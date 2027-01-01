#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de70e0
// hkbSetWorldFromModelModifier::staticClass   hkbsetworldfrommodelmodifierreflection.cpp:130
namespace f4m_141de70f0 {
extern unsigned char hkbSetWorldFromModelModifierClass_f[];

void* hkbSetWorldFromModelModifier_staticClass()
{
    return hkbSetWorldFromModelModifierClass_f;
}
}   // namespace f4m_141de70f0

// @f4 0x141de7110
// cleanupLoadedObjecthkbSetWorldFromModelModifier   hkbsetworldfrommodelmodifierreflection.cpp:143
namespace f4m_141de7120 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSetWorldFromModelModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7120

// @f4 0x141de7120
// getVtablehkbSetWorldFromModelModifier   hkbsetworldfrommodelmodifierreflection.cpp:147
namespace f4m_141de7130 {
// src: PC_PDB_2019 0x141de7130
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbSetWorldFromModelModifier
{
public:
	hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbSetWorldFromModelModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbSetWorldFromModelModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de7130

// @f4 0x142aff320
// `dynamic initializer for 'hkbSetWorldFromModelModifierClass''   hkbsetworldfrommodelmodifierreflection.cpp:127
namespace f4m_142aff330 {
extern unsigned char hkbSetWorldFromModelModifierClass_Members[];
extern unsigned char hkbSetWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbSetWorldFromModelModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbSetWorldFromModelModifierClass()
{
    hkClass_ctor(hkbSetWorldFromModelModifierClass_f, "hkbSetWorldFromModelModifier", hkbModifierClass, 144, 0, 0, 0, 0, hkbSetWorldFromModelModifierClass_Members, 4, hkbSetWorldFromModelModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142aff330

// @f4 0x142aff390
// `dynamic initializer for 'hkbSetWorldFromModelModifierTypeInfo''   hkbsetworldfrommodelmodifierreflection.cpp:169
namespace f4m_142aff3a0 {
extern const void* hkbSetWorldFromModelModifierTypeInfo_f;
extern const void* DAT_1465691c8;
extern void (*DAT_1465691d0)();
extern void (*DAT_1465691d8)();
extern void* DAT_1465691e0;
extern unsigned __int64 DAT_1465691e8;
extern char DAT_142e5c7f0[];
extern char DAT_142e5c810[];
void* getVtablehkbSetWorldFromModelModifier_f();
void finishLoadedObjecthkbSetWorldFromModelModifier();
void cleanupLoadedObjecthkbSetWorldFromModelModifier_f();

void init_hkbSetWorldFromModelModifierTypeInfo()
{
	void* pResult = getVtablehkbSetWorldFromModelModifier_f();
	hkbSetWorldFromModelModifierTypeInfo_f = DAT_142e5c7f0;
	DAT_1465691c8 = DAT_142e5c810;
	DAT_1465691d0 = finishLoadedObjecthkbSetWorldFromModelModifier;
	DAT_1465691d8 = cleanupLoadedObjecthkbSetWorldFromModelModifier_f;
	DAT_1465691e0 = pResult;
	DAT_1465691e8 = 0x90;
}
}   // namespace f4m_142aff3a0
