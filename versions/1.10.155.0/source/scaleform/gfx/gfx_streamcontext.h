#pragma once

namespace Scaleform { namespace Render { class Color; class Cxform; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace GFx {

struct StreamContext {
    StreamContext(const unsigned char *apValue, unsigned __int64 aiValue) :
        pData(apValue),
        DataSize(aiValue),
        CurByteIndex(0),
        CurBitIndex(0) {
    }
    unsigned long ReadU32();
    unsigned short ReadU16();
    unsigned char ReadU8() {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
        const unsigned char ucValue = pData[CurByteIndex];
        ++CurByteIndex;
        return ucValue;
    }
    char ReadS8();
    unsigned int ReadUInt4();
    unsigned int ReadUInt5();
    unsigned int ReadUInt(unsigned int);
    int ReadSInt(unsigned int);
    bool ReadUInt1() {
        unsigned int uiValue = (1 << 7 - CurBitIndex) & pData[CurByteIndex];
        ++CurBitIndex;
        if (CurBitIndex >= 8) {
            CurBitIndex = 0;
            ++CurByteIndex;
        }
        return uiValue != 0;
    }
    float ReadFloat();
    void ReadRgb(Scaleform::Render::Color *);
    void ReadRgba(Scaleform::Render::Color *);
    void ReadMatrix(Scaleform::Render::Matrix2x4<float> *);
    void ReadCxformRgb(Scaleform::Render::Cxform *);
    void ReadCxformRgba(Scaleform::Render::Cxform *);
    void Align();
    void Skip(unsigned long aiValue) {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
        CurByteIndex += aiValue;
    }
    const unsigned char * pData;  // 0x0
    unsigned __int64 DataSize;  // 0x8
    unsigned __int64 CurByteIndex;  // 0x10
    unsigned int CurBitIndex;  // 0x18
};

}  // namespace GFx

}  // namespace Scaleform
