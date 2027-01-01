#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5350
// finishLoadedObjecthkbManualSelectorGeneratorInternalState   hkbmanualselectorgeneratorinternalstatereflection.cpp:71
namespace f4m_141de5360 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58ad0;

void finishLoadedObjecthkbManualSelectorGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58ad0;
    }
}
}   // namespace f4m_141de5360

// @f4 0x141de5370
// cleanupLoadedObjecthkbManualSelectorGeneratorInternalState   hkbmanualselectorgeneratorinternalstatereflection.cpp:77
namespace f4m_141de5380 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5380

// @f4 0x141de5380
// getVtablehkbManualSelectorGeneratorInternalState   hkbmanualselectorgeneratorinternalstatereflection.cpp:81
namespace f4m_141de5390 {
extern unsigned char DAT_142e58ad0[];

void* getVtablehkbManualSelectorGeneratorInternalState_f()
{
    return DAT_142e58ad0;
}
}   // namespace f4m_141de5390

// @f4 0x142afdab0
// `dynamic initializer for 'hkbManualSelectorGeneratorInternalStateClass''   hkbmanualselectorgeneratorinternalstatereflection.cpp:61
namespace f4m_142afdac0 {
extern unsigned char hkbManualSelectorGeneratorInternalStateClass_Members[];
extern unsigned char hkbManualSelectorGeneratorInternalStateClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbManualSelectorGeneratorInternalStateClass()
{
    hkClass_ctor(hkbManualSelectorGeneratorInternalStateClass_f, "hkbManualSelectorGeneratorInternalState", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkbManualSelectorGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afdac0

// @f4 0x142afdb20
// `dynamic initializer for 'hkbManualSelectorGeneratorInternalStateTypeInfo''   hkbmanualselectorgeneratorinternalstatereflection.cpp:103
namespace f4m_142afdb30 {
extern uint64_t DAT_146568218;
extern const char* hkbManualSelectorGeneratorInternalStateTypeInfo_f;
extern void* DAT_146568210;
extern const char* DAT_1465681f8;
extern void (*DAT_146568200)();
extern void (*DAT_146568208)();

void* getVtablehkbManualSelectorGeneratorInternalState_f();
void finishLoadedObjecthkbManualSelectorGeneratorInternalState_2();
void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState_2();

// Fills a global class descriptor record.
void init_hkbManualSelectorGeneratorInternalStateTypeInfo()
{
    void* parent = getVtablehkbManualSelectorGeneratorInternalState_f();
    DAT_146568218 = 0x28;
    hkbManualSelectorGeneratorInternalStateTypeInfo_f = "hkbManualSelectorGeneratorInternalState";
    DAT_1465681f8 = "!hkbManualSelectorGeneratorInternalState";
    DAT_146568200 = finishLoadedObjecthkbManualSelectorGeneratorInternalState_2;
    DAT_146568208 = cleanupLoadedObjecthkbManualSelectorGeneratorInternalState_2;
    DAT_146568210 = parent;
}
}   // namespace f4m_142afdb30
