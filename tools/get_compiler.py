"""Get Microsoft's Visual C++ 2012 Update 5 (cl 17.00.61030) and the Windows 8 SDK headers, and the three older compilers of a few libraries, without
installing anything.

They come from Microsoft's own free disc images. Of their 3 GB only the packages with the compiler and the headers are downloaded, 270 MB. The older ones
are 160 MB: 2010 SP1 is an update of the Windows SDK 7.1, 2008 SP1 is that of the Windows Driver Kit 7.1, and 2005 SP1 that of the Windows SDK for Vista.
7-Zip takes them apart.

  tools/get_compiler.py VERSION FOLDER [DOWNLOADS]     only this compiler, in FOLDER"""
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

DOWNLOAD = "https://download.microsoft.com/download/"
LINKS = DOWNLOAD + "1/"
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
# The older compilers: what is downloaded of which image, as name, offset, size, SHA-256. A few files are enough here, and two of these images have no
# directory that Image.files could read.
KIT = DOWNLOAD + "4/A/2/4A25C7D5-EFBE-4182-B6A9-AE6850409A78/GRMWDK_EN_7600_1.ISO"  # the Windows Driver Kit 7.1
KIT_HEADERS = [
    ("headers.msi", 191240192, 227840, "8d958e7eed5e5e86ae666204ec8f786cdae13cc57b37791afb02534f01dfade5"),
    ("headers_cab001.cab", 191469568, 6821830, "96f84aa6cf8d7b36e74c5fa0fc13e42bf0e99fe7b06407377800cb0a32ce1bfb")]
OLDER = {
    "16.00.40219": [(DOWNLOAD + "7/5/0/75040801-126C-4591-BCE4-4CD1FD1499AA/VC-Compiler-KB2519277.exe", [
        ("update.exe", 0, 126890440, "46497a249dac03f8a6d6b4f4a737546246752ca751ae16c34127a1d784232645")]), (KIT, KIT_HEADERS)],
    "15.00.30729": [(KIT, [
        ("buildtools_x86fre.msi", 143777792, 135168, "cb2dff80b08d94744944bb64e884c0e4555038a3c773fc5e6cbae57930956097"),
        ("buildtools_x86fre_cab001.cab", 143912960, 18687841, "bcc532b9e55b5b1d8466894323380a56a19edbf88a5e1cec0078c56d6ee45ba7"),
        *KIT_HEADERS])],
    "14.00.50727": [(DOWNLOAD + "4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso", [
        ("compiler.msi", 111161344, 745984, "080e23e8de2d38949bc1ed9ea0dff64416a9c06b2b266c6a5f4921776b80ee0e"),
        ("compiler.cab", 86073344, 2670683, "30ac7b7293a8058f7c9755dd957ffa4cbefa050f43a37d1deee2a72c3bc053e4"),
        ("headers.cab", 73486336, 309314, "7c3c299fc96f9184e86378bf77c8c84d5bdf7deda21c2841623c3458e4887e3a"),
        ("runtime.cab", 14231552, 560042, "ce733a26f88a27485051b729bcd0c8157caf6084ad677bd60c2fb1f9bb4a77f9")])],
}
# Windows loads the run-time library of Visual C++ 2005 only with this beside it. Microsoft's own says 8.0.50727.762, but cl.exe asks for this version.
MANIFEST = """<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
    <noInheritable/>
    <assemblyIdentity type="win32" name="Microsoft.VC80.CRT" version="8.0.50608.0" processorArchitecture="x86" publicKeyToken="1fc8b3b9a1e18e3b"/>
    <file name="msvcr80.dll"/> <file name="msvcp80.dll"/> <file name="msvcm80.dll"/>
</assembly>
"""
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


def messages(folder):
    """wibo looks for the messages in the folder of language 0, and cannot move the file from the address it asks for, where the compiler is. It holds no
    code, so any other address will do."""
    shutil.copytree(folder / "1033", folder / "0")
    path = folder / "0/clui.dll"
    data = bytearray(path.read_bytes())
    struct.pack_into("<I", data, struct.unpack_from("<I", data, 60)[0] + 52, 0x5D000000)
    path.write_bytes(data)


def install_older(version, folder, downloads):
    """The same for a compiler of OLDER. folder/include has its headers and, for 2008 and 2010, those of Windows: it cannot read the ones of Windows 8."""
    with tempfile.TemporaryDirectory(dir=downloads) as temp:
        temp = Path(temp)
        packages, out, new = temp / "packages", temp / "out", temp / "new"
        packages.mkdir()
        for url, files in OLDER[version]:
            for name, offset, size, digest in files:
                (packages / name).write_bytes(Image(url, [(offset, size, digest)], downloads).read(offset, size))
        if version == "16.00.40219":
            run7("x", "-y", f"-o{temp / 'update'}", packages / "update.exe", "vc_stdx86.*")
            unpack(temp / "update/vc_stdx86.msi", out, temp)
            unpack(packages / "headers.msi", out, temp)
            studio = out / "Program Files/Microsoft Visual Studio 10.0"
            shutil.copytree(studio / "VC/bin/x86_amd64", new / "bin")
            for path in (*(out / "Win/System").glob("msvc?100.dll"), *(studio / "Common7/IDE").glob("ms*.dll")):
                shutil.copy(path, new / "bin")
            headers = [next((out / "WinDDK").iterdir()) / "inc/api", studio / "VC/include"]
        elif version == "15.00.30729":
            unpack(packages / "headers.msi", out, temp)
            unpack(packages / "buildtools_x86fre.msi", out, temp)
            kit = next((out / "WinDDK").iterdir())
            shutil.copytree(kit / "bin/x86/amd64", new / "bin")
            headers = [kit / "inc/api", kit / "inc/api/crt/stl70", kit / "inc/crt"]
        else:
            unpack(packages / "compiler.msi", out, temp)
            shutil.copytree(out / "VC/Bin/x86_x64", new / "bin")
            headers = [out / "VC/INCLUDE"]
            run7("x", "-y", f"-o{temp}", packages / "runtime.cab", "nosxs_msvc?80.dll.*")
            for path in temp.glob("nosxs_msvc?80.dll.*"):
                path.replace(new / "bin" / path.name[6:17])
            (new / "bin/Microsoft.VC80.CRT.manifest").write_text(MANIFEST, encoding="utf-8")
        for path in headers:  # where two have the same file, the last one wins
            shutil.copytree(path, new / "include", dirs_exist_ok=True)
        messages(new / "bin")
        folder.parent.mkdir(parents=True, exist_ok=True)
        new.replace(folder)


def install(folder, downloads, version="17.00.61030"):
    """folder/bin/cl.exe (x64 compiler that runs on x86), folder/include and, for 2012, folder/sdk."""
    downloads.mkdir(parents=True, exist_ok=True)
    if version in OLDER:
        return install_older(version, folder, downloads)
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
        messages(new / "bin")
        shutil.copytree(studio / "VC/include", new / "include")
        for part in ("shared", "um"):
            shutil.copytree(temp / "out/Windows Kits/8.0/Include" / part, new / "sdk" / part)
        folder.parent.mkdir(parents=True, exist_ok=True)
        new.replace(folder)


if __name__ == "__main__":
    if len(sys.argv) not in (3, 4) or sys.argv[1] not in ("17.00.61030", *OLDER):
        raise SystemExit(f"{__doc__}\n\nVERSION is 17.00.61030 or one of {', '.join(OLDER)}")
    install(Path(sys.argv[2]).resolve(), Path(sys.argv[3] if len(sys.argv) == 4 else "build/downloads").resolve(), sys.argv[1])
