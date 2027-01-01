#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141935760
// cleanupLoadedObjecthkClassMember   hkclassmemberreflection.cpp:158
namespace f4m_141935770 {
void cleanupLoadedObjecthkClassMember_f()
{
}
}   // namespace f4m_141935770

// @f4 0x142ae3190
// `dynamic initializer for 'hkClassMember::Members''   hkclassmemberreflection.cpp:126
namespace f4m_142ae31a0 {
extern void* hkClassMemberFlagValuesEnum;
extern void* hkClassMemberTypeEnum;
extern void* DAT_1438345b8;
extern void* DAT_1438345e0;
extern void* DAT_143834630;

void* init_Members()
{
    DAT_1438345b8 = hkClassMemberTypeEnum;
    DAT_1438345e0 = hkClassMemberTypeEnum;
    DAT_143834630 = hkClassMemberFlagValuesEnum;
    return hkClassMemberFlagValuesEnum;
}
}   // namespace f4m_142ae31a0

// @f4 0x142ae31c0
// `dynamic initializer for 'hkClassMemberClass''   hkclassmemberreflection.cpp:148
namespace f4m_142ae31d0 {
extern unsigned char hkClassMemberEnums[];
extern unsigned char hkClassMember_Members[];
extern unsigned char hkClassMemberClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassMemberClass()
{
    hkClass_ctor(hkClassMemberClass_f, "hkClassMember", 0, 40, 0, 0, hkClassMemberEnums, 3, hkClassMember_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142ae31d0
