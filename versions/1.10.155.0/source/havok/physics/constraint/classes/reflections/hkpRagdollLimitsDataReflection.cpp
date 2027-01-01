#include "f4_common.h"


// @f4 0x141df2f80
// finishLoadedObjecthkpRagdollLimitsDataAtoms   hkpragdolllimitsdatareflection.cpp:88
namespace f4m_141df2f90 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpRagdollLimitsDataAtoms_f() {
}
}   // namespace f4m_141df2f90

// @f4 0x141df2f90
// cleanupLoadedObjecthkpRagdollLimitsDataAtoms   hkpragdolllimitsdatareflection.cpp:94
namespace f4m_141df2fa0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRagdollLimitsDataAtoms_f() {
}
}   // namespace f4m_141df2fa0

// @f4 0x141df2fa0
// finishLoadedObjecthkpRagdollLimitsData   hkpragdolllimitsdatareflection.cpp:142
namespace f4m_141df2fb0 {
extern uint8_t DAT_142dd5b78[];
extern void hkpRagdollLimitsData_setConeLimitStabilization(uint64_t, uint8_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRagdollLimitsData_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5b78);
    if ((argument2 != 0) && (*(char *)((int64_t)argument1 + 0xb6) != '\0')) {
      hkpRagdollLimitsData_setConeLimitStabilization((uint64_t)(argument1), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace f4m_141df2fb0

// @f4 0x141df2ff0
// cleanupLoadedObjecthkpRagdollLimitsData   hkpragdolllimitsdatareflection.cpp:148
namespace f4m_141df3000 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRagdollLimitsData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3000

// @f4 0x141df3000
// getVtablehkpRagdollLimitsData   hkpragdolllimitsdatareflection.cpp:152
namespace f4m_141df3010 {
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

class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    hkpRagdollLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0xe8];  // 0x08
};

void* getVtablehkpRagdollLimitsData_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpRagdollLimitsData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141df3010

// @f4 0x142b09250
// `dynamic initializer for 'hkpRagdollLimitsDataAtomsClass''   hkpragdolllimitsdatareflection.cpp:78
namespace f4m_142b09260 {
extern char hkpRagdollLimitsDataAtomsClass_f[];
extern char DAT_142e7fb90[];
extern char hkpRagdollLimitsDataAtomsEnums[];
extern char hkpRagdollLimitsData_AtomsClass_Members[];
void hkClass_ctor(void*, void*, unsigned int, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, void*, unsigned int, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void init_hkpRagdollLimitsDataAtomsClass()
{
	hkClass_ctor(hkpRagdollLimitsDataAtomsClass_f, DAT_142e7fb90, 0, 0xd0, 0, 0, hkpRagdollLimitsDataAtomsEnums, 1, hkpRagdollLimitsData_AtomsClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09260

// @f4 0x142b092c0
// `dynamic initializer for 'hkpRagdollLimitsDataClass''   hkpragdolllimitsdatareflection.cpp:132
namespace f4m_142b092d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkpRagdollLimitsDataClass_f;
extern const hkClass hkpConstraintDataClass;
extern const hkClassMember hkpRagdollLimitsDataClass_Members;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkpRagdollLimitsDataClass()
{
    hkClass_ctor(&hkpRagdollLimitsDataClass_f, "hkpRagdollLimitsData", &hkpConstraintDataClass,
                  0xf0, 0, 0, 0, 0, &hkpRagdollLimitsDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b092d0

// @f4 0x142b09330
// `dynamic initializer for 'hkpRagdollLimitsDataTypeInfo''   hkpragdolllimitsdatareflection.cpp:174
namespace f4m_142b09340 {
void finishLoadedObjecthkpRagdollLimitsData_f(void* object);
void cleanupLoadedObjecthkpRagdollLimitsData_f(void* object);
void* getVtablehkpRagdollLimitsData_f();

struct TypeInfo_142b09340
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b09340 hkpRagdollLimitsDataTypeInfo_f;

// Registers the Havok type info for hkpRagdollLimitsData (src: STRING "hkpRagdollLimitsData").
void init_hkpRagdollLimitsDataTypeInfo()
{
    void* classInfo = getVtablehkpRagdollLimitsData_f();
    hkpRagdollLimitsDataTypeInfo_f.name = "hkpRagdollLimitsData";
    hkpRagdollLimitsDataTypeInfo_f.scopedName = "!hkpRagdollLimitsData";
    hkpRagdollLimitsDataTypeInfo_f.finishLoaded = finishLoadedObjecthkpRagdollLimitsData_f;
    hkpRagdollLimitsDataTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkpRagdollLimitsData_f;
    hkpRagdollLimitsDataTypeInfo_f.classInfo = classInfo;
    hkpRagdollLimitsDataTypeInfo_f.size = 0xf0;
}
}   // namespace f4m_142b09340
