#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418baa20
// hknpRagdollData::staticClass   hknpragdollreflection.cpp:64
namespace f4m_1418baa30 {
extern unsigned char hknpRagdollDataClass_f[];

void* hknpRagdollData_staticClass()
{
    return hknpRagdollDataClass_f;
}
}   // namespace f4m_1418baa30

// @f4 0x1418baa30
// finishLoadedObjecthknpRagdollData   hknpragdollreflection.cpp:71
namespace f4m_1418baa40 {
void hknpRagdollData_ctor(void* object);

void finishLoadedObjecthknpRagdollData_f(void* object)
{
    if (object != 0)
        hknpRagdollData_ctor(object);
}
}   // namespace f4m_1418baa40

// @f4 0x1418baa50
// cleanupLoadedObjecthknpRagdollData   hknpragdollreflection.cpp:77
namespace f4m_1418baa60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpRagdollData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418baa60

// @f4 0x1418baa60
// getVtablehknpRagdollData   hknpragdollreflection.cpp:81
namespace f4m_1418baa70 {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int f = 0) : m_finishing(f) {}
    int m_finishing;
};

class hknpRagdollData
{
public:
    hknpRagdollData(hkFinishLoadedObjectFlag f);
    virtual void v0();
    char pad[0x80];
};

// src: PC_PDB_2019 0x1418baa70
const void* getVtablehknpRagdollData()
{
    hknpRagdollData u(hkFinishLoadedObjectFlag(0));
    return *(const void**)&u;
}
}   // namespace f4m_1418baa70

// @f4 0x142ae2690
// `dynamic initializer for 'hknpRagdollDataClass''   hknpragdollreflection.cpp:61
namespace f4m_142ae26a0 {
extern unsigned char hknpRagdollDataClass_Members[];
extern unsigned char hknpRagdollDataClass_f[];
extern unsigned char hknpPhysicsSystemDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpRagdollDataClass()
{
    hkClass_ctor(hknpRagdollDataClass_f, "hknpRagdollData", hknpPhysicsSystemDataClass, 144, 0, 0, 0, 0, hknpRagdollDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae26a0

// @f4 0x142ae2700
// `dynamic initializer for 'hknpRagdollDataTypeInfo''   hknpragdollreflection.cpp:103
namespace f4m_142ae2710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpRagdollData_f();
void finishLoadedObjecthknpRagdollData_f();
void cleanupLoadedObjecthknpRagdollData_f();

extern const char* hknpRagdollDataTypeInfo_f;
extern const char* DAT_145b075c8;
extern void (*DAT_145b075d0)();
extern void (*DAT_145b075d8)();
extern void* DAT_145b075e0;
extern uint64_t DAT_145b075e8;

void init_hknpRagdollDataTypeInfo()
{
    void* parent = getVtablehknpRagdollData_f();
    DAT_145b075e8 = 0x90;
    hknpRagdollDataTypeInfo_f = "hknpRagdollData";
    DAT_145b075c8 = "!hknpRagdollData";
    DAT_145b075d0 = finishLoadedObjecthknpRagdollData_f;
    DAT_145b075d8 = cleanupLoadedObjecthknpRagdollData_f;
    DAT_145b075e0 = parent;
}
}   // namespace f4m_142ae2710
