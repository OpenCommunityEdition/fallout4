#pragma once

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

template <class T>
class PathDataEncoder : public Scaleform::GFx::PathDataTypes {
    // TODO PathDataEncoder: DEPENDENT PathDataEncoder(T &)
    // TODO Clear: DEPENDENT Clear()
    // TODO WriteChar: DEPENDENT WriteChar(DEPENDENT)
    // TODO WriteUInt16fixlen: DEPENDENT WriteUInt16fixlen(DEPENDENT)
    // TODO WriteUInt32fixlen: DEPENDENT WriteUInt32fixlen(DEPENDENT)
    // TODO WriteSInt16fixlen: DEPENDENT WriteSInt16fixlen(DEPENDENT)
    // TODO WriteSInt32fixlen: DEPENDENT WriteSInt32fixlen(DEPENDENT)
    // TODO UpdateUInt16fixlen: DEPENDENT UpdateUInt16fixlen(DEPENDENT, DEPENDENT)
    // TODO UpdateUInt32fixlen: DEPENDENT UpdateUInt32fixlen(DEPENDENT, DEPENDENT)
    // TODO UpdateSInt16fixlen: DEPENDENT UpdateSInt16fixlen(DEPENDENT, DEPENDENT)
    // TODO UpdateSInt32fixlen: DEPENDENT UpdateSInt32fixlen(DEPENDENT, DEPENDENT)
    // TODO WriteUInt15: DEPENDENT WriteUInt15(DEPENDENT)
    // TODO WriteUInt30: DEPENDENT WriteUInt30(DEPENDENT)
    // TODO WriteSInt15: DEPENDENT WriteSInt15(DEPENDENT)
    // TODO WriteSInt30: DEPENDENT WriteSInt30(DEPENDENT)
    // TODO WriteHLine: DEPENDENT WriteHLine(DEPENDENT)
    // TODO WriteVLine: DEPENDENT WriteVLine(DEPENDENT)
    // TODO WriteLine: DEPENDENT WriteLine(DEPENDENT, DEPENDENT)
    // TODO WriteQuad: DEPENDENT WriteQuad(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO CutAt: DEPENDENT CutAt(DEPENDENT)
    // TODO GetSize: DEPENDENT GetSize()
    // TODO Serialize: DEPENDENT Serialize(DEPENDENT *, DEPENDENT, DEPENDENT)
    // TODO Deserialize: DEPENDENT Deserialize(const DEPENDENT *, DEPENDENT)
    T * Data;
};

template <class T>
class PathDataDecoder : public Scaleform::GFx::PathDataTypes {
public:
    PathDataDecoder(const T &);
    unsigned int GetSize() const;
    const T & GetData() const;
    char ReadChar(unsigned int) const;
    unsigned int ReadUInt16fixlen(unsigned int) const;
    unsigned int ReadUInt32fixlen(unsigned int) const;
    int ReadSInt16fixlen(unsigned int) const;
    int ReadSInt32fixlen(unsigned int) const;
    unsigned int ReadSInt15(unsigned int, int *) const;
    unsigned int ReadSInt30(unsigned int, int *) const;
    unsigned int ReadUInt15(unsigned int, unsigned int *) const;
    unsigned int ReadUInt30(unsigned int, unsigned int *) const;
    unsigned int ReadRawEdge(unsigned int, unsigned char *) const;
    unsigned int ReadEdge(unsigned int, int *) const;
private:
    static const unsigned char Sizes[16];
    const T * Data;
};

}  // namespace GFx

}  // namespace Scaleform
