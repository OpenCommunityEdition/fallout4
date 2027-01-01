#include "f4_common.h"


// @f4 0x141df2a90
// finishLoadedObjecthkpPointToPlaneConstraintDataAtoms   hkppointtoplaneconstraintdatareflection.cpp:71
namespace f4m_141df2aa0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpPointToPlaneConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2aa0

// @f4 0x141df2aa0
// cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms   hkppointtoplaneconstraintdatareflection.cpp:77
namespace f4m_141df2ab0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2ab0

// @f4 0x141df2ab0
// finishLoadedObjecthkpPointToPlaneConstraintData   hkppointtoplaneconstraintdatareflection.cpp:125
namespace f4m_141df2ac0 {
extern uint8_t DAT_142dd6bf8[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpPointToPlaneConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd6bf8);
  }
  return;
}
}   // namespace f4m_141df2ac0

// @f4 0x141df2ae0
// cleanupLoadedObjecthkpPointToPlaneConstraintData   hkppointtoplaneconstraintdatareflection.cpp:131
namespace f4m_141df2af0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPointToPlaneConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2af0

// @f4 0x141df2af0
// getVtablehkpPointToPlaneConstraintData   hkppointtoplaneconstraintdatareflection.cpp:135
namespace f4m_141df2b00 {
// src: PC_PDB_2019 0x141df2b00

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

// A cog-wheel constraint's data block, 0xb8 bytes.
class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    hkpPointToPlaneConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df2b00
const void* getVtablehkpPointToPlaneConstraintData_f()
{
    hkpPointToPlaneConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2b00

// @f4 0x141df2b30
// hkpPointToPlaneConstraintData::hkpPointToPlaneConstraintData   hkppointtoplaneconstraintdata.h:66
namespace f4m_141df2b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd6bf8[];
void hkpConstraintData_ctor(void*);

void* hkpPointToPlaneConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd6bf8;
    return apArg1;
}
}   // namespace f4m_141df2b40

// @f4 0x142b08d20
// `dynamic initializer for 'hkpPointToPlaneConstraintDataAtomsClass''   hkppointtoplaneconstraintdatareflection.cpp:61
namespace f4m_142b08d30 {
extern unsigned char hkpPointToPlaneConstraintData_AtomsClass_Members[];
extern unsigned char hkpPointToPlaneConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPointToPlaneConstraintDataAtomsClass()
{
    hkClass_ctor(hkpPointToPlaneConstraintDataAtomsClass_f, "hkpPointToPlaneConstraintDataAtoms", 0, 160, 0, 0, 0, 0, hkpPointToPlaneConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b08d30

// @f4 0x142b08d80
// `dynamic initializer for 'hkpPointToPlaneConstraintDataClass''   hkppointtoplaneconstraintdatareflection.cpp:115
namespace f4m_142b08d90 {
extern unsigned char hkpPointToPlaneConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPointToPlaneConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPointToPlaneConstraintDataClass()
{
    hkClass_ctor(hkpPointToPlaneConstraintDataClass_f, "hkpPointToPlaneConstraintData", hkpConstraintDataClass, 192, 0, 0, 0, 0, hkpPointToPlaneConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08d90

// @f4 0x142b08df0
// `dynamic initializer for 'hkpPointToPlaneConstraintDataTypeInfo''   hkppointtoplaneconstraintdatareflection.cpp:157
namespace f4m_142b08e00 {
extern const void* hkpPointToPlaneConstraintDataTypeInfo_f;
extern const void* DAT_14656f5b8;
extern void (*DAT_14656f5c0)();
extern void (*DAT_14656f5c8)();
extern void* DAT_14656f5d0;
extern unsigned __int64 DAT_14656f5d8;
extern char DAT_142e7ec78[];
extern char DAT_142e7ec98[];
void* getVtablehkpPointToPlaneConstraintData_f();
void finishLoadedObjecthkpPointToPlaneConstraintData_f();
void cleanupLoadedObjecthkpPointToPlaneConstraintData_f();

void init_hkpPointToPlaneConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpPointToPlaneConstraintData_f();
	hkpPointToPlaneConstraintDataTypeInfo_f = DAT_142e7ec78;
	DAT_14656f5b8 = DAT_142e7ec98;
	DAT_14656f5c0 = finishLoadedObjecthkpPointToPlaneConstraintData_f;
	DAT_14656f5c8 = cleanupLoadedObjecthkpPointToPlaneConstraintData_f;
	DAT_14656f5d0 = pResult;
	DAT_14656f5d8 = 0xc0;
}
}   // namespace f4m_142b08e00
