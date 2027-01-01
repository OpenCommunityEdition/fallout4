#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4e00
// finishLoadedObjecthkbLayerGeneratorInternalState   hkblayergeneratorinternalstatereflection.cpp:71
namespace f4m_141de4e10 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e57660;

void finishLoadedObjecthkbLayerGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e57660;
    }
}
}   // namespace f4m_141de4e10

// @f4 0x141de4e20
// cleanupLoadedObjecthkbLayerGeneratorInternalState   hkblayergeneratorinternalstatereflection.cpp:77
namespace f4m_141de4e30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLayerGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4e30

// @f4 0x141de4e30
// getVtablehkbLayerGeneratorInternalState   hkblayergeneratorinternalstatereflection.cpp:81
namespace f4m_141de4e40 {
extern unsigned char DAT_142e57660[];

void* getVtablehkbLayerGeneratorInternalState_f()
{
    return DAT_142e57660;
}
}   // namespace f4m_141de4e40

// @f4 0x141de4e70
// hkbLayerGeneratorInternalState::hkbLayerGeneratorInternalState   hkblayergeneratorinternalstate.h:30
namespace f4m_141de4e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e57660[];

Object* hkbLayerGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e57660;
    return apArg1;
}
}   // namespace f4m_141de4e80

// @f4 0x142afd770
// `dynamic initializer for 'hkbLayerGeneratorInternalStateClass''   hkblayergeneratorinternalstatereflection.cpp:61
namespace f4m_142afd780 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbLayerGeneratorInternalStateClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern const hkClassMember hkbLayerGeneratorInternalStateClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbLayerGeneratorInternalStateClass()
{
    hkClass_ctor(&hkbLayerGeneratorInternalStateClass_f, "hkbLayerGeneratorInternalState", &hkReferencedObjectClass_f, 0x30,
        0, 0, 0, 0, hkbLayerGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afd780

// @f4 0x142afd7e0
// `dynamic initializer for 'hkbLayerGeneratorInternalStateTypeInfo''   hkblayergeneratorinternalstatereflection.cpp:103
namespace f4m_142afd7f0 {
extern const char* hkbLayerGeneratorInternalStateTypeInfo_f;
extern const char* DAT_146567ff8;
extern void* DAT_146568000;
extern void* DAT_146568008;
extern void* DAT_146568010;
extern unsigned __int64 DAT_146568018;
void* getVtablehkbLayerGeneratorInternalState_f();
void finishLoadedObjecthkbLayerGeneratorInternalState_f(void* apObject);
void cleanupLoadedObjecthkbLayerGeneratorInternalState_f(void* apObject);

void init_hkbLayerGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbLayerGeneratorInternalState_f();
	hkbLayerGeneratorInternalStateTypeInfo_f = "hkbLayerGeneratorInternalState";
	DAT_146567ff8 = "!hkbLayerGeneratorInternalState";
	DAT_146568000 = finishLoadedObjecthkbLayerGeneratorInternalState_f;
	DAT_146568008 = cleanupLoadedObjecthkbLayerGeneratorInternalState_f;
	DAT_146568010 = pType;
	DAT_146568018 = 0x30;
}
}   // namespace f4m_142afd7f0
