#!/usr/bin/env python3
"""Run the compiler for ninja:  cl.py DEPFILE OBJECT SOURCE -- COMMAND...  (it adds the paths of both, and writes the headers to DEPFILE)

With --join instead of DEPFILE, make one object of several, with the original's names:  cl.py --join OBJECT NAMES PART..."""
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WINDOWS = os.name == "nt"


def native(path):
    """A path as the compiler sees it: wibo and Wine have / as Z:."""
    path = os.path.abspath(path)
    return path if WINDOWS else "Z:" + path.replace("/", "\\")


def compile_file(source, output, command):
    """(exit code, messages, headers)"""
    Path(output).parent.mkdir(parents=True, exist_ok=True)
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
