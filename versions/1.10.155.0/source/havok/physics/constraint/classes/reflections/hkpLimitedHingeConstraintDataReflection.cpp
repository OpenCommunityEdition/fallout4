#include "f4_common.h"


// @f4 0x141df2320
// finishLoadedObjecthkpLimitedHingeConstraintDataAtoms   hkplimitedhingeconstraintdatareflection.cpp:95
namespace f4m_141df2330 {
void hkpLimitedHingeConstraintData_Atoms_ctor(void* object);

void finishLoadedObjecthkpLimitedHingeConstraintDataAtoms_f(void* object)
{
    if (object != 0)
        hkpLimitedHingeConstraintData_Atoms_ctor(object);
}
}   // namespace f4m_141df2330

// @f4 0x141df2340
// cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms   hkplimitedhingeconstraintdatareflection.cpp:101
namespace f4m_141df2350 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2350

// @f4 0x141df2350
// finishLoadedObjecthkpLimitedHingeConstraintData   hkplimitedhingeconstraintdatareflection.cpp:149
namespace f4m_141df2360 {
extern uint8_t DAT_142dd5548[];
extern void hkpLimitedHingeConstraintData_Atoms_ctor(uint64_t, uint64_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpLimitedHingeConstraintData_f(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5548);
    hkpLimitedHingeConstraintData_Atoms_ctor((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141df2360

// @f4 0x141df2390
// cleanupLoadedObjecthkpLimitedHingeConstraintData   hkplimitedhingeconstraintdatareflection.cpp:155
namespace f4m_141df23a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpLimitedHingeConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df23a0

// @f4 0x141df23a0
// getVtablehkpLimitedHingeConstraintData   hkplimitedhingeconstraintdatareflection.cpp:159
namespace f4m_141df23b0 {
extern unsigned char DAT_142dd5548[];
void hkpLimitedHingeConstraintData_Atoms_ctor(void*, int);
void hkpConstraintData_ctor(void*, int);

void* getVtablehkpLimitedHingeConstraintData_f(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    unsigned char tmp2[280];
    hkpConstraintData_ctor(&tmp, 0);
    tmp = DAT_142dd5548;
    hkpLimitedHingeConstraintData_Atoms_ctor(&tmp2[0x10], 0);
    return tmp;
}
}   // namespace f4m_141df23b0

// @f4 0x141df23e0
// hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData   hkplimitedhingeconstraintdata.h:96
namespace f4m_141df23f0 {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag141de8820 { int v; };

extern "C" {
void hkpConstraintData_ctor(void* self, Flag141de8820 flag);
void hkpLimitedHingeConstraintData_Atoms_ctor(void* self, Flag141de8820 flag);
extern char DAT_142dd5548[];
}

struct Obj141de8820 {
    char base[0x20];
    char atoms[1];
};

Obj141de8820* hkpLimitedHingeConstraintData_ctor(Obj141de8820* self, Flag141de8820 flag)
{
    hkpConstraintData_ctor(self, flag);
    *(void**)self = DAT_142dd5548;
    hkpLimitedHingeConstraintData_Atoms_ctor(self->atoms, flag);
    return self;
}
}   // namespace f4m_141df23f0

// @f4 0x142b086d0
// `dynamic initializer for 'hkpLimitedHingeConstraintDataAtomsClass''   hkplimitedhingeconstraintdatareflection.cpp:85
namespace f4m_142b086e0 {
extern unsigned char hkpLimitedHingeConstraintDataAtomsEnums[];
extern unsigned char hkpLimitedHingeConstraintData_AtomsClass_Members[];
extern unsigned char hkpLimitedHingeConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpLimitedHingeConstraintDataAtomsClass()
{
    hkClass_ctor(hkpLimitedHingeConstraintDataAtomsClass_f, "hkpLimitedHingeConstraintDataAtoms", 0, 272, 0, 0, hkpLimitedHingeConstraintDataAtomsEnums, 1, hkpLimitedHingeConstraintData_AtomsClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b086e0

// @f4 0x142b08740
// `dynamic initializer for 'hkpLimitedHingeConstraintDataClass''   hkplimitedhingeconstraintdatareflection.cpp:139
namespace f4m_142b08750 {
extern unsigned char hkpLimitedHingeConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpLimitedHingeConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLimitedHingeConstraintDataClass()
{
    hkClass_ctor(hkpLimitedHingeConstraintDataClass_f, "hkpLimitedHingeConstraintData", hkpConstraintDataClass, 304, 0, 0, 0, 0, hkpLimitedHingeConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08750

// @f4 0x142b087b0
// `dynamic initializer for 'hkpLimitedHingeConstraintDataTypeInfo''   hkplimitedhingeconstraintdatareflection.cpp:181
namespace f4m_142b087c0 {
extern const char* hkpLimitedHingeConstraintDataTypeInfo_f;
extern const char* DAT_14656f1a8;
extern void* DAT_14656f1b0;
extern void* DAT_14656f1b8;
extern void* DAT_14656f1c0;
extern unsigned __int64 DAT_14656f1c8;
void* getVtablehkpLimitedHingeConstraintData_f();
void finishLoadedObjecthkpLimitedHingeConstraintData_f(void* apObject);
void cleanupLoadedObjecthkpLimitedHingeConstraintData_f(void* apObject);

void init_hkpLimitedHingeConstraintDataTypeInfo()
{
	void* pType = getVtablehkpLimitedHingeConstraintData_f();
	hkpLimitedHingeConstraintDataTypeInfo_f = "hkpLimitedHingeConstraintData";
	DAT_14656f1a8 = "!hkpLimitedHingeConstraintData";
	DAT_14656f1b0 = finishLoadedObjecthkpLimitedHingeConstraintData_f;
	DAT_14656f1b8 = cleanupLoadedObjecthkpLimitedHingeConstraintData_f;
	DAT_14656f1c0 = pType;
	DAT_14656f1c8 = 0x130;
}
}   // namespace f4m_142b087c0
