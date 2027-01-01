#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12530
// hknpBSMaterialProperties::postFinish   hknpbsmaterial.h:49
namespace f4m_141e12540 {
extern uint8_t DAT_142e425a8[];

void hknpBSMaterialProperties_postFinish(int64_t argument1)
{
  int value1;
  uint64_t *value2;
  int64_t value3;

  value1 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value2 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value3);
      if (value2 != (uint64_t *)0x0) {
        *value2 = reinterpret_cast<uint64_t>(DAT_142e425a8);
      }
      value1 = value1 + 1;
      value3 = value3 + 0x18;
    } while (value1 < *(int *)(argument1 + 0x18));
  }
  return;
}
}   // namespace f4m_141e12540

// @f4 0x141e12560
// hknpBSMaterial::staticClass   hknpbsmaterialreflection.cpp:62
namespace f4m_141e12570 {
extern unsigned char hknpBSMaterialClass_f[];

void* hknpBSMaterial_staticClass()
{
    return hknpBSMaterialClass_f;
}
}   // namespace f4m_141e12570

// @f4 0x141e12570
// hknpBSMaterialProperties::staticClass   hknpbsmaterialreflection.cpp:137
namespace f4m_141e12580 {
extern unsigned char hknpBSMaterialPropertiesClass_f[];

void* hknpBSMaterialProperties_staticClass()
{
    return hknpBSMaterialPropertiesClass_f;
}
}   // namespace f4m_141e12580

// @f4 0x141e12580
// finishLoadedObjecthknpBSMaterial   hknpbsmaterialreflection.cpp:69
namespace f4m_141e12590 {
extern uint8_t DAT_142e425a8;

void finishLoadedObjecthknpBSMaterial_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e425a8;
    }
}
}   // namespace f4m_141e12590

// @f4 0x141e125a0
// cleanupLoadedObjecthknpBSMaterial   hknpbsmaterialreflection.cpp:75
namespace f4m_141e125b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpBSMaterial_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e125b0

// @f4 0x141e125b0
// getVtablehknpBSMaterial   hknpbsmaterialreflection.cpp:79
namespace f4m_141e125c0 {
extern unsigned char DAT_142e425a8[];

void* getVtablehknpBSMaterial_f()
{
    return DAT_142e425a8;
}
}   // namespace f4m_141e125c0

// @f4 0x141e125c0
// finishLoadedObjecthknpBSMaterialProperties   hknpbsmaterialreflection.cpp:144
namespace f4m_141e125d0 {
extern uint8_t DAT_142c86148;

void finishLoadedObjecthknpBSMaterialProperties_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142c86148;
    }
}
}   // namespace f4m_141e125d0

// @f4 0x141e125e0
// cleanupLoadedObjecthknpBSMaterialProperties   hknpbsmaterialreflection.cpp:150
namespace f4m_141e125f0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpBSMaterialProperties_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e125f0

// @f4 0x141e125f0
// getVtablehknpBSMaterialProperties   hknpbsmaterialreflection.cpp:154
namespace f4m_141e12600 {
extern unsigned char DAT_142c86148[];

void* getVtablehknpBSMaterialProperties_f()
{
    return DAT_142c86148;
}
}   // namespace f4m_141e12600

// @f4 0x141e12600
// hkArray<hknpBSMaterial,hkContainerHeapAllocator>::hkArray<hknpBSMaterial,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e12610 {
struct Obj_141e12610
{
    void* hkArray_ctor();
};

void* Obj_141e12610::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e12610

// @f4 0x141e12610
// hkArrayBase<hknpBSMaterial>::hkArrayBase<hknpBSMaterial>   hkarray.h:291
namespace f4m_141e12620 {
struct Obj_141e12620
{
    void* hkArrayBase_ctor();
};

void* Obj_141e12620::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e12620

// @f4 0x141e12620
// hknpBSMaterial::hknpBSMaterial   hknpbsmaterial.h:25
namespace f4m_141e12630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e425a8[];

Object* hknpBSMaterial_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e425a8;
    return apArg1;
}
}   // namespace f4m_141e12630

// @f4 0x141e12630
// hknpBSMaterialProperties::hknpBSMaterialProperties   hknpbsmaterial.h:45
namespace f4m_141e12640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c86148[];

Object* hknpBSMaterialProperties_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142c86148;
    return apArg1;
}
}   // namespace f4m_141e12640

