#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89f70
// finishLoadedObjecthkbBoneWeightArray   hkbboneweightarrayreflection.cpp:77
namespace f4m_141a89f80 {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t DAT_142dd02f8[];

void finishLoadedObjecthkbBoneWeightArray_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd02f8);
  }
  return;
}
}   // namespace f4m_141a89f80

// @f4 0x141a89fa0
// cleanupLoadedObjecthkbBoneWeightArray   hkbboneweightarrayreflection.cpp:83
namespace f4m_141a89fb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBoneWeightArray_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a89fb0

// @f4 0x141a89fb0
// getVtablehkbBoneWeightArray   hkbboneweightarrayreflection.cpp:87
namespace f4m_141a89fc0 {
extern unsigned char DAT_142dd02f8[];

void* getVtablehkbBoneWeightArray_f()
{
    return DAT_142dd02f8;
}
}   // namespace f4m_141a89fc0

// @f4 0x141a89fc0
// hkbBoneWeightArray::hkbBoneWeightArray   hkbboneweightarray.h:41
namespace f4m_141a89fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142dd02f8[];

Object* hkbBoneWeightArray_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142dd02f8;
    return apArg1;
}
}   // namespace f4m_141a89fd0

// @f4 0x141a89fe0
// hkbBoneWeightArray::operator new   hkbboneweightarray.h:23
namespace f4m_141a89ff0 {
// src: PC_PDB_2019 0x141a89ff0  static void* hkbBoneWeightArray::operator new(unsigned __int64, void* p)
void* hkbBoneWeightArray_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a89ff0

// @f4 0x142ae9290
// `dynamic initializer for 'hkbBoneWeightArrayClass''   hkbboneweightarrayreflection.cpp:67
namespace f4m_142ae92a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBoneWeightArrayClass_f;
extern const hkClass hkbBindableClass;
extern hkClassMember const hkbBoneWeightArrayClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBoneWeightArray"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBoneWeightArray()
{
    hkClass_ctor(&hkbBoneWeightArrayClass_f, "hkbBoneWeightArray", &hkbBindableClass, 0x40, 0, 0,
                  0, 0, hkbBoneWeightArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae92a0

// @f4 0x142ae9300
// `dynamic initializer for 'hkbBoneWeightArrayTypeInfo''   hkbboneweightarrayreflection.cpp:109
namespace f4m_142ae9310 {
extern const char* hkbBoneWeightArrayTypeInfo_f;
extern const char* DAT_145b0bbc8;
extern void* DAT_145b0bbd0;
extern void* DAT_145b0bbd8;
extern void* DAT_145b0bbe0;
extern unsigned __int64 DAT_145b0bbe8;
void* getVtablehkbBoneWeightArray_f();
void finishLoadedObjecthkbBoneWeightArray_f(void* apObject);
void cleanupLoadedObjecthkbBoneWeightArray_f(void* apObject);

void init_hkbBoneWeightArrayTypeInfo()
{
	void* pType = getVtablehkbBoneWeightArray_f();
	hkbBoneWeightArrayTypeInfo_f = "hkbBoneWeightArray";
	DAT_145b0bbc8 = "!hkbBoneWeightArray";
	DAT_145b0bbd0 = finishLoadedObjecthkbBoneWeightArray_f;
	DAT_145b0bbd8 = cleanupLoadedObjecthkbBoneWeightArray_f;
	DAT_145b0bbe0 = pType;
	DAT_145b0bbe8 = 0x40;
}
}   // namespace f4m_142ae9310
