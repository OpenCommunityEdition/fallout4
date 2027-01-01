#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f78260
// hclConstraintSet::hclConstraintSet   hclconstraintset.cpp:14
namespace f4m_141f78270 {
extern "C" void* DAT_142e842b8;
extern "C" const char DAT_142cbbfc0[];
extern "C" void hkStringPtr_ctor(void* self, const char* name);

struct hclConstraintSet_141f78270 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" hclConstraintSet_141f78270* hclConstraintSet_ctor(hclConstraintSet_141f78270* self, uint32_t value)
{
    self->unk08 = 0xFFFF0001;
    self->vtable = &DAT_142e842b8;
    hkStringPtr_ctor(reinterpret_cast<uint8_t*>(self) + 0x10, DAT_142cbbfc0);
    self->unk18 = value;
    return self;
}
}   // namespace f4m_141f78270

// @f4 0x141f782b0
// hclConstraintSet::~hclConstraintSet   hclconstraintset.cpp:19
namespace f4m_141f782c0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e842b8[];
void hkStringPtr_dtor(void* apThis);
extern void* DAT_142c4a7c0[];

void hclConstraintSet_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e842b8;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141f782c0

// @f4 0x141f782f0
// hclConstraintSet::createInstanceData   hclconstraintset.cpp:24
namespace f4m_141f78300 {
class hclConstraintSet;

int hclConstraintSet_createInstanceData(const hclConstraintSet*)
{
    return 0;
}
}   // namespace f4m_141f78300

// @f4 0x141f78300
// hclConstraintSet::spuSupported   hclconstraintset.cpp:34
namespace f4m_141f78310 {
unsigned char* hclConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f78310

// @f4 0x141f78310
// hclConstraintSet::spuElfsSupported   hclconstraintset.cpp:29
namespace f4m_141f78320 {
class hclConstraintSet;

int hclConstraintSet_spuElfsSupported(const hclConstraintSet*)
{
    return 0;
}
}   // namespace f4m_141f78320

// @f4 0x141f78320
// hclConstraintSet::getBufferUsage   hclconstraintset.cpp:39
namespace f4m_141f78330 {
class hclConstraintSet;

// src: RTTI (slot 7 of hclConstraintSet's vtable, shared with 13 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclConstraintSet_getBufferUsage(hclConstraintSet* object)
{
}
}   // namespace f4m_141f78330

// @f4 0x141f78330
// hclConstraintSet::getTransformSetUsage   hclconstraintset.cpp:44
namespace f4m_141f78340 {
class hclConstraintSet;

// src: RTTI (slot 8 of hclConstraintSet's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclConstraintSet_getTransformSetUsage(hclConstraintSet* object)
{
}
}   // namespace f4m_141f78340

// @f4 0x141f78340
// hkEnum<enum hclConstraintSetType,unsigned int>::hkEnum<enum hclConstraintSetType,unsigned int>   hkbasetypes.h:753
namespace f4m_141f78350 {
struct Self141f78350 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self141f78350* hkEnum_ctor(Self141f78350* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_141f78350
