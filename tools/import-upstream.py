#!/usr/bin/env python3
"""Import the pinned upstream release without modifying its contents."""
import hashlib
import pathlib
import tarfile
import tempfile
import urllib.request
import shutil

URL = "https://downloads.sourceforge.net/project/qmmp-dev/qmmp/2.4/qmmp-2.4.3.tar.bz2"
SHA256 = "4a50fe5df4704484e2855a39fe33f602e175e707d359bd92ca8a54008f2ecc25"
root = pathlib.Path(__file__).resolve().parents[1]
target = root / "upstream"
if target.exists():
    raise SystemExit("upstream already exists; refusing to overwrite")
with tempfile.TemporaryDirectory() as tmp:
    archive = pathlib.Path(tmp) / "source.tar.bz2"
    with urllib.request.urlopen(URL, timeout=120) as response, archive.open("wb") as out:
        shutil.copyfileobj(response, out)
    if hashlib.sha256(archive.read_bytes()).hexdigest() != SHA256:
        raise SystemExit("Upstream checksum mismatch")
    extracted = pathlib.Path(tmp) / "extracted"
    extracted.mkdir()
    with tarfile.open(archive, "r:bz2") as tar:
        tar.extractall(extracted, filter="data")
    entries = list(extracted.iterdir())
    if len(entries) != 1 or not (entries[0] / "CMakeLists.txt").is_file():
        raise SystemExit("Unexpected upstream layout")
    shutil.copytree(entries[0], target)
print("Imported Qmmp 2.4.3 into upstream/; review and commit the source.")
