#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7890
// hkbTimerModifier::staticClass   hkbtimermodifierreflection.cpp:110
namespace f4m_141de78a0 {
extern unsigned char hkbTimerModifierClass_f[];

void* hkbTimerModifier_staticClass()
{
    return hkbTimerModifierClass_f;
}
}   // namespace f4m_141de78a0

// @f4 0x141de78a0
// finishLoadedObjecthkbTimerModifier   hkbtimermodifierreflection.cpp:117
namespace f4m_141de78b0 {
void hkbTimerModifier_ctor(void* object);

void finishLoadedObjecthkbTimerModifier_f(void* object)
{
    if (object != 0)
        hkbTimerModifier_ctor(object);
}
}   // namespace f4m_141de78b0

// @f4 0x141de78c0
// cleanupLoadedObjecthkbTimerModifier   hkbtimermodifierreflection.cpp:123
namespace f4m_141de78d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbTimerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de78d0

// @f4 0x141de78d0
// getVtablehkbTimerModifier   hkbtimermodifierreflection.cpp:127
namespace f4m_141de78e0 {
// src: PC_PDB_2019 0x141de78e0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbTimerModifier
{
public:
	hkbTimerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbTimerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbTimerModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de78e0

// @f4 0x142affe60
// `dynamic initializer for 'hkbTimerModifierClass''   hkbtimermodifierreflection.cpp:107
namespace f4m_142affe70 {
extern unsigned char hkbTimerModifier_Members[];
extern unsigned char hkbTimerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbTimerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbTimerModifierClass()
{
    hkClass_ctor(hkbTimerModifierClass_f, "hkbTimerModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbTimerModifier_Members, 3, hkbTimerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142affe70

// @f4 0x142affed0
// `dynamic initializer for 'hkbTimerModifierTypeInfo''   hkbtimermodifierreflection.cpp:149
namespace f4m_142affee0 {
extern const void* hkbTimerModifierTypeInfo_f;
extern const void* DAT_146569958;
extern void (*DAT_146569960)();
extern void (*DAT_146569968)();
extern void* DAT_146569970;
extern unsigned __int64 DAT_146569978;
extern char DAT_142ddea38[];
extern char DAT_142e5e708[];
void* getVtablehkbTimerModifier_f();
void finishLoadedObjecthkbTimerModifier_f();
void cleanupLoadedObjecthkbTimerModifier_f();

void init_hkbTimerModifierTypeInfo()
{
	void* pResult = getVtablehkbTimerModifier_f();
	hkbTimerModifierTypeInfo_f = DAT_142ddea38;
	DAT_146569958 = DAT_142e5e708;
	DAT_146569960 = finishLoadedObjecthkbTimerModifier_f;
	DAT_146569968 = cleanupLoadedObjecthkbTimerModifier_f;
	DAT_146569970 = pResult;
	DAT_146569978 = 0x78;
}
}   // namespace f4m_142affee0
