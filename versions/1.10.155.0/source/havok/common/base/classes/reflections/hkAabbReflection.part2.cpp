#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141994750
// cleanupLoadedObjecthkAabb   hkaabbreflection.cpp:66
namespace f4m_141994760 {
void cleanupLoadedObjecthkAabb_f()
{
}
}   // namespace f4m_141994760

// @f4 0x141994760
// cleanupLoadedObjecthkAabbUint32   hkaabbreflection.cpp:117
namespace f4m_141994770 {
void cleanupLoadedObjecthkAabbUint32_f()
{
}
}   // namespace f4m_141994770

// @f4 0x142ae3bc0
// `dynamic initializer for 'hkAabbClass''   hkaabbreflection.cpp:56
namespace f4m_142ae3bd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkAabbClass_Members[];
extern unsigned char hkAabbClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkAabbClass()
{
    hkClass_ctor(hkAabbClass_f, "hkAabb", 0, 32,
                  0, 0, 0, 0, hkAabbClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3bd0

// @f4 0x142ae3c20
// `dynamic initializer for 'hkAabbUint32Class''   hkaabbreflection.cpp:107
namespace f4m_142ae3c30 {
extern unsigned char hkAabbUint32Class_Members[];
extern unsigned char hkAabbUint32Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkAabbUint32Class()
{
    hkClass_ctor(hkAabbUint32Class_f, "hkAabbUint32", 0, 32, 0, 0, 0, 0, hkAabbUint32Class_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3c30
