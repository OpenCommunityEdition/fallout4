#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4810
// hkbJigglerGroup::staticClass   hkbjigglergroupreflection.cpp:208
namespace f4m_141de4820 {
extern unsigned char hkbJigglerGroupClass_f[];

void* hkbJigglerGroup_staticClass()
{
    return hkbJigglerGroupClass_f;
}
}   // namespace f4m_141de4820

// @f4 0x141de4820
// finishLoadedObjecthkbJigglerGroup   hkbjigglergroupreflection.cpp:215
namespace f4m_141de4830 {
extern uint8_t DAT_142e56388[];

void finishLoadedObjecthkbJigglerGroup_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e56388);
  }
  return;
}
}   // namespace f4m_141de4830

// @f4 0x141de4850
// cleanupLoadedObjecthkbJigglerGroup   hkbjigglergroupreflection.cpp:221
namespace f4m_141de4860 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbJigglerGroup_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4860

// @f4 0x141de4860
// getVtablehkbJigglerGroup   hkbjigglergroupreflection.cpp:225
namespace f4m_141de4870 {
extern unsigned char DAT_142e56388[];

void* getVtablehkbJigglerGroup_f()
{
    return DAT_142e56388;
}
}   // namespace f4m_141de4870

// @f4 0x141de4880
// hkbJigglerGroup::hkbJigglerGroup   hkbjigglergroup.h:82
namespace f4m_141de4890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142e56388[];

Object* hkbJigglerGroup_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e56388;
    return apArg1;
}
}   // namespace f4m_141de4890

// @f4 0x142afd160
// `dynamic initializer for 'hkbJigglerGroupClass''   hkbjigglergroupreflection.cpp:205
namespace f4m_142afd170 {
extern unsigned char hkbJigglerGroupClass_Members[];
extern unsigned char hkbJigglerGroup_Default[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbJigglerGroupClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbJigglerGroupClass()
{
    hkClass_ctor(hkbJigglerGroupClass_f, "hkbJigglerGroup", hkbBindableClass, 88, 0, 0, 0, 0, hkbJigglerGroupClass_Members, 10, hkbJigglerGroup_Default, 0, 0, 1);
}
}   // namespace f4m_142afd170

// @f4 0x142afd1d0
// `dynamic initializer for 'hkbJigglerGroupTypeInfo''   hkbjigglergroupreflection.cpp:247
namespace f4m_142afd1e0 {
extern const void* hkbJigglerGroupTypeInfo_f;
extern const void* DAT_146567c48;
extern void (*DAT_146567c50)();
extern void (*DAT_146567c58)();
extern void* DAT_146567c60;
extern unsigned __int64 DAT_146567c68;
extern char DAT_142e563c0[];
extern char DAT_142e563d0[];
void* getVtablehkbJigglerGroup_f();
void finishLoadedObjecthkbJigglerGroup_f();
void cleanupLoadedObjecthkbJigglerGroup_f();

void init_hkbJigglerGroupTypeInfo()
{
	void* pResult = getVtablehkbJigglerGroup_f();
	hkbJigglerGroupTypeInfo_f = DAT_142e563c0;
	DAT_146567c48 = DAT_142e563d0;
	DAT_146567c50 = finishLoadedObjecthkbJigglerGroup_f;
	DAT_146567c58 = cleanupLoadedObjecthkbJigglerGroup_f;
	DAT_146567c60 = pResult;
	DAT_146567c68 = 0x58;
}
}   // namespace f4m_142afd1e0
