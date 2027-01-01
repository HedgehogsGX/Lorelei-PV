"""Cut the two Daylight excerpts from freshly rendered silent segments."""
from pathlib import Path
from fractions import Fraction
import argparse
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "F - Afterglow" / "Source"))
import project as film


def excerpt(folder, name, first, end):
    stage = folder / "plates"
    a, b = film.CUTS[first], film.CUTS[end]
    listing = ["ffconcat version 1.0"]
    for index in range(first, end):
        length = film.CUTS[index + 1] - film.CUTS[index]
        clip = stage / f"B{index}.mp4"
        film.check_video(clip, length)
        listing.extend([f"file '{clip.name}'", "duration " + film.fmt(Fraction(length, 60))])
    playlist = stage / f"preview-{first}.ffconcat"
    playlist.write_text("\n".join(listing) + "\n")
    # The one-segment Garden excerpt was delivered without chapters.
    notes = None
    if end - first > 1:
        notes = stage / f"preview-{first}.ffmeta"
        notes.write_text(film.chapter_table(a, b))
    film.sound(["-f", "concat", "-safe", "0", "-i", playlist],
               folder / (name + " - Daylight.mp4"), a, b, 1920, 60,
               chapters=notes, title="LORELEI · F · " + name)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    dest = parser.parse_args().directory.resolve()
    excerpt(dest, "The garden", 1, 2)
    excerpt(dest, "Spire and return", 5, 8)
