#!/usr/bin/env python3
"""Compare the functions of a source file with the original program, byte by byte.

  tools/match.py game/ai/AIProcess.cpp                 the functions that do not match, and how many do
  tools/match.py game/ai/AIProcess.cpp Update          the code of the functions with that in their name, side by side
  tools/match.py -v beta game/ai/AIProcess.cpp         the same with Fallout4Beta.exe
  tools/match.py --asm game/ai/AIProcess.cpp Update    only the original's code

It compiles what has changed first (ninja). A function matches when all its bytes are the original's and everything it refers to, by name, is
where the original refers to. Run bootstrap.py first."""
import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT), str(ROOT / "tools")]

import bootstrap  # noqa: E402
from coff import Coff  # noqa: E402
from pdb import Program, Symbols  # noqa: E402

UNNAMED = re.compile(r"data_([0-9a-f]{9})")  # a variable of fallout4_pc_final that the PDB has no name for
CONTENTS = ("??_C@", "__real@", "__xmm@")  # constants: what they hold is in the name


def pdb_name(name):
    """What the PDB calls the code that the compiler makes for a global variable: ??__Ex@A@@YAXXZ is A::`dynamic initializer for 'x''."""
    found = re.fullmatch(r"\?\?__([EF])(\w+)((?:@\??\w+)*)@@YAXXZ", name)
    if not found:
        return name
    scopes = ["`anonymous namespace'" if s.startswith("?A0x") else s for s in reversed(found[3].split("@")[1:])]
    kind = "initializer" if found[1] == "E" else "atexit destructor"
    return "::".join([*scopes, f"`dynamic {kind} for '{found[2]}''"])


HASH = re.compile(r"\?A0x[0-9a-f]+")


def family(name):
    """What kind of name that no two compilations share a function has, and the part of it that they do: lambdas have a hash in theirs, and so have unnamed
    namespaces; the PDB writes initializers of static members of templates and cleanup code in another way. None for an ordinary name."""
    found = re.match(r"\?(dtor|catch|filt|fin)\$\d+@", name) or re.search(r"'::(?:`\d+'::)?(dtor|catch|filt|fin)\$\d+", name)
    if found:  # the code that cleans up after an exception, which the compiler numbers
        return "funclet", found[1]
    if "<lambda_" in name:
        last = name.split("@<lambda_")[0] if name.startswith("?") else name.rsplit("::", 1)[-1]
        return "lambda", "call" if re.match(r"\?\?R|operator\(\)", last) else ""
    if name.startswith(("??__E", "??__F")) or "`dynamic " in name:
        return "initializer" if name.startswith("??__E") or "`dynamic initializer" in name else "atexit", ""
    # a class inside a function: the PDB and the compiler number the block in different ways
    found = re.match(r"\?(\w+)@(?:\w+@)*\?[0-9A-P]+\?\?", name) or re.search(r"'::`\d+'::(?:\w+::)*(\w+)$", name)
    if found:
        return "local", found[1]
    if "?A0x" in name or "`anonymous namespace'" in name:
        found = re.match(r"\?(\w+)@", name) or re.search(r"(\w+)(?:<.*>)?$", name)
        return ("unnamed", found[1]) if found else None
    return None


def without_arguments(name):
    """A name as the PDB writes it, without the arguments of templates."""
    while (shorter := re.sub(r"<[^<>]*>", "", name)) != name:
        name = shorter
    return name


def plain(name):
    """("plain", function, outermost scope) of an ordinary function: what there is to go by when the original has no public name for it, as for `static`
    ones. None when the name is of another kind."""
    if name.startswith("?"):
        found = (re.match(r"\?(\w+)@@Y()", name) or re.match(r"\?(\w+)@(?:\w+@)*?(\w+)@@", name)
                 or re.match(r"\?\?\$(\w+)@.*?@(?:(?:\w+@)*?(\w+)@)?@[SY]A", name))
        return ("plain", found[1], found[2] or "") if found else None
    found = re.fullmatch(r"(?:(\w+)::(?:\w+::)*)?(\w+)", without_arguments(name.replace(" __ptr64", "")))
    return ("plain", found[2], found[1] or "") if found else None


