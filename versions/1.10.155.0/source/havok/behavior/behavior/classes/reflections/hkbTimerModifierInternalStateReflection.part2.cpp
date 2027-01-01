#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7910
// finishLoadedObjecthkbTimerModifierInternalState   hkbtimermodifierinternalstatereflection.cpp:66
namespace f4m_141de7920 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5e750;

void finishLoadedObjecthkbTimerModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5e750;
    }
}
}   // namespace f4m_141de7920

// @f4 0x141de7930
// cleanupLoadedObjecthkbTimerModifierInternalState   hkbtimermodifierinternalstatereflection.cpp:72
namespace f4m_141de7940 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTimerModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7940

// @f4 0x141de7940
// getVtablehkbTimerModifierInternalState   hkbtimermodifierinternalstatereflection.cpp:76
namespace f4m_141de7950 {
extern unsigned char DAT_142e5e750[];

void* getVtablehkbTimerModifierInternalState_f()
{
    return DAT_142e5e750;
}
}   // namespace f4m_141de7950

// @f4 0x142afff30
// `dynamic initializer for 'hkbTimerModifierInternalStateClass''   hkbtimermodifierinternalstatereflection.cpp:56
namespace f4m_142afff40 {
extern unsigned char hkbTimerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbTimerModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbTimerModifierInternalStateClass()
{
    hkClass_ctor(hkbTimerModifierInternalStateClass_f, "hkbTimerModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbTimerModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afff40

// @f4 0x142afffa0
// `dynamic initializer for 'hkbTimerModifierInternalStateTypeInfo''   hkbtimermodifierinternalstatereflection.cpp:98
namespace f4m_142afffb0 {
void finishLoadedObjecthkbTimerModifierInternalState_f(void* object);
void cleanupLoadedObjecthkbTimerModifierInternalState_f(void* object);
void* getVtablehkbTimerModifierInternalState_f();

struct TypeInfo_142afffb0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afffb0 hkbTimerModifierInternalStateTypeInfo_f;

// Registers the Havok type info for hkbTimerModifierInternalState (src: STRING "hkbTimerModifierInternalState").
void init_hkbTimerModifierInternalStateTypeInfo()
{
    void* classInfo = getVtablehkbTimerModifierInternalState_f();
    hkbTimerModifierInternalStateTypeInfo_f.name = "hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo_f.scopedName = "!hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo_f.finishLoaded = finishLoadedObjecthkbTimerModifierInternalState_f;
    hkbTimerModifierInternalStateTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbTimerModifierInternalState_f;
    hkbTimerModifierInternalStateTypeInfo_f.classInfo = classInfo;
    hkbTimerModifierInternalStateTypeInfo_f.size = 0x18;
}
}   // namespace f4m_142afffb0
