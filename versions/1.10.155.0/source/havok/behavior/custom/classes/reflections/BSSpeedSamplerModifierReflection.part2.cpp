#include "f4_common.h"


// @f4 0x141df2a10
// finishLoadedObjectBSSpeedSamplerModifier   bsspeedsamplermodifierreflection.cpp:142
namespace f4m_141df2a20 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSSpeedSamplerModifier_ctor(void* apThis);

void finishLoadedObjectBSSpeedSamplerModifier_f(void* apThis)
{
	if (apThis)
		BSSpeedSamplerModifier_ctor(apThis);
}
}   // namespace f4m_141df2a20

// @f4 0x141df2a30
// cleanupLoadedObjectBSSpeedSamplerModifier   bsspeedsamplermodifierreflection.cpp:148
namespace f4m_141df2a40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSSpeedSamplerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2a40

// @f4 0x141df2a40
// getVtableBSSpeedSamplerModifier   bsspeedsamplermodifierreflection.cpp:152
namespace f4m_141df2a50 {
// src: REASONED 0x141df2a50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSSpeedSamplerModifier
{
public:
	BSSpeedSamplerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtableBSSpeedSamplerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSSpeedSamplerModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df2a50

// @f4 0x142b08c50
// `dynamic initializer for 'BSSpeedSamplerModifierClass''   bsspeedsamplermodifierreflection.cpp:132
namespace f4m_142b08c60 {
extern unsigned char BSSpeedSamplerModifierClass_Members[];
extern unsigned char BSSpeedSamplerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSSpeedSamplerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSSpeedSamplerModifierClass()
{
    hkClass_ctor(BSSpeedSamplerModifierClass_f, "BSSpeedSamplerModifier", hkbModifierClass, 104, 0, 0, 0, 0, BSSpeedSamplerModifierClass_Members, 4, BSSpeedSamplerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b08c60

// @f4 0x142b08cc0
// `dynamic initializer for 'BSSpeedSamplerModifierTypeInfo''   bsspeedsamplermodifierreflection.cpp:174
namespace f4m_142b08cd0 {
extern const void* BSSpeedSamplerModifierTypeInfo_f;
extern const void* DAT_14656f588;
extern void (*DAT_14656f590)();
extern void (*DAT_14656f598)();
extern void* DAT_14656f5a0;
extern unsigned __int64 DAT_14656f5a8;
extern char DAT_142e7ea40[];
extern char DAT_142e7ea58[];
void* getVtableBSSpeedSamplerModifier_f();
void finishLoadedObjectBSSpeedSamplerModifier_f();
void cleanupLoadedObjectBSSpeedSamplerModifier_f();

void init_BSSpeedSamplerModifierTypeInfo()
{
	void* pResult = getVtableBSSpeedSamplerModifier_f();
	BSSpeedSamplerModifierTypeInfo_f = DAT_142e7ea40;
	DAT_14656f588 = DAT_142e7ea58;
	DAT_14656f590 = finishLoadedObjectBSSpeedSamplerModifier_f;
	DAT_14656f598 = cleanupLoadedObjectBSSpeedSamplerModifier_f;
	DAT_14656f5a0 = pResult;
	DAT_14656f5a8 = 0x68;
}
}   // namespace f4m_142b08cd0
