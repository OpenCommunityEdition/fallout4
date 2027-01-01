#pragma once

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

template <class T>
class PathDataEncoder : public Scaleform::Render::PathDataPackerTypes {
public:
    PathDataEncoder(T &);
    void Clear();
    void WriteChar(char);
    void WriteUInt16fixlen(unsigned int);
    void WriteUInt32fixlen(unsigned int);
    void WriteSInt16fixlen(int);
    void WriteSInt32fixlen(int);
    void WriteFloat(float);
    void UpdateUInt16fixlen(unsigned int, unsigned int);
    void UpdateUInt32fixlen(unsigned int, unsigned int);
    void UpdateFloat(unsigned int, float);
    void UpdateSInt16fixlen(unsigned int, int);
    void UpdateSInt32fixlen(unsigned int, int);
    unsigned int WriteUInt15(unsigned int);
    unsigned int WriteUInt30(unsigned int);
    unsigned int WriteSInt15(int);
    unsigned int WriteSInt30(int);
    unsigned int WriteHLine(int);
    unsigned int WriteVLine(int);
    unsigned int WriteLine(int, int);
    unsigned int WriteQuad(int, int, int, int);
    unsigned int WriteEndPath();
    void CutAt(unsigned int);
    unsigned __int64 GetSize() const;
    void Serialize(void *, unsigned int, unsigned int) const;
    void Deserialize(const void *, unsigned int);
private:
    T * Data;
};

template <class T>
class PathDataDecoder : public Scaleform::Render::PathDataPackerTypes {
public:
    PathDataDecoder(const T &);
    unsigned int GetSize() const;
    const T & GetData() const;
    char ReadChar(unsigned int) const;
    unsigned int ReadUInt16fixlen(unsigned int) const;
    unsigned int ReadUInt32fixlen(unsigned int) const;
    int ReadSInt16fixlen(unsigned int) const;
    int ReadSInt32fixlen(unsigned int) const;
    float ReadFloat(unsigned int) const;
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

}  // namespace Render

}  // namespace Scaleform
