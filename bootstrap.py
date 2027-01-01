#!/usr/bin/env python3
"""Set up the decompilation: get the tools, split the original programs, write build.ninja and objdiff.json.

config/ has a folder for each build of the game, named after its version, and in it one for each program of that build:
PROGRAM_PLATFORM_PROFILE. So 1.10.155.0/fallout4_pc_final is a version. Those whose original files are not there are left out.

Run it again after adding a source file or editing anything in config/. A program is only split again when it or the splitter changed."""
import argparse
import hashlib
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent
DEFAULT = "1.10.155.0/fallout4_pc_final"
WINDOWS = os.name == "nt"
TOOLS_DIR = Path("build/tools")
GITHUB = "https://github.com"
DELINK = f"{GITHUB}/HaydnTrigg/delink/releases/download/v0.20.0"
OBJDIFF = f"{GITHUB}/encounter/objdiff/releases/download/v3.8.3"
TOOLS = {
    "delink": (f"{DELINK}/delink-windows-x86_64.exe", "32f0d346b72a2e0ede3a8b1562365c2b4380f6f2993bc072cc4fabec8c16191e") if WINDOWS else
              (f"{DELINK}/delink-linux-x86_64", "ef0b1f394de236b63dd3ac7cc00daae3366385d50bf3cd19b3b74f32cd94958a"),
    "objdiff-cli": (f"{OBJDIFF}/objdiff-cli-windows-x86_64.exe", "dd12dfb5e9e94a7f6c949a37e1815963cf2cffe4c87b4999b7ebc8c15b398a1f")
                   if WINDOWS else
                   (f"{OBJDIFF}/objdiff-cli-linux-x86_64", "e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008"),
}
if not WINDOWS:  # runs cl.exe without Wine
    TOOLS["wibo"] = (f"{GITHUB}/decompals/wibo/releases/download/1.3.0/wibo-i686",
                     "0c84510f18d3236771d31865900b3cf99911541f1c2cda2895f9be287cabe191")
COMPILERS = {  # tools/get_compiler.py gets them
    "17.00.61030": Path("build/compilers/vc110-17.00.61030"),  # Visual C++ 2012 Update 5: the game
    "16.00.40219": Path("build/compilers/vc100-16.00.40219"),  # 2010 SP1: libpng, PCRE, expat and one object of zlib
    "15.00.30729": Path("build/compilers/vc90-15.00.30729"),  # 2008 SP1, build 207: nvapi
    "14.00.50727": Path("build/compilers/vc80-14.00.50727"),  # 2005 SP1: the audio library of the DirectX SDK
}
INCLUDED = re.compile(r"/xmltok_(impl|ns)\.c$")  # files of source/external that others include: they are not built on their own
PART = re.compile(r"\.(part\d+|inline)(?=\.\w+$)")


def load_json(path):
    """JSON with // comments on their own lines."""
    return json.loads(re.sub(r"^\s*//.*$", "", Path(path).read_text(encoding="utf-8"), flags=re.MULTILINE))


def versions():
    found = sorted(p.parent.relative_to(ROOT / "config").as_posix() for p in (ROOT / "config").glob("*/*/config.json"))
    return sorted(found, key=lambda version: version != DEFAULT)


def find(text):
    """The version that a text means: its name, or a part that no other has, such as beta."""
    found = [v for v in versions() if v == text] or [v for v in versions() if text in v]
    if len(found) != 1:
        raise SystemExit(f"{text!r} is {'more than one version' if found else 'no version'}:\n  " + "\n  ".join(found or versions()))
    return found[0]


def config_dir(version):
    return ROOT / "config" / version


def build_dir(version):
    return ROOT / "build" / version


def load_config(version):
    """config.json. A program that `shares_parts` with another of its build takes the flags of the older parts from there."""
    config = load_json(config_dir(version) / "config.json")
    if "shares_parts" in config:
        other = load_json(config_dir(version.split("/")[0] + "/" + config["shares_parts"]) / "config.json")
        for key in ("cflags", "source_cflags"):
            config[key] = {**{k: v for k, v in other[key].items() if key == "cflags" or is_part(k)}, **config[key]}
    return config


def is_part(source):
    """Whether a file holds older code that is not converted yet: FILE.part2.cpp."""
    return re.search(r"\.part\d+\.\w+$", source) is not None


