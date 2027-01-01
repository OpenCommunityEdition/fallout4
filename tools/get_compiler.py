"""Get Microsoft's Visual C++ 2012 Update 5 (cl 17.00.61030) and the Windows 8 SDK headers, without installing anything.

They come from Microsoft's own free disc images. Of their 3 GB only the packages with the compiler and the headers are downloaded, 270 MB.
7-Zip takes them apart."""
import concurrent.futures
import hashlib
import shutil
import struct
import sys
import tempfile
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from msi_read import msi_paths, run7  # noqa: E402

LINKS = "https://download.microsoft.com/download/1/"
# An image, and the pieces of it that are needed: offset, size, SHA-256. The first piece is the image's directory.
IMAGES = [
    (LINKS + "7/A/17A8493D-BB25-4811-8242-CCCB74EF982E/VS2012.5.iso", [
        (0, 565248, "192e63a443a5f151d803462dac00760cc08c403d2d9bda5be6f5300287d964f9"),
        (1491499008, 164333568, "10019536df13fc6e1a36b24ad98ad9d480c22432c6a865f22211571ce205c571"),
        (2463700992, 391168, "5abd86df450e7c3fd3a94c9cb3463795e0d5cbc46f73576525b51ca416ef1371")],
     ["packages/vc_compilercore86", "packages/vc_compilercore", "packages/vc_librarycore86", "packages/vc_librarycore",
      "packages/vc_compilercore86res/enu"]),
    (LINKS + "F/5/1F519CC5-0B90-4EA3-8159-33BFB97EF4D9/VS2012_WDX_ENU.iso", [
        (0, 1351680, "21bbe16d7115b474661f2733f6791a08d7e8f8c97f07638e19f5686f0d284bb3"),
        (143230976, 108341248, "f39383abf6773969c3cf010a37872bf5b5de3ba50f25ef91c93d2c83b9da1180")], ["packages/Windows_SDK"]),
]
SDK = ("Windows Software Development Kit-x86_en-us.msi", "Windows Software Development Kit for Metro style Apps-x86_en-us.msi")
BLOCK = 8 << 20


