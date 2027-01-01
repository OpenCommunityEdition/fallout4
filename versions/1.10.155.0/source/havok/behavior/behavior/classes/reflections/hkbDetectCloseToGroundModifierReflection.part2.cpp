#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de19e0
// finishLoadedObjecthkbDetectCloseToGroundModifier   hkbdetectclosetogroundmodifierreflection.cpp:178
namespace f4m_141de19f0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDetectCloseToGroundModifier_ctor(void* apThis);

void finishLoadedObjecthkbDetectCloseToGroundModifier_f(void* apThis)
{
	if (apThis)
		hkbDetectCloseToGroundModifier_ctor(apThis);
}
}   // namespace f4m_141de19f0

// @f4 0x141de1a00
// cleanupLoadedObjecthkbDetectCloseToGroundModifier   hkbdetectclosetogroundmodifierreflection.cpp:184
namespace f4m_141de1a10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDetectCloseToGroundModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1a10

// @f4 0x141de1a10
// getVtablehkbDetectCloseToGroundModifier   hkbdetectclosetogroundmodifierreflection.cpp:188
namespace f4m_141de1a20 {
// src: REASONED 0x141de1a20

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbDetectCloseToGroundModifier
{
public:
    hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbDetectCloseToGroundModifierName()
{
    hkbDetectCloseToGroundModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de1a20

// @f4 0x142afb310
// `dynamic initializer for 'hkbDetectCloseToGroundModifierClass''   hkbdetectclosetogroundmodifierreflection.cpp:168
namespace f4m_142afb320 {
extern unsigned char hkbDetectCloseToGroundModifier_Members[];
extern unsigned char hkbDetectCloseToGroundModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbDetectCloseToGroundModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbDetectCloseToGroundModifierClass()
{
    hkClass_ctor(hkbDetectCloseToGroundModifierClass_f, "hkbDetectCloseToGroundModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbDetectCloseToGroundModifier_Members, 7, hkbDetectCloseToGroundModifier_Default, 0, 0, 2);
}
}   // namespace f4m_142afb320

// @f4 0x142afb380
// `dynamic initializer for 'hkbDetectCloseToGroundModifierTypeInfo''   hkbdetectclosetogroundmodifierreflection.cpp:210
namespace f4m_142afb390 {
extern const void* hkbDetectCloseToGroundModifierTypeInfo_f;
extern const void* DAT_1465669a8;
extern void (*DAT_1465669b0)();
extern void (*DAT_1465669b8)();
extern void* DAT_1465669c0;
extern unsigned __int64 DAT_1465669c8;
extern char DAT_142e4ecd0[];
extern char DAT_142e4ecf0[];
void* getVtablehkbDetectCloseToGroundModifier_f();
void finishLoadedObjecthkbDetectCloseToGroundModifier_f();
void cleanupLoadedObjecthkbDetectCloseToGroundModifier_f();

void init_hkbDetectCloseToGroundModifierTypeInfo()
{
	void* pResult = getVtablehkbDetectCloseToGroundModifier_f();
	hkbDetectCloseToGroundModifierTypeInfo_f = DAT_142e4ecd0;
	DAT_1465669a8 = DAT_142e4ecf0;
	DAT_1465669b0 = finishLoadedObjecthkbDetectCloseToGroundModifier_f;
	DAT_1465669b8 = cleanupLoadedObjecthkbDetectCloseToGroundModifier_f;
	DAT_1465669c0 = pResult;
	DAT_1465669c8 = 0x80;
}
}   // namespace f4m_142afb390
