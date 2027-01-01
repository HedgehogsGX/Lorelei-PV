"""Portable, uncompressed glTF 2.0 copy of the film sculpture and its lenses."""
import argparse
import json
from pathlib import Path
import struct
import subprocess
import numpy as np
from PIL import Image

source = Path(__file__).resolve().parent.parent
art = source / "Art"
parser = argparse.ArgumentParser()
parser.add_argument("destination", nargs="?", type=Path, default=art / "Loreley.glb")
parser.add_argument("--renderer", type=Path, help="Built renderer for fresh camera matrices")
opt = parser.parse_args()
presets = ["228", "b66", "b74", "b83", "b91", "220", "b484", "b509.6", "b517", "b486.7", "232", "235"]
names = ["The monument", "On the knee", "In the aspen", "Above the river", "The path",
         "Front study", "In sunlight", "Above the garden", "Petal drift", "The eyelid",
         "Photograph I", "Photograph II"]
lens_file = source / "Sculpture" / "Lenses.txt"
if opt.renderer:
    rows = subprocess.check_output([opt.renderer.resolve(), "--cameras", *presets], cwd=source)
    assert len(rows.splitlines()) == len(presets)
    lens_file.write_bytes(rows)
rows = np.loadtxt(lens_file)
assert rows.shape == (len(presets), 15)

with (art / "Monument.mesh").open("rb") as f:
    num, face_count = struct.unpack("<II", f.read(8))
    data = np.fromfile(f, dtype="<f4", count=7*num).reshape(num, 7)
    indices = np.fromfile(f, dtype="<u4", count=3*face_count)
    assert len(indices) == 3*face_count and indices.max() < num and not f.read(1)
xyz = data[:, :3]
normals = data[:, 3:6]
ao = np.clip(data[:, 6], 0, 1)
assert np.isfinite(data).all()
assert np.all(np.abs(np.linalg.norm(normals, axis=1) - 1) < .0001)
# An approximate presentation scale in metres. The local origin is the sole
# of the plinth, and the film's Y-up orientation is retained.
scale = .2
origin = np.array([0, xyz[:, 1].min(), 0], dtype="<f4")
vertices = ((xyz - origin) * scale).astype("<f4")

# Sample the film's stone colour into the vertices. This needs no light rig
# or UV extension in the receiving renderer. The actual chips are geometry.
albedo = np.asarray(Image.open(art / "marble_rock_01_diff.jpg").convert("RGB"), dtype="f") / 255
albedo = ((albedo + .055)/1.055)**2.4
def sample(pos):
    weights = normals**4
    weights /= np.maximum(weights.sum(axis=1, keepdims=True), .001)
    shade = np.zeros((num,3), dtype="f")
    h, w = albedo.shape[:2]
    for i, (s, t) in enumerate([(2,1), (0,2), (0,1)]):
        u = (np.mod(pos[:,s],1)*w).astype("i") % w
        v = (np.mod(pos[:,t],1)*h).astype("i") % h
        shade += albedo[v,u] * weights[:,i,None]
    return shade
tone = .48 + .91*sample(xyz*.761) + .38*sample(xyz*.761*3+.61)[:,1,None]
tone *= np.array([.765,.724,.69])[None,:]
tone *= (.228 + .772*ao**1.93)[:,None]
colors = np.ones((num,4),dtype="u1")*255
colors[:,:3] = np.round(np.clip(tone,0,1)*255).astype("u1")

root = {
    "asset":{"version":"2.0","generator":"Lorelei · Sculpture / export.py"},
    "scene":0, "scenes":[{"name":"Loreley","nodes":list(range(len(names)+1))}],
    "nodes":[{"mesh":0,"name":"Loreley · seated figure and limestone plinth"}],
    "cameras":[], "buffers":[], "bufferViews":[], "accessors":[],
    "meshes":[{"name":"Loreley","primitives":[{"attributes":{"POSITION":0,"NORMAL":1,"COLOR_0":2},
                "indices":3,"material":0,"mode":4}]}],
    "materials":[{"name":"Weathered limestone","pbrMetallicRoughness":{
        "baseColorFactor":[1,1,1,1],"metallicFactor":0,"roughnessFactor":.76}}],
    "extras":{"study":"Sculpted for LORELEI after the 1979 Loreley by Mariano Pinton.",
              "metresPerSceneUnit":scale,"filmOrigin":(-origin * scale).tolist()}
}
payload = bytearray()
def attr(a, shape, kind, target=34962, normalized=False, bounds=False):
    item = {"bufferView":len(root["bufferViews"]), "type":shape, "componentType":kind, "count":len(a)}
    if normalized:
        item["normalized"] = True
    if bounds:
        item["min"] = a.min(axis=0).tolist()
        item["max"] = a.max(axis=0).tolist()
    root["accessors"].append(item)
    root["bufferViews"].append({"buffer":0,"byteOffset":len(payload),"byteLength":a.nbytes,"target":target})
    payload.extend(a.tobytes(order="C"))
attr(vertices, "VEC3", 5126, bounds=True)
attr(normals, "VEC3", 5126)
attr(colors, "VEC4", 5121, normalized=True)
attr(indices, "SCALAR", 5125, target=34963)
root["buffers"].append({"byteLength":len(payload)})
for i, (row, preset, name) in enumerate(zip(rows,presets,names)):
    seconds, fov, focus = row[:3]
    transform = np.eye(4)
    transform[:3,:3] = row[3:12].reshape(3,3).T
    transform[:3,3] = (row[12:15]-origin)*scale
    assert np.isclose(np.linalg.det(transform),1,atol=1e-5)
    root["nodes"].append({"name":name,"camera":i,"matrix":transform.T.ravel().tolist()})
    root["cameras"].append({"name":name,"type":"perspective",
        "perspective":{"aspectRatio":16/9,"yfov":fov,"znear":.0016,"zfar":300},
        "extras":{"cue":preset, "focusDistance":focus*scale}})
header = json.dumps(root,ensure_ascii=False,allow_nan=False,separators=(",",":")).encode("utf8")
header += b" " * ((-len(header))%4)
assert len(payload)%4 == 0
with opt.destination.open("wb") as f:
    f.write(struct.pack("<4sIII4s",b"glTF",2,28+len(header)+len(payload),len(header),b"JSON"))
    f.write(header)
    f.write(struct.pack("<I4s",len(payload),b"BIN\x00"))
    f.write(payload)
print(f"{opt.destination}  {num:,} vertices, {face_count:,} triangles, {len(names)} cameras")
