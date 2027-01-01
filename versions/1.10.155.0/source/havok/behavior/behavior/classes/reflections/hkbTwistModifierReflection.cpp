#include "f4_common.h"
#include <cstdint>

// @f4 0x141de89b0
// finishLoadedObjecthkbTwistModifier   hkbtwistmodifierreflection.cpp:217
namespace f4m_141de89c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbTwistModifier_ctor(void* apThis);

void finishLoadedObjecthkbTwistModifier_f(void* apThis)
{
	if (apThis)
		hkbTwistModifier_ctor(apThis);
}
}   // namespace f4m_141de89c0

// @f4 0x141de89d0
// cleanupLoadedObjecthkbTwistModifier   hkbtwistmodifierreflection.cpp:223
namespace f4m_141de89e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTwistModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de89e0

// @f4 0x141de89e0
// getVtablehkbTwistModifier   hkbtwistmodifierreflection.cpp:227
namespace f4m_141de89f0 {
// src: REASONED - constructs an hkbTwistModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbTwistModifier
{
public:
    hkbTwistModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void *getVtablehkbTwistModifier_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbTwistModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de89f0

// @f4 0x142b00580
// `dynamic initializer for 'hkbTwistModifier::Members''   hkbtwistmodifierreflection.cpp:161
namespace f4m_142b00590 {
extern uint64_t hkbTwistModifierSetAngleMethodEnum;
extern uint64_t DAT_143859ed0;
extern uint64_t hkbTwistModifierRotationAxisCoordinatesEnum;
extern uint64_t DAT_143859ef8;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_143859ed0 = hkbTwistModifierSetAngleMethodEnum;
    DAT_143859ef8 = hkbTwistModifierRotationAxisCoordinatesEnum;
}
}   // namespace f4m_142b00590

// @f4 0x142b005a0
// `dynamic initializer for 'hkbTwistModifierClass''   hkbtwistmodifierreflection.cpp:207
namespace f4m_142b005b0 {
extern const char hkbTwistModifier_Default[];
extern unsigned char hkbTwistModifierEnums[];
extern unsigned char hkbTwistModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbTwistModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbTwistModifierClass()
{
    hkClass_ctor(hkbTwistModifierClass_f, "hkbTwistModifier", hkbModifierClass, 160, 0, 0, hkbTwistModifierEnums, 2, hkbTwistModifier_Members, 9, hkbTwistModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b005b0

// @f4 0x142b00620
// `dynamic initializer for 'hkbTwistModifierTypeInfo''   hkbtwistmodifierreflection.cpp:249
namespace f4m_142b00630 {
extern const void* hkbTwistModifierTypeInfo_f;
extern const void* DAT_146569e58;
extern void (*DAT_146569e60)();
extern void (*DAT_146569e68)();
extern void* DAT_146569e70;
extern unsigned __int64 DAT_146569e78;
extern char DAT_142e5fb78[];
extern char DAT_142e5fb90[];
void* getVtablehkbTwistModifier_f();
void finishLoadedObjecthkbTwistModifier_f();
void cleanupLoadedObjecthkbTwistModifier_f();

void init_hkbTwistModifierTypeInfo()
{
	void* pResult = getVtablehkbTwistModifier_f();
	hkbTwistModifierTypeInfo_f = DAT_142e5fb78;
	DAT_146569e58 = DAT_142e5fb90;
	DAT_146569e60 = finishLoadedObjecthkbTwistModifier_f;
	DAT_146569e68 = cleanupLoadedObjecthkbTwistModifier_f;
	DAT_146569e70 = pResult;
	DAT_146569e78 = 0xa0;
}
}   // namespace f4m_142b00630
