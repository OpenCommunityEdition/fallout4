#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x1428dd3a0
// BSLODMultiIndexTriShape::BSLODMultiIndexTriShape   bslodmultiindextrishape.cpp:90
namespace f4m_1428dd3b0 {
struct Object
{
	void** pVtable;
	char pad08[0x150];
	volatile unsigned char u158;
	char pad159[0x97];
	volatile unsigned __int64 u1f0;
	volatile unsigned __int64 u1f8;
	volatile unsigned __int64 u200;
};
void BSMultiIndexTriShape_ctor_2(Object* apThis);
extern void* DAT_14309edb8[];

Object* BSLODMultiIndexTriShape_ctor_2(Object* apThis)
{
	BSMultiIndexTriShape_ctor_2(apThis);
	apThis->u158 = 6;
	apThis->pVtable = DAT_14309edb8;
	apThis->u1f0 = 0;
	apThis->u1f8 = 0;
	apThis->u200 = 0;
	return apThis;
}
}   // namespace f4m_1428dd3b0

// @f4 0x1428dd590
// BSLODMultiIndexTriShape::GetStartIndex   bslodmultiindextrishape.cpp:150
namespace f4m_1428dd5a0 {
int BSLODMultiIndexTriShape_GetStartIndex(__int64 obj, int value, int value2)
{
    unsigned int value4;
    unsigned int value5;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    unsigned int value11;
    __int64 cursor;
    __int64 value12;
    __int64 count;
    unsigned int value3 = 0;
    if ((value & (unsigned int)128) > 0) {
        value4 = (unsigned int)value & -129;
        value5 = value3;
        value6 = value3;
        value7 = value3;
        value8 = value3;
        if ((int)value4 >= 2) {
            value9 = value4 + -2;
            value10 = (__int64)(unsigned int)value2 + 126;
            value11 = value9 >> 1;
            cursor = obj + (value10 << 2);
            value12 = value11 + 1;
            count = (unsigned int)value12;
            value7 = (unsigned int)value12 + (unsigned int)value12;
            value8 = value12 + value12;
            do {
                value5 += *(int*)((char*)cursor - 8);
                value6 += *(int*)cursor;
                cursor += 16;
                --count;
            } while (count != 0);
        }
        if (value7 < value4) {
            value3 = *(int*)((char*)obj + ((unsigned int)value2 + (value8 << 1)) * 4 + 496);
        }
        value3 += value6 + value5;
    }
    return value3 + (value3 << 1);
}
}   // namespace f4m_1428dd5a0

// @f4 0x1428dd630
// BSLODMultiIndexTriShape::GetNumPrimitivesAtLodMode   bslodmultiindextrishape.cpp:122
namespace f4m_1428dd640 {
struct Pad64 {
    uint64_t a, b, c, d, e, f, g, h;
};

class BSMultiIndexTriShape {
public:
    Pad64 p000;
    Pad64 p040;
    Pad64 p080;
    Pad64 p0c0;
    Pad64 p100;
    Pad64 p140;
    Pad64 p180;
    uint64_t p1c0;
    uint64_t p1c8;
    uint64_t p1d0;
    uint64_t p1d8;
    uint64_t p1e0;
    uint64_t p1e8;
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape {
public:
    unsigned int uiNumPrimitivesA[3][2];

    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode, unsigned int auiMaterial) const;
};

// src: PC_PDB_2019 0x1428dd640
unsigned int BSLODMultiIndexTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode, unsigned int auiMaterial) const
{
    unsigned int uiNumPrimitives = 0;
    if ((auiLODMode & 0x80) > 0) {
        uiNumPrimitives = uiNumPrimitivesA[auiLODMode & ~0x80][auiMaterial];
    } else {
        for (unsigned int i = 0; i < auiLODMode; ++i) {
            uiNumPrimitives += uiNumPrimitivesA[i][auiMaterial];
        }
    }
    return uiNumPrimitives;
}
}   // namespace f4m_1428dd640

// @f4 0x142b502c0
// `dynamic initializer for 'BSLODMultiIndexTriShape::ms_RTTI''   bslodmultiindextrishape.cpp:26
namespace f4m_142b502d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLODMultiIndexTriShape_ms_RTTI;
extern TypeInfo BSMultiIndexTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLODMultiIndexTriShape type by name.  src: STRING "BSLODMultiIndexTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLODMultiIndexTriShape_ms_RTTI, "BSLODMultiIndexTriShape", &BSMultiIndexTriShape_ms_RTTI);
}
}   // namespace f4m_142b502d0
