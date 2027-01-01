"""Read a program and its PDB: where every named function and variable is, and the bytes there."""
import bisect
import collections
import pickle
import struct
from pathlib import Path

FUNCTIONS, VARIABLES, PUBLIC = (0x110F, 0x1110, 0x1146, 0x1147), (0x110C, 0x110D), 0x110E
VERSION = 1  # of the saved form


class Program:
    """The executable, read by address."""

    def __init__(self, path):
        data = self.data = Path(path).read_bytes()
        pe = struct.unpack_from("<I", data, 60)[0]
        count, optional = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
        self.base = struct.unpack_from("<Q", data, pe + 48)[0]
        headers = [struct.unpack_from("<IIII", data, pe + 24 + optional + 40 * i + 8) for i in range(count)]
        self.sections = [(self.base + va, size, min(size, raw), at) for size, va, raw, at in headers]
        directory = lambda i: struct.unpack_from("<II", data, pe + 24 + 112 + 8 * i)
        self.tls = struct.unpack("<Q", self.read(self.base + directory(9)[0], 8))[0] if directory(9)[0] else 0
        at, size = directory(3)
        table = self.read(self.base + at, size)
        self.pieces = {self.base + start: end - start for start, end, _ in struct.iter_unpack("<III", table[:size // 12 * 12])}

    def read(self, address, size):
        for start, _, raw, at in self.sections:
            if start <= address < start + raw:
                return self.data[at + address - start:at + min(address - start + size, raw)]
        return b""

    def address(self, section, offset):
        return self.sections[section - 1][0] + offset if 0 < section <= len(self.sections) else 0


def streams(data):
    block, _, _, size, _, _ = struct.unpack_from("<6I", data, 32)
    count = lambda n: -(-n // block)
    take = lambda blocks: b"".join(data[b * block:(b + 1) * block] for b in blocks)
    numbers = struct.unpack_from(f"<{count(4 * count(size))}I", data, 52)
    directory = take(struct.unpack_from(f"<{count(size)}I", take(numbers)))
    total = struct.unpack_from("<I", directory)[0]
    at, found = 4 + 4 * total, []
    for n in struct.unpack_from(f"<{total}I", directory, 4):
        n = 0 if n == 0xFFFFFFFF else n
        found.append((n, struct.unpack_from(f"<{count(n)}I", directory, at)))
        at += 4 * count(n)
    return lambda i: take(found[i][1])[:found[i][0]]


def records(data, at, end):
    while at + 4 <= end:
        size, kind = struct.unpack_from("<HH", data, at)
        if size < 2:
            break
        yield kind, at + 4
        at += 2 + size


def read_symbols(program, path):
    stream = streams(Path(path).read_bytes())
    info = stream(3)
    header = struct.unpack_from("<iIIHHHHHHiiiiiIiiHHI", info)
    text = lambda data, at: data[at:data.index(b"\0", at)].decode("latin1")
    modules, at = [], 64
    while at < 64 + header[9]:
        number, size = struct.unpack_from("<HI", info, at + 34)
        name = text(info, at + 64)
        library = text(info, at + 65 + len(name))
        modules.append((name, library, number, size))
        at = (at + 66 + len(name) + len(library) + 3) & ~3
    ranges, at = [], 64 + header[9] + 4
    while at + 28 <= 64 + header[9] + header[10]:
        section, _, offset, size, _, module = struct.unpack_from("<HHiiIH", info, at)
        ranges.append((program.address(section, offset), size, module))
        at += 28
    functions, variables, public = [], [], collections.defaultdict(list)  # [(address, size, name, module)], [(address, name, module)], {address: names}
    everything = [(i, stream(number), 4, size) for i, (_, _, number, size) in enumerate(modules) if number != 0xFFFF]
    symbols = stream(header[7])
    for module, data, start, end in [*everything, (-1, symbols, 0, len(symbols))]:
        for kind, p in records(data, start, end):
            if kind in FUNCTIONS:
                size = struct.unpack_from("<I", data, p + 12)[0]
                offset, section = struct.unpack_from("<IH", data, p + 28)
                functions.append((program.address(section, offset), size, text(data, p + 35), module))
            elif kind in VARIABLES:
                offset, section = struct.unpack_from("<IH", data, p + 4)
                variables.append((program.address(section, offset), text(data, p + 10), module))
            elif kind == PUBLIC:
                offset, section = struct.unpack_from("<IH", data, p + 4)
                public[program.address(section, offset)].append(text(data, p + 10))
    return [m[:2] for m in modules], sorted(ranges), functions, variables, dict(public)


class Symbols:
    """places(name, module): the addresses that a name can stand for."""

    def __init__(self, program, path, cache):
        stamp = (VERSION, Path(path).stat().st_size, Path(path).stat().st_mtime_ns)
        cache, saved = Path(cache), None
        if cache.exists():
            with cache.open("rb") as file:
                saved = pickle.load(file)
        if not saved or saved[0] != stamp:
            saved = stamp, read_symbols(program, path)
            cache.parent.mkdir(parents=True, exist_ok=True)
            cache.write_bytes(pickle.dumps(saved))
        self.modules, self.ranges, self.functions, self.variables, self.public = saved[1]
        self.starts = [r[0] for r in self.ranges]
        self.named, self.local = collections.defaultdict(set), collections.defaultdict(set)
        for address, names in self.public.items():
            for name in names:
                self.named[name].add(address)
        self.size = {address: size for address, size, _, _ in self.functions}
        for address, _, name, module in self.functions:
            self.local[name].add((module, address))
        for address, name, module in self.variables:
            self.local[name].add((module, address))

    def module(self, address):
        i = bisect.bisect_right(self.starts, address) - 1
        return self.ranges[i][2] if i >= 0 and address < self.starts[i] + self.ranges[i][1] else None

    def places(self, name, module=None):
        found = self.named.get(name)
        if found:
            return found
        local = self.local.get(name, ())
        return {a for m, a in local if m == module} or {a for _, a in local}