class Image:
    """A disc image of which only some pieces are there."""

    def __init__(self, url, pieces, folder):
        self.pieces = []
        for offset, size, digest in pieces:
            path = folder / f"{url.rsplit('/', 1)[1]}.{offset}"
            if not path.exists() or hashlib.sha256(path.read_bytes()).hexdigest() != digest:
                data = self.download(url, offset, size)
                if hashlib.sha256(data).hexdigest() != digest:
                    raise SystemExit(f"{url}: bytes {offset} to {offset + size - 1} are not the expected ones")
                path.write_bytes(data)
            self.pieces.append((offset, path.read_bytes()))

    @staticmethod
    def download(url, offset, size):
        print(f"Downloading {size / 1e6:.0f} MB of {url}", flush=True)

        def part(start):
            end = min(start + BLOCK, offset + size) - 1
            for attempt in range(5):
                try:
                    request = urllib.request.Request(url, headers={"Range": f"bytes={start}-{end}"})
                    with urllib.request.urlopen(request, timeout=60) as response:
                        data = response.read()
                    if len(data) == end - start + 1:
                        return data
                except OSError as error:
                    if attempt == 4:
                        raise SystemExit(f"{url}: {error}")
            raise SystemExit(f"{url}: incomplete download")

        with concurrent.futures.ThreadPoolExecutor(8) as pool:
            return b"".join(pool.map(part, range(offset, offset + size, BLOCK)))

    def read(self, offset, size):
        for start, data in self.pieces:
            if start <= offset and offset + size <= start + len(data):
                return data[offset - start:offset - start + size]
        raise SystemExit(f"the pieces of the image do not hold {offset:#x}")

    def files(self):
        """(path, offset, size) of every file: the directory of ISO 9660, that of Joliet if there is one."""
        heads = {self.read(s * 2048, 6): s for s in range(20, 15, -1)}
        joliet = b"\x02CD001" in heads
        sector = heads[b"\x02CD001" if joliet else b"\x01CD001"]

        def walk(record, path):
            at, size = struct.unpack_from("<I", record, 2)[0] * 2048, struct.unpack_from("<I", record, 10)[0]
            data, i = self.read(at, size), 0
            while i < len(data):
                if not data[i]:
                    i = (i // 2048 + 1) * 2048  # records do not cross sectors
                    continue
                entry = data[i:i + data[i]]
                i += data[i]
                name = entry[33:33 + entry[32]]
                if name in (b"\0", b"\1"):
                    continue
                name = path + name.decode("utf-16-be" if joliet else "latin1").split(";")[0]
                if entry[25] & 2:
                    yield from walk(entry, name + "/")
                else:
                    yield name, struct.unpack_from("<I", entry, 2)[0] * 2048, struct.unpack_from("<I", entry, 10)[0]

        yield from walk(self.read(sector * 2048 + 156, 34), "")


def unpack(package, output, temp):
    """Put the files of an installer where it would. It gives them their names; they are in the cabinets beside it or in itself."""
    streams = temp / "streams"
    run7("x", "-y", f"-o{streams}", package)
    names = msi_paths(str(streams))
    cabinets = [*package.parent.glob("*.cab"), *(p for p in streams.iterdir() if p.is_file() and p.open("rb").read(4) == b"MSCF")]
    for cabinet in cabinets:
        run7("x", "-y", f"-o{temp / 'files'}", cabinet)
        for path in (temp / "files").iterdir():
            if path.name in names:
                to = output / names[path.name].lstrip("/")
                if output.resolve() not in to.resolve().parents:
                    raise SystemExit(f"{package}: {names[path.name]}")
                to.parent.mkdir(parents=True, exist_ok=True)
                path.replace(to)
        shutil.rmtree(temp / "files")
    shutil.rmtree(streams)


def install(folder, downloads):
    """folder/bin/cl.exe (x64 compiler that runs on x86), folder/include and folder/sdk."""
    downloads.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=downloads) as temp:
        temp = Path(temp)
        for number, (url, pieces, wanted) in enumerate(IMAGES):
            image = Image(url, pieces, downloads)
            for name, offset, size in image.files():
                if name.rpartition("/")[0] in wanted:
                    path = temp / str(number) / name
                    path.parent.mkdir(parents=True, exist_ok=True)
                    path.write_bytes(image.read(offset, size))
            for package in sorted((temp / str(number)).rglob("*.msi")):
                if "Windows_SDK" not in package.parts or package.name in SDK:
                    unpack(package, temp / "out", temp)
        studio = temp / "out/Program Files/Microsoft Visual Studio 11.0"
        new = temp / "new"
        shutil.copytree(studio / "VC/bin/x86_amd64", new / "bin")
        for name in ("VC/redist/x86/Microsoft.VC110.CRT/msvcr110.dll", "VC/redist/x86/Microsoft.VC110.CRT/msvcp110.dll",
                     "Common7/IDE/mspdb110.dll", "Common7/IDE/mspdbcore.dll"):
            shutil.copy(studio / name, new / "bin")
        # wibo looks for the messages in the folder of language 0, and cannot move the file from the address it asks for, where the
        # compiler is. It holds no code, so any other address will do.
        shutil.copytree(new / "bin/1033", new / "bin/0")
        messages = new / "bin/0/clui.dll"
        data = bytearray(messages.read_bytes())
        struct.pack_into("<I", data, struct.unpack_from("<I", data, 60)[0] + 52, 0x5D000000)
        messages.write_bytes(data)
        shutil.copytree(studio / "VC/include", new / "include")
        for part in ("shared", "um"):
            shutil.copytree(temp / "out/Windows Kits/8.0/Include" / part, new / "sdk" / part)
        folder.parent.mkdir(parents=True, exist_ok=True)
        new.replace(folder)