def originals(version, config):
    return [ROOT / "orig" / version / f"{config['executable']}.{kind}" for kind in ("exe", "pdb")]


def sources(version):
    """{source file: its object of the original} of a program."""
    return {source: target for library in load_json(config_dir(version) / "objects.json").values() for source, target in library["objects"].items()}


def find_source(version, name):
    """A file of a program, given with or without versions/<build>/source, and its object of the original."""
    known, build = sources(version), version.split("/")[0]
    path = PART.sub("", Path(os.path.relpath(name, ROOT)).as_posix())
    for source in (path, f"versions/{build}/source/" + PART.sub("", name.replace("\\", "/")).removeprefix("source/")):
        if source in known:
            return source, known[source]
    raise SystemExit(f"{name} is not in config/{version}/objects.json")


def parts(source):
    """A source file and those that go on where it cannot yet: FILE.part2.cpp and so on have other headers, and FILE.inline.cpp asks for the inline
    functions and templates of the original's headers."""
    path = ROOT / source
    more = sorted(path.parent.glob(f"{glob_escape(path.stem)}.part*{path.suffix}"), key=lambda p: int(re.search(r"\.part(\d+)\.", p.name)[1]))
    return [p.relative_to(ROOT).as_posix() for p in [path, *more, path.with_name(path.stem + ".inline.cpp")] if p.exists()]


def glob_escape(text):
    return re.sub(r"([*?\[])", r"[\1]", text)


def object_path(version, source):
    """The object of a source file with all its parts."""
    return f"build/{version}/obj/{source.split('/source/', 1)[1].rsplit('.', 1)[0]}.obj"


def part_path(version, source):
    """The object of one file. The programs of a build share those of the older parts."""
    folder = version.split("/")[0] if is_part(source) else version
    return f"build/{folder}/part/{source.split('/source/', 1)[1]}.obj"


def names_path(source):
    """What the original calls the functions and variables that the source has other names for."""
    build, inside = re.fullmatch(r"versions/([^/]+)/source/(.*)", source).groups()
    return f"config/{build}/names/{inside}.json"


def flags_of(config, name):
    entry = config["cflags"][name]
    return (flags_of(config, entry["base"]) if "base" in entry else []) + entry["flags"]


def defines_of(config, source):
    """Macros that only this source needs, as flags: config.json has them by the source's name, and they hold for its FILE.inline.cpp, too."""
    if is_part(source):
        return []
    path = re.sub(r"\.inline(\.\w+)$", "", source)
    entry = config.get("source_defines", {})
    return ["/D" + x for x in entry.get(source) or entry.get(path) or next((entry[path + e] for e in (".cpp", ".cxx", ".c") if path + e in entry), [])]


def flags_name(config, library, source):
    """The name of the flags of a file: its own, or those of its library. The parts are older code, with flags of their own."""
    if source in config["source_cflags"]:
        return config["source_cflags"][source]
    return library["part_cflags"] if is_part(source) else library["cflags"]


def compiler_of(config, name):
    """The version of the compiler that goes with flags: most have that of the program."""
    return config["cflags"][name].get("compiler", config["compiler"])


def command(compiler, build, flags):
    """The compiler and its flags, without the source file. WIBO in the environment is another build of wibo: see docs/setup.md."""
    folder = ROOT / COMPILERS[compiler]
    native = lambda p: str(p) if WINDOWS else "Z:" + str(p).replace("/", "\\")
    include = [ROOT / "versions" / build / "source", ROOT / "versions" / build / "include", folder / "include",
               *(p for p in (folder / "sdk/shared", folder / "sdk/um") if p.exists())]
    return [*([] if WINDOWS else [os.environ.get("WIBO") or str(ROOT / TOOLS_DIR / "wibo")]), str(folder / "bin/cl.exe"), "/nologo", "/c", "/Gy", *flags,
            *("/I" + native(p) for p in include)]


def sha256(path):
    with open(path, "rb") as file:
        return hashlib.file_digest(file, "sha256").hexdigest()


