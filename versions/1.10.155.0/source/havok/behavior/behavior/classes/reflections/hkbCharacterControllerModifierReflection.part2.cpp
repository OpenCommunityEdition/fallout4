#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de09e0
// finishLoadedObjecthkbCharacterControllerModifier   hkbcharactercontrollermodifierreflection.cpp:219
namespace f4m_141de09f0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterControllerModifier_ctor(void* apThis);

void finishLoadedObjecthkbCharacterControllerModifier_f(void* apThis)
{
	if (apThis)
		hkbCharacterControllerModifier_ctor(apThis);
}
}   // namespace f4m_141de09f0

// @f4 0x141de0a00
// cleanupLoadedObjecthkbCharacterControllerModifier   hkbcharactercontrollermodifierreflection.cpp:225
namespace f4m_141de0a10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterControllerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0a10

// @f4 0x141de0a10
// getVtablehkbCharacterControllerModifier   hkbcharactercontrollermodifierreflection.cpp:229
namespace f4m_141de0a20 {
// src: PC_PDB_2019 0x141de0a20
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbCharacterControllerModifier
{
public:
    hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* getVtablehkbCharacterControllerModifier_f()
{
    hkbCharacterControllerModifier modifier(hkFinishLoadedObjectFlag(0));
    return modifier.m_pFirst;
}
}   // namespace f4m_141de0a20

// @f4 0x141de0a40
// finishLoadedObjecthkbCharacterControllerModifierControlData   hkbcharactercontrollermodifierreflection.cpp:362
namespace f4m_141de0a50 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbCharacterControllerModifierControlData_f() {
}
}   // namespace f4m_141de0a50

// @f4 0x141de0a50
// cleanupLoadedObjecthkbCharacterControllerModifierControlData   hkbcharactercontrollermodifierreflection.cpp:368
namespace f4m_141de0a60 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbCharacterControllerModifierControlData_f() {
}
}   // namespace f4m_141de0a60

// @f4 0x141de0a60
// hkbCharacterControllerModifierControlData::hkbCharacterControllerModifierControlData   hkbcharactercontrollermodifier.h:57
namespace f4m_141de0a70 {
// src: PC_PDB_2019 0x141de0a70  
struct hkbCharacterControllerModifierControlData_ctor
{
    hkbCharacterControllerModifierControlData_ctor();
};

hkbCharacterControllerModifierControlData_ctor::hkbCharacterControllerModifierControlData_ctor()
{
}
}   // namespace f4m_141de0a70

// @f4 0x141de0a70
// hkbCharacterControllerModifier::operator new   hkbcharactercontrollermodifier.h:67
namespace f4m_141de0a80 {
// src: PC_PDB_2019 0x141de0a80  static void* hkbCharacterControllerModifier::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerModifier_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0a80

// @f4 0x141de0a80
// hkbCharacterControllerModifierControlData::operator new   hkbcharactercontrollermodifier.h:17
namespace f4m_141de0a90 {
// src: PC_PDB_2019 0x141de0a90  static void* hkbCharacterControllerModifierControlData::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerModifierControlData_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0a90

// @f4 0x142afa1f0
// `dynamic initializer for 'hkbCharacterControllerModifier::Members''   hkbcharactercontrollermodifierreflection.cpp:160
namespace f4m_142afa200 {
extern uint64_t hkbCharacterControllerModifierInitialVelocityCoordinatesEnum;
extern uint64_t DAT_1438568a0;
extern uint64_t hkbCharacterControllerModifierMotionModeEnum;
extern uint64_t DAT_1438568c8;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_1438568a0 = hkbCharacterControllerModifierInitialVelocityCoordinatesEnum;
    DAT_1438568c8 = hkbCharacterControllerModifierMotionModeEnum;
}
}   // namespace f4m_142afa200

// @f4 0x142afa210
// `dynamic initializer for 'hkbCharacterControllerModifierClass''   hkbcharactercontrollermodifierreflection.cpp:209
namespace f4m_142afa220 {
extern unsigned char hkbCharacterControllerModifierEnums[];
extern unsigned char hkbCharacterControllerModifier_Default[];
extern unsigned char hkbCharacterControllerModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbCharacterControllerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbCharacterControllerModifierClass()
{
    hkClass_ctor(hkbCharacterControllerModifierClass_f, "hkbCharacterControllerModifier", hkbModifierClass, 176, 0, 0, hkbCharacterControllerModifierEnums, 2, hkbCharacterControllerModifier_Members, 10, hkbCharacterControllerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142afa220

// @f4 0x142afa290
// `dynamic initializer for 'hkbCharacterControllerModifierControlDataClass''   hkbcharactercontrollermodifierreflection.cpp:352
namespace f4m_142afa2a0 {
extern unsigned char hkbCharacterControllerModifierControlData_Default[];
extern unsigned char hkbCharacterControllerModifierControlDataClass_Members[];
extern unsigned char hkbCharacterControllerModifierControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbCharacterControllerModifierControlDataClass()
{
    hkClass_ctor(hkbCharacterControllerModifierControlDataClass_f, "hkbCharacterControllerModifierControlData", 0, 16, 0, 0, 0, 0, hkbCharacterControllerModifierControlDataClass_Members, 4, hkbCharacterControllerModifierControlData_Default, 0, 0, 0);
}
}   // namespace f4m_142afa2a0

// @f4 0x142afa300
// `dynamic initializer for 'hkbCharacterControllerModifierTypeInfo''   hkbcharactercontrollermodifierreflection.cpp:251
namespace f4m_142afa310 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbCharacterControllerModifierTypeInfo_f;
const void* getVtablehkbCharacterControllerModifier_f();
void finishLoadedObjecthkbCharacterControllerModifier_2(void* object, int finishing);
void cleanupLoadedObjecthkbCharacterControllerModifier_2(void* object);

// src: string ("hkbCharacterControllerModifier" type info registration)
void InitTypeInfo_hkbCharacterControllerModifier()
{
    const void* vtable = getVtablehkbCharacterControllerModifier_f();
    hkbCharacterControllerModifierTypeInfo_f.typeName = "hkbCharacterControllerModifier";
    hkbCharacterControllerModifierTypeInfo_f.scopedName = "!hkbCharacterControllerModifier";
    hkbCharacterControllerModifierTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbCharacterControllerModifier_2;
    hkbCharacterControllerModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbCharacterControllerModifier_2;
    hkbCharacterControllerModifierTypeInfo_f.vtable = vtable;
    hkbCharacterControllerModifierTypeInfo_f.size = 0xb0;
}
}   // namespace f4m_142afa310
