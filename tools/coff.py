"""Read COFF objects, give their symbols other names, and join several into one."""
import re
import struct


class Coff:
    def __init__(self, data):
        self.data = data
        count, _, self.table, self.count, optional = struct.unpack_from("<HIIIH", data, 2)
        self.strings = self.table + 18 * self.count
        self.symbols = [None] * self.count  # (name, value, section, type, storage class, auxiliary records)
        self.sections = [None]  # (name, file offset, size, relocations at, first, count, flags, header at)
        i = 0
        while i < self.count:
            at = self.table + 18 * i
            value, section, kind, storage, more = struct.unpack_from("<IHHBB", data, at + 8)
            section = section - 0x10000 if section > 0xFEFF else section  # -1 and -2 are not sections
            self.symbols[i] = (self.name(data[at:at + 8]), value, section, kind, storage, more)
            i += 1 + more
        for i in range(count):
            at = 20 + optional + 40 * i
            size, raw, relocations, _, number, _, flags = struct.unpack_from("<IIIIHHI", data, at + 16)
            first, name = 0, data[at:at + 8].rstrip(b"\0").decode("latin1")
            if name.startswith("/"):
                name = self.string(int(name[1:]))
            if flags & 0x01000000 and number == 0xFFFF:  # more than 65,534 relocations: the first one has their number
                number, first = struct.unpack_from("<I", data, relocations)[0], 1
            self.sections.append((name, raw, size, relocations, first, number, flags, at))

    def string(self, offset):
        start = self.strings + offset
        return self.data[start:self.data.index(b"\0", start)].decode("latin1")

    def name(self, raw):
        return self.string(struct.unpack("<I", raw[4:])[0]) if raw[:4] == b"\0\0\0\0" else raw.rstrip(b"\0").decode("latin1")

    def contents(self, section):
        _, raw, size, *_ = self.sections[section]
        return self.data[raw:raw + size] if raw else b""

    def relocations(self, section):
        """(offset, symbol index, type) of each."""
        _, _, _, at, first, number, *_ = self.sections[section]
        return [struct.unpack_from("<IIH", self.data, at + 10 * i) for i in range(first, number)]

    def functions(self):
        """{name: [(section, offset)]} of the functions defined here. Parts of one file can each bring the same inline function."""
        found = {}
        for s in self.symbols:
            if s and s[2] > 0 and s[3] == 0x20:
                found.setdefault(s[0], []).append((s[2], s[1]))
        return found

    def end(self, section, start):
        """Where the function at `start` ends: at the next one in the section, or with it. The code that cleans up after the exceptions of a function is
        several functions in one section."""
        if not hasattr(self, "starts"):
            self.starts = {}
            for s in self.symbols:
                if s and s[2] > 0 and s[3] == 0x20:
                    self.starts.setdefault(s[2], set()).add(s[1])
        return min((x for x in self.starts.get(section, ()) if x > start), default=self.sections[section][2])

    def repeated(self, defined, names):
        """The sections that a linker would leave out, because what they define is in `defined` already; and those that go with them."""
        out, owner = set(), {}
        for i, s in enumerate(self.symbols):
            if s and s[2] > 0:
                if s[4] == 3 and s[5] and s[1] == 0 and s[3] == 0 and self.data[self.table + 18 * (i + 1) + 14] == 5:
                    owner[s[2]] = struct.unpack_from("<H", self.data, self.table + 18 * (i + 1) + 12)[0]
                elif s[4] == 2 and self.sections[s[2]][6] & 0x1000:
                    name = names.get(s[0], s[0])
                    if name in defined:
                        out.add(s[2])
                    defined.add(name)
        return out | {section for section, other in owner.items() if other in out}


LIMIT = 0xFEFF  # sections in an object


ANONYMOUS, LAMBDA = re.compile(r"\?A0x[0-9a-f]{8}@"), re.compile(r"<lambda_([0-9a-f]{32})>")


def steady(symbols):
    """{name: the name without what depends on where the file is}. The compiler numbers unnamed namespaces and lambdas with a hash of the path:
    the first lose it, and a lambda gets its place in the object."""
    order, found = {}, {}
    for s in symbols:
        if s and ("?A0x" in s[0] or "<lambda_" in s[0]):
            found[s[0]] = LAMBDA.sub(lambda m: f"<lambda_{order.setdefault(m[1], len(order) + 1)}>", ANONYMOUS.sub("?A0x@", s[0]))
    return found


OFFSET = re.compile(r"(.+)\+0x([0-9a-f]+)")