class Original:
    """A program to compare with."""

    def __init__(self, version):
        self.version = version
        config = bootstrap.load_config(version)
        exe, pdb = bootstrap.originals(version, config)
        self.program = Program(exe)
        self.symbols = Symbols(self.program, pdb, bootstrap.build_dir(version) / "symbols.pickle")
        self.final = config["executable"] == "Fallout4"
        self.modules = {}
        for i, (name, _) in enumerate(self.symbols.modules):
            self.modules.setdefault(re.split(r"[\\/]", name)[-1].rsplit(".", 1)[0].lower(), set()).add(i)
        self.names = {address: name for address, _, name, _ in self.symbols.functions}
        self.functions = {}  # {module: {address: size}}
        for address, size, _, module in self.symbols.functions:
            self.functions.setdefault(module, {})[address] = size
        debug = set(self.functions)
        code = self.program.sections[0]
        for address in self.symbols.public:  # libraries without debug information have only public names
            if code[0] <= address < code[0] + code[1]:
                module = self.symbols.module(address)
                if module is not None and module not in debug and address in self.program.pieces:
                    self.functions.setdefault(module, {})[address] = self.program.pieces[address]

    def modules_of(self, target):
        return self.modules.get(re.sub(r"^\d+_", "", Path(target).stem).lower(), set())

    def compare(self, path, target):
        """[(name, address, size, why it does not match or None)] of the functions in an object, and the addresses of all in the original's."""
        modules, symbols, program = self.modules_of(target), self.symbols, self.program
        obj = Coff(Path(path).read_bytes()) if Path(path).exists() else None
        wanted = {}
        for module in modules:
            wanted.update(self.functions.get(module, {}))
        results, unnamed, taken = [], {}, set()
        hashed = {}  # public names of unnamed namespaces: each compilation has another hash in them
        for address in wanted:
            for name in symbols.public.get(address, ()):
                if "?A0x" in name and "<lambda" not in name:
                    hashed.setdefault(HASH.sub("?A0x", name), set()).add(address)
        for name, definitions in (obj.functions() if obj else {}).items():
            places = {a for a in symbols.places(pdb_name(name)) if a in wanted}
            if not places and re.fullmatch(r".*_\d+", name):  # the split numbers equal names of one object
                places = {a for a in symbols.places(name.rsplit("_", 1)[0]) if a in wanted}
            if not places and "?A0x" in name:
                places = hashed.get(HASH.sub("?A0x", name), set())
            if not places:
                continue
            answers = [(self.difference(obj, section, start, a, wanted[a], unnamed), a)
                       for a in sorted(places - taken or places) for section, start in definitions]
            why, address = next((x for x in answers if x[0] is None), answers[0])
            taken.add(address)
            results.append((name, address, wanted[address], why))
        if obj:
            results += self.pair(obj, wanted, {a for _, a, _, why in results if why is None}, unnamed, {n for n, _, _, why in results if why is None and "?A0x" in n})
        return results, wanted

    def pair(self, obj, wanted, taken, unnamed, paired=None):
        """Functions whose names say nothing: those with the same code, and the same functions and variables in it, are the same."""
        ours, results, paired = collections.defaultdict(list), [], paired or set()
        for name, definitions in obj.functions().items():
            kind = family(name) or plain(name)
            if kind and not self.symbols.places(name) and name not in paired:
                ours[kind] += [(name, d) for d in definitions]
        if not ours:
            return results
        names = {}
        for address in wanted:
            if address not in taken:
                name = self.names.get(address, "")
                kind = family(name) or (None if address in self.symbols.public else plain(name))
                if kind:
                    names.setdefault(kind, []).append(address)
        for kind, addresses in names.items():
            left = {}
            for name, (section, start) in ours.get(kind, []):
                left.setdefault(obj.end(section, start) - start, []).append((name, section, start))
            for address in sorted(addresses):
                size = wanted[address]
                for length in range(size, size + 32):  # functions that share a section are padded up to where the next one starts
                    same = left.get(length, [])
                    at = next((i for i, (name, section, start) in enumerate(same)
                               if self.difference(obj, section, start, address, size, dict(unnamed)) is None), None)
                    if at is not None:
                        results.append((same.pop(at)[0], address, size, None))
                        break
        return results

    def follow(self, address):
        """Where a jump of the incremental linker leads: Fallout4Beta.exe calls through a table of them."""
        if address not in self.symbols.size and address not in self.symbols.public:
            code = self.program.read(address, 5)
            if code[:1] == b"\xE9" and len(code) == 5:
                return address + 5 + int.from_bytes(code[1:], "little", signed=True)
        return address

    def difference(self, obj, section, start, address, size, unnamed):
        """None, or why the function at `start` in a section is not the one at `address`."""
        ours = bytearray(obj.contents(section)[start:obj.end(section, start)])
        theirs = self.program.read(address, len(ours))
        if len(ours) < size or len(theirs) != len(ours):
            return "size"
        program, found = self.program, []
        for offset, index, kind in obj.relocations(section):
            at = offset - start
            if not 0 <= at < len(ours):
                continue
            width = 8 if kind == 1 else 4
            value = lambda data: int.from_bytes(data[at:at + width], "little", signed=True)
            mine, game = value(ours), value(theirs)
            if kind == 1:
                to = game - mine
            elif kind == 3:
                to = program.base + (game & 0xFFFFFFFF) - mine
            elif 4 <= kind <= 9:
                to = address + at + kind + game - mine
            elif kind == 11:
                to = program.tls + game - mine
            else:
                return f"a reference of type {kind}"
            ours[at:at + width] = theirs[at:at + width]
            found.append((obj.symbols[index], to))
        if ours != theirs:
            return "code"
        for (name, value, where, _, storage, _), to in found:
            to = self.follow(to)
            if where == section and storage in (3, 6):  # a place in the function itself
                if to != address + value - start:
                    return "jump"
            elif name.startswith(CONTENTS):
                if where > 0:
                    data = obj.contents(where)[value:]
                    if self.program.read(to, len(data)) != data:
                        return f"constant {name}"
            elif UNNAMED.fullmatch(name):
                if self.final and int(UNNAMED.fullmatch(name)[1], 16) != to or unnamed.setdefault(name, to) != to:
                    return f"refers to {to:#x}, not to {name}"
            else:
                places = {program.base} if name == "__ImageBase" else self.symbols.places(pdb_name(name))
                if not places and re.fullmatch(r"(_sub_|function_)([0-9A-Fa-f]{9})", name):
                    places = {int(name[-9:], 16)} if self.final else set()
                if places and to not in places or not places and unnamed.setdefault(name, to) != to:
                    return f"refers to {to:#x}, not to {name}"
        return None


