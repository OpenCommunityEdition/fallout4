#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05ef0
// finishLoadedObjecthknpDisableCollisionFilter   hknpdisablecollisionfilterreflection.cpp:63
namespace f4m_141e05f00 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e902c8;

void finishLoadedObjecthknpDisableCollisionFilter_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e902c8;
    }
}
}   // namespace f4m_141e05f00

// @f4 0x141e05f10
// cleanupLoadedObjecthknpDisableCollisionFilter   hknpdisablecollisionfilterreflection.cpp:69
namespace f4m_141e05f20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDisableCollisionFilter_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05f20

// @f4 0x141e05f20
// getVtablehknpDisableCollisionFilter   hknpdisablecollisionfilterreflection.cpp:73
namespace f4m_141e05f30 {
extern unsigned char DAT_142e902c8[];

void* getVtablehknpDisableCollisionFilter_f()
{
    return DAT_142e902c8;
}
}   // namespace f4m_141e05f30

// @f4 0x141e05f30
// hknpDisableCollisionFilter::hknpDisableCollisionFilter   hknpdisablecollisionfilter.h:58
namespace f4m_141e05f40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e902c8[];

Object* hknpDisableCollisionFilter_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e902c8;
    return apArg1;
}
}   // namespace f4m_141e05f40

// @f4 0x142b10690
// `dynamic initializer for 'hknpDisableCollisionFilterClass''   hknpdisablecollisionfilterreflection.cpp:53
namespace f4m_142b106a0 {
extern unsigned char hknpDisableCollisionFilterClass_f[];
extern unsigned char hknpCollisionFilterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpDisableCollisionFilterClass()
{
    hkClass_ctor(hknpDisableCollisionFilterClass_f, "hknpDisableCollisionFilter", hknpCollisionFilterClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b106a0

// @f4 0x142b106f0
// `dynamic initializer for 'hknpDisableCollisionFilterTypeInfo''   hknpdisablecollisionfilterreflection.cpp:95
namespace f4m_142b10700 {
extern const char* hknpDisableCollisionFilterTypeInfo_f;
extern const char* DAT_146574708;
extern void* DAT_146574710;
extern void* DAT_146574718;
extern void* DAT_146574720;
extern unsigned __int64 DAT_146574728;
void* getVtablehknpDisableCollisionFilter_f();
void finishLoadedObjecthknpDisableCollisionFilter_f(void* apObject);
void cleanupLoadedObjecthknpDisableCollisionFilter_f(void* apObject);

void init_hknpDisableCollisionFilterTypeInfo()
{
	void* pType = getVtablehknpDisableCollisionFilter_f();
	hknpDisableCollisionFilterTypeInfo_f = "hknpDisableCollisionFilter";
	DAT_146574708 = "!hknpDisableCollisionFilter";
	DAT_146574710 = finishLoadedObjecthknpDisableCollisionFilter_f;
	DAT_146574718 = cleanupLoadedObjecthknpDisableCollisionFilter_f;
	DAT_146574720 = pType;
	DAT_146574728 = 0x18;
}
}   // namespace f4m_142b10700
