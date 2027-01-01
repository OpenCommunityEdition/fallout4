#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13360
// finishLoadedObjecthkaLosslessCompressedAnimation   hkalosslessanimationreflection.cpp:93
namespace f4m_141e13370 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98d78;

void finishLoadedObjecthkaLosslessCompressedAnimation_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98d78;
    }
}
}   // namespace f4m_141e13370

// @f4 0x141e13380
// cleanupLoadedObjecthkaLosslessCompressedAnimation   hkalosslessanimationreflection.cpp:99
namespace f4m_141e13390 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaLosslessCompressedAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13390

// @f4 0x141e13390
// getVtablehkaLosslessCompressedAnimation   hkalosslessanimationreflection.cpp:103
namespace f4m_141e133a0 {
extern unsigned char DAT_142e98d78[];

void* getVtablehkaLosslessCompressedAnimation_f()
{
    return DAT_142e98d78;
}
}   // namespace f4m_141e133a0

// @f4 0x142b141e0
// `dynamic initializer for 'hkaLosslessCompressedAnimationClass''   hkalosslessanimationreflection.cpp:83
namespace f4m_142b141f0 {
extern unsigned char hkaLosslessCompressedAnimationEnums[];
extern unsigned char hkaLosslessCompressedAnimationClass_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaLosslessCompressedAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaLosslessCompressedAnimationClass()
{
    hkClass_ctor(hkaLosslessCompressedAnimationClass_f, "hkaLosslessCompressedAnimation", hkaAnimationClass, 224, 0, 0, hkaLosslessCompressedAnimationEnums, 1, hkaLosslessCompressedAnimationClass_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b141f0

// @f4 0x142b14250
// `dynamic initializer for 'hkaLosslessCompressedAnimationTypeInfo''   hkalosslessanimationreflection.cpp:125
namespace f4m_142b14260 {
extern const void* hkaLosslessCompressedAnimationTypeInfo_f;
extern const void* DAT_146576f58;
extern void (*DAT_146576f60)();
extern void (*DAT_146576f68)();
extern void* DAT_146576f70;
extern unsigned __int64 DAT_146576f78;
extern char DAT_142e98e20[];
extern char DAT_142e98e40[];
void* getVtablehkaLosslessCompressedAnimation_f();
void finishLoadedObjecthkaLosslessCompressedAnimation_f();
void cleanupLoadedObjecthkaLosslessCompressedAnimation_f();

void init_hkaLosslessCompressedAnimationTypeInfo()
{
	void* pResult = getVtablehkaLosslessCompressedAnimation_f();
	hkaLosslessCompressedAnimationTypeInfo_f = DAT_142e98e20;
	DAT_146576f58 = DAT_142e98e40;
	DAT_146576f60 = finishLoadedObjecthkaLosslessCompressedAnimation_f;
	DAT_146576f68 = cleanupLoadedObjecthkaLosslessCompressedAnimation_f;
	DAT_146576f70 = pResult;
	DAT_146576f78 = 0xe0;
}
}   // namespace f4m_142b14260
