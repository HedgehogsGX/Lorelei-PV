#!/usr/bin/env python3
"""Restore the Lorelei PV handover into this checkout, or verify it offline."""
import argparse
import csv
import hashlib
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
REPO = "HedgehogsGX/Lorelei-PV"
TAG = "handover-v1"
REFERENCE = "AWC-G6WpxJLc2ss.mp4"
DAYLIGHT = "F-Afterglow-B-Daylight.mp4"
REFRACTION = "LORELEI-Refraction.mp4"
SETS = {
    "110": {REFERENCE, "LORELEI-110.mp4", "LORELEI-110-F.mp4"},
    "refraction": {REFERENCE, "F-Refraction-Opening-1m50.mp4", REFRACTION, DAYLIGHT},
    "resonance": {DAYLIGHT, REFRACTION, "LORELEI-Resonance.mp4",
                  "F-Resonance-F-Before-and-After.mp4"},
}


def valid(path, row):
    if not path.is_file() or path.stat().st_size != int(row["bytes"]):
        return False
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest() == row["sha256"]


def restore(path, row, options):
    asset = row["release_asset"]
    if Path(asset).name != asset or not path.resolve().is_relative_to(ROOT):
        raise ValueError("Unexpected destination in manifest")
    if not options.from_dir and not shutil.which("gh"):
        raise RuntimeError("Install GitHub CLI and run 'gh auth login', or use --from-dir.")
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=".handover-", dir=path.parent) as folder:
        temp = Path(folder) / asset
        if options.from_dir:
            shutil.copyfile(options.from_dir / asset, temp)
        else:
            subprocess.run(["gh", "release", "download", TAG, "--repo", options.repo,
                            "--pattern", asset, "--dir", folder], check=True)
        if not valid(temp, row):
            raise ValueError("Downloaded file did not match the expected size or SHA-256")
        if path.exists() or path.is_symlink():
            raise FileExistsError("Destination already exists")
        temp.rename(path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true", help="Verify files without downloading")
    mode.add_argument("--list", action="store_true", help="Show release downloads and destinations")
    parser.add_argument("--only", choices=SETS, help="Select one film with its review and rebuild media")
    parser.add_argument("--from-dir", type=Path, help="Use a folder of release downloads instead of GitHub")
    parser.add_argument("--repo", default=REPO, help="GitHub owner/repo if transferred")
    args = parser.parse_args()
    with (ROOT / "handover.csv").open(encoding="utf-8", newline="") as file:
        rows = list(csv.DictReader(file))
    assets = [row for row in rows if row["release_asset"]]
    if args.only:
        assets = [row for row in assets if row["release_asset"] in SETS[args.only]]
        if {row["release_asset"] for row in assets} != SETS[args.only]:
            parser.error("The requested set is incomplete in handover.csv")
    size = sum(int(row["bytes"]) for row in assets)
    print(f"{len(assets)} release files · {size / 1e9:.2f} GB", flush=True)
    if args.list:
        for row in assets:
            print(f"{int(row['bytes']) / 1e6:7.1f} MB  {row['release_asset']}  →  {row['path']}")
        return 0

    # Check Git files as well, including when the checkout came from a source ZIP.
    selected = [row for row in rows if not row["release_asset"]] + assets
    problems = 0
    restored = 0
    for row in selected:
        path = ROOT / row["path"]
        try:
            if path.exists() or path.is_symlink():
                if not valid(path, row):
                    raise ValueError("Changed or incomplete. Kept existing file.")
            elif args.check or not row["release_asset"]:
                raise ValueError("Missing release file" if row["release_asset"] else "Missing source file")
            else:
                print(f"Restoring {row['path']} …", flush=True)
                restore(path, row, args)
                restored += 1
        except (OSError, ValueError, RuntimeError, subprocess.CalledProcessError) as exc:
            print(f"{row['path']} — {exc}", file=sys.stderr)
            problems += 1
            if isinstance(exc, (RuntimeError, subprocess.CalledProcessError)):
                print("Check GitHub access and retry. Verified files stay in place.", file=sys.stderr)
                return 1
    print(f"Verified {len(selected) - problems}/{len(selected)} files · "
          f"{restored} restored · {problems} issues")
    return int(problems > 0)


if __name__ == "__main__":
    sys.exit(main())
