#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedaa0
// finishLoadedObjecthkpWheelConstraintDataAtoms   hkpwheelconstraintdatareflection.cpp:95
namespace f4m_141dedab0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpWheelConstraintDataAtoms_f() {
}
}   // namespace f4m_141dedab0

// @f4 0x141dedab0
// cleanupLoadedObjecthkpWheelConstraintDataAtoms   hkpwheelconstraintdatareflection.cpp:101
namespace f4m_141dedac0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpWheelConstraintDataAtoms_f() {
}
}   // namespace f4m_141dedac0

// @f4 0x141dedac0
// finishLoadedObjecthkpWheelConstraintData   hkpwheelconstraintdatareflection.cpp:151
namespace f4m_141dedad0 {
extern uint8_t DAT_142dd63b8[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpWheelConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd63b8);
  }
  return;
}
}   // namespace f4m_141dedad0

// @f4 0x141dedaf0
// cleanupLoadedObjecthkpWheelConstraintData   hkpwheelconstraintdatareflection.cpp:157
namespace f4m_141dedb00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpWheelConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedb00

// @f4 0x141dedb00
// getVtablehkpWheelConstraintData   hkpwheelconstraintdatareflection.cpp:161
namespace f4m_141dedb10 {
// src: PC_PDB_2019 0x141dedb10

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

// A wheel constraint's data block, 0x188 bytes.
class hkpWheelConstraintData : public hkpConstraintData
{
public:
    hkpWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x180];
};

// src: PC_PDB_2019 0x141dedb10
const void* getVtablehkpWheelConstraintData_f()
{
    hkpWheelConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141dedb10

// @f4 0x141dedb60
// hkpWheelConstraintData::hkpWheelConstraintData   hkpwheelconstraintdata.h:90
namespace f4m_141dedb70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd63b8[];
void hkpConstraintData_ctor(void*);

void* hkpWheelConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd63b8;
    return apArg1;
}
}   // namespace f4m_141dedb70

// @f4 0x142b03960
// `dynamic initializer for 'hkpWheelConstraintDataAtomsClass''   hkpwheelconstraintdatareflection.cpp:85
namespace f4m_142b03970 {
extern unsigned char hkpWheelConstraintDataAtomsEnums[];
extern unsigned char hkpWheelConstraintData_AtomsClass_Members[];
extern unsigned char hkpWheelConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWheelConstraintDataAtomsClass()
{
    hkClass_ctor(hkpWheelConstraintDataAtomsClass_f, "hkpWheelConstraintDataAtoms", 0, 336, 0, 0, hkpWheelConstraintDataAtomsEnums, 1, hkpWheelConstraintData_AtomsClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b03970

// @f4 0x142b039d0
// `dynamic initializer for 'hkpWheelConstraintDataClass''   hkpwheelconstraintdatareflection.cpp:141
namespace f4m_142b039e0 {
extern "C" char hkpWheelConstraintDataClass_Members[];
extern "C" char hkpConstraintDataClass[];
extern "C" char hkpWheelConstraintDataClass_f[];
// src: the "hkpWheelConstraintData" type-name string in the executable.
extern "C" void hkClass_ctor(void* registry, const char* typeName, const void* typeData, uint32_t typeSize,
    void* a, uint32_t b, void* c, uint32_t d, void* e, uint32_t f, void* g, void* h, uint32_t i, uint32_t j);
void RegisterWheelConstraintDataType()
{
    hkClass_ctor(&hkpWheelConstraintDataClass_f, "hkpWheelConstraintData", &hkpConstraintDataClass, 0x190,
        nullptr, 0, nullptr, 0, &hkpWheelConstraintDataClass_Members, 3, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b039e0

// @f4 0x142b03a40
// `dynamic initializer for 'hkpWheelConstraintDataTypeInfo''   hkpwheelconstraintdatareflection.cpp:183
namespace f4m_142b03a50 {
extern const char* hkpWheelConstraintDataTypeInfo_f;
extern const char* DAT_14656c0c8;
extern void* DAT_14656c0d0;
extern void* DAT_14656c0d8;
extern void* DAT_14656c0e0;
extern unsigned __int64 DAT_14656c0e8;
void* getVtablehkpWheelConstraintData_f();
void finishLoadedObjecthkpWheelConstraintData_f(void* apObject);
void cleanupLoadedObjecthkpWheelConstraintData_f(void* apObject);

void init_hkpWheelConstraintDataTypeInfo()
{
	void* pType = getVtablehkpWheelConstraintData_f();
	hkpWheelConstraintDataTypeInfo_f = "hkpWheelConstraintData";
	DAT_14656c0c8 = "!hkpWheelConstraintData";
	DAT_14656c0d0 = finishLoadedObjecthkpWheelConstraintData_f;
	DAT_14656c0d8 = cleanupLoadedObjecthkpWheelConstraintData_f;
	DAT_14656c0e0 = pType;
	DAT_14656c0e8 = 0x190;
}
}   // namespace f4m_142b03a50
