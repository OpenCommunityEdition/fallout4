#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4130
// finishLoadedObjecthkbGeneratorTransitionEffectInternalState   hkbgeneratortransitioneffectinternalstatereflection.cpp:80
namespace f4m_141de4140 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de98a0;

void finishLoadedObjecthkbGeneratorTransitionEffectInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de98a0;
    }
}
}   // namespace f4m_141de4140

// @f4 0x141de4150
// cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState   hkbgeneratortransitioneffectinternalstatereflection.cpp:86
namespace f4m_141de4160 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4160

// @f4 0x141de4160
// getVtablehkbGeneratorTransitionEffectInternalState   hkbgeneratortransitioneffectinternalstatereflection.cpp:90
namespace f4m_141de4170 {
extern unsigned char DAT_142de98a0[];

void* getVtablehkbGeneratorTransitionEffectInternalState_f()
{
    return DAT_142de98a0;
}
}   // namespace f4m_141de4170

// @f4 0x141de4170
// hkbGeneratorTransitionEffectInternalState::hkbGeneratorTransitionEffectInternalState   hkbgeneratortransitioneffectinternalstate.h:29
namespace f4m_141de4180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de98a0[];

Object* hkbGeneratorTransitionEffectInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de98a0;
    return apArg1;
}
}   // namespace f4m_141de4180

// @f4 0x141de4180
// hkbGeneratorTransitionEffectInternalState::operator new   hkbgeneratortransitioneffectinternalstate.h:24
namespace f4m_141de4190 {
class hkbGeneratorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGeneratorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de4190

// @f4 0x142afc8f0
// `dynamic initializer for 'hkbGeneratorTransitionEffectInternalStateClass''   hkbgeneratortransitioneffectinternalstatereflection.cpp:70
namespace f4m_142afc900 {
extern unsigned char hkbGeneratorTransitionEffectInternalStateClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbGeneratorTransitionEffectInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbGeneratorTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbGeneratorTransitionEffectInternalStateClass_f, "hkbGeneratorTransitionEffectInternalState", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkbGeneratorTransitionEffectInternalStateClass_Members_f, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142afc900

// @f4 0x142afc960
// `dynamic initializer for 'hkbGeneratorTransitionEffectInternalStateClass_Members''   hkbgeneratortransitioneffectinternalstatereflection.cpp:48
namespace f4m_142afc970 {
extern void* hkbTransitionEffectSelfTransitionModeEnum;
extern void* hkbGeneratorTransitionEffectStageEnum;
extern void* hkbGeneratorTransitionEffectToGeneratorStateEnum;
extern void* DAT_143857f40;
extern void* DAT_143857f90;
extern void* DAT_143858008;

void* init_hkbGeneratorTransitionEffectInternalStateClass_Members()
{
    DAT_143857f40 = hkbGeneratorTransitionEffectToGeneratorStateEnum;
    DAT_143857f90 = hkbTransitionEffectSelfTransitionModeEnum;
    DAT_143858008 = hkbGeneratorTransitionEffectStageEnum;
    return hkbGeneratorTransitionEffectStageEnum;
}
}   // namespace f4m_142afc970

// @f4 0x142afc990
// `dynamic initializer for 'hkbGeneratorTransitionEffectInternalStateTypeInfo''   hkbgeneratortransitioneffectinternalstatereflection.cpp:112
namespace f4m_142afc9a0 {
extern uint64_t DAT_146567748;
extern const char* hkbGeneratorTransitionEffectInternalStateTypeInfo_f;
extern void* DAT_146567740;
extern const char* DAT_146567728;
extern void (*DAT_146567730)();
extern void (*DAT_146567738)();

void* getVtablehkbGeneratorTransitionEffectInternalState_f();
void finishLoadedObjecthkbGeneratorTransitionEffectInternalState_2();
void cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState_2();

// Fills a global class descriptor record.
void init_hkbGeneratorTransitionEffectInternalStateTypeInfo()
{
    void* parent = getVtablehkbGeneratorTransitionEffectInternalState_f();
    DAT_146567748 = 0x28;
    hkbGeneratorTransitionEffectInternalStateTypeInfo_f = "hkbGeneratorTransitionEffectInternalState";
    DAT_146567728 = "!hkbGeneratorTransitionEffectInternalState";
    DAT_146567730 = finishLoadedObjecthkbGeneratorTransitionEffectInternalState_2;
    DAT_146567738 = cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState_2;
    DAT_146567740 = parent;
}
}   // namespace f4m_142afc9a0
