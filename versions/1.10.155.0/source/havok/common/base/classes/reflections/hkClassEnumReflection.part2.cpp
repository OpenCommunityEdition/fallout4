#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141935770
// hkClassEnum::staticClass   hkclassenumreflection.cpp:124
namespace f4m_141935780 {
extern unsigned char hkClassEnumClass_f[];

void* hkClassEnum_staticClass()
{
    return hkClassEnumClass_f;
}
}   // namespace f4m_141935780

// @f4 0x141935780
// hkClassEnum::Item::staticClass   hkclassenumreflection.cpp:75
namespace f4m_141935790 {
extern unsigned char hkClassEnumItemClass_f[];

void* hkClassEnum_Item_staticClass()
{
    return hkClassEnumItemClass_f;
}
}   // namespace f4m_141935790

// @f4 0x141935790
// cleanupLoadedObjecthkClassEnumItem   hkclassenumreflection.cpp:82
namespace f4m_1419357a0 {
// src: PC_PDB_2019 0x1419357a0
void cleanupLoadedObjecthkClassEnumItem(void* p) {}
}   // namespace f4m_1419357a0

// @f4 0x1419357a0
// cleanupLoadedObjecthkClassEnum   hkclassenumreflection.cpp:131
namespace f4m_1419357b0 {
void cleanupLoadedObjecthkClassEnum_f()
{
}
}   // namespace f4m_1419357b0

// @f4 0x142ae3230
// `dynamic initializer for 'hkClassEnum::Members''   hkclassenumreflection.cpp:104
namespace f4m_142ae3240 {
extern uint64_t hkClassEnumFlagValuesEnum;
extern uint64_t DAT_143834768;

void init_Members()
{
    DAT_143834768 = hkClassEnumFlagValuesEnum;
}
}   // namespace f4m_142ae3240

// @f4 0x142ae3240
// `dynamic initializer for 'hkClassEnumClass''   hkclassenumreflection.cpp:121
namespace f4m_142ae3250 {
extern unsigned char hkClassEnumEnums[];
extern unsigned char hkClassEnum_Members[];
extern unsigned char hkClassEnumClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassEnumClass()
{
    hkClass_ctor(hkClassEnumClass_f, "hkClassEnum", 0, 40, 0, 0, hkClassEnumEnums, 1, hkClassEnum_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3250

// @f4 0x142ae32b0
// `dynamic initializer for 'hkClassEnumItemClass''   hkclassenumreflection.cpp:72
namespace f4m_142ae32c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkClassEnum_Item_Members[];
extern unsigned char hkClassEnumItemClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkClassEnumItemClass()
{
    hkClass_ctor(hkClassEnumItemClass_f, "hkClassEnumItem", 0, 16,
                  0, 0, 0, 0, hkClassEnum_Item_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae32c0
