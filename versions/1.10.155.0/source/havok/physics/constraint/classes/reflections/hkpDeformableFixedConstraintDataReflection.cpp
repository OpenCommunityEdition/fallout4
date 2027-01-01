#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1e70
// finishLoadedObjecthkpDeformableFixedConstraintDataAtoms   hkpdeformablefixedconstraintdatareflection.cpp:73
namespace f4m_141df1e80 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpDeformableFixedConstraintDataAtoms_f() {
}
}   // namespace f4m_141df1e80

// @f4 0x141df1e80
// cleanupLoadedObjecthkpDeformableFixedConstraintDataAtoms   hkpdeformablefixedconstraintdatareflection.cpp:79
namespace f4m_141df1e90 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpDeformableFixedConstraintDataAtoms_f() {
}
}   // namespace f4m_141df1e90

// @f4 0x141df1e90
// finishLoadedObjecthkpDeformableFixedConstraintData   hkpdeformablefixedconstraintdatareflection.cpp:127
namespace f4m_141df1ea0 {
extern uint8_t DAT_142dd5968[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpDeformableFixedConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5968);
  }
  return;
}
}   // namespace f4m_141df1ea0

// @f4 0x141df1ec0
// cleanupLoadedObjecthkpDeformableFixedConstraintData   hkpdeformablefixedconstraintdatareflection.cpp:133
namespace f4m_141df1ed0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpDeformableFixedConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1ed0

// @f4 0x141df1ed0
// getVtablehkpDeformableFixedConstraintData   hkpdeformablefixedconstraintdatareflection.cpp:137
namespace f4m_141df1ee0 {
// src: PC_PDB_2019 0x141df1ee0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

// The class constructor is reached by its address.
void hkpConstraintData_ctor(void* object, hkFinishLoadedObjectFlag flag);

// The vtable this helper hands out.
extern char DAT_142dd5968;

void* getVtablehkpDeformableFixedConstraintData()
{
    unsigned char storage[0x170];
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpConstraintData_ctor(storage, flag);
    return &DAT_142dd5968;
}
}   // namespace f4m_141df1ee0

// @f4 0x141df1f20
// hkpDeformableFixedConstraintData::hkpDeformableFixedConstraintData   hkpdeformablefixedconstraintdata.h:71
namespace f4m_141df1f30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5968[];
void hkpConstraintData_ctor(void*);

void* hkpDeformableFixedConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd5968;
    return apArg1;
}
}   // namespace f4m_141df1f30

// @f4 0x142b080c0
// `dynamic initializer for 'hkpDeformableFixedConstraintDataAtomsClass''   hkpdeformablefixedconstraintdatareflection.cpp:63
namespace f4m_142b080d0 {
extern unsigned char hkpDeformableFixedConstraintData_AtomsClass_Members[];
extern unsigned char hkpDeformableFixedConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpDeformableFixedConstraintDataAtomsClass()
{
    hkClass_ctor(hkpDeformableFixedConstraintDataAtomsClass_f, "hkpDeformableFixedConstraintDataAtoms", 0, 336, 0, 0, 0, 0, hkpDeformableFixedConstraintData_AtomsClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b080d0

// @f4 0x142b08120
// `dynamic initializer for 'hkpDeformableFixedConstraintDataClass''   hkpdeformablefixedconstraintdatareflection.cpp:117
namespace f4m_142b08130 {
// Builds the static hkClass descriptor for hkpDeformableFixedConstraintData: the
// hkClass named by the string below, derived from hkpConstraintData, 0x170 bytes
// large, with the single declared member "atoms".
// src: string "hkpDeformableFixedConstraintData" in the executable (reasoned name).

struct hkClass;
struct hkClassMember;
struct hkClassEnum;

// hkClass registration constructor: fills the class descriptor from its parts.
void hkClass_ctor(hkClass* self, const char* name, const hkClass* parent, int objectSize,
                   const void* interfaces, int numImplementedInterfaces,
                   const hkClassEnum* enums, int numEnums, const hkClassMember* members,
                   int numMembers, const hkClass* describedClass, void* defaultObject,
                   uint32_t flags, int version);

// The descriptor this unit fills, its parent class, and the class's member table.
extern hkClass hkpDeformableFixedConstraintDataClass_f;
extern const hkClass hkpConstraintDataClass;
extern const hkClassMember hkpDeformableFixedConstraintDataClass_Members;

void hkpDeformableFixedConstraintData_RegisterClass()
{
    hkClass_ctor(&hkpDeformableFixedConstraintDataClass_f, "hkpDeformableFixedConstraintData", &hkpConstraintDataClass, 0x170, 0, 0,
                  0, 0, &hkpDeformableFixedConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08130

// @f4 0x142b08190
// `dynamic initializer for 'hkpDeformableFixedConstraintDataTypeInfo''   hkpdeformablefixedconstraintdatareflection.cpp:159
namespace f4m_142b081a0 {
extern const char* hkpDeformableFixedConstraintDataTypeInfo_f;
extern const char* DAT_14656ee58;
extern void* DAT_14656ee60;
extern void* DAT_14656ee68;
extern void* DAT_14656ee70;
extern unsigned __int64 DAT_14656ee78;
void* getVtablehkpDeformableFixedConstraintData_f();
void finishLoadedObjecthkpDeformableFixedConstraintData_f(void* apObject);
void cleanupLoadedObjecthkpDeformableFixedConstraintData_f(void* apObject);

void init_hkpDeformableFixedConstraintDataTypeInfo()
{
	void* pType = getVtablehkpDeformableFixedConstraintData_f();
	hkpDeformableFixedConstraintDataTypeInfo_f = "hkpDeformableFixedConstraintData";
	DAT_14656ee58 = "!hkpDeformableFixedConstraintData";
	DAT_14656ee60 = finishLoadedObjecthkpDeformableFixedConstraintData_f;
	DAT_14656ee68 = cleanupLoadedObjecthkpDeformableFixedConstraintData_f;
	DAT_14656ee70 = pType;
	DAT_14656ee78 = 0x170;
}
}   // namespace f4m_142b081a0
