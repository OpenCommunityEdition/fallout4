#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e139e0
// cleanupLoadedObjecthkaQuantizedAnimationTrackCompressionParams   hkaquantizedanimationreflection.cpp:73
namespace f4m_141e139f0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkaQuantizedAnimationTrackCompressionParams_f() {
}
}   // namespace f4m_141e139f0

// @f4 0x141e139f0
// finishLoadedObjecthkaQuantizedAnimation   hkaquantizedanimationreflection.cpp:123
namespace f4m_141e13a00 {
extern void* DAT_142e999f8;

void hkaQuantizedAnimation_handleEndian(void* object);

void finishLoadedObjecthkaQuantizedAnimation_f(void* object, int flags)
{
    if (!object)
        return;

    *(void**)object = &DAT_142e999f8;

    if (flags != 0)
        hkaQuantizedAnimation_handleEndian(object);
}
}   // namespace f4m_141e13a00

// @f4 0x141e13a10
// cleanupLoadedObjecthkaQuantizedAnimation   hkaquantizedanimationreflection.cpp:129
namespace f4m_141e13a20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaQuantizedAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13a20

// @f4 0x141e13a20
// getVtablehkaQuantizedAnimation   hkaquantizedanimationreflection.cpp:133
namespace f4m_141e13a30 {
extern unsigned char DAT_142e999f8[];

void* getVtablehkaQuantizedAnimation_f()
{
    return DAT_142e999f8;
}
}   // namespace f4m_141e13a30

// @f4 0x141e13a30
// hkaQuantizedAnimation::hkaQuantizedAnimation   hkaquantizedanimation.h:300
namespace f4m_141e13a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e999f8[];
void hkaQuantizedAnimation_handleEndian(Object*, int);

void* hkaQuantizedAnimation_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e999f8;
    if (apArg2 != 0)
    {
        hkaQuantizedAnimation_handleEndian(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141e13a40

// @f4 0x142b144c0
// `dynamic initializer for 'hkaQuantizedAnimationClass''   hkaquantizedanimationreflection.cpp:113
namespace f4m_142b144d0 {
extern unsigned char hkaQuantizedAnimation_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaQuantizedAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaQuantizedAnimationClass()
{
    hkClass_ctor(hkaQuantizedAnimationClass_f, "hkaQuantizedAnimation", hkaAnimationClass, 88, 0, 0, 0, 0, hkaQuantizedAnimation_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b144d0

// @f4 0x142b14530
// `dynamic initializer for 'hkaQuantizedAnimationTrackCompressionParamsClass''   hkaquantizedanimationreflection.cpp:63
namespace f4m_142b14540 {
extern unsigned char hkaQuantizedAnimation_TrackCompressionParamsClass_Members[];
extern unsigned char hkaQuantizedAnimationTrackCompressionParamsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaQuantizedAnimationTrackCompressionParamsClass()
{
    hkClass_ctor(hkaQuantizedAnimationTrackCompressionParamsClass_f, "hkaQuantizedAnimationTrackCompressionParams", 0, 16, 0, 0, 0, 0, hkaQuantizedAnimation_TrackCompressionParamsClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b14540

// @f4 0x142b14590
// `dynamic initializer for 'hkaQuantizedAnimationTypeInfo''   hkaquantizedanimationreflection.cpp:155
namespace f4m_142b145a0 {
extern const void* hkaQuantizedAnimationTypeInfo_f;
extern const void* DAT_146577178;
extern void (*DAT_146577180)();
extern void (*DAT_146577188)();
extern void* DAT_146577190;
extern unsigned __int64 DAT_146577198;
extern char DAT_142e99b00[];
extern char DAT_142e99b18[];
void* getVtablehkaQuantizedAnimation_f();
void finishLoadedObjecthkaQuantizedAnimation_f();
void cleanupLoadedObjecthkaQuantizedAnimation_f();

void init_hkaQuantizedAnimationTypeInfo()
{
	void* pResult = getVtablehkaQuantizedAnimation_f();
	hkaQuantizedAnimationTypeInfo_f = DAT_142e99b00;
	DAT_146577178 = DAT_142e99b18;
	DAT_146577180 = finishLoadedObjecthkaQuantizedAnimation_f;
	DAT_146577188 = cleanupLoadedObjecthkaQuantizedAnimation_f;
	DAT_146577190 = pResult;
	DAT_146577198 = 0x58;
}
}   // namespace f4m_142b145a0
