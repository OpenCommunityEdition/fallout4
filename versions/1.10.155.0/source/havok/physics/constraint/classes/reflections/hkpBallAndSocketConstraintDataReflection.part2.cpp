#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df18f0
// finishLoadedObjecthkpBallAndSocketConstraintDataAtoms   hkpballandsocketconstraintdatareflection.cpp:73
namespace f4m_141df1900 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpBallAndSocketConstraintDataAtoms_f()
{
}
}   // namespace f4m_141df1900

// @f4 0x141df1900
// cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms   hkpballandsocketconstraintdatareflection.cpp:79
namespace f4m_141df1910 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms_f()
{
}
}   // namespace f4m_141df1910

// @f4 0x141df1910
// finishLoadedObjecthkpBallAndSocketConstraintData   hkpballandsocketconstraintdatareflection.cpp:127
namespace f4m_141df1920 {
uint64_t hkpConstraintData_ctor(uint64_t);

extern unsigned char DAT_142dd61a8[];

void finishLoadedObjecthkpBallAndSocketConstraintData_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        hkpConstraintData_ctor(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dd61a8);
    }
}
}   // namespace f4m_141df1920

// @f4 0x141df1940
// cleanupLoadedObjecthkpBallAndSocketConstraintData   hkpballandsocketconstraintdatareflection.cpp:133
namespace f4m_141df1950 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpBallAndSocketConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1950

// @f4 0x141df1950
// getVtablehkpBallAndSocketConstraintData   hkpballandsocketconstraintdatareflection.cpp:137
namespace f4m_141df1960 {
struct Localm78;

struct Localm78
{
	char pad00[0x68];
};

extern void* DAT_142dd61a8[];
void hkpConstraintData_ctor(void*, unsigned int);

void* getVtablehkpBallAndSocketConstraintData_f()
{
	Localm78 kLocalm78;
	hkpConstraintData_ctor(&kLocalm78, 0);
	return DAT_142dd61a8;
}
}   // namespace f4m_141df1960

// @f4 0x141df1990
// hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData   hkpballandsocketconstraintdata.h:69
namespace f4m_141df19a0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkpConstraintData_ctor(ConstructedObject* object);

extern const char DAT_142dd61a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkpBallAndSocketConstraintData_ctor(ConstructedObject* object)
{
    hkpConstraintData_ctor(object);
    object->vtable = &DAT_142dd61a8;
    return object;
}
}   // namespace f4m_141df19a0

// @f4 0x142b07af0
// `dynamic initializer for 'hkpBallAndSocketConstraintDataAtomsClass''   hkpballandsocketconstraintdatareflection.cpp:63
namespace f4m_142b07b00 {
extern unsigned char hkpBallAndSocketConstraintData_AtomsClass_Members[];
extern unsigned char hkpBallAndSocketConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpBallAndSocketConstraintDataAtomsClass()
{
    hkClass_ctor(hkpBallAndSocketConstraintDataAtomsClass_f, "hkpBallAndSocketConstraintDataAtoms", 0, 80, 0, 0, 0, 0, hkpBallAndSocketConstraintData_AtomsClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b07b00

// @f4 0x142b07b60
// `dynamic initializer for 'hkpBallAndSocketConstraintDataClass''   hkpballandsocketconstraintdatareflection.cpp:117
namespace f4m_142b07b70 {
extern unsigned char hkpBallAndSocketConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpBallAndSocketConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBallAndSocketConstraintDataClass()
{
    hkClass_ctor(hkpBallAndSocketConstraintDataClass_f, "hkpBallAndSocketConstraintData", hkpConstraintDataClass, 112, 0, 0, 0, 0, hkpBallAndSocketConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b07b70

// @f4 0x142b07bd0
// `dynamic initializer for 'hkpBallAndSocketConstraintDataTypeInfo''   hkpballandsocketconstraintdatareflection.cpp:159
namespace f4m_142b07be0 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkpBallAndSocketConstraintDataTypeInfo_f;
const void* getVtablehkpBallAndSocketConstraintData_f();
void finishLoadedObjecthkpBallAndSocketConstraintData_f(void* object, int finishing);
void cleanupLoadedObjecthkpBallAndSocketConstraintData_2(void* object);

// src: string ("hkpBallAndSocketConstraintData" type info registration)
void InitTypeInfo_hkpBallAndSocketConstraintData()
{
    const void* vtable = getVtablehkpBallAndSocketConstraintData_f();
    hkpBallAndSocketConstraintDataTypeInfo_f.typeName = "hkpBallAndSocketConstraintData";
    hkpBallAndSocketConstraintDataTypeInfo_f.scopedName = "!hkpBallAndSocketConstraintData";
    hkpBallAndSocketConstraintDataTypeInfo_f.finishLoadedObject = finishLoadedObjecthkpBallAndSocketConstraintData_f;
    hkpBallAndSocketConstraintDataTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkpBallAndSocketConstraintData_2;
    hkpBallAndSocketConstraintDataTypeInfo_f.vtable = vtable;
    hkpBallAndSocketConstraintDataTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b07be0
