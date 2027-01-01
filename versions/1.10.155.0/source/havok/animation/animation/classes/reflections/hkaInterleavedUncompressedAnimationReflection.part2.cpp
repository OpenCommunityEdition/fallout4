#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e131b0
// finishLoadedObjecthkaInterleavedUncompressedAnimation   hkainterleaveduncompressedanimationreflection.cpp:70
namespace f4m_141e131c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98938;

void finishLoadedObjecthkaInterleavedUncompressedAnimation_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98938;
    }
}
}   // namespace f4m_141e131c0

// @f4 0x141e131d0
// cleanupLoadedObjecthkaInterleavedUncompressedAnimation   hkainterleaveduncompressedanimationreflection.cpp:76
namespace f4m_141e131e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaInterleavedUncompressedAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e131e0

// @f4 0x141e131e0
// getVtablehkaInterleavedUncompressedAnimation   hkainterleaveduncompressedanimationreflection.cpp:80
namespace f4m_141e131f0 {
extern unsigned char DAT_142e98938[];

void* getVtablehkaInterleavedUncompressedAnimation_f()
{
    return DAT_142e98938;
}
}   // namespace f4m_141e131f0

// @f4 0x142b14110
// `dynamic initializer for 'hkaInterleavedUncompressedAnimationClass''   hkainterleaveduncompressedanimationreflection.cpp:60
namespace f4m_142b14120 {
extern unsigned char hkaInterleavedUncompressedAnimationClass_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaInterleavedUncompressedAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaInterleavedUncompressedAnimationClass()
{
    hkClass_ctor(hkaInterleavedUncompressedAnimationClass_f, "hkaInterleavedUncompressedAnimation", hkaAnimationClass, 88, 0, 0, 0, 0, hkaInterleavedUncompressedAnimationClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b14120

// @f4 0x142b14180
// `dynamic initializer for 'hkaInterleavedUncompressedAnimationTypeInfo''   hkainterleaveduncompressedanimationreflection.cpp:102
namespace f4m_142b14190 {
extern const void* hkaInterleavedUncompressedAnimationTypeInfo_f;
extern const void* DAT_146576ed8;
extern void (*DAT_146576ee0)();
extern void (*DAT_146576ee8)();
extern void* DAT_146576ef0;
extern unsigned __int64 DAT_146576ef8;
extern char DAT_142dddb70[];
extern char DAT_142e989e0[];
void* getVtablehkaInterleavedUncompressedAnimation_f();
void finishLoadedObjecthkaInterleavedUncompressedAnimation_f();
void cleanupLoadedObjecthkaInterleavedUncompressedAnimation_f();

void init_hkaInterleavedUncompressedAnimationTypeInfo()
{
	void* pResult = getVtablehkaInterleavedUncompressedAnimation_f();
	hkaInterleavedUncompressedAnimationTypeInfo_f = DAT_142dddb70;
	DAT_146576ed8 = DAT_142e989e0;
	DAT_146576ee0 = finishLoadedObjecthkaInterleavedUncompressedAnimation_f;
	DAT_146576ee8 = cleanupLoadedObjecthkaInterleavedUncompressedAnimation_f;
	DAT_146576ef0 = pResult;
	DAT_146576ef8 = 0x58;
}
}   // namespace f4m_142b14190
