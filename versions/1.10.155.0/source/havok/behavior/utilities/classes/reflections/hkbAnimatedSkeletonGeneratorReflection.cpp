#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedc30
// finishLoadedObjecthkbAnimatedSkeletonGenerator   hkbanimatedskeletongeneratorreflection.cpp:69
namespace f4m_141dedc40 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbAnimatedSkeletonGenerator_ctor(void* apThis);

void finishLoadedObjecthkbAnimatedSkeletonGenerator_f(void* apThis)
{
	if (apThis)
		hkbAnimatedSkeletonGenerator_ctor(apThis);
}
}   // namespace f4m_141dedc40

// @f4 0x141dedc50
// cleanupLoadedObjecthkbAnimatedSkeletonGenerator   hkbanimatedskeletongeneratorreflection.cpp:75
namespace f4m_141dedc60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAnimatedSkeletonGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedc60

// @f4 0x141dedc60
// getVtablehkbAnimatedSkeletonGenerator   hkbanimatedskeletongeneratorreflection.cpp:79
namespace f4m_141dedc70 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbAnimatedSkeletonGenerator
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
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;

    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141dedc70
void* getVtablehkbAnimatedSkeletonGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAnimatedSkeletonGenerator u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141dedc70

// @f4 0x142b03b90
// `dynamic initializer for 'hkbAnimatedSkeletonGeneratorClass''   hkbanimatedskeletongeneratorreflection.cpp:59
namespace f4m_142b03ba0 {
extern unsigned char hkbAnimatedSkeletonGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbAnimatedSkeletonGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAnimatedSkeletonGeneratorClass()
{
    hkClass_ctor(hkbAnimatedSkeletonGeneratorClass_f, "hkbAnimatedSkeletonGenerator", hkbGeneratorClass, 144, 0, 0, 0, 0, hkbAnimatedSkeletonGenerator_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b03ba0

// @f4 0x142b03c00
// `dynamic initializer for 'hkbAnimatedSkeletonGeneratorTypeInfo''   hkbanimatedskeletongeneratorreflection.cpp:101
namespace f4m_142b03c10 {
extern const void* hkbAnimatedSkeletonGeneratorTypeInfo_f;
extern const void* DAT_14656c1c8;
extern void (*DAT_14656c1d0)();
extern void (*DAT_14656c1d8)();
extern void* DAT_14656c1e0;
extern unsigned __int64 DAT_14656c1e8;
extern char DAT_142e678c8[];
extern char DAT_142e678e8[];
void* getVtablehkbAnimatedSkeletonGenerator_f();
void finishLoadedObjecthkbAnimatedSkeletonGenerator_f();
void cleanupLoadedObjecthkbAnimatedSkeletonGenerator_f();

void init_hkbAnimatedSkeletonGeneratorTypeInfo()
{
	void* pResult = getVtablehkbAnimatedSkeletonGenerator_f();
	hkbAnimatedSkeletonGeneratorTypeInfo_f = DAT_142e678c8;
	DAT_14656c1c8 = DAT_142e678e8;
	DAT_14656c1d0 = finishLoadedObjecthkbAnimatedSkeletonGenerator_f;
	DAT_14656c1d8 = cleanupLoadedObjecthkbAnimatedSkeletonGenerator_f;
	DAT_14656c1e0 = pResult;
	DAT_14656c1e8 = 0x90;
}
}   // namespace f4m_142b03c10
