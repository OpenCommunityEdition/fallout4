#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x1428dd290
// BSLODMultiIndexTriShape::CopyMembers   bslodmultiindextrishape.cpp:34
namespace f4m_1428dd2a0 {
class NiCloningProcess;

class BSMultiIndexTriShape
{
public:
    void CopyMembers(BSMultiIndexTriShape* pkDest, NiCloningProcess& kCloning);

    char pad[496];
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    void CopyMembers(BSLODMultiIndexTriShape* pkDest, NiCloningProcess& kCloning);

    unsigned int uiNumPrimitivesA[3][2];
};

// src: PC_PDB_2019 0x1428dd2a0
void BSLODMultiIndexTriShape::CopyMembers(BSLODMultiIndexTriShape* pkDest, NiCloningProcess& kCloning)
{
    BSMultiIndexTriShape::CopyMembers(pkDest, kCloning);
    for (int j = 0; j < 2; j++)
    {
        for (int i = 0; i < 3; i++)
            pkDest->uiNumPrimitivesA[i][j] = uiNumPrimitivesA[i][j];
    }
}
}   // namespace f4m_1428dd2a0

// @f4 0x1428dd2f0
// BSLODMultiIndexTriShape::BSLODMultiIndexTriShape   bslodmultiindextrishape.cpp:75
namespace f4m_1428dd300 {
extern uint8_t DAT_14309edb8;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t BSMultiIndexTriShape_ctor(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * BSLODMultiIndexTriShape_ctor(uint8_t *self,uint8_t *a1,uint32_t *a2)
{

    BSMultiIndexTriShape_ctor((uint8_t *)self,(uint8_t *)a1);
    *(uint8_t ***)self = (uint8_t **)(&DAT_14309edb8);
    MemoryContextScope ctx0(0x24);
    *(uint32_t *)(self + 0x1f0) = *(uint32_t *)(a1 + 0x170);
    *(uint32_t *)(self + 500) = *a2;
    *(uint32_t *)(self + 0x1f8) = *(uint32_t *)(a1 + 0x174);
    *(uint32_t *)(self + 0x1fc) = a2[1];
    *(uint32_t *)(self + 0x200) = *(uint32_t *)(a1 + 0x178);
    *(uint32_t *)(self + 0x204) = a2[2];
    self[0x158] = (uint8_t)0x6;
    return self;
}
}   // namespace f4m_1428dd300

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

// @f4 0x1428dd3f0
// BSLODMultiIndexTriShape::GetRenderableTris   bslodmultiindextrishape.cpp:174
namespace f4m_1428dd400 {
void BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(void*, void*, int);

void BSLODMultiIndexTriShape_GetRenderableTris(void* apArg1, void* apArg2)
{
    BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(apArg1, apArg2, 0);
}
}   // namespace f4m_1428dd400

// @f4 0x1428dd400
// BSLODMultiIndexTriShape::GetRenderable   bslodmultiindextrishape.cpp:186
namespace f4m_1428dd410 {
struct ChannelSet {
    uint32_t BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(uint32_t channel, uint32_t mask);
    bool BSLODMultiIndexTriShape_GetRenderable(uint32_t first, uint32_t second, uint32_t mask, bool checkSecond);
};

// True when either channel matches the mask.
bool ChannelSet::BSLODMultiIndexTriShape_GetRenderable(uint32_t first, uint32_t second, uint32_t mask, bool checkSecond) {
    bool firstMatch = BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(first, mask) != 0;
    bool secondMatch = checkSecond;
    if (checkSecond) {
        secondMatch = BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(second, mask) != 0;
    }
    return firstMatch || secondMatch;
}
}   // namespace f4m_1428dd410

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

// @f4 0x1428dd6f0
// BSLODMultiIndexTriShape::`scalar deleting destructor'
namespace f4m_1428dd700 {
struct AlignedResource;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSMultiIndexTriShape_dtor(AlignedResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

AlignedResource* BSLODMultiIndexTriShape_scalar_deleting_destructor(AlignedResource* resource, uint32_t flags)
{
    BSMultiIndexTriShape_dtor(resource);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, resource, true);
    }
    return resource;
}
}   // namespace f4m_1428dd700

// @f4 0x1428dd750
// BSLODMultiIndexTriShape::GetRTTI   bslodmultiindextrishape.h:35
namespace f4m_1428dd760 {
class NiRTTI;
class BSLODMultiIndexTriShape;
extern const NiRTTI BSLODMultiIndexTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSLODMultiIndexTriShape_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLODMultiIndexTriShape_GetRTTI(const BSLODMultiIndexTriShape*)
{
    return &BSLODMultiIndexTriShape_ms_RTTI;
}
}   // namespace f4m_1428dd760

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
