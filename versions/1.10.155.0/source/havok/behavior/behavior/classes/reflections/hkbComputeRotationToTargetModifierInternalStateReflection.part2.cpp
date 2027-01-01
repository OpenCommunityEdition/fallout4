#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1570
// finishLoadedObjecthkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:66
namespace f4m_141de1580 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d8e8;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d8e8;
    }
}
}   // namespace f4m_141de1580

// @f4 0x141de1590
// cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:72
namespace f4m_141de15a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de15a0

// @f4 0x141de15a0
// getVtablehkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:76
namespace f4m_141de15b0 {
extern unsigned char DAT_142e4d8e8[];

void* getVtablehkbComputeRotationToTargetModifierInternalState_f()
{
    return DAT_142e4d8e8;
}
}   // namespace f4m_141de15b0

// @f4 0x141de15b0
// hkbComputeRotationToTargetModifierInternalState::hkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstate.h:29
namespace f4m_141de15c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d8e8[];

Object* hkbComputeRotationToTargetModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d8e8;
    return apArg1;
}
}   // namespace f4m_141de15c0

// @f4 0x142afaf00
// `dynamic initializer for 'hkbComputeRotationToTargetModifierInternalStateClass''   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:56
namespace f4m_142afaf10 {
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeRotationToTargetModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeRotationToTargetModifierInternalStateClass_f, "hkbComputeRotationToTargetModifierInternalState", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbComputeRotationToTargetModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afaf10

// @f4 0x142afaf70
// `dynamic initializer for 'hkbComputeRotationToTargetModifierInternalStateTypeInfo''   hkbcomputerotationtotargetmodifierinternalstatereflection.cpp:98
namespace f4m_142afaf80 {
struct ReflectionType
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupObject)(void* object);
    const void* vtable;
    size_t size;
};

extern ReflectionType hkbComputeRotationToTargetModifierInternalStateTypeInfo_f;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(void* object, int32_t finishing);
void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState_f(void* object);
const void* getVtablehkbComputeRotationToTargetModifierInternalState_f();

void init_hkbComputeRotationToTargetModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbComputeRotationToTargetModifierInternalState_f();
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.name = "hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.scopedName = "!hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbComputeRotationToTargetModifierInternalState_f;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.cleanupObject = cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState_f;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.vtable = vtable;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo_f.size = 32;
}
}   // namespace f4m_142afaf80
