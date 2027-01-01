#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de13d0
// finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState   hkbcomputerotationfromaxisanglemodifierinternalstatereflection.cpp:66
namespace f4m_141de13e0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d308;

void finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d308;
    }
}
}   // namespace f4m_141de13e0

// @f4 0x141de13f0
// cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState   hkbcomputerotationfromaxisanglemodifierinternalstatereflection.cpp:72
namespace f4m_141de1400 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1400

// @f4 0x141de1400
// getVtablehkbComputeRotationFromAxisAngleModifierInternalState   hkbcomputerotationfromaxisanglemodifierinternalstatereflection.cpp:76
namespace f4m_141de1410 {
extern unsigned char DAT_142e4d308[];

void* getVtablehkbComputeRotationFromAxisAngleModifierInternalState_f()
{
    return DAT_142e4d308;
}
}   // namespace f4m_141de1410

// @f4 0x141de1410
// hkbComputeRotationFromAxisAngleModifierInternalState::hkbComputeRotationFromAxisAngleModifierInternalState   hkbcomputerotationfromaxisanglemodifierinternalstate.h:29
namespace f4m_141de1420 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d308[];

Object* hkbComputeRotationFromAxisAngleModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d308;
    return apArg1;
}
}   // namespace f4m_141de1420

// @f4 0x142afad60
// `dynamic initializer for 'hkbComputeRotationFromAxisAngleModifierInternalStateClass''   hkbcomputerotationfromaxisanglemodifierinternalstatereflection.cpp:56
namespace f4m_142afad70 {
extern unsigned char hkbComputeRotationFromAxisAngleModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbComputeRotationFromAxisAngleModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeRotationFromAxisAngleModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeRotationFromAxisAngleModifierInternalStateClass_f, "hkbComputeRotationFromAxisAngleModifierInternalState", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbComputeRotationFromAxisAngleModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afad70

// @f4 0x142afadd0
// `dynamic initializer for 'hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo''   hkbcomputerotationfromaxisanglemodifierinternalstatereflection.cpp:98
namespace f4m_142afade0 {
extern const char* hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_f;
extern const char* DAT_146566628;
extern void* DAT_146566630;
extern void* DAT_146566638;
extern void* DAT_146566640;
extern unsigned __int64 DAT_146566648;
void* getVtablehkbComputeRotationFromAxisAngleModifierInternalState_f();
void finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState_f(void* apObject);

void init_hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbComputeRotationFromAxisAngleModifierInternalState_f();
	hkbComputeRotationFromAxisAngleModifierInternalStateTypeInfo_f = "hkbComputeRotationFromAxisAngleModifierInternalState";
	DAT_146566628 = "!hkbComputeRotationFromAxisAngleModifierInternalState";
	DAT_146566630 = finishLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState_f;
	DAT_146566638 = cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifierInternalState_f;
	DAT_146566640 = pType;
	DAT_146566648 = 0x20;
}
}   // namespace f4m_142afade0
