#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8b40
// hkPackedVector3::staticClass   hkpackedvector3reflection.cpp:58
namespace f4m_141de8b50 {
extern unsigned char hkPackedVector3Class_f[];

void* hkPackedVector3_staticClass()
{
    return hkPackedVector3Class_f;
}
}   // namespace f4m_141de8b50

// @f4 0x141de8b50
// hkPackedVector8_3::staticClass   hkpackedvector3reflection.cpp:106
namespace f4m_141de8b60 {
extern unsigned char hkPackedVector8_3Class_f[];

void* hkPackedVector8_3_staticClass()
{
    return hkPackedVector8_3Class_f;
}
}   // namespace f4m_141de8b60

// @f4 0x141de8b60
// cleanupLoadedObjecthkPackedVector3   hkpackedvector3reflection.cpp:65
namespace f4m_141de8b70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkPackedVector3_f() {
}
}   // namespace f4m_141de8b70

// @f4 0x141de8b70
// cleanupLoadedObjecthkPackedVector8_3   hkpackedvector3reflection.cpp:113
namespace f4m_141de8b80 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkPackedVector8_3_f() {
}
}   // namespace f4m_141de8b80

// @f4 0x142b008a0
// `dynamic initializer for 'hkPackedVector3Class''   hkpackedvector3reflection.cpp:55
namespace f4m_142b008b0 {
extern unsigned char hkPackedVector3Class_Members[];
extern unsigned char hkPackedVector3Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkPackedVector3Class()
{
    hkClass_ctor(hkPackedVector3Class_f, "hkPackedVector3", 0, 8, 0, 0, 0, 0, hkPackedVector3Class_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b008b0

// @f4 0x142b00900
// `dynamic initializer for 'hkPackedVector8_3Class''   hkpackedvector3reflection.cpp:103
namespace f4m_142b00910 {
// Type descriptions filled in by the registration helper below.
extern uint8_t hkPackedVector8_3Class_f[];
extern uint8_t hkPackedVector8_3Class_Members[];

void hkClass_ctor(void* dst, const char* name, void* p2, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hkPackedVector8_3" string in the executable
void RegisterHavokPackedVector8_3()
{
    hkClass_ctor(&hkPackedVector8_3Class_f, "hkPackedVector8_3", 0, 4,
                  0, 0, 0, 0, &hkPackedVector8_3Class_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b00910
