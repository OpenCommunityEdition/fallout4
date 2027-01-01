#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de57a0
// finishLoadedObjecthkbModifierList   hkbmodifierlistreflection.cpp:79
namespace f4m_141de57b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbModifierList_ctor(void* apThis);

void finishLoadedObjecthkbModifierList_f(void* apThis)
{
	if (apThis)
		hkbModifierList_ctor(apThis);
}
}   // namespace f4m_141de57b0

// @f4 0x141de57c0
// cleanupLoadedObjecthkbModifierList   hkbmodifierlistreflection.cpp:85
namespace f4m_141de57d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierList_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de57d0

// @f4 0x141de57d0
// getVtablehkbModifierList   hkbmodifierlistreflection.cpp:89
namespace f4m_141de57e0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbModifierList
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;

    hkbModifierList(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de57e0
void* getVtablehkbModifierList_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbModifierList u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de57e0

// @f4 0x142afded0
// `dynamic initializer for 'hkbModifierListClass''   hkbmodifierlistreflection.cpp:69
namespace f4m_142afdee0 {
extern unsigned char hkbModifierListClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbModifierListClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierListClass()
{
    hkClass_ctor(hkbModifierListClass_f, "hkbModifierList", hkbModifierClass, 104, 0, 0, 0, 0, hkbModifierListClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdee0

// @f4 0x142afdf40
// `dynamic initializer for 'hkbModifierListTypeInfo''   hkbmodifierlistreflection.cpp:111
namespace f4m_142afdf50 {
extern const void* hkbModifierListTypeInfo_f;
extern const void* DAT_146568478;
extern void (*DAT_146568480)();
extern void (*DAT_146568488)();
extern void* DAT_146568490;
extern unsigned __int64 DAT_146568498;
extern char DAT_142ddd0f8[];
extern char DAT_142e59140[];
void* getVtablehkbModifierList_f();
void finishLoadedObjecthkbModifierList_f();
void cleanupLoadedObjecthkbModifierList_f();

void init_hkbModifierListTypeInfo()
{
	void* pResult = getVtablehkbModifierList_f();
	hkbModifierListTypeInfo_f = DAT_142ddd0f8;
	DAT_146568478 = DAT_142e59140;
	DAT_146568480 = finishLoadedObjecthkbModifierList_f;
	DAT_146568488 = cleanupLoadedObjecthkbModifierList_f;
	DAT_146568490 = pResult;
	DAT_146568498 = 0x68;
}
}   // namespace f4m_142afdf50
