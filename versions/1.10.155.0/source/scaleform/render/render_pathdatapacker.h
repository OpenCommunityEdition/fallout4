#pragma once
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {

namespace Render {

struct PathDataPackerTypes {
    enum RawEdgeType {
        Edge_H12,
        Edge_H28,
        Edge_V12,
        Edge_V28,
        Edge_L6,
        Edge_L10,
        Edge_L14,
        Edge_L30,
        Edge_C5,
        Edge_C7,
        Edge_C9,
        Edge_C11,
        Edge_C13,
        Edge_C15,
        Edge_C31,
        EndPath,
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
        MinSInt21 = -1048576,
        MaxSInt21 = 0xfffff,
        MinSInt22 = -2097152,
        MaxSInt22 = 0x1fffff,
        MinSInt23 = -4194304,
        MaxSInt23 = 0x3fffff,
        MinSInt24 = -8388608,
        MaxSInt24 = 0x7fffff,
        MinSInt25 = -16777216,
        MaxSInt25 = 0xffffff,
        MinSInt26 = -33554432,
        MaxSInt26 = 0x1ffffff,
        MinSInt27 = -67108864,
        MaxSInt27 = 0x3ffffff,
        MinSInt28 = -268435456,
        MaxSInt28 = 0xfffffff,
        MinSInt29 = -268435456,
        MaxSInt29 = 0xfffffff,
        MinSInt30 = -536870912,
        MaxSInt30 = 0x1fffffff,
        MinSInt31 = -1073741824,
        MaxSInt31 = 0x3fffffff,
    };
    enum EdgeType {
        Edge_HLine,
        Edge_VLine,
        Edge_Line,
        Edge_Quad,
        Edge_EndPath,
    };
};

// The data of paths in as few bytes as their numbers need: how many is in the lowest bits of the first byte.
template <class ContainerType>
class PathDataEncoder : public PathDataPackerTypes {
public:
    PathDataEncoder(ContainerType &data) : Data(&data) { }

    void Clear() { Data->Clear(); }
    __forceinline void WriteChar(char v) { Data->PushBack((UByte &)v); }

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
    void WriteSInt16fixlen(int v) { WriteUInt16fixlen(unsigned(v)); }
    void WriteSInt32fixlen(int v) { WriteUInt32fixlen(unsigned(v)); }

    void WriteFloat(float v) {
        const UByte *bytes = (const UByte *)&v;
        Data->PushBack(bytes[0]);
        Data->PushBack(bytes[1]);
        Data->PushBack(bytes[2]);
        Data->PushBack(bytes[3]);
    }

    void UpdateUInt16fixlen(unsigned pos, unsigned v) {
        (*Data)[pos] = UByte(v);
        (*Data)[pos + 1] = UByte(v >> 8);
    }
    void UpdateUInt32fixlen(unsigned pos, unsigned v) {
        (*Data)[pos] = UByte(v);
        (*Data)[pos + 1] = UByte(v >> 8);
        (*Data)[pos + 2] = UByte(v >> 16);
        (*Data)[pos + 3] = UByte(v >> 24);
    }
    void UpdateFloat(unsigned pos, float v) {
        const UByte *bytes = (const UByte *)&v;
        (*Data)[pos] = bytes[0];
        (*Data)[pos + 1] = bytes[1];
        (*Data)[pos + 2] = bytes[2];
        (*Data)[pos + 3] = bytes[3];
    }
    void UpdateSInt16fixlen(unsigned pos, int v) { UpdateUInt16fixlen(pos, unsigned(v)); }
    void UpdateSInt32fixlen(unsigned pos, int v) { UpdateUInt32fixlen(pos, unsigned(v)); }

    unsigned WriteUInt15(unsigned v);
    unsigned WriteUInt30(unsigned v);
    unsigned WriteSInt15(int v);
    unsigned WriteSInt30(int v);
    unsigned WriteHLine(int x);
    unsigned WriteVLine(int y);
    unsigned WriteLine(int x, int y);
    unsigned WriteQuad(int cx, int cy, int ax, int ay);
    unsigned WriteEndPath() {
        WriteChar(char(EndPath));
        return 1;
    }

    void CutAt(unsigned pos) { Data->CutAt(pos); }
    UPInt GetSize() const { return Data->GetSize(); }

    void Serialize(void *ptr, unsigned start, unsigned size) const;
    void Deserialize(const void *ptr, unsigned size);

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
unsigned PathDataEncoder<ContainerType>::WriteSInt30(int v) {
    if (v >= MinSInt6 && v <= MaxSInt6) {
        WriteChar(char(v << 2));
        return 1;
    }
    if (v >= MinSInt14 && v <= MaxSInt14) {
        WriteChar(char((v << 2) | 1));
        WriteChar(char(v >> 6));
        return 2;
    }
    if (v >= MinSInt22 && v <= MaxSInt22) {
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
    WriteChar(char((x << 4) | Edge_H28));
    WriteChar(char(x >> 4));
    WriteChar(char(x >> 12));
    WriteChar(char(x >> 20));
    return 3;  // although there are four
}

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteVLine(int y) {
    if (y >= MinSInt12 && y <= MaxSInt12) {
        WriteChar(char((y << 4) | Edge_V12));
        WriteChar(char(y >> 4));
        return 2;
    }
    WriteChar(char((y << 4) | Edge_V28));
    WriteChar(char(y >> 4));
    WriteChar(char(y >> 12));
    WriteChar(char(y >> 20));
    return 3;  // although there are four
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
    WriteChar(char((x << 4) | Edge_L30));
    WriteChar(char(x >> 4));
    WriteChar(char(x >> 12));
    WriteChar(char(x >> 20));
    WriteChar(char(((x >> 28) & 0x03) | (y << 2)));
    WriteChar(char(y >> 6));
    WriteChar(char(y >> 14));
    WriteChar(char(y >> 22));
    return 8;
}

template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteQuad(int cx, int cy, int ax, int ay) {
    int minCoord = cx;
    int maxCoord = cx;
    if (cy < minCoord)
        minCoord = cy;
    if (cy > maxCoord)
        maxCoord = cy;
    if (ax < minCoord)
        minCoord = ax;
    if (ax > maxCoord)
        maxCoord = ax;
    if (ay < minCoord)
        minCoord = ay;
    if (ay > maxCoord)
        maxCoord = ay;

    if (minCoord >= MinSInt5 && maxCoord <= MaxSInt5) {
        WriteChar(char((cx << 4) | Edge_C5));
        WriteChar(char(((((cx >> 4) & 0x01) | (cy << 1)) & 0x3F) | (ax << 6)));
        WriteChar(char(((ax >> 2) & 0x07) | (ay << 3)));
        return 3;
    }
    if (minCoord >= MinSInt7 && maxCoord <= MaxSInt7) {
        WriteChar(char((cx << 4) | Edge_C7));
        WriteChar(char(((cx >> 4) & 0x07) | (cy << 3)));
        WriteChar(char(((cy >> 5) & 0x03) | (ax << 2)));
        WriteChar(char(((ax >> 6) & 0x01) | (ay << 1)));
        return 4;
    }
    if (minCoord >= MinSInt9 && maxCoord <= MaxSInt9) {
        WriteChar(char((cx << 4) | Edge_C9));
        WriteChar(char(((cx >> 4) & 0x1F) | (cy << 5)));
        WriteChar(char(((cy >> 3) & 0x3F) | (ax << 6)));
        WriteChar(char(((ax >> 2) & 0x7F) | (ay << 7)));
        WriteChar(char(ay >> 1));
        return 5;
    }
    if (minCoord >= MinSInt11 && maxCoord <= MaxSInt11) {
        WriteChar(char((cx << 4) | Edge_C11));
        WriteChar(char(((cx >> 4) & 0x7F) | (cy << 7)));
        WriteChar(char(cy >> 1));
        WriteChar(char(((cy >> 9) & 0x03) | (ax << 2)));
        WriteChar(char(((ax >> 6) & 0x1F) | (ay << 5)));
        WriteChar(char(ay >> 3));
        return 6;
    }
    if (minCoord >= MinSInt13 && maxCoord <= MaxSInt13) {
        WriteChar(char((cx << 4) | Edge_C13));
        WriteChar(char(cx >> 4));
        WriteChar(char(((cx >> 12) & 0x01) | (cy << 1)));
        WriteChar(char(((cy >> 7) & 0x3F) | (ax << 6)));
        WriteChar(char(ax >> 2));
        WriteChar(char(((ax >> 10) & 0x07) | (ay << 3)));
        WriteChar(char(ay >> 5));
        return 7;
    }
    if (minCoord >= MinSInt15 && maxCoord <= MaxSInt15) {
        WriteChar(char((cx << 4) | Edge_C15));
        WriteChar(char(cx >> 4));
        WriteChar(char(((cx >> 12) & 0x07) | (cy << 3)));
        WriteChar(char(cy >> 5));
        WriteChar(char(((cy >> 13) & 0x03) | (ax << 2)));
        WriteChar(char(ax >> 6));
        WriteChar(char(((ax >> 14) & 0x01) | (ay << 1)));
        WriteChar(char(ay >> 7));
        return 8;
    }
    WriteChar(char((cx << 4) | Edge_C31));
    WriteChar(char(cx >> 4));
    WriteChar(char(cx >> 12));
    WriteChar(char(cx >> 20));
    WriteChar(char(((cx >> 28) & 0x07) | (cy << 3)));
    WriteChar(char(cy >> 5));
    WriteChar(char(cy >> 13));
    WriteChar(char(cy >> 21));
    WriteChar(char(((cy >> 29) & 0x03) | (ax << 2)));
    WriteChar(char(ax >> 6));
    WriteChar(char(ax >> 14));
    WriteChar(char(ax >> 22));
    WriteChar(char(((ax >> 30) & 0x01) | (ay << 1)));
    WriteChar(char(ay >> 7));
    WriteChar(char(ay >> 15));
    WriteChar(char(ay >> 23));
    return 16;
}

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    PathDataDecoder(const ContainerType &data) : Data(&data) { }

    unsigned GetSize() const { return unsigned(Data->GetSize()); }
    const ContainerType &GetData() const { return *Data; }

    char ReadChar(unsigned pos) const { return char((*Data)[pos]); }
    unsigned ReadUInt16fixlen(unsigned pos) const { return unsigned((*Data)[pos]) | (unsigned((*Data)[pos + 1]) << 8); }
    unsigned ReadUInt32fixlen(unsigned pos) const {
        return unsigned((*Data)[pos]) | (unsigned((*Data)[pos + 1]) << 8) | (unsigned((*Data)[pos + 2]) << 16) |
               (unsigned((*Data)[pos + 3]) << 24);
    }
    int ReadSInt16fixlen(unsigned pos) const { return SInt16(ReadUInt16fixlen(pos)); }
    int ReadSInt32fixlen(unsigned pos) const { return int(ReadUInt32fixlen(pos)); }

    float ReadFloat(unsigned pos) const {
        float v = 0;
        UByte *bytes = (UByte *)&v;
        bytes[0] = (*Data)[pos];
        bytes[1] = (*Data)[pos + 1];
        bytes[2] = (*Data)[pos + 2];
        bytes[3] = (*Data)[pos + 3];
        return v;
    }

    unsigned ReadSInt15(unsigned pos, int *v) const;
    unsigned ReadSInt30(unsigned pos, int *v) const;
    unsigned ReadUInt15(unsigned pos, unsigned *v) const;
    unsigned ReadUInt30(unsigned pos, unsigned *v) const;
    unsigned ReadRawEdge(unsigned pos, UByte *data) const;
    unsigned ReadEdge(unsigned pos, int *data) const;

private:
    static const UByte Sizes[16];

    const ContainerType *Data;
};

// How many bytes follow the first one of a raw edge.
template <class ContainerType>
const UByte PathDataDecoder<ContainerType>::Sizes[16] = { 1, 3, 1, 3, 1, 2, 3, 7, 2, 3, 4, 5, 6, 7, 15, 0 };

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadUInt15(unsigned pos, unsigned *v) const {
    unsigned t = (*Data)[pos];
    if (!(t & 1)) {
        *v = t >> 1;
        return 1;
    }
    *v = (t >> 1) | (unsigned((*Data)[pos + 1]) << 7);
    return 2;
}

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadSInt15(unsigned pos, int *v) const {
    int t = SInt8((*Data)[pos]);
    if (t & 1) {
        *v = ((t >> 1) & 0x7F) | (int(SInt8((*Data)[pos + 1])) << 7);
        return 2;
    }
    *v = t >> 1;
    return 1;
}

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadRawEdge(unsigned pos, UByte *data) const {
    *data = (*Data)[pos++];
    const unsigned numBytes = Sizes[*data++ & 0xF];
    for (unsigned i = 0; i < numBytes; ++i)
        *data++ = (*Data)[pos++];
    return numBytes + 1;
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
unsigned PathDataDecoder<ContainerType>::ReadSInt30(unsigned pos, int *v) const {
    int t = SInt8((*Data)[pos]);
    switch (t & 3) {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = ((t >> 2) & 0x3F) | (int(SInt8((*Data)[pos + 1])) << 6);
        return 2;
    case 2:
        *v = ((t >> 2) & 0x3F) | (int((*Data)[pos + 1]) << 6) | (int(SInt8((*Data)[pos + 2])) << 14);
        return 3;
    }
    *v = ((t >> 2) & 0x3F) | (int((*Data)[pos + 1]) << 6) | (int((*Data)[pos + 2]) << 14) | (int(SInt8((*Data)[pos + 3])) << 22);
    return 4;
}

template <class ContainerType>
unsigned PathDataDecoder<ContainerType>::ReadEdge(unsigned pos, int *data) const {
    UByte raw[16];
    unsigned numBytes = ReadRawEdge(pos, raw);
    switch (raw[0] & 0xF) {
    case Edge_H12:
        data[0] = Edge_HLine;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1])) << 4);
        break;
    case Edge_H28:
        data[0] = Edge_HLine;
        data[1] = int(raw[0] >> 4) | (int(raw[1]) << 4) | (int(SInt8(raw[2])) << 12) | (int(SInt8(raw[3])) << 20);
        break;
    case Edge_V12:
        data[0] = Edge_VLine;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1])) << 4);
        break;
    case Edge_V28:
        data[0] = Edge_VLine;
        data[1] = int(raw[0] >> 4) | (int(raw[1]) << 4) | (int(SInt8(raw[2])) << 12) | (int(SInt8(raw[3])) << 20);
        break;
    case Edge_L6:
        data[0] = Edge_Line;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1] << 6)) >> 2);
        data[2] = int(SInt8(raw[1])) >> 2;
        break;
    case Edge_L10:
        data[0] = Edge_Line;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1] << 2)) << 2);
        data[2] = int(raw[1] >> 6) | (int(SInt8(raw[2])) << 2);
        break;
    case Edge_L14:
        data[0] = Edge_Line;
        data[1] = int(raw[0] >> 4) | (int(raw[1]) << 4) | (int(SInt8(raw[2] << 6)) << 6);
        data[2] = int(raw[2] >> 2) | (int(SInt8(raw[3])) << 6);
        break;
    case Edge_L30:
        data[0] = Edge_Line;
        data[1] = int(raw[0] >> 4) | (int(raw[1]) << 4) | (int(raw[2]) << 12) | (int(raw[3]) << 20) |
                  (int(SInt8(raw[4] << 6)) << 22);
        data[2] = int(raw[4] >> 2) | (int(raw[5]) << 6) | (int(raw[6]) << 14) | (int(SInt8(raw[7])) << 22);
        break;
    case Edge_C5:
        data[0] = Edge_Quad;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1] << 7)) >> 3);
        data[2] = int(SInt8(raw[1] << 2)) >> 3;
        data[3] = int(raw[1] >> 6) | (int(SInt8(raw[2] << 5)) >> 3);
        data[4] = int(SInt8(raw[2])) >> 3;
        break;
    case Edge_C7:
        data[0] = Edge_Quad;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1] << 5)) >> 1);
        data[2] = int(raw[1] >> 3) | (int(SInt8(raw[2] << 6)) >> 1);
        data[3] = int(raw[2] >> 2) | (int(SInt8(raw[3] << 7)) >> 1);
        data[4] = int(SInt8(raw[3])) >> 1;
        break;
    case Edge_C9:
        data[0] = Edge_Quad;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1] << 3)) << 1);
        data[2] = int(raw[1] >> 5) | (int(SInt8(raw[2] << 2)) << 1);
        data[3] = int(raw[2] >> 6) | (int(SInt8(raw[3] << 1)) << 1);
        data[4] = int(raw[3] >> 7) | (int(SInt8(raw[4])) << 1);
        break;
    case Edge_C11:
        data[0] = Edge_Quad;
        data[1] = int(raw[0] >> 4) | (int(SInt8(raw[1] << 1)) << 3);
        data[2] = int(raw[1] >> 7) | (int(raw[2]) << 1) | (int(SInt8(raw[3] << 6)) << 3);
        data[3] = int(raw[3] >> 2) | (int(SInt8(raw[4] << 3)) << 3);
        data[4] = int(raw[4] >> 5) | (int(SInt8(raw[5])) << 3);
        break;
    case Edge_C13:
        data[0] = Edge_Quad;
        data[1] = int(raw[0] >> 4) | (int(raw[1]) << 4) | (int(SInt8(raw[2] << 7)) << 5);
        data[2] = int(raw[2] >> 1) | (int(SInt8(raw[3] << 2)) << 5);
        data[3] = int(raw[3] >> 6) | (int(raw[4]) << 2) | (int(SInt8(raw[5] << 5)) << 5);
        data[4] = int(raw[5] >> 3) | (int(SInt8(raw[6])) << 5);
        break;
    case Edge_C15:
        data[0] = Edge_Quad;
        data[1] = int(raw[0] >> 4) | (int(raw[1]) << 4) | (int(SInt8(raw[2] << 5)) << 7);
        data[2] = int(raw[2] >> 3) | (int(raw[3]) << 5) | (int(SInt8(raw[4] << 6)) << 7);
        data[3] = int(raw[4] >> 2) | (int(raw[5]) << 6) | (int(SInt8(raw[6] << 7)) << 7);
        data[4] = int(raw[6] >> 1) | (int(SInt8(raw[7])) << 7);
        break;
    case Edge_C31:
        data[0] = Edge_Quad;
        data[1] = int(raw[0] >> 4) | (int(raw[1]) << 4) | (int(raw[2]) << 12) | (int(raw[3]) << 20) |
                  (int(SInt8(raw[4] << 5)) << 23);
        data[2] = int(raw[4] >> 3) | (int(raw[5]) << 5) | (int(raw[6]) << 13) | (int(raw[7]) << 21) |
                  (int(SInt8(raw[8] << 6)) << 23);
        data[3] = int(raw[8] >> 2) | (int(raw[9]) << 6) | (int(raw[10]) << 14) | (int(raw[11]) << 22) |
                  (int(SInt8(raw[12] << 7)) << 23);
        data[4] = int(raw[12] >> 1) | (int(raw[13]) << 7) | (int(raw[14]) << 15) | (int(SInt8(raw[15])) << 23);
        break;
    case EndPath:
        data[0] = Edge_EndPath;
        break;
    }
    return numBytes;
}

}  // namespace Render

}  // namespace Scaleform