def get_tools():
    for name, (url, digest) in TOOLS.items():
        path = ROOT / TOOLS_DIR / (name + (".exe" if WINDOWS else ""))
        if not path.exists() or sha256(path) != digest:
            print(f"Downloading {url}")
            path.parent.mkdir(parents=True, exist_ok=True)
            partial = path.with_name(path.name + ".part")
            with urllib.request.urlopen(url) as response, partial.open("wb") as file:
                shutil.copyfileobj(response, file)
            if sha256(partial) != digest:
                raise SystemExit(f"{url} is not the expected file")
            partial.replace(path)
        path.chmod(0o755)


def get_compiler(version):
    folder = ROOT / COMPILERS[version]
    if not (folder / "bin/cl.exe").exists():
        sys.path.insert(0, str(ROOT / "tools"))
        import get_compiler as package
        package.install(folder, ROOT / "build/downloads", version)


def get_originals(version, config, folder):
    """Whether the program and its PDB are in orig/<version>. Those in the folder given with --orig are linked there, or copied."""
    for path, digest in zip(originals(version, config), (config["sha256"]["exe"], config["sha256"]["pdb"])):
        if not path.exists():
            given = folder / path.name if folder else None
            if not given or not given.is_file():
                print(f"{version}: left out, because {path.relative_to(ROOT)} is missing. Pass --orig with the folder that has {path.name}")
                return False
            if sha256(given) != digest:
                raise SystemExit(f"{given}: this is another build. SHA-256 must be {digest}")
            path.parent.mkdir(parents=True, exist_ok=True)
            try:
                os.link(given, path)
            except OSError:
                shutil.copyfile(given, path)
        checked = build_dir(version) / f"{path.name}.checked"
        stamp = f"{path.stat().st_size} {path.stat().st_mtime_ns} {digest}"
        if not checked.exists() or checked.read_text() != stamp:
            if sha256(path) != digest:
                raise SystemExit(f"{path}: this is another build. SHA-256 must be {digest}")
            checked.parent.mkdir(parents=True, exist_ok=True)
            checked.write_text(stamp)
    return True


def split(version, config, force):
    """One object for each of the original's, in build/<version>/target."""
    target, stamp = build_dir(version) / "target", build_dir(version) / "split.stamp"
    state = "\n".join([*config["sha256"].values(), TOOLS["delink"][1]])
    if not force and target.exists() and stamp.exists() and stamp.read_text() == state:
        return
    print(f"{version}: splitting the program. This takes some minutes.", flush=True)
    stamp.unlink(missing_ok=True)
    build_dir(version).mkdir(parents=True, exist_ok=True)
    exe, pdb = originals(version, config)
    with tempfile.TemporaryDirectory(dir=build_dir(version), prefix="split-") as work:
        subprocess.run([ROOT / TOOLS_DIR / ("delink" + (".exe" if WINDOWS else "")), "pe-split", "--deduplicate", exe, "--pdb", pdb, "-o",
                        Path(work) / "target"], check=True, env={**os.environ, "RUST_LOG": "warn"})
        (Path(work) / "target/inlined_functions.txt").unlink(missing_ok=True)
        if target.exists():
            shutil.rmtree(target)
        (Path(work) / "target").replace(target)
    stamp.write_text(state)


def escape(path):
    return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def quote(words):
    words = [str(w) for w in words]
    return (subprocess.list2cmdline(words) if WINDOWS else shlex.join(words)).replace("$", "$$")


