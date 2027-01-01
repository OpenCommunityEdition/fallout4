#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13950
// cleanupLoadedObjecthkaPredictiveCompressedAnimationTrackCompressionParams   hkapredictivecompressedanimationreflection.cpp:121
namespace f4m_141e13960 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkaPredictiveCompressedAnimationTrackCompressionParams_f() {
}
}   // namespace f4m_141e13960

// @f4 0x141e13980
// cleanupLoadedObjecthkaPredictiveCompressedAnimation   hkapredictivecompressedanimationreflection.cpp:185
namespace f4m_141e13990 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaPredictiveCompressedAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13990

// @f4 0x141e13990
// getVtablehkaPredictiveCompressedAnimation   hkapredictivecompressedanimationreflection.cpp:189
namespace f4m_141e139a0 {
void hkaPredictiveCompressedAnimation_ctor(void* out, int value);

void* getVtablehkaPredictiveCompressedAnimation_f()
{
    uint8_t buffer[0xb8];
    hkaPredictiveCompressedAnimation_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141e139a0

// @f4 0x142b14380
// `dynamic initializer for 'hkaPredictiveCompressedAnimationClass''   hkapredictivecompressedanimationreflection.cpp:169
namespace f4m_142b14390 {
extern unsigned char hkaPredictiveCompressedAnimation_Members[];
extern unsigned char hkaPredictiveCompressedAnimationEnums[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaPredictiveCompressedAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaPredictiveCompressedAnimationClass()
{
    hkClass_ctor(hkaPredictiveCompressedAnimationClass_f, "hkaPredictiveCompressedAnimation", hkaAnimationClass, 192, 0, 0, hkaPredictiveCompressedAnimationEnums, 3, hkaPredictiveCompressedAnimation_Members, 11, 0, 0, 0, 1);
}
}   // namespace f4m_142b14390

// @f4 0x142b14400
// `dynamic initializer for 'hkaPredictiveCompressedAnimationTrackCompressionParamsClass''   hkapredictivecompressedanimationreflection.cpp:111
namespace f4m_142b14410 {
extern unsigned char hkaPredictiveCompressedAnimation_TrackCompressionParamsClass_Members[];
extern unsigned char hkaPredictiveCompressedAnimationTrackCompressionParamsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaPredictiveCompressedAnimationTrackCompressionParamsClass()
{
    hkClass_ctor(hkaPredictiveCompressedAnimationTrackCompressionParamsClass_f, "hkaPredictiveCompressedAnimationTrackCompressionParams", 0, 32, 0, 0, 0, 0, hkaPredictiveCompressedAnimation_TrackCompressionParamsClass_Members, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142b14410

// @f4 0x142b14460
// `dynamic initializer for 'hkaPredictiveCompressedAnimationTypeInfo''   hkapredictivecompressedanimationreflection.cpp:211
namespace f4m_142b14470 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkaPredictiveCompressedAnimationTypeInfo_f;
void finishLoadedObjecthkaPredictiveCompressedAnimation(void* object, int finishing);
void cleanupLoadedObjecthkaPredictiveCompressedAnimation_f(void* object);
const void* getVtablehkaPredictiveCompressedAnimation_f();

void init_hkaPredictiveCompressedAnimationTypeInfo()
{
    const void* animationVtable = getVtablehkaPredictiveCompressedAnimation_f();
    hkaPredictiveCompressedAnimationTypeInfo_f.name = "hkaPredictiveCompressedAnimation";
    hkaPredictiveCompressedAnimationTypeInfo_f.scopedName = "!hkaPredictiveCompressedAnimation";
    hkaPredictiveCompressedAnimationTypeInfo_f.finish = finishLoadedObjecthkaPredictiveCompressedAnimation;
    hkaPredictiveCompressedAnimationTypeInfo_f.cleanup = cleanupLoadedObjecthkaPredictiveCompressedAnimation_f;
    hkaPredictiveCompressedAnimationTypeInfo_f.vtable = animationVtable;
    hkaPredictiveCompressedAnimationTypeInfo_f.objectSize = 0xc0;
}
}   // namespace f4m_142b14470
