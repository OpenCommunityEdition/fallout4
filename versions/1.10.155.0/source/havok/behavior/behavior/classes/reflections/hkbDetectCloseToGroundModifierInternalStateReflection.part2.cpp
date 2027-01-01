#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1a50
// finishLoadedObjecthkbDetectCloseToGroundModifierInternalState   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:66
namespace f4m_141de1a60 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4ed40;

void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4ed40;
    }
}
}   // namespace f4m_141de1a60

// @f4 0x141de1a70
// cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:72
namespace f4m_141de1a80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1a80

// @f4 0x141de1a80
// getVtablehkbDetectCloseToGroundModifierInternalState   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:76
namespace f4m_141de1a90 {
extern unsigned char DAT_142e4ed40[];

void* getVtablehkbDetectCloseToGroundModifierInternalState_f()
{
    return DAT_142e4ed40;
}
}   // namespace f4m_141de1a90

// @f4 0x142afb3e0
// `dynamic initializer for 'hkbDetectCloseToGroundModifierInternalStateClass''   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:56
namespace f4m_142afb3f0 {
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDetectCloseToGroundModifierInternalStateClass()
{
    hkClass_ctor(hkbDetectCloseToGroundModifierInternalStateClass_f, "hkbDetectCloseToGroundModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbDetectCloseToGroundModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb3f0

// @f4 0x142afb450
// `dynamic initializer for 'hkbDetectCloseToGroundModifierInternalStateTypeInfo''   hkbdetectclosetogroundmodifierinternalstatereflection.cpp:98
namespace f4m_142afb460 {
extern const char* hkbDetectCloseToGroundModifierInternalStateTypeInfo_f;
extern const char* DAT_146566a28;
extern void* DAT_146566a30;
extern void* DAT_146566a38;
extern void* DAT_146566a40;
extern unsigned __int64 DAT_146566a48;
void* getVtablehkbDetectCloseToGroundModifierInternalState_f();
void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState_f(void* apObject);

void init_hkbDetectCloseToGroundModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbDetectCloseToGroundModifierInternalState_f();
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_f = "hkbDetectCloseToGroundModifierInternalState";
	DAT_146566a28 = "!hkbDetectCloseToGroundModifierInternalState";
	DAT_146566a30 = finishLoadedObjecthkbDetectCloseToGroundModifierInternalState_f;
	DAT_146566a38 = cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState_f;
	DAT_146566a40 = pType;
	DAT_146566a48 = 0x18;
}
}   // namespace f4m_142afb460