// @f4 0x141e12640
// hknpBSMaterial::operator new   hknpbsmaterial.h:20
namespace f4m_141e12650 {
// src: PC_PDB_2019 0x141e12650
class hknpBSMaterialProperties {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpBSMaterialProperties::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e12650

// @f4 0x141e12650
// hknpBSMaterialProperties::operator new   hknpbsmaterial.h:35
namespace f4m_141e12660 {
void* hknpBSMaterialProperties_op_new(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e12660

// @f4 0x142b139c0
// `dynamic initializer for 'hknpBSMaterialClass''   hknpbsmaterialreflection.cpp:59
namespace f4m_142b139d0 {
// Havok type-info registration tables filled in by this helper.
extern uint8_t hknpBSMaterialClass_f[];
extern uint8_t hkReferencedObjectClass_f[];
extern uint8_t hknpBSMaterialClass_Members[];

void hkClass_ctor(void* dst, const char* name, void* parent, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hknpBSMaterial" string in the executable
void hknpBSMaterial_RegisterClass()
{
    hkClass_ctor(&hknpBSMaterialClass_f, "hknpBSMaterial", &hkReferencedObjectClass_f, 0x18,
                  0, 0, 0, 0, &hknpBSMaterialClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b139d0

// @f4 0x142b13a30
// `dynamic initializer for 'hknpBSMaterialPropertiesClass''   hknpbsmaterialreflection.cpp:134
namespace f4m_142b13a40 {
extern unsigned char hknpBSMaterialProperties_Attributes[];
extern unsigned char hknpBSMaterialPropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpBSMaterialPropertiesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpBSMaterialPropertiesClass()
{
    hkClass_ctor(hknpBSMaterialPropertiesClass_f, "hknpBSMaterialProperties", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hknpBSMaterialPropertiesClass_Members, 1, 0, hknpBSMaterialProperties_Attributes, 0, 0);
}
}   // namespace f4m_142b13a40

// @f4 0x142b13aa0
// `dynamic initializer for 'hknpBSMaterialPropertiesTypeInfo''   hknpbsmaterialreflection.cpp:176
namespace f4m_142b13ab0 {
extern const char* hknpBSMaterialPropertiesTypeInfo_f;
extern const char* DAT_146576ab8;
extern void* DAT_146576ac0;
extern void* DAT_146576ac8;
extern void* DAT_146576ad0;
extern unsigned __int64 DAT_146576ad8;
void* getVtablehknpBSMaterialProperties_f();
void finishLoadedObjecthknpBSMaterialProperties_f(void* apObject);
void cleanupLoadedObjecthknpBSMaterialProperties_f(void* apObject);

void init_hknpBSMaterialPropertiesTypeInfo()
{
	void* pType = getVtablehknpBSMaterialProperties_f();
	hknpBSMaterialPropertiesTypeInfo_f = "hknpBSMaterialProperties";
	DAT_146576ab8 = "!hknpBSMaterialProperties";
	DAT_146576ac0 = finishLoadedObjecthknpBSMaterialProperties_f;
	DAT_146576ac8 = cleanupLoadedObjecthknpBSMaterialProperties_f;
	DAT_146576ad0 = pType;
	DAT_146576ad8 = 0x20;
}
}   // namespace f4m_142b13ab0

// @f4 0x142b13b00
// `dynamic initializer for 'hknpBSMaterialTypeInfo''   hknpbsmaterialreflection.cpp:101
namespace f4m_142b13b10 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hknpBSMaterialTypeInfo_f;

void finishLoadedObjecthknpBSMaterial_f(void* object, int finishing);
void cleanupLoadedObjecthknpBSMaterial_f(void* object);
const void* getVtablehknpBSMaterial_f();

void init_hknpBSMaterialTypeInfo()
{
    const void* vtable = getVtablehknpBSMaterial_f();
    hknpBSMaterialTypeInfo_f.name = "hknpBSMaterial";
    hknpBSMaterialTypeInfo_f.scopedName = "!hknpBSMaterial";
    hknpBSMaterialTypeInfo_f.finishLoadedObject = finishLoadedObjecthknpBSMaterial_f;
    hknpBSMaterialTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthknpBSMaterial_f;
    hknpBSMaterialTypeInfo_f.vtable = vtable;
    hknpBSMaterialTypeInfo_f.objectSize = 0x18;
}
}   // namespace f4m_142b13b10
