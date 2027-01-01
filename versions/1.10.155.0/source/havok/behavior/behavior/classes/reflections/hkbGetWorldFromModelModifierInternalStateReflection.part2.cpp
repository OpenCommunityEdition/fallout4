#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4420
// finishLoadedObjecthkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:67
namespace f4m_141de4430 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e54968;

void finishLoadedObjecthkbGetWorldFromModelModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e54968;
    }
}
}   // namespace f4m_141de4430

// @f4 0x141de4440
// cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:73
namespace f4m_141de4450 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4450

// @f4 0x141de4450
// getVtablehkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:77
namespace f4m_141de4460 {
extern unsigned char DAT_142e54968[];

void* getVtablehkbGetWorldFromModelModifierInternalState_f()
{
    return DAT_142e54968;
}
}   // namespace f4m_141de4460

// @f4 0x141de4460
// hkbGetWorldFromModelModifierInternalState::hkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstate.h:29
namespace f4m_141de4470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e54968[];

Object* hkbGetWorldFromModelModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e54968;
    return apArg1;
}
}   // namespace f4m_141de4470

// @f4 0x142afcd30
// `dynamic initializer for 'hkbGetWorldFromModelModifierInternalStateClass''   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:57
namespace f4m_142afcd40 {
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGetWorldFromModelModifierInternalStateClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierInternalStateClass_f, "hkbGetWorldFromModelModifierInternalState", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbGetWorldFromModelModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afcd40

// @f4 0x142afcda0
// `dynamic initializer for 'hkbGetWorldFromModelModifierInternalStateTypeInfo''   hkbgetworldfrommodelmodifierinternalstatereflection.cpp:99
namespace f4m_142afcdb0 {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbGetWorldFromModelModifierInternalStateTypeInfo_f;
void finishLoadedObjecthkbGetWorldFromModelModifierInternalState_f(void* object, int32_t finishing);
void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState_f(void* object);
const void* getVtablehkbGetWorldFromModelModifierInternalState_f();

void init_hkbGetWorldFromModelModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbGetWorldFromModelModifierInternalState_f();
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.name = "hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.signature = "!hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbGetWorldFromModelModifierInternalState_f;
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState_f;
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.vtable = vtable;
    hkbGetWorldFromModelModifierInternalStateTypeInfo_f.objectSize = 0x30;
}
}   // namespace f4m_142afcdb0
