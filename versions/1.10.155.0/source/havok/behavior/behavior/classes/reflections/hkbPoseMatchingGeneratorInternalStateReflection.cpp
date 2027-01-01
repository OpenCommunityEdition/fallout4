#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5c70
// finishLoadedObjecthkbPoseMatchingGeneratorInternalState   hkbposematchinggeneratorinternalstatereflection.cpp:70
namespace f4m_141de5c80 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dc27e0;

void finishLoadedObjecthkbPoseMatchingGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dc27e0;
    }
}
}   // namespace f4m_141de5c80

// @f4 0x141de5c90
// cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState   hkbposematchinggeneratorinternalstatereflection.cpp:76
namespace f4m_141de5ca0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5ca0

// @f4 0x141de5ca0
// getVtablehkbPoseMatchingGeneratorInternalState   hkbposematchinggeneratorinternalstatereflection.cpp:80
namespace f4m_141de5cb0 {
extern unsigned char DAT_142dc27e0[];

void* getVtablehkbPoseMatchingGeneratorInternalState_f()
{
    return DAT_142dc27e0;
}
}   // namespace f4m_141de5cb0

// @f4 0x141de5cb0
// hkbPoseMatchingGeneratorInternalState::hkbPoseMatchingGeneratorInternalState   hkbposematchinggeneratorinternalstate.h:29
namespace f4m_141de5cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc27e0[];

Object* hkbPoseMatchingGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc27e0;
    return apArg1;
}
}   // namespace f4m_141de5cc0

// @f4 0x141de5cc0
// hkbPoseMatchingGeneratorInternalState::operator new   hkbposematchinggeneratorinternalstate.h:24
namespace f4m_141de5cd0 {
class hkbPoseMatchingGeneratorInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbPoseMatchingGeneratorInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de5cd0

// @f4 0x142afe3d0
// `dynamic initializer for 'hkbPoseMatchingGeneratorInternalStateClass''   hkbposematchinggeneratorinternalstatereflection.cpp:60
namespace f4m_142afe3e0 {
extern unsigned char hkbPoseMatchingGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbPoseMatchingGeneratorInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseMatchingGeneratorInternalStateClass()
{
    hkClass_ctor(hkbPoseMatchingGeneratorInternalStateClass_f, "hkbPoseMatchingGeneratorInternalState", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkbPoseMatchingGeneratorInternalStateClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142afe3e0

// @f4 0x142afe440
// `dynamic initializer for 'hkbPoseMatchingGeneratorInternalStateTypeInfo''   hkbposematchinggeneratorinternalstatereflection.cpp:102
namespace f4m_142afe450 {
extern uint64_t DAT_146568798;
extern const char* hkbPoseMatchingGeneratorInternalStateTypeInfo_f;
extern void* DAT_146568790;
extern const char* DAT_146568778;
extern void (*DAT_146568780)();
extern void (*DAT_146568788)();

void* getVtablehkbPoseMatchingGeneratorInternalState_f();
void finishLoadedObjecthkbPoseMatchingGeneratorInternalState_2();
void cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState_2();

// Fills a global class descriptor record.
void init_hkbPoseMatchingGeneratorInternalStateTypeInfo()
{
    void* parent = getVtablehkbPoseMatchingGeneratorInternalState_f();
    DAT_146568798 = 0x28;
    hkbPoseMatchingGeneratorInternalStateTypeInfo_f = "hkbPoseMatchingGeneratorInternalState";
    DAT_146568778 = "!hkbPoseMatchingGeneratorInternalState";
    DAT_146568780 = finishLoadedObjecthkbPoseMatchingGeneratorInternalState_2;
    DAT_146568788 = cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState_2;
    DAT_146568790 = parent;
}
}   // namespace f4m_142afe450
