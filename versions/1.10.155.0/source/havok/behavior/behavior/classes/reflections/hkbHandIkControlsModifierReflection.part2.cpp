#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4560
// finishLoadedObjecthkbHandIkControlsModifierHand   hkbhandikcontrolsmodifierreflection.cpp:124
namespace f4m_141de4570 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbHandIkControlsModifierHand_f() {
}
}   // namespace f4m_141de4570

// @f4 0x141de4570
// cleanupLoadedObjecthkbHandIkControlsModifierHand   hkbhandikcontrolsmodifierreflection.cpp:130
namespace f4m_141de4580 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbHandIkControlsModifierHand_f() {
}
}   // namespace f4m_141de4580

// @f4 0x141de4580
// finishLoadedObjecthkbHandIkControlsModifier   hkbhandikcontrolsmodifierreflection.cpp:189
namespace f4m_141de4590 {
void hkbHandIkControlsModifier_ctor(void* object);

void finishLoadedObjecthkbHandIkControlsModifier_f(void* object)
{
    if (object != 0)
        hkbHandIkControlsModifier_ctor(object);
}
}   // namespace f4m_141de4590

// @f4 0x141de45a0
// cleanupLoadedObjecthkbHandIkControlsModifier   hkbhandikcontrolsmodifierreflection.cpp:195
namespace f4m_141de45b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkControlsModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de45b0

// @f4 0x141de45b0
// getVtablehkbHandIkControlsModifier   hkbhandikcontrolsmodifierreflection.cpp:199
namespace f4m_141de45c0 {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph modifier: the first member is its table pointer.
class hkbHandIkControlsModifier
{
public:
    hkbHandIkControlsModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141de45c0
void* getVtablehkbHandIkControlsModifier_f()
{
    hkbHandIkControlsModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace f4m_141de45c0

// @f4 0x142afce00
// `dynamic initializer for 'hkbHandIkControlsModifierClass''   hkbhandikcontrolsmodifierreflection.cpp:179
namespace f4m_142afce10 {
extern unsigned char hkbHandIkControlsModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbHandIkControlsModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbHandIkControlsModifierClass()
{
    hkClass_ctor(hkbHandIkControlsModifierClass_f, "hkbHandIkControlsModifier", hkbModifierClass, 104, 0, 0, 0, 0, hkbHandIkControlsModifierClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afce10

// @f4 0x142afce70
// `dynamic initializer for 'hkbHandIkControlsModifierHandClass''   hkbhandikcontrolsmodifierreflection.cpp:114
namespace f4m_142afce80 {
extern unsigned char hkbHandIkControlsModifier_HandClass_Members[];
extern unsigned char hkbHandIkControlsModifierHand_Default[];
extern unsigned char hkbHandIkControlsModifierHandClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHandIkControlsModifierHandClass()
{
    hkClass_ctor(hkbHandIkControlsModifierHandClass_f, "hkbHandIkControlsModifierHand", 0, 112, 0, 0, 0, 0, hkbHandIkControlsModifier_HandClass_Members, 3, hkbHandIkControlsModifierHand_Default, 0, 0, 0);
}
}   // namespace f4m_142afce80

// @f4 0x142afcee0
// `dynamic initializer for 'hkbHandIkControlsModifierTypeInfo''   hkbhandikcontrolsmodifierreflection.cpp:221
namespace f4m_142afcef0 {
extern const void* hkbHandIkControlsModifierTypeInfo_f;
extern const void* DAT_146567a78;
extern void (*DAT_146567a80)();
extern void (*DAT_146567a88)();
extern void* DAT_146567a90;
extern unsigned __int64 DAT_146567a98;
extern char DAT_142e54cc0[];
extern char DAT_142e54ce0[];
void* getVtablehkbHandIkControlsModifier_f();
void finishLoadedObjecthkbHandIkControlsModifier_f();
void cleanupLoadedObjecthkbHandIkControlsModifier_f();

void init_hkbHandIkControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbHandIkControlsModifier_f();
	hkbHandIkControlsModifierTypeInfo_f = DAT_142e54cc0;
	DAT_146567a78 = DAT_142e54ce0;
	DAT_146567a80 = finishLoadedObjecthkbHandIkControlsModifier_f;
	DAT_146567a88 = cleanupLoadedObjecthkbHandIkControlsModifier_f;
	DAT_146567a90 = pResult;
	DAT_146567a98 = 0x68;
}
}   // namespace f4m_142afcef0
