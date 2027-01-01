#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a150
// hclRuntimeConversionInfo::staticClass   hclruntimeconversioninforeflection.cpp:183
namespace f4m_141e0a160 {
extern unsigned char hclRuntimeConversionInfoClass_f[];

void* hclRuntimeConversionInfo_staticClass()
{
    return hclRuntimeConversionInfoClass_f;
}
}   // namespace f4m_141e0a160

// @f4 0x141e0a160
// hclRuntimeConversionInfo::SlotConversion::staticClass   hclruntimeconversioninforeflection.cpp:87
namespace f4m_141e0a170 {
extern unsigned char hclRuntimeConversionInfoSlotConversionClass_f[];

void* hclRuntimeConversionInfo_SlotConversion_staticClass()
{
    return hclRuntimeConversionInfoSlotConversionClass_f;
}
}   // namespace f4m_141e0a170

// @f4 0x141e0a170
// hclRuntimeConversionInfo::ElementConversion::staticClass   hclruntimeconversioninforeflection.cpp:134
namespace f4m_141e0a180 {
extern unsigned char hclRuntimeConversionInfoElementConversionClass_f[];

void* hclRuntimeConversionInfo_ElementConversion_staticClass()
{
    return hclRuntimeConversionInfoElementConversionClass_f;
}
}   // namespace f4m_141e0a180

// @f4 0x141e0a180
// cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion   hclruntimeconversioninforeflection.cpp:94
namespace f4m_141e0a190 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion_f() {
}
}   // namespace f4m_141e0a190

// @f4 0x141e0a190
// cleanupLoadedObjecthclRuntimeConversionInfoElementConversion   hclruntimeconversioninforeflection.cpp:141
namespace f4m_141e0a1a0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfoElementConversion_f() {
}
}   // namespace f4m_141e0a1a0

// @f4 0x141e0a1a0
// cleanupLoadedObjecthclRuntimeConversionInfo   hclruntimeconversioninforeflection.cpp:190
namespace f4m_141e0a1b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfo_f() {
}
}   // namespace f4m_141e0a1b0

// @f4 0x142b13000
// `dynamic initializer for 'hclRuntimeConversionInfoClass''   hclruntimeconversioninforeflection.cpp:180
namespace f4m_142b13010 {
extern unsigned char hclRuntimeConversionInfoEnums[];
extern unsigned char hclRuntimeConversionInfoClass_Members[];
extern unsigned char hclRuntimeConversionInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoClass()
{
    hkClass_ctor(hclRuntimeConversionInfoClass_f, "hclRuntimeConversionInfo", 0, 42, 0, 0, hclRuntimeConversionInfoEnums, 1, hclRuntimeConversionInfoClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b13010

// @f4 0x142b13070
// `dynamic initializer for 'hclRuntimeConversionInfoElementConversionClass''   hclruntimeconversioninforeflection.cpp:131
namespace f4m_142b13080 {
extern unsigned char hclRuntimeConversionInfo_ElementConversionClass_Members_f[];
extern unsigned char hclRuntimeConversionInfoElementConversionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoElementConversionClass()
{
    hkClass_ctor(hclRuntimeConversionInfoElementConversionClass_f, "hclRuntimeConversionInfoElementConversion", 0, 3, 0, 0, 0, 0, hclRuntimeConversionInfo_ElementConversionClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b13080

// @f4 0x142b130d0
// `dynamic initializer for 'hclRuntimeConversionInfoSlotConversionClass''   hclruntimeconversioninforeflection.cpp:84
namespace f4m_142b130e0 {
extern unsigned char hclRuntimeConversionInfo_SlotConversionClass_Members[];
extern unsigned char hclRuntimeConversionInfoSlotConversionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoSlotConversionClass()
{
    hkClass_ctor(hclRuntimeConversionInfoSlotConversionClass_f, "hclRuntimeConversionInfoSlotConversion", 0, 7, 0, 0, 0, 0, hclRuntimeConversionInfo_SlotConversionClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b130e0

// @f4 0x142b13130
// `dynamic initializer for 'hclRuntimeConversionInfo_ElementConversionClass_Members''   hclruntimeconversioninforeflection.cpp:115
namespace f4m_142b13140 {
extern uint64_t hclRuntimeConversionInfoVectorConversionEnum;
extern uint64_t DAT_143862a80;

void init_hclRuntimeConversionInfo_ElementConversionClass_Members()
{
    DAT_143862a80 = hclRuntimeConversionInfoVectorConversionEnum;
}
}   // namespace f4m_142b13140
