#!/usr/bin/env python3
"""Run the compiler for ninja:  cl.py DEPFILE OBJECT SOURCE -- COMMAND...  (it adds the paths of both, and writes the headers to DEPFILE)

With --join instead of DEPFILE, make one object of several, with the original's names:  cl.py --join OBJECT NAMES PART..."""
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WINDOWS = os.name == "nt"


def native(path):
    """A path as the compiler sees it: wibo and Wine have / as Z:."""
    path = os.path.abspath(path)
    return path if WINDOWS else "Z:" + path.replace("/", "\\")


def split_includes(text):
    """(the #include lines that a file begins with, the file with one #include "{name}" in their place). The numbers of the lines stay the same."""
    lines = text.split("\n")
    last, taken = -1, []
    for i, line in enumerate(lines):
        if re.match(r"\s*#\s*include\b", line):
            last = i
            taken.append(line.strip())
        elif line.strip() and not line.lstrip().startswith("//"):
            break
    if last < 0:
        return None, text
    return "\n".join(taken) + "\n", "\n".join([*[""] * last, '#include "{name}"', *lines[last + 1:]])


def compile_precompiled(source, output, command):
    """As compile_file, for a file whose flags have /Yu: its first #include lines go into a precompiled header, as in the original. The compiler does not
    inline functions that are imported from a DLL when they come from one."""
    command = [x for x in command if x != "/Yu"]
    text = Path(source).read_text(encoding="latin-1")
    header, rest = split_includes(text)
    if header is None:
        return compile_file(source, output, command)
    with tempfile.TemporaryDirectory(dir=Path(output).parent) as folder:
        folder = Path(folder)
        name = Path(source).stem + ".pch.h"
        main = folder / Path(source).name
        (folder / name).write_text(header, encoding="latin-1")
        (folder / "precompiled.cpp").write_text(f'#include "{name}"\n', encoding="latin-1")
        main.write_text(rest.replace("{name}", name, 1), encoding="latin-1")
        use = ["/Fp" + native(folder / "headers.pch")]
        code, messages, headers = compile_file(folder / "precompiled.cpp", folder / "precompiled.obj", [*command, "/Yc" + name, *use])
        if not code:
            code, messages, more = compile_file(main, output, [*command, "/Yu" + name, *use])
            headers += more
        inside = str(folder).replace("/", "\\").lower()
        return code, messages, [h for h in headers if inside not in h.replace("/", "\\").lower()]


def compile_file(source, output, command):
    """(exit code, messages, headers)"""
    Path(output).parent.mkdir(parents=True, exist_ok=True)
    if "/Yu" in command:
        return compile_precompiled(source, output, command)
    result = subprocess.run([*command, "/showIncludes", native(source), "/Fo" + native(output)], stdin=subprocess.DEVNULL,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    messages, headers = [], []
    for line in result.stdout.decode("latin-1").splitlines():
        found = re.match(r"Note: including file:\s*(.*)", line)
        if found:
            headers.append(found[1].strip())
        elif line.strip() and line.strip() != Path(source).name:
            messages.append(line)
    return result.returncode, "\n".join(messages), headers


def dependency(path):
    path = path if WINDOWS else re.sub(r"^[zZ]:", "", path).replace("\\", "/")
    path = os.path.normpath(path)
    path = os.path.relpath(path, ROOT) if path.startswith(str(ROOT)) else path
    return path.replace("\\", "/").replace(" ", "\\ ")


def main():
    if sys.argv[1] == "--join":
        from coff import join
        output, names, parts = Path(sys.argv[2]), Path(sys.argv[3]), sys.argv[4:]
        names = json.loads(names.read_text(encoding="utf-8")) if names.exists() else {}
        output.parent.mkdir(parents=True, exist_ok=True)
        number = lambda path: (re.search(r"\.part(\d+)\.\w+\.obj$", path) or ("", "1"))[1]
        output.write_bytes(join([(Path(p).read_bytes(), names.get(number(p), {})) for p in parts]))
        return 0
    depfile, output, source, command = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[5:]
    code, messages, headers = compile_file(source, output, command)
    if messages:
        print(messages)
    if code:
        Path(output).unlink(missing_ok=True)
        return code
    Path(depfile).write_text(f"{dependency(os.path.abspath(output))}: " + " \\\n  ".join(dict.fromkeys(map(dependency, headers))) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
