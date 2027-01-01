#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141a9b610
// finishLoadedObjecthkxAttributeGroup   hkxattributegroupreflection.cpp:69
namespace f4m_141a9b620 {
void hkStringPtr_ctor(void* object);

void finishLoadedObjecthkxAttributeGroup_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor(object);
}
}   // namespace f4m_141a9b620

// @f4 0x141a9b630
// cleanupLoadedObjecthkxAttributeGroup   hkxattributegroupreflection.cpp:75
namespace f4m_141a9b640 {
void hkxAttributeGroup_dtor();

void cleanupLoadedObjecthkxAttributeGroup_f(void)
{
    hkxAttributeGroup_dtor();
    return;
}
}   // namespace f4m_141a9b640

// @f4 0x141a9b640
// hkArray<hkxAttribute,hkContainerHeapAllocator>::hkArray<hkxAttribute,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141a9b650 {
// src: PC_PDB_2019 0x141a9b650  hkArrayBase<hkxAttribute>::hkArrayBase<hkxAttribute>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141a9b650

// @f4 0x141a9b650
// hkArrayBase<hkxAttribute>::hkArrayBase<hkxAttribute>   hkarray.h:291
namespace f4m_141a9b660 {
// src: PC_PDB_2019 0x141a9b660  hkArrayBase<hkxAttribute>::hkArrayBase<hkxAttribute>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141a9b660

// @f4 0x141a9b660
// hkxAttributeGroup::hkxAttributeGroup   hkxattributegroup.h:34
namespace f4m_141a9b670 {
void hkStringPtr_ctor(void*);

void* hkxAttributeGroup_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141a9b670

// @f4 0x142aea160
// `dynamic initializer for 'hkxAttributeGroupClass''   hkxattributegroupreflection.cpp:59
namespace f4m_142aea170 {
extern unsigned char hkxAttributeGroupClass_Members[];
extern unsigned char hkxAttributeGroupClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxAttributeGroupClass()
{
    hkClass_ctor(hkxAttributeGroupClass_f, "hkxAttributeGroup", 0, 24, 0, 0, 0, 0, hkxAttributeGroupClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea170
