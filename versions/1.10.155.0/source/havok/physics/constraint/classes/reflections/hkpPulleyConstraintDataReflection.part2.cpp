#include "f4_common.h"


// @f4 0x141df2c80
// finishLoadedObjecthkpPulleyConstraintDataAtoms   hkppulleyconstraintdatareflection.cpp:71
namespace f4m_141df2c90 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpPulleyConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2c90

// @f4 0x141df2c90
// cleanupLoadedObjecthkpPulleyConstraintDataAtoms   hkppulleyconstraintdatareflection.cpp:77
namespace f4m_141df2ca0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpPulleyConstraintDataAtoms_f() {
}
}   // namespace f4m_141df2ca0

// @f4 0x141df2ca0
// finishLoadedObjecthkpPulleyConstraintData   hkppulleyconstraintdatareflection.cpp:125
namespace f4m_141df2cb0 {
extern uint8_t DAT_142dd6e08[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpPulleyConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd6e08);
  }
  return;
}
}   // namespace f4m_141df2cb0

// @f4 0x141df2cd0
// cleanupLoadedObjecthkpPulleyConstraintData   hkppulleyconstraintdatareflection.cpp:131
namespace f4m_141df2ce0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPulleyConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2ce0

// @f4 0x141df2ce0
// getVtablehkpPulleyConstraintData   hkppulleyconstraintdatareflection.cpp:135
namespace f4m_141df2cf0 {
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

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    hkpPulleyConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x88];  // 0x08
};

void* getVtablehkpPulleyConstraintData_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpPulleyConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141df2cf0

// @f4 0x141df2d30
// hkpPulleyConstraintData::hkpPulleyConstraintData   hkppulleyconstraintdata.h:63
namespace f4m_141df2d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd6e08[];
void hkpConstraintData_ctor(void*);

void* hkpPulleyConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd6e08;
    return apArg1;
}
}   // namespace f4m_141df2d40

// @f4 0x142b08ff0
// `dynamic initializer for 'hkpPulleyConstraintDataAtomsClass''   hkppulleyconstraintdatareflection.cpp:61
namespace f4m_142b09000 {
extern unsigned char hkpPulleyConstraintData_AtomsClass_Members[];
extern unsigned char hkpPulleyConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPulleyConstraintDataAtomsClass()
{
    hkClass_ctor(hkpPulleyConstraintDataAtomsClass_f, "hkpPulleyConstraintDataAtoms", 0, 112, 0, 0, 0, 0, hkpPulleyConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09000

// @f4 0x142b09050
// `dynamic initializer for 'hkpPulleyConstraintDataClass''   hkppulleyconstraintdatareflection.cpp:115
namespace f4m_142b09060 {
extern unsigned char hkpPulleyConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPulleyConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPulleyConstraintDataClass()
{
    hkClass_ctor(hkpPulleyConstraintDataClass_f, "hkpPulleyConstraintData", hkpConstraintDataClass, 144, 0, 0, 0, 0, hkpPulleyConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b09060

// @f4 0x142b090c0
// `dynamic initializer for 'hkpPulleyConstraintDataTypeInfo''   hkppulleyconstraintdatareflection.cpp:157
namespace f4m_142b090d0 {
extern const void* hkpPulleyConstraintDataTypeInfo_f;
extern const void* DAT_14656f788;
extern void (*DAT_14656f790)();
extern void (*DAT_14656f798)();
extern void* DAT_14656f7a0;
extern unsigned __int64 DAT_14656f7a8;
extern char DAT_142e7f550[];
extern char DAT_142e7f568[];
void* getVtablehkpPulleyConstraintData_f();
void finishLoadedObjecthkpPulleyConstraintData_f();
void cleanupLoadedObjecthkpPulleyConstraintData_f();

void init_hkpPulleyConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpPulleyConstraintData_f();
	hkpPulleyConstraintDataTypeInfo_f = DAT_142e7f550;
	DAT_14656f788 = DAT_142e7f568;
	DAT_14656f790 = finishLoadedObjecthkpPulleyConstraintData_f;
	DAT_14656f798 = cleanupLoadedObjecthkpPulleyConstraintData_f;
	DAT_14656f7a0 = pResult;
	DAT_14656f7a8 = 0x90;
}
}   // namespace f4m_142b090d0
