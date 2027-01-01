#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e064c0
// finishLoadedObjecthknpBridgeConstraintAtom   hknpbridgeconstraintatomreflection.cpp:72
namespace f4m_141e064d0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpBridgeConstraintAtom_f() {
}
}   // namespace f4m_141e064d0

// @f4 0x141e064d0
// cleanupLoadedObjecthknpBridgeConstraintAtom   hknpbridgeconstraintatomreflection.cpp:78
namespace f4m_141e064e0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpBridgeConstraintAtom_f() {
}
}   // namespace f4m_141e064e0

// @f4 0x141e064e0
// finishLoadedObjecthknpMalleableConstraintData   hknpbridgeconstraintatomreflection.cpp:128
namespace f4m_141e064f0 {
void hknpMalleableConstraintData_ctor(void* object);

void finishLoadedObjecthknpMalleableConstraintData_f(void* object)
{
    if (object != 0)
        hknpMalleableConstraintData_ctor(object);
}
}   // namespace f4m_141e064f0

// @f4 0x141e06500
// cleanupLoadedObjecthknpMalleableConstraintData   hknpbridgeconstraintatomreflection.cpp:134
namespace f4m_141e06510 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpMalleableConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06510

// @f4 0x141e06510
// getVtablehknpMalleableConstraintData   hknpbridgeconstraintatomreflection.cpp:138
namespace f4m_141e06520 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpMalleableConstraintData_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* getVtablehknpMalleableConstraintData_f()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hknpMalleableConstraintData_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141e06520

// @f4 0x142b110e0
// `dynamic initializer for 'hknpBridgeConstraintAtomClass''   hknpbridgeconstraintatomreflection.cpp:62
namespace f4m_142b110f0 {
extern unsigned char hknpBridgeConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hknpBridgeConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBridgeConstraintAtomClass()
{
    hkClass_ctor(hknpBridgeConstraintAtomClass_f, "hknpBridgeConstraintAtom", hkpConstraintAtomClass, 24, 0, 0, 0, 0, hknpBridgeConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b110f0

// @f4 0x142b11150
// `dynamic initializer for 'hknpMalleableConstraintDataClass''   hknpbridgeconstraintatomreflection.cpp:118
namespace f4m_142b11160 {
struct ReflectionClass;
struct ReflectionMember;

extern ReflectionClass hknpMalleableConstraintDataClass_f;
extern const ReflectionClass hkpWrappedConstraintDataClass;
extern const ReflectionMember hknpMalleableConstraintDataClass_Members[];

void hkClass_ctor(ReflectionClass* type, const char* name,
    const ReflectionClass* base, int32_t objectSize,
    const void* interfaces, int32_t interfaceCount,
    const void* enums, int32_t enumCount,
    const ReflectionMember* members, int32_t memberCount,
    const void* defaults, const void* attributes,
    uint32_t flags, int32_t version);

void init_hknpMalleableConstraintDataClass()
{
    hkClass_ctor(&hknpMalleableConstraintDataClass_f, "hknpMalleableConstraintData",
        &hkpWrappedConstraintDataClass, 0x40, 0, 0, 0, 0, hknpMalleableConstraintDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11160

// @f4 0x142b111c0
// `dynamic initializer for 'hknpMalleableConstraintDataTypeInfo''   hknpbridgeconstraintatomreflection.cpp:160
namespace f4m_142b111d0 {
extern const char* hknpMalleableConstraintDataTypeInfo_f;
extern const char* DAT_146574eb8;
extern void* DAT_146574ec0;
extern void* DAT_146574ec8;
extern void* DAT_146574ed0;
extern unsigned __int64 DAT_146574ed8;
void* getVtablehknpMalleableConstraintData_f();
void finishLoadedObjecthknpMalleableConstraintData_f(void* apObject);
void cleanupLoadedObjecthknpMalleableConstraintData_f(void* apObject);

void init_hknpMalleableConstraintDataTypeInfo()
{
	void* pType = getVtablehknpMalleableConstraintData_f();
	hknpMalleableConstraintDataTypeInfo_f = "hknpMalleableConstraintData";
	DAT_146574eb8 = "!hknpMalleableConstraintData";
	DAT_146574ec0 = finishLoadedObjecthknpMalleableConstraintData_f;
	DAT_146574ec8 = cleanupLoadedObjecthknpMalleableConstraintData_f;
	DAT_146574ed0 = pType;
	DAT_146574ed8 = 0x40;
}
}   // namespace f4m_142b111d0
