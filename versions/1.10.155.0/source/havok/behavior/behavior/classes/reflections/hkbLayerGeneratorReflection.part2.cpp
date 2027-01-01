#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4d40
// finishLoadedObjecthkbLayerGeneratorLayerInternalState   hkblayergeneratorreflection.cpp:101
namespace f4m_141de4d50 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbLayerGeneratorLayerInternalState_f() {
}
}   // namespace f4m_141de4d50

// @f4 0x141de4d50
// cleanupLoadedObjecthkbLayerGeneratorLayerInternalState   hkblayergeneratorreflection.cpp:107
namespace f4m_141de4d60 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbLayerGeneratorLayerInternalState_f() {
}
}   // namespace f4m_141de4d60

// @f4 0x141de4d60
// finishLoadedObjecthkbLayerGenerator   hkblayergeneratorreflection.cpp:202
namespace f4m_141de4d70 {
void hkbLayerGenerator_ctor(void* object);

void finishLoadedObjecthkbLayerGenerator_f(void* object)
{
    if (object != 0)
        hkbLayerGenerator_ctor(object);
}
}   // namespace f4m_141de4d70

// @f4 0x141de4d80
// cleanupLoadedObjecthkbLayerGenerator   hkblayergeneratorreflection.cpp:208
namespace f4m_141de4d90 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbLayerGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4d90

// @f4 0x141de4d90
// getVtablehkbLayerGenerator   hkblayergeneratorreflection.cpp:212
namespace f4m_141de4da0 {
void hkbLayerGenerator_ctor(void* pObject, int flag);

void* getVtablehkbLayerGenerator_f()
{
    char object[0xc0];
    hkbLayerGenerator_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de4da0

// @f4 0x142afd600
// `dynamic initializer for 'hkbLayerGenerator::Members''   hkblayergeneratorreflection.cpp:151
namespace f4m_142afd610 {
extern uint64_t hkbLayerGeneratorLayerFlagBitsEnum;
extern uint64_t DAT_1438586a0;

void init_Members()
{
    DAT_1438586a0 = hkbLayerGeneratorLayerFlagBitsEnum;
}
}   // namespace f4m_142afd610

// @f4 0x142afd610
// `dynamic initializer for 'hkbLayerGeneratorClass''   hkblayergeneratorreflection.cpp:192
namespace f4m_142afd620 {
extern unsigned char hkbLayerGeneratorEnums[];
extern unsigned char hkbLayerGenerator_Default[];
extern unsigned char hkbLayerGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbLayerGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbLayerGeneratorClass()
{
    hkClass_ctor(hkbLayerGeneratorClass_f, "hkbLayerGenerator", hkbGeneratorClass, 184, 0, 0, hkbLayerGeneratorEnums, 1, hkbLayerGenerator_Members, 6, hkbLayerGenerator_Default, 0, 0, 0);
}
}   // namespace f4m_142afd620

// @f4 0x142afd690
// `dynamic initializer for 'hkbLayerGeneratorLayerInternalStateClass''   hkblayergeneratorreflection.cpp:91
namespace f4m_142afd6a0 {
extern unsigned char hkbLayerGeneratorLayerInternalStateEnums[];
extern unsigned char hkbLayerGenerator_LayerInternalStateClass_Members_f[];
extern unsigned char hkbLayerGeneratorLayerInternalStateClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbLayerGeneratorLayerInternalStateClass()
{
    hkClass_ctor(hkbLayerGeneratorLayerInternalStateClass_f, "hkbLayerGeneratorLayerInternalState", 0, 16, 0, 0, hkbLayerGeneratorLayerInternalStateEnums, 1, hkbLayerGenerator_LayerInternalStateClass_Members_f, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142afd6a0

// @f4 0x142afd700
// `dynamic initializer for 'hkbLayerGeneratorTypeInfo''   hkblayergeneratorreflection.cpp:234
namespace f4m_142afd710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbLayerGenerator_f();
void finishLoadedObjecthkbLayerGenerator_f();
void cleanupLoadedObjecthkbLayerGenerator_f();

extern uint64_t DAT_146567f98;
extern const char* hkbLayerGeneratorTypeInfo_f;
extern const char* DAT_146567f78;
extern void (*DAT_146567f80)();
extern void (*DAT_146567f88)();
extern void* DAT_146567f90;

void init_hkbLayerGeneratorTypeInfo()
{
    void* parent = getVtablehkbLayerGenerator_f();
    DAT_146567f98 = 0xb8;
    hkbLayerGeneratorTypeInfo_f = "hkbLayerGenerator";
    DAT_146567f78 = "!hkbLayerGenerator";
    DAT_146567f80 = finishLoadedObjecthkbLayerGenerator_f;
    DAT_146567f88 = cleanupLoadedObjecthkbLayerGenerator_f;
    DAT_146567f90 = parent;
}
}   // namespace f4m_142afd710

// @f4 0x142afd760
// `dynamic initializer for 'hkbLayerGenerator_LayerInternalStateClass_Members''   hkblayergeneratorreflection.cpp:72
namespace f4m_142afd770 {
extern uint64_t hkbLayerGeneratorLayerInternalStateFadingStateEnum;
extern uint64_t DAT_1438587b8;

void init_hkbLayerGenerator_LayerInternalStateClass_Members()
{
    DAT_1438587b8 = hkbLayerGeneratorLayerInternalStateFadingStateEnum;
}
}   // namespace f4m_142afd770
