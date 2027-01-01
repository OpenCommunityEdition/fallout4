#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba890
// finishLoadedObjecthkaSkeletonMapper   hkaskeletonmapperreflection.cpp:83
namespace f4m_1418ba8a0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkaSkeletonMapperData_ctor(uint64_t);

extern unsigned char DAT_142dcc230[];

void finishLoadedObjecthkaSkeletonMapper_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142dcc230);
        hkaSkeletonMapperData_ctor((arg1 + 16));
    }
}
}   // namespace f4m_1418ba8a0

// @f4 0x1418ba8c0
// cleanupLoadedObjecthkaSkeletonMapper   hkaskeletonmapperreflection.cpp:89
namespace f4m_1418ba8d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaSkeletonMapper_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418ba8d0

// @f4 0x1418ba8d0
// getVtablehkaSkeletonMapper   hkaskeletonmapperreflection.cpp:93
namespace f4m_1418ba8e0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkaSkeletonMapper
{
    void* m_vtable;
    __int64 m_pad;
    unsigned __int64 m_base[21];
};

extern "C" char DAT_142dcc230;
extern "C" void hkaSkeletonMapperData_ctor(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1418ba8e0
void* getVtablehkaSkeletonMapper()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkaSkeletonMapper u;
    u.m_vtable = &DAT_142dcc230;
    hkaSkeletonMapperData_ctor(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_1418ba8e0

// @f4 0x142ae2400
// `dynamic initializer for 'hkaSkeletonMapperClass''   hkaskeletonmapperreflection.cpp:73
namespace f4m_142ae2410 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hkaSkeletonMapperClass_f;
extern const HkClass hkReferencedObjectClass_f;
extern const HkClassEnum hkaSkeletonMapperEnums;
extern const HkClassMember hkaSkeletonMapperClass_Members;

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkaSkeletonMapperClass()
{
    hkClass_ctor(&hkaSkeletonMapperClass_f, "hkaSkeletonMapper", &hkReferencedObjectClass_f, 0xc0,
                  0, 0, &hkaSkeletonMapperEnums, 1, &hkaSkeletonMapperClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2410

// @f4 0x142ae2470
// `dynamic initializer for 'hkaSkeletonMapperTypeInfo''   hkaskeletonmapperreflection.cpp:115
namespace f4m_142ae2480 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaSkeletonMapper_f();

extern unsigned char finishLoadedObjecthkaSkeletonMapper_2[];
extern unsigned char cleanupLoadedObjecthkaSkeletonMapper_2[];
extern const char* hkaSkeletonMapperTypeInfo_f;
extern const char* DAT_145b07448;
extern void* DAT_145b07450;
extern void* DAT_145b07458;
extern void* DAT_145b07460;
extern uint64_t DAT_145b07468;

void init_hkaSkeletonMapperTypeInfo()
{
    void* parent = getVtablehkaSkeletonMapper_f();
    DAT_145b07468 = 0xc0;
    hkaSkeletonMapperTypeInfo_f = "hkaSkeletonMapper";
    DAT_145b07448 = "!hkaSkeletonMapper";
    DAT_145b07450 = finishLoadedObjecthkaSkeletonMapper_2;
    DAT_145b07458 = cleanupLoadedObjecthkaSkeletonMapper_2;
    DAT_145b07460 = parent;
}
}   // namespace f4m_142ae2480
