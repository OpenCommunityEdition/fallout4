#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14284c670
// ImageSpaceBaseData::ImageSpaceBaseData   imagespacedata.cpp:26
namespace f4m_14284c680 {
#pragma pack(push, 1)
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned __int64 u2c;
	unsigned __int64 u34;
	unsigned __int64 u3c;
	unsigned __int64 u44;
	unsigned __int64 u4c;
	unsigned int u54;
};
#pragma pack(pop)

Object* ImageSpaceBaseData_ctor(Object* apThis)
{
	apThis->u0 = 0x40400000;
	apThis->u4 = 0x40e00000;
	apThis->u34 = 0;
	apThis->u3c = 0;
	apThis->u44 = 0;
	apThis->u54 = 0;
	apThis->u8 = 0x3f19999a;
	apThis->uc = 0x3f000000;
	apThis->u10 = 0x3e19999a;
	apThis->u14 = 0x3e19999a;
	apThis->u1c = 0x3fc00000;
	apThis->u18 = 0x3fe66666;
	apThis->u20 = 0x40600000;
	apThis->u24 = 0x3f666666;
	apThis->u28 = 0x3fc00000;
	apThis->u2c = 0x3f8ccccd;
	apThis->u4c = 0x40000000;
	return apThis;
}
}   // namespace f4m_14284c680

// @f4 0x14284cf80
// ImageSpaceData::ApplyModifierData   imagespacedata.cpp:292
namespace f4m_14284cf90 {
struct Src_14284cf90 {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    uint32_t u1c;
    uint32_t u20;
    uint32_t u24;
    uint32_t u28;
    uint32_t u2c;
    uint32_t u30;
    float f34;
    uint32_t u38;
    uint32_t u3c;
    float f40;
    float f44;
    uint32_t u48;
    float f4c;
};

struct Dst_14284cf90 {
    uint8_t unk00[0x58];
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
    uint32_t u74;
    uint32_t u78;
    uint32_t u7c;
    uint32_t u80;
    uint32_t u84;
    uint32_t u88;
    float f8c;
    uint32_t u90;
    uint32_t u94;
    float f98;
    float f9c;
    uint32_t ua0;
    float fa4;
    uint32_t ua8;
    float fac;
};

extern "C" void ImageSpaceData_ApplyModifierData(Dst_14284cf90* self, Src_14284cf90* src)
{
    float v = src->f00;
    if (v > self->fac) {
        self->fac = v;
    }

    float x = src->f00;
    self->f58 = x + self->f58;
    self->f5c = x * src->f04 + self->f5c;
    self->f60 = x * src->f08 + self->f60;
    self->f64 = x * src->f0c + self->f64;

    float v10 = src->f10;
    if (v10 > self->f68) {
        self->f68 = v10;
    }

    float v14 = src->f14;
    if (v14 > self->f6c) {
        self->f6c = v14;
    }

    float v18 = src->f18;
    if (v18 > self->f70) {
        self->f70 = v18;
        self->u74 = src->u1c;
        self->u78 = src->u20;
        self->u7c = src->u24;
        self->u80 = src->u28;
        self->u84 = src->u2c;
        self->u88 = src->u30;
    }

    float v34 = src->f34;
    if (v34 > self->f8c) {
        self->f8c = v34;
        self->u90 = src->u38;
        self->u94 = src->u3c;
        self->ua0 = src->u48;
    }

    float v98 = self->f98;
    float v40 = src->f40;
    if (!(v40 > v98)) {
        v40 = v98;
    }
    self->f98 = v40;

    float v9c = self->f9c;
    float v44 = src->f44;
    if (!(v44 > v9c)) {
        v44 = v9c;
    }
    self->f9c = v44;

    self->fa4 = src->f4c * self->fa4;
}
}   // namespace f4m_14284cf90
