#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea420
// hkbWorldFromModelModeData::staticClass   hkbworldfrommodelmodedatareflection.cpp:159
namespace f4m_141dea430 {
extern unsigned char hkbWorldFromModelModeDataClass_f[];

void* hkbWorldFromModelModeData_staticClass()
{
    return hkbWorldFromModelModeDataClass_f;
}
}   // namespace f4m_141dea430

// @f4 0x141dea430
// cleanupLoadedObjecthkbWorldFromModelModeData   hkbworldfrommodelmodedatareflection.cpp:166
namespace f4m_141dea440 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbWorldFromModelModeData_f() {
}
}   // namespace f4m_141dea440

// @f4 0x142b02360
// `dynamic initializer for 'hkbWorldFromModelModeDataClass''   hkbworldfrommodelmodedatareflection.cpp:156
namespace f4m_142b02370 {
extern unsigned char hkbWorldFromModelModeData_Default[];
extern unsigned char hkbWorldFromModelModeDataEnums[];
extern unsigned char hkbWorldFromModelModeDataClass_Members_f[];
extern unsigned char hkbWorldFromModelModeDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbWorldFromModelModeDataClass()
{
    hkClass_ctor(hkbWorldFromModelModeDataClass_f, "hkbWorldFromModelModeData", 0, 8, 0, 0, hkbWorldFromModelModeDataEnums, 1, hkbWorldFromModelModeDataClass_Members_f, 4, hkbWorldFromModelModeData_Default, 0, 0, 0);
}
}   // namespace f4m_142b02370

// @f4 0x142b023d0
// `dynamic initializer for 'hkbWorldFromModelModeDataClass_Members''   hkbworldfrommodelmodedatareflection.cpp:115
namespace f4m_142b023e0 {
extern void* hkbWorldFromModelModeDataWorldFromModelModeEnum;
extern void* DAT_14385ad88;

void* init_hkbWorldFromModelModeDataClass_Members()
{
    DAT_14385ad88 = hkbWorldFromModelModeDataWorldFromModelModeEnum;
    return hkbWorldFromModelModeDataWorldFromModelModeEnum;
}
}   // namespace f4m_142b023e0
