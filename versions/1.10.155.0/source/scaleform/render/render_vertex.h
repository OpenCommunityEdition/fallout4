#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/scaleformenums.h"

namespace Scaleform { namespace Render { class SystemVertexFormat; struct VertexElement; struct VertexFormat; }}

namespace Scaleform {

namespace Render {

struct AttributeType {
    unsigned int Components : 4;  // 0x0
    Scaleform::Render::VertexElementDataType DataType : 4;  // 0x0
    Scaleform::Render::VertexElementUsageType UsageType : 4;  // 0x0
    Scaleform::Render::VertexElementIndexType IndexType : 4;  // 0x0
    unsigned int Argument : 1;  // 0x0
};

enum VertexElementType {
    VET_Argument_Flag = 0x10000,
    VET_Type_Mask = 0xffff,
    VET_Components_Mask = 15,
    VET_CompType_Mask = 240,
    VET_CompType_Shift = 4,
    VET_Usage_Mask = 0xf00,
    VET_Usage_Shift = 8,
    VET_Index_Mask = 0xf000,
    VET_Index_Shift = 12,
    VET_U8N = 16,
    VET_U8 = 32,
    VET_S16 = 48,
    VET_U16 = 64,
    VET_U32 = 80,
    VET_F32 = 96,
    VET_I8 = 112,
    VET_I16 = 128,
    VET_None = 0,
    VET_Pos = 256,
    VET_Color = 512,
    VET_TexCoord = 768,
    VET_Instance = 0x400,
    VET_Index1 = 0x1000,
    VET_Index2 = 0x2000,
    VET_XY16i = 306,
    VET_XYZ16i,
    VET_XY32f = 354,
    VET_XYZ32f,
    VET_UV32f = 866,
    VET_ColorRGBA8 = 532,
    VET_ColorARGB8 = 593,
    VET_FactorAlpha8 = 0x1211,
    VET_T0Weight8 = 0x2211,
    VET_IndexedFactors = 0x1272,
    VET_Instance8 = 0x10421,
};

struct VertexElement {
    // The size of one component, and of all.
    unsigned CompSize() const {
        static const unsigned compSizes[] = { 1, 1, 2, 2, 4, 4, 1, 2 };
        return compSizes[((Attribute & VET_CompType_Mask) >> VET_CompType_Shift) - 1];
    }
    unsigned Size() const { return CompSize() * (Attribute & VET_Components_Mask); }
    bool operator==(const VertexElement &other) const { return Offset == other.Offset && Attribute == other.Attribute; }
    bool operator!=(const VertexElement &other) const { return !(*this == other); }
    unsigned int Offset;  // 0x0
    union {
        unsigned int Attribute;  // 0x4
        Scaleform::Render::AttributeType AttributeNice;  // 0x4
    };
};

class SystemVertexFormat : public Scaleform::RefCountBase<Scaleform::Render::SystemVertexFormat, 2> {
public:
    virtual ~SystemVertexFormat();
};

struct VertexFormat {
    // Instance data of integer type does not count.
    bool operator==(const VertexFormat &other) const {
        const VertexElement *pe1 = pElements;
        const VertexElement *pe2 = other.pElements;
        for (;;) {
            if ((pe1->Attribute & VET_CompType_Mask) == VET_I8 || (pe1->Attribute & VET_CompType_Mask) == VET_I16)
                pe1++;
            if ((pe2->Attribute & VET_CompType_Mask) == VET_I8 || (pe2->Attribute & VET_CompType_Mask) == VET_I16)
                pe2++;
            if (pe1->Attribute == VET_None || pe2->Attribute == VET_None)
                return *pe1 == *pe2;
            if (*pe1 != *pe2)
                return false;
            pe1++;
            pe2++;
        }
    }
    const Scaleform::Render::VertexElement *GetElement(unsigned int auiValue, unsigned int auiValue2) const {
        unsigned int uiAttribute = pElements->Attribute;
        for (Scaleform::Render::VertexElement *pElements2 = pElements; uiAttribute != 0; ++pElements2) {
            if ((uiAttribute & auiValue2) == auiValue)
                return pElements2;
            unsigned int uiAttribute2 = pElements2[1].Attribute;
            uiAttribute = uiAttribute2;
        }
        return 0;
    }
    bool HasUsage(VertexElementType usage) const { return GetElement(usage, VET_Usage_Mask) != 0; }
    unsigned int Size;  // 0x0
    Scaleform::Render::VertexElement * pElements;  // 0x8
    Scaleform::Ptr<Scaleform::Render::SystemVertexFormat> pSysFormat;  // 0x10
};

struct VertexXY16i {
    static Scaleform::Render::VertexElement VertexElements[3];
    static Scaleform::Render::VertexFormat Format;
    short x;  // 0x0
    short y;  // 0x2
};

struct VertexXY16iAlpha {
    static VertexElement VertexElements[3];
    static VertexFormat Format;
    short x;
    short y;
    UByte Alpha[4];
};

struct VertexXY16fAlpha {
    static Scaleform::Render::VertexElement VertexElements[3];
    static Scaleform::Render::VertexFormat Format;
    float x;  // 0x0
    float y;  // 0x4
    unsigned char Alpha[4];  // 0x8
};

struct VertexXY16iC32 {
    static Scaleform::Render::VertexElement VertexElements[3];
    static Scaleform::Render::VertexFormat Format;
    short x;  // 0x0
    short y;  // 0x2
    unsigned long Color;  // 0x4
};

struct VertexXY16iCF32 {
    static Scaleform::Render::VertexElement VertexElements[5];
    static Scaleform::Render::VertexFormat Format;
    short x;  // 0x0
    short y;  // 0x2
    unsigned long Color;  // 0x4
    unsigned char Factors[4];  // 0x8
};

}  // namespace Render

}  // namespace Scaleform
