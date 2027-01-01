#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1130
// finishLoadedObjecthkpHingeConstraintDataAtoms   hkphingeconstraintdatareflection.cpp:87
namespace f4m_141de1140 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpHingeConstraintDataAtoms_f() {
}
}   // namespace f4m_141de1140

// @f4 0x141de1140
// cleanupLoadedObjecthkpHingeConstraintDataAtoms   hkphingeconstraintdatareflection.cpp:93
namespace f4m_141de1150 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpHingeConstraintDataAtoms_f() {
}
}   // namespace f4m_141de1150

// @f4 0x141de1150
// finishLoadedObjecthkpHingeConstraintData   hkphingeconstraintdatareflection.cpp:141
namespace f4m_141de1160 {
extern uint8_t DAT_142dd65c8[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpHingeConstraintData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd65c8);
  }
  return;
}
}   // namespace f4m_141de1160

// @f4 0x141de1180
// cleanupLoadedObjecthkpHingeConstraintData   hkphingeconstraintdatareflection.cpp:147
namespace f4m_141de1190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpHingeConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1190

// @f4 0x141de1190
// getVtablehkpHingeConstraintData   hkphingeconstraintdatareflection.cpp:151
namespace f4m_141de11a0 {
// src: PC_PDB_2019 0x141de11a0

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
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    hkpHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd8];
};

// src: PC_PDB_2019 0x141de11a0
const void* getVtablehkpHingeConstraintData_f()
{
    hkpHingeConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de11a0

// @f4 0x141de11d0
// hkpHingeConstraintData::hkpHingeConstraintData   hkphingeconstraintdata.h:78
namespace f4m_141de11e0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkpConstraintData_ctor(ConstructedObject* object);

extern const char DAT_142dd65c8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkpHingeConstraintData_ctor(ConstructedObject* object)
{
    hkpConstraintData_ctor(object);
    object->vtable = &DAT_142dd65c8;
    return object;
}
}   // namespace f4m_141de11e0

// @f4 0x142afaa80
// `dynamic initializer for 'hkpHingeConstraintDataAtomsClass''   hkphingeconstraintdatareflection.cpp:77
namespace f4m_142afaa90 {
extern unsigned char hkpHingeConstraintDataAtomsEnums[];
extern unsigned char hkpHingeConstraintData_AtomsClass_Members[];
extern unsigned char hkpHingeConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpHingeConstraintDataAtomsClass()
{
    hkClass_ctor(hkpHingeConstraintDataAtomsClass_f, "hkpHingeConstraintDataAtoms", 0, 192, 0, 0, hkpHingeConstraintDataAtomsEnums, 1, hkpHingeConstraintData_AtomsClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142afaa90

// @f4 0x142afaaf0
// `dynamic initializer for 'hkpHingeConstraintDataClass''   hkphingeconstraintdatareflection.cpp:131
namespace f4m_142afab00 {
extern unsigned char hkpHingeConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpHingeConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeConstraintDataClass()
{
    hkClass_ctor(hkpHingeConstraintDataClass_f, "hkpHingeConstraintData", hkpConstraintDataClass, 224, 0, 0, 0, 0, hkpHingeConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afab00

// @f4 0x142afab60
// `dynamic initializer for 'hkpHingeConstraintDataTypeInfo''   hkphingeconstraintdatareflection.cpp:173
namespace f4m_142afab70 {
typedef void (*FinishLoadedObject)(void* object, int finishing);
typedef void (*CleanupLoadedObject)(void* object);

struct TypeInfo
{
    const char* name;
    const char* scopedName;
    FinishLoadedObject finish;
    CleanupLoadedObject cleanup;
    const void* vtable;
    size_t objectSize;

    TypeInfo(const char* typeName, const char* typeScopedName,
             FinishLoadedObject finishObject, CleanupLoadedObject cleanupObject,
             const void* typeVtable, size_t size)
        : name(typeName), scopedName(typeScopedName), finish(finishObject),
          cleanup(cleanupObject), vtable(typeVtable), objectSize(size)
    {
    }
};

extern TypeInfo hkpHingeConstraintDataTypeInfo_f;
void finishLoadedObjecthkpHingeConstraintData_f(void* object, int finishing);
void cleanupLoadedObjecthkpHingeConstraintData_2(void* object);
const void* getVtablehkpHingeConstraintData_f();

void init_hkpHingeConstraintDataTypeInfo()
{
    hkpHingeConstraintDataTypeInfo_f.TypeInfo::TypeInfo("hkpHingeConstraintData", "!hkpHingeConstraintData",
                                    finishLoadedObjecthkpHingeConstraintData_f, cleanupLoadedObjecthkpHingeConstraintData_2, getVtablehkpHingeConstraintData_f(), 0xe0);
}
}   // namespace f4m_142afab70
