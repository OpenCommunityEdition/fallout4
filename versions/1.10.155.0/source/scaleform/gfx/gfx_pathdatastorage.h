#pragma once
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {

namespace GFx {

struct PathDataTypes {
    enum RawEdgeType {
        Edge_H12,
        Edge_H20,
        Edge_V12,
        Edge_V20,
        Edge_L6,
        Edge_L10,
        Edge_L14,
        Edge_L18,
        Edge_C5,
        Edge_C7,
        Edge_C9,
        Edge_C11,
        Edge_C13,
        Edge_C15,
        Edge_C17,
        Edge_C19,
    };
    enum RangeType {
        MaxUInt6 = 63,
        MaxUInt7 = 127,
        MaxUInt14 = 0x3fff,
        MaxUInt22 = 0x3fffff,
        MaxUInt30 = 0x3fffffff,
        MinSInt5 = -16,
        MaxSInt5 = 15,
        MinSInt6 = -32,
        MaxSInt6 = 31,
        MinSInt7 = -64,
        MaxSInt7 = 63,
        MinSInt8 = -128,
        MaxSInt8 = 127,
        MinSInt9 = -256,
        MaxSInt9 = 255,
        MinSInt10 = -512,
        MaxSInt10 = 511,
        MinSInt11 = -1024,
        MaxSInt11 = 1023,
        MinSInt12 = -2048,
        MaxSInt12 = 0x7ff,
        MinSInt13 = -4096,
        MaxSInt13 = 0xfff,
        MinSInt14 = -8192,
        MaxSInt14 = 0x1fff,
        MinSInt15 = -16384,
        MaxSInt15 = 0x3fff,
        MinSInt17 = -65536,
        MaxSInt17 = 0xffff,
        MinSInt18 = -131072,
        MaxSInt18 = 0x1ffff,
        MinSInt19 = -262144,
        MaxSInt19 = 0x3ffff,
        MinSInt20 = -524288,
        MaxSInt20 = 0x7ffff,
        MinSInt22 = -2097152,
        MaxSInt22 = 0x1fffff,
    };
    enum EdgeType {
        Edge_HLine,
        Edge_VLine,
        Edge_Line,
        Edge_Quad,
    };
};

// Outlines of glyphs in as few bytes as their numbers need: how many is in the lowest bits of the first byte.
template <class ContainerType>
class PathDataEncoder : public PathDataTypes {
public:
    PathDataEncoder(ContainerType &data) : Data(&data) { }

    void Clear() { Data->Clear(); }
    __forceinline void WriteChar(char v) { Data->PushBack(static_cast<unsigned char>(v)); }

    void WriteUInt16fixlen(unsigned v) {
        WriteChar(char(v));
        WriteChar(char(v >> 8));
    }

    void WriteUInt32fixlen(unsigned v) {
        WriteChar(char(v));
        WriteChar(char(v >> 8));
        WriteChar(char(v >> 16));
        WriteChar(char(v >> 24));
    }

    void WriteSInt16fixlen(int v) {
        WriteChar(char(v));
        WriteChar(char(v >> 8));
    }

    void WriteSInt32fixlen(int v) { WriteUInt32fixlen(unsigned(v)); }

    void UpdateUInt16fixlen(unsigned pos, unsigned v) {
        (*Data)[pos] = static_cast<unsigned char>(v);
        (*Data)[pos + 1] = static_cast<unsigned char>(v >> 8);
    }

    void UpdateUInt32fixlen(unsigned pos, unsigned v) {
        (*Data)[pos] = static_cast<unsigned char>(v);
        (*Data)[pos + 1] = static_cast<unsigned char>(v >> 8);
        (*Data)[pos + 2] = static_cast<unsigned char>(v >> 16);
        (*Data)[pos + 3] = static_cast<unsigned char>(v >> 24);
    }

    void UpdateSInt16fixlen(unsigned pos, int v) {
        (*Data)[pos] = static_cast<unsigned char>(v);
        (*Data)[pos + 1] = static_cast<unsigned char>(v >> 8);
    }

    void UpdateSInt32fixlen(unsigned pos, int v) { UpdateUInt32fixlen(pos, unsigned(v)); }

    unsigned WriteUInt15(unsigned v);
    unsigned WriteUInt30(unsigned v);
    unsigned WriteSInt15(int v);
    unsigned WriteSInt30(int v);
    unsigned WriteHLine(int x);
    unsigned WriteVLine(int y);
    unsigned WriteLine(int x, int y);
    unsigned WriteQuad(int cx, int cy, int ax, int ay);

    void CutAt(unsigned pos) { Data->CutAt(pos); }
    UPInt GetSize() const { return Data->GetSize(); }

    void Serialize(void *ptr, UPInt start, UPInt size) const;
    void Deserialize(const void *ptr, UPInt size);

private:
    ContainerType *Data;
};

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteUInt15(unsigned v) {
    if (v <= MaxUInt7) {
        WriteChar(char(v << 1));
        return 1;
    }
    WriteChar(char((v << 1) | 1));
    WriteChar(char(v >> 7));
    return 2;
}

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteSInt15(int v) {
    if (v >= MinSInt7 && v <= MaxSInt7) {
        WriteChar(char(v << 1));
        return 1;
    }
    WriteChar(char((v << 1) | 1));
    WriteChar(char(v >> 7));
    return 2;
}

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteUInt30(unsigned v) {
    if (v <= MaxUInt6) {
        WriteChar(char(v << 2));
        return 1;
    }
    if (v <= MaxUInt14) {
        WriteChar(char((v << 2) | 1));
        WriteChar(char(v >> 6));
        return 2;
    }
    if (v <= MaxUInt22) {
        WriteChar(char((v << 2) | 2));
        WriteChar(char(v >> 6));
        WriteChar(char(v >> 14));
        return 3;
    }
    WriteChar(char((v << 2) | 3));
    WriteChar(char(v >> 6));
    WriteChar(char(v >> 14));
    WriteChar(char(v >> 22));
    return 4;
}

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteHLine(int x) {
    if (x >= MinSInt12 && x <= MaxSInt12) {
        WriteChar(char((x << 4) | Edge_H12));
        WriteChar(char(x >> 4));
        return 2;
    }
    WriteChar(char((x << 4) | Edge_H20));
    WriteChar(char(x >> 4));
    WriteChar(char(x >> 12));
    return 3;
}

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteVLine(int y) {
    if (y >= MinSInt12 && y <= MaxSInt12) {
        WriteChar(char((y << 4) | Edge_V12));
        WriteChar(char(y >> 4));
        return 2;
    }
    WriteChar(char((y << 4) | Edge_V20));
    WriteChar(char(y >> 4));
    WriteChar(char(y >> 12));
    return 3;
}

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteLine(int x, int y) {
    if (x >= MinSInt6 && x <= MaxSInt6 && y >= MinSInt6 && y <= MaxSInt6) {
        WriteChar(char((x << 4) | Edge_L6));
        WriteChar(char(((x >> 4) & 0x03) | (y << 2)));
        return 2;
    }
    if (x >= MinSInt10 && x <= MaxSInt10 && y >= MinSInt10 && y <= MaxSInt10) {
        WriteChar(char((x << 4) | Edge_L10));
        WriteChar(char(((x >> 4) & 0x3F) | (y << 6)));
        WriteChar(char(y >> 2));
        return 3;
    }
    if (x >= MinSInt14 && x <= MaxSInt14 && y >= MinSInt14 && y <= MaxSInt14) {
        WriteChar(char((x << 4) | Edge_L14));
        WriteChar(char(x >> 4));
        WriteChar(char(((x >> 12) & 0x03) | (y << 2)));
        WriteChar(char(y >> 6));
        return 4;
    }
    WriteChar(char((x << 4) | Edge_L18));
    WriteChar(char(x >> 4));
    WriteChar(char(((x >> 12) & 0x3F) | (y << 6)));
    WriteChar(char(y >> 2));
    WriteChar(char(y >> 10));
    return 5;
}

template <class ContainerType>
class PathDataDecoder : public PathDataTypes {
public:
    PathDataDecoder(const ContainerType &data) : Data(&data) { }

    unsigned GetSize() const { return static_cast<unsigned>(Data->GetSize()); }
    const ContainerType &GetData() const { return *Data; }

    char ReadChar(unsigned pos) const { return static_cast<char>((*Data)[pos]); }
    unsigned ReadUInt16fixlen(unsigned pos) const { return unsigned((*Data)[pos]) | (unsigned((*Data)[pos + 1]) << 8); }

    unsigned ReadUInt32fixlen(unsigned pos) const {
        return unsigned((*Data)[pos]) | (unsigned((*Data)[pos + 1]) << 8) | (unsigned((*Data)[pos + 2]) << 16) | (unsigned((*Data)[pos + 3]) << 24);
    }

    int ReadSInt16fixlen(unsigned pos) const { return short(unsigned((*Data)[pos]) | (unsigned((*Data)[pos + 1]) << 8)); }
    int ReadSInt32fixlen(unsigned pos) const { return int(ReadUInt32fixlen(pos)); }

    unsigned ReadSInt15(unsigned pos, int *v) const;
    unsigned ReadSInt30(unsigned pos, int *v) const;
    unsigned ReadUInt15(unsigned pos, unsigned *v) const;
    unsigned ReadUInt30(unsigned pos, unsigned *v) const;
    unsigned ReadRawEdge(unsigned pos, unsigned char *data) const;
    unsigned ReadEdge(unsigned pos, int *data) const;

private:
    static const unsigned char Sizes[16];

    const ContainerType *Data;
};

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadUInt15(unsigned pos, unsigned *v) const {
    unsigned t = (*Data)[pos];
    if ((t & 1) == 0) {
        *v = t >> 1;
        return 1;
    }
    *v = (t >> 1) | (unsigned((*Data)[pos + 1]) << 7);
    return 2;
}

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadSInt15(unsigned pos, int *v) const {
    int t = static_cast<signed char>((*Data)[pos]);
    if ((t & 1) == 0) {
        *v = t >> 1;
        return 1;
    }
    *v = ((t >> 1) & 0x7F) | (int(static_cast<signed char>((*Data)[pos + 1])) << 7);
    return 2;
}

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadUInt30(unsigned pos, unsigned *v) const {
    unsigned t = (*Data)[pos];
    switch (t & 3) {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (unsigned((*Data)[pos + 1]) << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (unsigned((*Data)[pos + 1]) << 6) | (unsigned((*Data)[pos + 2]) << 14);
        return 3;
    }
    *v = (t >> 2) | (unsigned((*Data)[pos + 1]) << 6) | (unsigned((*Data)[pos + 2]) << 14) | (unsigned((*Data)[pos + 3]) << 22);
    return 4;
}

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadRawEdge(unsigned pos, unsigned char *data) const {
    *data = (*Data)[pos++];
    const unsigned numBytes = Sizes[*data++ & 0xF];
    for (unsigned i = 0; i < numBytes; ++i)
        *data++ = (*Data)[pos++];
    return numBytes + 1;
}

}  // namespace GFx

}  // namespace Scaleform
