#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141a6b6a0
// finishLoadedObjecthkbBlenderGeneratorChild   hkbblendergeneratorchildreflection.cpp:115
namespace f4m_141a6b6b0 {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t DAT_142dd0338[];

void finishLoadedObjecthkbBlenderGeneratorChild_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd0338);
  }
  return;
}
}   // namespace f4m_141a6b6b0

// @f4 0x141a6b6d0
// cleanupLoadedObjecthkbBlenderGeneratorChild   hkbblendergeneratorchildreflection.cpp:121
namespace f4m_141a6b6e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlenderGeneratorChild_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a6b6e0

// @f4 0x141a6b6e0
// getVtablehkbBlenderGeneratorChild   hkbblendergeneratorchildreflection.cpp:125
namespace f4m_141a6b6f0 {
extern unsigned char DAT_142dd0338[];

void* getVtablehkbBlenderGeneratorChild_f()
{
    return DAT_142dd0338;
}
}   // namespace f4m_141a6b6f0

// @f4 0x141a6b6f0
// hkRefPtr<hkbBoneWeightArray>::hkRefPtr<hkbBoneWeightArray>   hkrefptr.inl:15
namespace f4m_141a6b700 {
// src: PC_PDB_2019 0x141a6b700  
struct hkRefPtr_ctor
{
    hkRefPtr_ctor();
};

hkRefPtr_ctor::hkRefPtr_ctor()
{
}
}   // namespace f4m_141a6b700

// @f4 0x141a6b700
// hkbBlenderGeneratorChild::hkbBlenderGeneratorChild   hkbblendergeneratorchild.inl:43
namespace f4m_141a6b710 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142dd0338[];

Object* hkbBlenderGeneratorChild_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142dd0338;
    return apArg1;
}
}   // namespace f4m_141a6b710

// @f4 0x141a6b720
// hkbBlenderGeneratorChild::operator new   hkbblendergeneratorchild.h:26
namespace f4m_141a6b730 {
// src: PC_PDB_2019 0x141a6b730  static void* hkbBlenderGeneratorChild::operator new(unsigned __int64, void* p)
void* hkbBlenderGeneratorChild_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a6b730

// @f4 0x142ae8560
// `dynamic initializer for 'hkbBlenderGeneratorChildClass''   hkbblendergeneratorchildreflection.cpp:105
namespace f4m_142ae8570 {
extern unsigned char hkbBlenderGeneratorChild_Default[];
extern unsigned char hkbBlenderGeneratorChildClass_Members[];
extern unsigned char hkbBlenderGeneratorChildClass_f[];
extern unsigned char hkbBindableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlenderGeneratorChildClass()
{
    hkClass_ctor(hkbBlenderGeneratorChildClass_f, "hkbBlenderGeneratorChild", hkbBindableClass, 80, 0, 0, 0, 0, hkbBlenderGeneratorChildClass_Members, 4, hkbBlenderGeneratorChild_Default, 0, 0, 2);
}
}   // namespace f4m_142ae8570

// @f4 0x142ae85d0
// `dynamic initializer for 'hkbBlenderGeneratorChildTypeInfo''   hkbblendergeneratorchildreflection.cpp:147
namespace f4m_142ae85e0 {
extern const void* hkbBlenderGeneratorChildTypeInfo_f;
extern const void* DAT_145b0b1c8;
extern void (*DAT_145b0b1d0)();
extern void (*DAT_145b0b1d8)();
extern void* DAT_145b0b1e0;
extern unsigned __int64 DAT_145b0b1e8;
extern char DAT_142dde4a0[];
extern char DAT_142dffdf0[];
void* getVtablehkbBlenderGeneratorChild_f();
void finishLoadedObjecthkbBlenderGeneratorChild_f();
void cleanupLoadedObjecthkbBlenderGeneratorChild_f();

void init_hkbBlenderGeneratorChildTypeInfo()
{
	void* pResult = getVtablehkbBlenderGeneratorChild_f();
	hkbBlenderGeneratorChildTypeInfo_f = DAT_142dde4a0;
	DAT_145b0b1c8 = DAT_142dffdf0;
	DAT_145b0b1d0 = finishLoadedObjecthkbBlenderGeneratorChild_f;
	DAT_145b0b1d8 = cleanupLoadedObjecthkbBlenderGeneratorChild_f;
	DAT_145b0b1e0 = pResult;
	DAT_145b0b1e8 = 0x50;
}
}   // namespace f4m_142ae85e0