def join(parts):
    """One object from several [(object, {its name: original name})]. An original name can end in +0xN: a place inside a variable, so N is
    added where the name is used. The second definition of a name keeps the name its compiler gave it."""
    headers, bodies, symbols, strings, index = bytearray(), [], bytearray(), bytearray(), {}
    parts = [(Coff(data), names) for data, names in parts]
    for i, (c, names) in enumerate(parts):
        plain = steady(c.symbols)
        parts[i] = c, {**names, **{ours: names[short] for ours, short in plain.items() if short in names}}
    sections, seen, without = sum(len(c.sections) - 1 for c, _ in parts), set(), [set() for _ in parts]
    if sections > LIMIT:
        without = [c.repeated(seen, names) for c, names in parts]
        sections -= sum(map(len, without))
    if sections > LIMIT:
        raise SystemExit(f"{sections} sections are too many for one object")
    at, base, defined = 20 + 40 * sections, 0, set()

    def text(name):
        raw = name.encode("latin1")
        if len(raw) <= 8:
            return raw.ljust(8, b"\0")
        if raw not in index:
            index[raw] = 4 + len(strings)
            strings.extend(raw + b"\0")
        return struct.pack("<II", 0, index[raw])

    total = 0
    for (c, names), left in zip(parts, without):
        names = {ours: (OFFSET.fullmatch(theirs).group(1, 2) if OFFSET.fullmatch(theirs) else (theirs, "0")) for ours, theirs in names.items()}
        number_of = {}
        for i in range(1, len(c.sections)):
            if i in left:
                continue
            number_of[i] = total + 1
            name, raw, size, relocations, skip, number, flags, header = c.sections[i]
            data, entries = bytearray(c.contents(i)), c.relocations(i)
            for offset, symbol, kind in entries:
                shift = int(names.get(c.symbols[symbol][0], ("", "0"))[1], 16)
                if shift and kind == 1:
                    struct.pack_into("<q", data, offset, struct.unpack_from("<q", data, offset)[0] + shift)
                elif shift and kind in range(2, 12):
                    struct.pack_into("<i", data, offset, struct.unpack_from("<i", data, offset)[0] + shift)
            table = b"".join(struct.pack("<IIH", offset, base + symbol, kind) for offset, symbol, kind in entries)
            many = len(entries) >= 0xFFFF
            if many:
                table = struct.pack("<IIH", len(entries) + 1, 0, 0) + table
            new = bytearray(c.data[header:header + 40])
            new[:8] = name.encode("latin1").ljust(8, b"\0") if len(name) <= 8 else (b"/%d" % struct.unpack("<II", text(name))[1]).ljust(8, b"\0")
            struct.pack_into("<IIIIHHI", new, 16, size, at if data else 0, at + len(data) if table else 0, 0,
                             0xFFFF if many else len(entries), 0, flags | 0x01000000 if many else flags & ~0x01000000)
            headers += new
            bodies += [bytes(data), table]
            at += len(data) + len(table)
            total += 1
        here = set()
        for i, s in enumerate(c.symbols):
            if s is None:
                continue
            name, value, section, kind, storage, more = s
            theirs = names.get(name, (name,))[0]
            if section in left:  # defined in another part
                section, value = (0, 0) if storage == 2 else (-1, 0)
            if section > 0 and storage == 2:
                if theirs in defined and theirs != name:
                    theirs = name
                here.add(theirs)
            symbols += text(theirs) + struct.pack("<IHHBB", value, number_of[section] if section > 0 else section & 0xFFFF, kind, storage, more)
            for j in range(1, more + 1):
                record = bytearray(c.data[c.table + 18 * (i + j):c.table + 18 * (i + j + 1)])
                if storage == 3 and value == 0 and kind == 0 and section > 0 and j == 1:  # of a section: it can name the one it belongs to
                    other = struct.unpack_from("<H", record, 12)[0]
                    if record[14] == 5 and other:
                        struct.pack_into("<H", record, 12, number_of.get(other, 0))
                elif storage == 105 and j == 1:  # a weak symbol: the other one that stands for it
                    struct.pack_into("<I", record, 0, struct.unpack_from("<I", record, 0)[0] + base)
                symbols += record
        defined |= here
        base += c.count
    head = struct.pack("<HHIIIHH", 0x8664, sections, 0, at, base, 0, 0)
    return head + bytes(headers) + b"".join(bodies) + bytes(symbols) + struct.pack("<I", 4 + len(strings)) + bytes(strings)
