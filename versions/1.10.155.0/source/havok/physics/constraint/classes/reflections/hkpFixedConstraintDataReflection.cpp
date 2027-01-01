#include "f4_common.h"


// @f4 0x141df2010
// finishLoadedObjecthkpFixedConstraintDataAtoms   hkpfixedconstraintdatareflection.cpp:75
namespace f4m_141df2020 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpFixedConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2020

// @f4 0x141df2020
// cleanupLoadedObjecthkpFixedConstraintDataAtoms   hkpfixedconstraintdatareflection.cpp:81
namespace f4m_141df2030 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpFixedConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2030

// @f4 0x141df2030
// finishLoadedObjecthkpFixedConstraintData   hkpfixedconstraintdatareflection.cpp:129
namespace f4m_141df2040 {
extern uint8_t DAT_142dd5758[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpFixedConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5758);
  }
  return;
}
}   // namespace f4m_141df2040

// @f4 0x141df2060
// cleanupLoadedObjecthkpFixedConstraintData   hkpfixedconstraintdatareflection.cpp:135
namespace f4m_141df2070 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpFixedConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2070

// @f4 0x141df2070
// getVtablehkpFixedConstraintData   hkpfixedconstraintdatareflection.cpp:139
namespace f4m_141df2080 {
// src: PC_PDB_2019 0x141df2080

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpFixedConstraintData : public hkpConstraintData
{
public:
    hkpFixedConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd0];
};

// src: PC_PDB_2019 0x141df2080
const void* getVtablehkpFixedConstraintData_f()
{
    hkpFixedConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2080

// @f4 0x141df20c0
// hkpFixedConstraintData::hkpFixedConstraintData   hkpfixedconstraintdata.h:72
namespace f4m_141df20d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5758[];
void hkpConstraintData_ctor(void*);

void* hkpFixedConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd5758;
    return apArg1;
}
}   // namespace f4m_141df20d0

// @f4 0x142b082c0
// `dynamic initializer for 'hkpFixedConstraintDataAtomsClass''   hkpfixedconstraintdatareflection.cpp:65
namespace f4m_142b082d0 {
extern unsigned char hkpFixedConstraintData_AtomsClass_Members[];
extern unsigned char hkpFixedConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpFixedConstraintDataAtomsClass()
{
    hkClass_ctor(hkpFixedConstraintDataAtomsClass_f, "hkpFixedConstraintDataAtoms", 0, 192, 0, 0, 0, 0, hkpFixedConstraintData_AtomsClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b082d0

// @f4 0x142b08320
// `dynamic initializer for 'hkpFixedConstraintDataClass''   hkpfixedconstraintdatareflection.cpp:119
namespace f4m_142b08330 {
extern unsigned char hkpFixedConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpFixedConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpFixedConstraintDataClass()
{
    hkClass_ctor(hkpFixedConstraintDataClass_f, "hkpFixedConstraintData", hkpConstraintDataClass, 224, 0, 0, 0, 0, hkpFixedConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08330

// @f4 0x142b08390
// `dynamic initializer for 'hkpFixedConstraintDataTypeInfo''   hkpfixedconstraintdatareflection.cpp:161
namespace f4m_142b083a0 {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hkpFixedConstraintDataTypeInfo_f;

void finishLoadedObjecthkpFixedConstraintData_f(void* object, int finishing);
void cleanupLoadedObjecthkpFixedConstraintData_f(void* object);
const void* getVtablehkpFixedConstraintData_f();

// Start-up construction of the type description of hkpFixedConstraintData.
// src: STRING "hkpFixedConstraintData"
void init_hkpFixedConstraintDataTypeInfo()
{
    const void* vtable = getVtablehkpFixedConstraintData_f();
    hkpFixedConstraintDataTypeInfo_f.m_typeName = "hkpFixedConstraintData";
    hkpFixedConstraintDataTypeInfo_f.m_scopedName = "!hkpFixedConstraintData";
    hkpFixedConstraintDataTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthkpFixedConstraintData_f;
    hkpFixedConstraintDataTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpFixedConstraintData_f;
    hkpFixedConstraintDataTypeInfo_f.m_vtable = vtable;
    hkpFixedConstraintDataTypeInfo_f.m_size = 0xE0;
}
}   // namespace f4m_142b083a0
