#pragma once
#include "scaleform/render/render_color.h"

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
    unsigned long ReadU32() {
        Align();
        const UInt32 value = (((((UInt32(pData[CurByteIndex + 3]) << 8) | pData[CurByteIndex + 2]) << 8) | pData[CurByteIndex + 1]) << 8) | pData[CurByteIndex];
        CurByteIndex += 4;
        return value;
    }

    unsigned short ReadU16() {
        Align();
        const UInt16 value = UInt16(pData[CurByteIndex] | (pData[CurByteIndex + 1] << 8));
        CurByteIndex += 2;
        return value;
    }

    unsigned char ReadU8() {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
        const unsigned char ucValue = pData[CurByteIndex];
        ++CurByteIndex;
        return ucValue;
    }
    char ReadS8() { return static_cast<char>(ReadU8()); }
    unsigned int ReadUInt4() {
        unsigned value;
        switch (CurBitIndex) {
        case 0:
            value = pData[CurByteIndex] >> 4;
            CurBitIndex = 4;
            break;
        case 1:
            value = (pData[CurByteIndex] >> 3) & 0xF;
            CurBitIndex = 5;
            break;
        case 2:
            value = (pData[CurByteIndex] >> 2) & 0xF;
            CurBitIndex = 6;
            break;
        case 3:
            value = (pData[CurByteIndex] >> 1) & 0xF;
            CurBitIndex = 7;
            break;
        case 4:
            value = pData[CurByteIndex] & 0xF;
            ++CurByteIndex;
            CurBitIndex = 0;
            break;
        case 5:
            value = ((pData[CurByteIndex] & 0x7) << 1) | (pData[CurByteIndex + 1] >> 7);
            ++CurByteIndex;
            CurBitIndex = 1;
            break;
        case 6:
            value = ((pData[CurByteIndex] & 0x3) << 2) | (pData[CurByteIndex + 1] >> 6);
            ++CurByteIndex;
            CurBitIndex = 2;
            break;
        case 7:
            value = ((pData[CurByteIndex] & 0x1) << 3) | (pData[CurByteIndex + 1] >> 5);
            ++CurByteIndex;
            CurBitIndex = 3;
            break;
        default:
            value = 0;
            break;
        }
        return value;
    }

    unsigned int ReadUInt5() {
        unsigned value;
        switch (CurBitIndex) {
        case 0:
            value = pData[CurByteIndex] >> 3;
            CurBitIndex = 5;
            break;
        case 1:
            value = (pData[CurByteIndex] >> 2) & 0x1F;
            CurBitIndex = 6;
            break;
        case 2:
            value = (pData[CurByteIndex] >> 1) & 0x1F;
            CurBitIndex = 7;
            break;
        case 3:
            value = pData[CurByteIndex] & 0x1F;
            ++CurByteIndex;
            CurBitIndex = 0;
            break;
        case 4:
            value = ((pData[CurByteIndex] & 0xf) << 1) | (pData[CurByteIndex + 1] >> 7);
            ++CurByteIndex;
            CurBitIndex = 1;
            break;
        case 5:
            value = ((pData[CurByteIndex] & 0x7) << 2) | (pData[CurByteIndex + 1] >> 6);
            ++CurByteIndex;
            CurBitIndex = 2;
            break;
        case 6:
            value = ((pData[CurByteIndex] & 0x3) << 3) | (pData[CurByteIndex + 1] >> 5);
            ++CurByteIndex;
            CurBitIndex = 3;
            break;
        case 7:
            value = ((pData[CurByteIndex] & 0x1) << 4) | (pData[CurByteIndex + 1] >> 4);
            ++CurByteIndex;
            CurBitIndex = 4;
            break;
        default:
            value = 0;
            break;
        }
        return value;
    }

    unsigned int ReadUInt(unsigned int);
    int ReadSInt(unsigned int bitcount) {
        unsigned value = ReadUInt(bitcount);
        // Extends the sign.;
        if (value & (1 << (bitcount - 1)))
            value |= -1 << bitcount;
        return static_cast<int>(value);
    }

    bool ReadUInt1() {
        unsigned int uiValue = (1 << 7 - CurBitIndex) & pData[CurByteIndex];
        ++CurBitIndex;
        if (CurBitIndex >= 8) {
            CurBitIndex = 0;
            ++CurByteIndex;
        }
        return uiValue != 0;
    }
    float ReadFloat() {
        union {
            UInt32 Bits;
            float Value;
        } value;
        value.Bits = ReadU32();
        return value.Value;
    }

    void ReadRgb(Scaleform::Render::Color * pc) {
        pc->SetRed(ReadU8());
        pc->SetGreen(ReadU8());
        pc->SetBlue(ReadU8());
        pc->SetAlpha(0xFF);
    }

    void ReadRgba(Scaleform::Render::Color * pc) {
        pc->SetRed(ReadU8());
        pc->SetGreen(ReadU8());
        pc->SetBlue(ReadU8());
        pc->SetAlpha(ReadU8());
    }

    void ReadMatrix(Scaleform::Render::Matrix2x4<float> *);
    void ReadCxformRgb(Scaleform::Render::Cxform *);
    void ReadCxformRgba(Scaleform::Render::Cxform *);
    void Align() {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }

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