def generate(chosen):
    """build.ninja, objdiff.json and compile_commands.json."""
    python = sys.executable
    ninja = ["# Generated by bootstrap.py", "ninja_required_version = 1.7", "builddir = build", "",
             "rule cl", f"  command = {quote([python, 'tools/cl.py'])} $out.d $out $in -- $cl", "  description = CL $in", "  depfile = $out.d",
             "  deps = gcc", "",
             "rule join", f"  command = {quote([python, 'tools/cl.py'])} --join $out $names $in", "  description = JOIN $out", "",
             "rule progress", f"  command = {quote([python, 'tools/progress.py'])} $args", "  description = PROGRESS", "  pool = console", ""]
    units, commands, made, builds, unlisted, other, categories = [], [], {}, {}, set(), set(), {}
    for version, config in chosen.items():
        build, objects, count = version.split("/")[0], [], 0
        listed = set()
        for library, entry in load_json(config_dir(version) / "objects.json").items():
            for source, target in entry["objects"].items():
                count += 1
                found = parts(source)
                listed.update(found)
                cflags = {part: flags_name(config, entry, part) for part in found}
                other.update(part for part in found if compiler_of(config, cflags[part]) not in COMPILERS)
                found = [part for part in found if part not in other]
                unit = {"name": f"{version}/{library}/{source.split('/source/', 1)[1].rsplit('.', 1)[0]}",
                        "target_path": f"build/{version}/target/{target}",
                        "metadata": {"source_path": source, "progress_categories": [f"{version}/{library}"]}}
                categories[f"{version}/{library}"] = f"{version.split('/')[1]} {library}"
                if found:
                    obj = object_path(version, source)
                    unit["base_path"] = obj
                    objects.append(obj)
                    if obj not in made:
                        raw = []
                        for part in found:
                            cl = command(compiler_of(config, cflags[part]), build, flags_of(config, cflags[part]) + defines_of(config, part))
                            out = part_path(version, part)
                            raw.append(out)
                            if out in made:
                                continue
                            made[out] = True
                            ninja += [f"build {escape(out)}: cl {escape(part)} | tools/cl.py", f"  cl = {quote(cl)}", ""]
                            commands.append({"directory": str(ROOT), "file": str(ROOT / part), "arguments": ["cl.exe", *cl[1 if WINDOWS else 2:], part]})
                        names = names_path(source)
                        given = f" {escape(names)}" if (ROOT / names).exists() else ""
                        ninja += [f"build {escape(obj)}: join {' '.join(map(escape, raw))} | tools/cl.py tools/coff.py{given}",
                                  f"  names = {quote([names])}", ""]
                        made[obj] = True
                units.append(unit)
        ninja += [f"build {escape(version)}: phony {' '.join(map(escape, objects))}", ""]
        builds.setdefault(build, []).append(version)
        known = {s.rsplit(".", 1)[0] for v in versions() if v.startswith(build + "/") for s in sources(v)}
        unlisted.update(p.relative_to(ROOT).as_posix() for p in (ROOT / "versions" / build / "source").rglob("*.c*")
                        if PART.sub("", p.relative_to(ROOT).as_posix()).rsplit(".", 1)[0] not in known and not INCLUDED.search(p.as_posix()))
        print(f"{version}: {count} objects, {len(objects)} with source")
    for build, found in builds.items():
        ninja += [f"build {escape(build)}: phony {' '.join(map(escape, found))}", ""]
    ninja += ["build progress: progress | " + " ".join(map(escape, chosen)), "", "build readme: progress | " + " ".join(map(escape, chosen)),
              "  args = --readme README.md", "", "default " + " ".join(map(escape, chosen)), ""]
    if other:
        print(f"{len(other)} files are not built, because they need another compiler: see docs/setup.md")
    for path in sorted(unlisted):
        print(f"WARNING: {path} is in no objects.json, so it is not built")
    (ROOT / "build.ninja").write_text("\n".join(ninja), encoding="utf-8")
    (ROOT / "compile_commands.json").write_text(json.dumps(commands, indent=1) + "\n", encoding="utf-8")
    project = {"$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json", "min_version": "3.0.0",
               "custom_make": "ninja", "build_target": False, "build_base": True,
               "watch_patterns": ["*.c", "*.cpp", "*.cxx", "*.h", "*.inl", "*.json"], "units": units,
               "progress_categories": [{"id": k, "name": v} for k, v in categories.items()]}
    (ROOT / "objdiff.json").write_text(json.dumps(project, indent=1) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--orig", type=Path, help="the folder with Fallout4.exe and Fallout4.pdb, Fallout4Beta.exe and Fallout4Beta.pdb")
    parser.add_argument("--force-split", action="store_true", help="split again even if nothing changed")
    args = parser.parse_args()
    if sys.version_info < (3, 12):
        raise SystemExit("Python 3.12 or later is needed")
    folder = args.orig.resolve() if args.orig else None
    os.chdir(ROOT)
    chosen = {v: c for v, c in ((v, load_config(v)) for v in versions()) if get_originals(v, c, folder)}
    if not chosen:
        raise SystemExit("No original files: see README.md, Getting started")
    get_tools()
    for compiler in sorted({compiler_of(c, name) for c in chosen.values() for name in c["cflags"]} & COMPILERS.keys()):
        get_compiler(compiler)
    for version, config in chosen.items():
        split(version, config, args.force_split)
    generate(chosen)


if __name__ == "__main__":
    main()
