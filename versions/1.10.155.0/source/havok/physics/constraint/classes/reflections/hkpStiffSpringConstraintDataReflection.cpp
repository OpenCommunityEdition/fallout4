#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de33f0
// finishLoadedObjecthkpStiffSpringConstraintDataAtoms   hkpstiffspringconstraintdatareflection.cpp:73
namespace f4m_141de3400 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpStiffSpringConstraintDataAtoms_f() {
}
}   // namespace f4m_141de3400

// @f4 0x141de3400
// cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms   hkpstiffspringconstraintdatareflection.cpp:79
namespace f4m_141de3410 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms_f() {
}
}   // namespace f4m_141de3410

// @f4 0x141de3410
// finishLoadedObjecthkpStiffSpringConstraintData   hkpstiffspringconstraintdatareflection.cpp:127
namespace f4m_141de3420 {
extern uint8_t DAT_142dd5f98[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpStiffSpringConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5f98);
  }
  return;
}
}   // namespace f4m_141de3420

// @f4 0x141de3440
// cleanupLoadedObjecthkpStiffSpringConstraintData   hkpstiffspringconstraintdatareflection.cpp:133
namespace f4m_141de3450 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpStiffSpringConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3450

// @f4 0x141de3450
// getVtablehkpStiffSpringConstraintData   hkpstiffspringconstraintdatareflection.cpp:137
namespace f4m_141de3460 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    hkpStiffSpringConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x68];  // 0x08
};

void* getVtablehkpStiffSpringConstraintData_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpStiffSpringConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141de3460

// @f4 0x141de34b0
// hkpStiffSpringConstraintData::hkpStiffSpringConstraintData   hkpstiffspringconstraintdata.h:69
namespace f4m_141de34c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5f98[];
void hkpConstraintData_ctor(void*);

void* hkpStiffSpringConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd5f98;
    return apArg1;
}
}   // namespace f4m_141de34c0

// @f4 0x142afc020
// `dynamic initializer for 'hkpStiffSpringConstraintDataAtomsClass''   hkpstiffspringconstraintdatareflection.cpp:63
namespace f4m_142afc030 {
extern unsigned char hkpStiffSpringConstraintData_AtomsClass_Members[];
extern unsigned char hkpStiffSpringConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpStiffSpringConstraintDataAtomsClass()
{
    hkClass_ctor(hkpStiffSpringConstraintDataAtomsClass_f, "hkpStiffSpringConstraintDataAtoms", 0, 80, 0, 0, 0, 0, hkpStiffSpringConstraintData_AtomsClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afc030

// @f4 0x142afc090
// `dynamic initializer for 'hkpStiffSpringConstraintDataClass''   hkpstiffspringconstraintdatareflection.cpp:117
namespace f4m_142afc0a0 {
extern unsigned char hkpStiffSpringConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpStiffSpringConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpStiffSpringConstraintDataClass()
{
    hkClass_ctor(hkpStiffSpringConstraintDataClass_f, "hkpStiffSpringConstraintData", hkpConstraintDataClass, 112, 0, 0, 0, 0, hkpStiffSpringConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afc0a0

// @f4 0x142afc100
// `dynamic initializer for 'hkpStiffSpringConstraintDataTypeInfo''   hkpstiffspringconstraintdatareflection.cpp:159
namespace f4m_142afc110 {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkpStiffSpringConstraintDataTypeInfo_f;
void finishLoadedObjecthkpStiffSpringConstraintData_f(void* object, int32_t finishing);
void cleanupLoadedObjecthkpStiffSpringConstraintData_2(void* object);
const void* getVtablehkpStiffSpringConstraintData_f();

void init_hkpStiffSpringConstraintDataTypeInfo()
{
    const void* vtable = getVtablehkpStiffSpringConstraintData_f();
    hkpStiffSpringConstraintDataTypeInfo_f.name = "hkpStiffSpringConstraintData";
    hkpStiffSpringConstraintDataTypeInfo_f.signature = "!hkpStiffSpringConstraintData";
    hkpStiffSpringConstraintDataTypeInfo_f.finishLoadedObject = finishLoadedObjecthkpStiffSpringConstraintData_f;
    hkpStiffSpringConstraintDataTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkpStiffSpringConstraintData_2;
    hkpStiffSpringConstraintDataTypeInfo_f.vtable = vtable;
    hkpStiffSpringConstraintDataTypeInfo_f.objectSize = 0x70;
}
}   // namespace f4m_142afc110
