#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0050
// finishLoadedObjecthkpRagdollConstraintDataAtoms   hkpragdollconstraintdatareflection.cpp:110
namespace f4m_141df0060 {
void hkpRagdollConstraintData_Atoms_ctor(void* object);

void finishLoadedObjecthkpRagdollConstraintDataAtoms_f(void* object)
{
    if (object != 0)
        hkpRagdollConstraintData_Atoms_ctor(object);
}
}   // namespace f4m_141df0060

// @f4 0x141df0070
// cleanupLoadedObjecthkpRagdollConstraintDataAtoms   hkpragdollconstraintdatareflection.cpp:116
namespace f4m_141df0080 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRagdollConstraintDataAtoms_f() {
}
}   // namespace f4m_141df0080

// @f4 0x141df0080
// finishLoadedObjecthkpRagdollConstraintData   hkpragdollconstraintdatareflection.cpp:164
namespace f4m_141df0090 {
extern uint8_t DAT_142dd69e8[];
extern void hkpRagdollConstraintData_Atoms_ctor(uint64_t, uint32_t);
extern void hkpRagdollConstraintData_setConeLimitStabilization(uint64_t, uint8_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRagdollConstraintData_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd69e8);
    hkpRagdollConstraintData_Atoms_ctor((uint64_t)(argument1 + 4), (uint32_t)(argument2));
    if ((argument2 != 0) && (*(char *)((int64_t)argument1 + 0x156) != '\0')) {
      hkpRagdollConstraintData_setConeLimitStabilization((uint64_t)(argument1), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace f4m_141df0090

// @f4 0x141df00e0
// cleanupLoadedObjecthkpRagdollConstraintData   hkpragdollconstraintdatareflection.cpp:170
namespace f4m_141df00f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRagdollConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df00f0

// @f4 0x141df00f0
// getVtablehkpRagdollConstraintData   hkpragdollconstraintdatareflection.cpp:174
namespace f4m_141df0100 {
extern unsigned char DAT_142dd69e8[];
void hkpRagdollConstraintData_Atoms_ctor(void*, int);
void hkpConstraintData_ctor(void*, int);

void* getVtablehkpRagdollConstraintData_f(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    unsigned char tmp2[392];
    hkpConstraintData_ctor(&tmp, 0);
    tmp = DAT_142dd69e8;
    hkpRagdollConstraintData_Atoms_ctor(&tmp2[0x10], 0);
    return tmp;
}
}   // namespace f4m_141df0100

// @f4 0x142b05af0
// `dynamic initializer for 'hkpRagdollConstraintDataAtomsClass''   hkpragdollconstraintdatareflection.cpp:100
namespace f4m_142b05b00 {
extern unsigned char hkpRagdollConstraintDataAtomsEnums[];
extern unsigned char hkpRagdollConstraintData_AtomsClass_Members[];
extern unsigned char hkpRagdollConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpRagdollConstraintDataAtomsClass()
{
    hkClass_ctor(hkpRagdollConstraintDataAtomsClass_f, "hkpRagdollConstraintDataAtoms", 0, 384, 0, 0, hkpRagdollConstraintDataAtomsEnums, 1, hkpRagdollConstraintData_AtomsClass_Members, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b05b00

// @f4 0x142b05b60
// `dynamic initializer for 'hkpRagdollConstraintDataClass''   hkpragdollconstraintdatareflection.cpp:154
namespace f4m_142b05b70 {
extern unsigned char hkpRagdollConstraintDataEnums[];
extern unsigned char hkpRagdollConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpRagdollConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRagdollConstraintDataClass()
{
    hkClass_ctor(hkpRagdollConstraintDataClass_f, "hkpRagdollConstraintData", hkpConstraintDataClass, 416, 0, 0, hkpRagdollConstraintDataEnums, 1, hkpRagdollConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b05b70

// @f4 0x142b05bd0
// `dynamic initializer for 'hkpRagdollConstraintDataTypeInfo''   hkpragdollconstraintdatareflection.cpp:196
namespace f4m_142b05be0 {
extern const char* hkpRagdollConstraintDataTypeInfo_f;
extern const char* DAT_14656d658;
extern void* DAT_14656d660;
extern void* DAT_14656d668;
extern void* DAT_14656d670;
extern unsigned __int64 DAT_14656d678;
void* getVtablehkpRagdollConstraintData_f();
void finishLoadedObjecthkpRagdollConstraintData_f(void* apObject);
void cleanupLoadedObjecthkpRagdollConstraintData_f(void* apObject);

void init_hkpRagdollConstraintDataTypeInfo()
{
	void* pType = getVtablehkpRagdollConstraintData_f();
	hkpRagdollConstraintDataTypeInfo_f = "hkpRagdollConstraintData";
	DAT_14656d658 = "!hkpRagdollConstraintData";
	DAT_14656d660 = finishLoadedObjecthkpRagdollConstraintData_f;
	DAT_14656d668 = cleanupLoadedObjecthkpRagdollConstraintData_f;
	DAT_14656d670 = pType;
	DAT_14656d678 = 0x1a0;
}
}   // namespace f4m_142b05be0
