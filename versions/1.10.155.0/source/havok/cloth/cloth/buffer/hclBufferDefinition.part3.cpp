#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f80490
// hclBufferDefinition::checkBufferValidity   hclbufferdefinition.cpp:68
namespace f4m_141f804a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    unsigned int m18;
    uint8_t pad1c[0x14];
    unsigned int m30;
    uint8_t pad34[0xc];
    unsigned int m40;
    uint8_t pad44[0x14];
    unsigned int m58;
    uint8_t pad5c[0x14];
    unsigned int m70;
};

struct Object2
{
    uint8_t m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned int m20;
    unsigned int m24;
};

Object2* hclBufferDefinition_checkBufferValidity(Object3* apArg1, Object2* __restrict apArg2, Object* apArg3)
{
    unsigned int value = apArg3->m18;
    unsigned int value2 = apArg3->m70;
    unsigned int value3 = apArg3->m58;
    unsigned int value4 = apArg3->m40;
    unsigned int value5 = value3 > value2 ? value3 : value2;
    if (value4 > value5)
    {
        value5 = value4;
    }
    if (value > value5)
    {
        value5 = value;
    }
    unsigned int zero = 0;
    apArg2->m0 = 1;
    if (value != 0)
    {
        if (value != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value4 != 0)
    {
        if (value4 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value3 != 0)
    {
        if (value3 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value2 != 0)
    {
        if (value2 != value5)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    if (value5 != apArg1->m20)
    {
        apArg2->m0 = (uint8_t)zero;
    }
    unsigned int value6 = apArg1->m24;
    if (value6 != 0)
    {
        if (apArg3->m30 != value6)
        {
            apArg2->m0 = (uint8_t)zero;
        }
    }
    return apArg2;
}
}   // namespace f4m_141f804a0

// @f4 0x141f80700
// _getVectorBuffer   hclbufferdefinition.cpp:21
namespace f4m_141f80710 {
// Returns the part of the object for the slot: +0x38, +0x50 or +0x68 for slots 1 to 3, +0x10 for any other slot.
char* getVectorBuffer(char* object, int slot)
{
    switch (slot) {
    case 0:
        return object + 0x10;
    case 1:
        return object + 0x38;
    case 2:
        return object + 0x50;
    case 3:
        return object + 0x68;
    }
    return object + 0x10;
}
}   // namespace f4m_141f80710

// @f4 0x141f80730
// _buffersOverlap   hclbufferdefinition.cpp:55
namespace f4m_141f80740 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned char uc;
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned char uc;
};



unsigned char buffersOverlap(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = (unsigned __int64)apArg1->uc + apArg1->u0;
	if (apThis->u0 >= (v0))
	{
	return 0;
	}
	return apArg1->u0 < ((unsigned __int64)apThis->uc + apThis->u0);
}
}   // namespace f4m_141f80740

// @f4 0x141f80760
// hkMath::max2<unsigned int,unsigned int>   hkssemathfuncs.inl:823
namespace f4m_141f80770 {
// Returns the larger of two unsigned values.
unsigned int hkMath_max2(unsigned int a, unsigned int b)
{
    if (a > b) {
        b = a;
    }
    return b;
}
}   // namespace f4m_141f80770

// @f4 0x141f80770
// hkEnum<enum hclBufferLayout::TriangleFormat,unsigned char>::operator enum hclBufferLayout::TriangleFormat   hkbasetypes.h:759
namespace f4m_141f80780 {
unsigned char hkEnum_operator_enum_hclBufferLayout_TriangleFormat(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141f80780