def disassemble(original, address, size, data=None, names=None):
    import capstone
    engine = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    lines = []
    for i in engine.disasm(bytes(data if data is not None else original.program.read(address, size)), address):
        text = f"{i.mnemonic} {i.op_str}"
        target = re.search(r"0x1[0-9a-f]{8}\b", text)
        rip = re.search(r"\[rip ([+-]) (0x[0-9a-f]+)\]", text)
        to = int(target[0], 16) if target else i.address + i.size + int(rip[1] + rip[2], 16) if rip else 0
        if names is not None and i.address - address in names:
            text = re.sub(r"0x1[0-9a-f]{8}\b|rip [+-] 0x[0-9a-f]+|\brip\b", names[i.address - address], text, count=1)
        elif names is None and to and to in original.symbols.public:
            text = (text.replace(target[0], original.symbols.public[to][0]) if target else text.replace(rip[0][1:-1], original.symbols.public[to][0]))
        elif target and address <= to < address + size:
            text = text.replace(target[0], f"+{to - address:#x}")
        lines.append(text)
    return lines


def show(original, obj, name, address, size, why, whole):
    print(f"\n=== {name}  {address:#x}  {size} bytes  {'matches' if why is None else 'differs: ' + why}")
    theirs = disassemble(original, address, size)
    if obj is None:
        print("\n".join("    " + line for line in theirs))
        return
    choices = obj.functions()[name]
    section, start = next((d for d in choices if original.difference(obj, *d, address, size, {}) is None), choices[0])
    names = {}
    for offset, index, kind in obj.relocations(section):
        for back in range(1, 12):  # the instruction begins a few bytes before the reference in it
            names.setdefault(offset - start - back, None)
        names[offset - start] = obj.symbols[index][0]
    import capstone
    data, spans = bytes(obj.contents(section)[start:start + size]), {}
    for i in capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64).disasm(data, address):
        inside = [names[o] for o in range(i.address - address, i.address - address + i.size) if names.get(o)]
        if inside:
            spans[i.address - address] = inside[0]
    ours = disassemble(original, address, size, data, spans)
    for i in range(max(len(ours), len(theirs))):
        left, right = theirs[i] if i < len(theirs) else "", ours[i] if i < len(ours) else ""
        if left != right or whole:
            print(f" {'*' if left != right else ' '} {left:<70.70} | {right}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("source")
    parser.add_argument("names", nargs="*", help="functions to show: a part of the name")
    parser.add_argument("-v", "--version", default=bootstrap.DEFAULT, help="the program, or a part of its name: " + ", ".join(bootstrap.versions()))
    parser.add_argument("-a", "--all", action="store_true", help="show whole functions, not only what differs")
    parser.add_argument("--asm", action="store_true", help="show only the original's code")
    args = parser.parse_args()
    version = bootstrap.find(args.version)
    source, target = bootstrap.find_source(version, args.source)
    path = ROOT / bootstrap.object_path(version, source)
    if not args.asm and (ROOT / source).exists():
        if subprocess.run(["ninja", "-C", ROOT, "--quiet", bootstrap.object_path(version, source)]).returncode:
            return 1
    original = Original(version)
    results, wanted = original.compare(path, target)
    if args.asm:
        for address, size in sorted(wanted.items()):
            names = original.symbols.public.get(address, []) + [n for a, _, n, _ in original.symbols.functions if a == address]
            if not args.names or any(w in n for w in args.names for n in names):
                show(original, None, names[0], address, size, "", True)
        return 0
    if args.names:
        obj = Coff(path.read_bytes())
        for name, address, size, why in results:
            if any(w in name for w in args.names):
                show(original, obj, name, address, size, why, args.all)
        return 0
    for name, address, size, why in sorted(results, key=lambda r: r[1]):
        if why is not None:
            print(f"  {address:#x}  {size:>6}  {name}  ({why})")
    good = sum(why is None for *_, why in results)
    missing = len(wanted) - len({a for _, a, _, _ in results})
    print(f"{good} / {len(wanted)} functions match" + (f", {missing} have no source yet" if missing else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
