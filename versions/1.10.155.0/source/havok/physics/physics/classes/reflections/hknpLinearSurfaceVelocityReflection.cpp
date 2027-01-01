#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e063a0
// hknpLinearSurfaceVelocity::staticClass   hknplinearsurfacevelocityreflection.cpp:81
namespace f4m_141e063b0 {
extern unsigned char hknpLinearSurfaceVelocityClass_f[];

void* hknpLinearSurfaceVelocity_staticClass()
{
    return hknpLinearSurfaceVelocityClass_f;
}
}   // namespace f4m_141e063b0

// @f4 0x141e063b0
// finishLoadedObjecthknpLinearSurfaceVelocity   hknplinearsurfacevelocityreflection.cpp:88
namespace f4m_141e063c0 {
extern uint8_t DAT_142dba678;

void finishLoadedObjecthknpLinearSurfaceVelocity_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dba678;
    }
}
}   // namespace f4m_141e063c0

// @f4 0x141e063d0
// cleanupLoadedObjecthknpLinearSurfaceVelocity   hknplinearsurfacevelocityreflection.cpp:94
namespace f4m_141e063e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpLinearSurfaceVelocity_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e063e0

// @f4 0x141e063e0
// getVtablehknpLinearSurfaceVelocity   hknplinearsurfacevelocityreflection.cpp:98
namespace f4m_141e063f0 {
extern unsigned char DAT_142dba678[];

void* getVtablehknpLinearSurfaceVelocity_f()
{
    return DAT_142dba678;
}
}   // namespace f4m_141e063f0

// @f4 0x141e063f0
// hknpLinearSurfaceVelocity::hknpLinearSurfaceVelocity   hknplinearsurfacevelocity.h:39
namespace f4m_141e06400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dba678[];

Object* hknpLinearSurfaceVelocity_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dba678;
    return apArg1;
}
}   // namespace f4m_141e06400

// @f4 0x141e06400
// hknpLinearSurfaceVelocity::operator new   hknplinearsurfacevelocity.h:29
namespace f4m_141e06410 {
// src: PC_PDB_2019 0x141e06410
class hknpLinearSurfaceVelocity {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpLinearSurfaceVelocity::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06410

// @f4 0x142b10ec0
// `dynamic initializer for 'hknpLinearSurfaceVelocityClass''   hknplinearsurfacevelocityreflection.cpp:78
namespace f4m_142b10ed0 {
extern unsigned char hknpLinearSurfaceVelocityEnums[];
extern unsigned char hknpLinearSurfaceVelocityClass_Members_f[];
extern unsigned char hknpSurfaceVelocityClass[];
extern unsigned char hknpLinearSurfaceVelocityClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpLinearSurfaceVelocityClass()
{
    hkClass_ctor(hknpLinearSurfaceVelocityClass_f, "hknpLinearSurfaceVelocity", hknpSurfaceVelocityClass, 64, 0, 0, hknpLinearSurfaceVelocityEnums, 1, hknpLinearSurfaceVelocityClass_Members_f, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b10ed0

// @f4 0x142b10f30
// `dynamic initializer for 'hknpLinearSurfaceVelocityClass_Members''   hknplinearsurfacevelocityreflection.cpp:57
namespace f4m_142b10f40 {
extern uint64_t hknpSurfaceVelocitySpaceEnum;
extern uint64_t DAT_143861c30;
extern uint64_t hknpLinearSurfaceVelocityProjectMethodEnum;
extern uint64_t DAT_143861c58;

// src: REASONED; Copies two static values in order.
void init_hknpLinearSurfaceVelocityClass_Members() {
    DAT_143861c30 = hknpSurfaceVelocitySpaceEnum;
    DAT_143861c58 = hknpLinearSurfaceVelocityProjectMethodEnum;
}
}   // namespace f4m_142b10f40

// @f4 0x142b10f50
// `dynamic initializer for 'hknpLinearSurfaceVelocityTypeInfo''   hknplinearsurfacevelocityreflection.cpp:120
namespace f4m_142b10f60 {
void finishLoadedObjecthknpLinearSurfaceVelocity_f(void* object);
void cleanupLoadedObjecthknpLinearSurfaceVelocity_f(void* object);
void* getVtablehknpLinearSurfaceVelocity_f();

struct TypeInfo_142b10f60
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b10f60 hknpLinearSurfaceVelocityTypeInfo_f;

// Registers the Havok type info for hknpLinearSurfaceVelocity (src: STRING "hknpLinearSurfaceVelocity").
void init_hknpLinearSurfaceVelocityTypeInfo()
{
    void* classInfo = getVtablehknpLinearSurfaceVelocity_f();
    hknpLinearSurfaceVelocityTypeInfo_f.name = "hknpLinearSurfaceVelocity";
    hknpLinearSurfaceVelocityTypeInfo_f.scopedName = "!hknpLinearSurfaceVelocity";
    hknpLinearSurfaceVelocityTypeInfo_f.finishLoaded = finishLoadedObjecthknpLinearSurfaceVelocity_f;
    hknpLinearSurfaceVelocityTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthknpLinearSurfaceVelocity_f;
    hknpLinearSurfaceVelocityTypeInfo_f.classInfo = classInfo;
    hknpLinearSurfaceVelocityTypeInfo_f.size = 0x40;
}
}   // namespace f4m_142b10f60
