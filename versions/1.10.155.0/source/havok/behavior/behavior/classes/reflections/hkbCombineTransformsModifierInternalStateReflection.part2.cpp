#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0d40
// finishLoadedObjecthkbCombineTransformsModifierInternalState   hkbcombinetransformsmodifierinternalstatereflection.cpp:67
namespace f4m_141de0d50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4ba18;

void finishLoadedObjecthkbCombineTransformsModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4ba18;
    }
}
}   // namespace f4m_141de0d50

// @f4 0x141de0d60
// cleanupLoadedObjecthkbCombineTransformsModifierInternalState   hkbcombinetransformsmodifierinternalstatereflection.cpp:73
namespace f4m_141de0d70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCombineTransformsModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0d70

// @f4 0x141de0d70
// getVtablehkbCombineTransformsModifierInternalState   hkbcombinetransformsmodifierinternalstatereflection.cpp:77
namespace f4m_141de0d80 {
extern unsigned char DAT_142e4ba18[];

void* getVtablehkbCombineTransformsModifierInternalState_f()
{
    return DAT_142e4ba18;
}
}   // namespace f4m_141de0d80

// @f4 0x141de0d80
// hkbCombineTransformsModifierInternalState::hkbCombineTransformsModifierInternalState   hkbcombinetransformsmodifierinternalstate.h:29
namespace f4m_141de0d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4ba18[];

Object* hkbCombineTransformsModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4ba18;
    return apArg1;
}
}   // namespace f4m_141de0d90

// @f4 0x142afa6a0
// `dynamic initializer for 'hkbCombineTransformsModifierInternalStateClass''   hkbcombinetransformsmodifierinternalstatereflection.cpp:57
namespace f4m_142afa6b0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbCombineTransformsModifierInternalStateClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern const hkClassMember hkbCombineTransformsModifierInternalStateClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hkbCombineTransformsModifierInternalStateClass() {
    hkClass_ctor(&hkbCombineTransformsModifierInternalStateClass_f, "hkbCombineTransformsModifierInternalState",
        &hkReferencedObjectClass_f, 0x30, 0, 0, 0, 0, &hkbCombineTransformsModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afa6b0

// @f4 0x142afa710
// `dynamic initializer for 'hkbCombineTransformsModifierInternalStateTypeInfo''   hkbcombinetransformsmodifierinternalstatereflection.cpp:99
namespace f4m_142afa720 {
extern const char* hkbCombineTransformsModifierInternalStateTypeInfo_f;
extern const char* DAT_146566208;
extern void* DAT_146566210;
extern void* DAT_146566218;
extern void* DAT_146566220;
extern unsigned __int64 DAT_146566228;
void* getVtablehkbCombineTransformsModifierInternalState_f();
void finishLoadedObjecthkbCombineTransformsModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbCombineTransformsModifierInternalState_f(void* apObject);

void init_hkbCombineTransformsModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbCombineTransformsModifierInternalState_f();
	hkbCombineTransformsModifierInternalStateTypeInfo_f = "hkbCombineTransformsModifierInternalState";
	DAT_146566208 = "!hkbCombineTransformsModifierInternalState";
	DAT_146566210 = finishLoadedObjecthkbCombineTransformsModifierInternalState_f;
	DAT_146566218 = cleanupLoadedObjecthkbCombineTransformsModifierInternalState_f;
	DAT_146566220 = pType;
	DAT_146566228 = 0x30;
}
}   // namespace f4m_142afa720
