#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1230
// finishLoadedObjecthkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstatereflection.cpp:69
namespace f4m_141de1240 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d008;

void finishLoadedObjecthkbComputeDirectionModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d008;
    }
}
}   // namespace f4m_141de1240

// @f4 0x141de1250
// cleanupLoadedObjecthkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstatereflection.cpp:75
namespace f4m_141de1260 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeDirectionModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1260

// @f4 0x141de1260
// getVtablehkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstatereflection.cpp:79
namespace f4m_141de1270 {
extern unsigned char DAT_142e4d008[];

void* getVtablehkbComputeDirectionModifierInternalState_f()
{
    return DAT_142e4d008;
}
}   // namespace f4m_141de1270

// @f4 0x141de1270
// hkbComputeDirectionModifierInternalState::hkbComputeDirectionModifierInternalState   hkbcomputedirectionmodifierinternalstate.h:29
namespace f4m_141de1280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d008[];

Object* hkbComputeDirectionModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d008;
    return apArg1;
}
}   // namespace f4m_141de1280

// @f4 0x142afabc0
// `dynamic initializer for 'hkbComputeDirectionModifierInternalStateClass''   hkbcomputedirectionmodifierinternalstatereflection.cpp:59
namespace f4m_142afabd0 {
extern unsigned char hkbComputeDirectionModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbComputeDirectionModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeDirectionModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeDirectionModifierInternalStateClass_f, "hkbComputeDirectionModifierInternalState", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbComputeDirectionModifierInternalStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afabd0

// @f4 0x142afac30
// `dynamic initializer for 'hkbComputeDirectionModifierInternalStateTypeInfo''   hkbcomputedirectionmodifierinternalstatereflection.cpp:101
namespace f4m_142afac40 {
extern const char* hkbComputeDirectionModifierInternalStateTypeInfo_f;
extern const char* DAT_146566528;
extern void* DAT_146566530;
extern void* DAT_146566538;
extern void* DAT_146566540;
extern unsigned __int64 DAT_146566548;
void* getVtablehkbComputeDirectionModifierInternalState_f();
void finishLoadedObjecthkbComputeDirectionModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbComputeDirectionModifierInternalState_f(void* apObject);

void init_hkbComputeDirectionModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbComputeDirectionModifierInternalState_f();
	hkbComputeDirectionModifierInternalStateTypeInfo_f = "hkbComputeDirectionModifierInternalState";
	DAT_146566528 = "!hkbComputeDirectionModifierInternalState";
	DAT_146566530 = finishLoadedObjecthkbComputeDirectionModifierInternalState_f;
	DAT_146566538 = cleanupLoadedObjecthkbComputeDirectionModifierInternalState_f;
	DAT_146566540 = pType;
	DAT_146566548 = 0x30;
}
}   // namespace f4m_142afac40
