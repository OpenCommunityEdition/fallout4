#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de51b0
// finishLoadedObjecthkbLookAtModifierInternalState   hkblookatmodifierinternalstatereflection.cpp:68
namespace f4m_141de51c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58500;

void finishLoadedObjecthkbLookAtModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58500;
    }
}
}   // namespace f4m_141de51c0

// @f4 0x141de51d0
// cleanupLoadedObjecthkbLookAtModifierInternalState   hkblookatmodifierinternalstatereflection.cpp:74
namespace f4m_141de51e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLookAtModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de51e0

// @f4 0x141de51e0
// getVtablehkbLookAtModifierInternalState   hkblookatmodifierinternalstatereflection.cpp:78
namespace f4m_141de51f0 {
extern unsigned char DAT_142e58500[];

void* getVtablehkbLookAtModifierInternalState_f()
{
    return DAT_142e58500;
}
}   // namespace f4m_141de51f0

// @f4 0x141de51f0
// hkbLookAtModifierInternalState::hkbLookAtModifierInternalState   hkblookatmodifierinternalstate.h:29
namespace f4m_141de5200 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e58500[];

Object* hkbLookAtModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e58500;
    return apArg1;
}
}   // namespace f4m_141de5200

// @f4 0x142afd910
// `dynamic initializer for 'hkbLookAtModifierInternalStateClass''   hkblookatmodifierinternalstatereflection.cpp:58
namespace f4m_142afd920 {
extern unsigned char hkbLookAtModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbLookAtModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbLookAtModifierInternalStateClass()
{
    hkClass_ctor(hkbLookAtModifierInternalStateClass_f, "hkbLookAtModifierInternalState", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbLookAtModifierInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afd920

// @f4 0x142afd980
// `dynamic initializer for 'hkbLookAtModifierInternalStateTypeInfo''   hkblookatmodifierinternalstatereflection.cpp:100
namespace f4m_142afd990 {
// src: modding community (Havok hkTypeInfo)
struct hkTypeInfo_142afd990
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern hkTypeInfo_142afd990 hkbLookAtModifierInternalStateTypeInfo_f;

const void* getVtablehkbLookAtModifierInternalState_f(); // the class's vtable
void        finishLoadedObjecthkbLookAtModifierInternalState_f(); // finishes a loaded object
void        cleanupLoadedObjecthkbLookAtModifierInternalState_f(); // cleans up a loaded object

// Static initialiser: the type info of hkbLookAtModifierInternalState.
void init_hkbLookAtModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbLookAtModifierInternalState_f();
    hkbLookAtModifierInternalStateTypeInfo_f.typeName = "hkbLookAtModifierInternalState";
    hkbLookAtModifierInternalStateTypeInfo_f.scopedName = "!hkbLookAtModifierInternalState";
    hkbLookAtModifierInternalStateTypeInfo_f.finishLoaded = finishLoadedObjecthkbLookAtModifierInternalState_f;
    hkbLookAtModifierInternalStateTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbLookAtModifierInternalState_f;
    hkbLookAtModifierInternalStateTypeInfo_f.vtable = vtable;
    hkbLookAtModifierInternalStateTypeInfo_f.size = 0x30;
}
}   // namespace f4m_142afd990
