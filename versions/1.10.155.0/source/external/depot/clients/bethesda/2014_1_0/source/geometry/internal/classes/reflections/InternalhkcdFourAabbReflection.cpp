#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee300
// finishLoadedObjecthkcdFourAabb   internalhkcdfouraabbreflection.cpp:98
namespace f4m_141dee310 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdFourAabb_f() {
}
}   // namespace f4m_141dee310

// @f4 0x141dee310
// cleanupLoadedObjecthkcdFourAabb   internalhkcdfouraabbreflection.cpp:104
namespace f4m_141dee320 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdFourAabb_f() {
}
}   // namespace f4m_141dee320

// @f4 0x141dee320
// hkcdFourAabb::operator new   hkcdfouraabb.h:18
namespace f4m_141dee330 {
// src: PC_PDB_2019 0x141dee330
class hkcdFourAabb {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdFourAabb::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee330

// @f4 0x142b046d0
// `dynamic initializer for 'hkcdFourAabbClass''   internalhkcdfouraabbreflection.cpp:88
namespace f4m_142b046e0 {
extern unsigned char hkcdFourAabbEnums[];
extern unsigned char hkcdFourAabbClass_Members[];
extern unsigned char hkcdFourAabbClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdFourAabbClass()
{
    hkClass_ctor(hkcdFourAabbClass_f, "hkcdFourAabb", 0, 96, 0, 0, hkcdFourAabbEnums, 1, hkcdFourAabbClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b046e0
