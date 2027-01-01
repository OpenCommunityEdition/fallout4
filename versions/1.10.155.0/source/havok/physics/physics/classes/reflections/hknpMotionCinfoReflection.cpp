#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a700
// finishLoadedObjecthknpMotionCinfo   hknpmotioncinforeflection.cpp:107
namespace f4m_141a6a710 {
void finishLoadedObjecthknpMotionCinfo_f()
{
}
}   // namespace f4m_141a6a710

// @f4 0x141a6a710
// cleanupLoadedObjecthknpMotionCinfo   hknpmotioncinforeflection.cpp:113
namespace f4m_141a6a720 {
void cleanupLoadedObjecthknpMotionCinfo_f()
{
}
}   // namespace f4m_141a6a720

// @f4 0x141a6a720
// hknpMotionCinfo::hknpMotionCinfo   hknpmotioncinfo.h:31
namespace f4m_141a6a730 {
// src: PC_PDB_2019 0x141a6a730  
struct hknpMotionCinfo_ctor
{
    hknpMotionCinfo_ctor();
};

hknpMotionCinfo_ctor::hknpMotionCinfo_ctor()
{
}
}   // namespace f4m_141a6a730

// @f4 0x141a6a730
// hknpMotionCinfo::operator new   hknpmotioncinfo.h:24
namespace f4m_141a6a740 {
// src: PC_PDB_2019 0x141a6a740  static void* hknpMotionCinfo::operator new(unsigned __int64, void* p)
void* hknpMotionCinfo_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a6a740

// @f4 0x142ae84f0
// `dynamic initializer for 'hknpMotionCinfoClass''   hknpmotioncinforeflection.cpp:97
namespace f4m_142ae8500 {
extern unsigned char hknpMotionCinfoClass_Members[];
extern unsigned char hknpMotionCinfo_Default[];
extern unsigned char hknpMotionCinfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpMotionCinfoClass()
{
    hkClass_ctor(hknpMotionCinfoClass_f, "hknpMotionCinfo", 0, 112, 0, 0, 0, 0, hknpMotionCinfoClass_Members, 11, hknpMotionCinfo_Default, 0, 0, 1);
}
}   // namespace f4m_142ae8500
