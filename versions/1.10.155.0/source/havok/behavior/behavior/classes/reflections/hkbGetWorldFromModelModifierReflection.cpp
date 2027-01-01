#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de43b0
// finishLoadedObjecthkbGetWorldFromModelModifier   hkbgetworldfrommodelmodifierreflection.cpp:115
namespace f4m_141de43c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGetWorldFromModelModifier_ctor(void* apThis);

void finishLoadedObjecthkbGetWorldFromModelModifier_f(void* apThis)
{
	if (apThis)
		hkbGetWorldFromModelModifier_ctor(apThis);
}
}   // namespace f4m_141de43c0

// @f4 0x141de43d0
// cleanupLoadedObjecthkbGetWorldFromModelModifier   hkbgetworldfrommodelmodifierreflection.cpp:121
namespace f4m_141de43e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetWorldFromModelModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de43e0

// @f4 0x141de43e0
// getVtablehkbGetWorldFromModelModifier   hkbgetworldfrommodelmodifierreflection.cpp:125
namespace f4m_141de43f0 {
// src: PC_PDB_2019 0x141de43f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag;
};

struct hkbGetWorldFromModelModifier
{
    hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    void* vfptr;
    int   unk08[0x1c];
};

void* getVtablehkbGetWorldFromModelModifier()
{
    hkbGetWorldFromModelModifier u(hkFinishLoadedObjectFlag(0));
    return u.vfptr;
}
}   // namespace f4m_141de43f0

// @f4 0x142afcc60
// `dynamic initializer for 'hkbGetWorldFromModelModifierClass''   hkbgetworldfrommodelmodifierreflection.cpp:105
namespace f4m_142afcc70 {
extern unsigned char hkbGetWorldFromModelModifierClass_Members[];
extern unsigned char hkbGetWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbGetWorldFromModelModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbGetWorldFromModelModifierClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierClass_f, "hkbGetWorldFromModelModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbGetWorldFromModelModifierClass_Members, 2, hkbGetWorldFromModelModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afcc70

// @f4 0x142afccd0
// `dynamic initializer for 'hkbGetWorldFromModelModifierTypeInfo''   hkbgetworldfrommodelmodifierreflection.cpp:147
namespace f4m_142afcce0 {
extern const void* hkbGetWorldFromModelModifierTypeInfo_f;
extern const void* DAT_146567928;
extern void (*DAT_146567930)();
extern void (*DAT_146567938)();
extern void* DAT_146567940;
extern unsigned __int64 DAT_146567948;
extern char DAT_142e548c8[];
extern char DAT_142e548e8[];
void* getVtablehkbGetWorldFromModelModifier_f();
void finishLoadedObjecthkbGetWorldFromModelModifier_f();
void cleanupLoadedObjecthkbGetWorldFromModelModifier_f();

void init_hkbGetWorldFromModelModifierTypeInfo()
{
	void* pResult = getVtablehkbGetWorldFromModelModifier_f();
	hkbGetWorldFromModelModifierTypeInfo_f = DAT_142e548c8;
	DAT_146567928 = DAT_142e548e8;
	DAT_146567930 = finishLoadedObjecthkbGetWorldFromModelModifier_f;
	DAT_146567938 = cleanupLoadedObjecthkbGetWorldFromModelModifier_f;
	DAT_146567940 = pResult;
	DAT_146567948 = 0x80;
}
}   // namespace f4m_142afcce0
