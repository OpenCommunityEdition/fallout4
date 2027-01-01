#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a5e6f0
// finishLoadedObjecthknpMotionProperties   hknpmotionpropertiesreflection.cpp:152
namespace f4m_141a5e700 {
void hknpMotionProperties_ctor(void* object);

void finishLoadedObjecthknpMotionProperties_f(void* object)
{
    if (object != 0)
        hknpMotionProperties_ctor(object);
}
}   // namespace f4m_141a5e700

// @f4 0x141a5e710
// cleanupLoadedObjecthknpMotionProperties   hknpmotionpropertiesreflection.cpp:158
namespace f4m_141a5e720 {
void cleanupLoadedObjecthknpMotionProperties_f()
{
}
}   // namespace f4m_141a5e720

// @f4 0x141a5e720
// hknpMotionProperties::operator new   hknpmotionproperties.h:91
namespace f4m_141a5e730 {
// src: PC_PDB_2019 0x141a5e730  static void* hknpMotionProperties::operator new(unsigned __int64, void* p)
void* hknpMotionProperties_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a5e730

// @f4 0x142ae75e0
// `dynamic initializer for 'hknpMotionPropertiesClass''   hknpmotionpropertiesreflection.cpp:142
namespace f4m_142ae75f0 {
extern unsigned char hknpMotionPropertiesEnums[];
extern unsigned char hknpMotionProperties_Default[];
extern unsigned char hknpMotionPropertiesClass_Members_f[];
extern unsigned char hknpMotionPropertiesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpMotionPropertiesClass()
{
    hkClass_ctor(hknpMotionPropertiesClass_f, "hknpMotionProperties", 0, 64, 0, 0, hknpMotionPropertiesEnums, 3, hknpMotionPropertiesClass_Members_f, 20, hknpMotionProperties_Default, 0, 0, 3);
}
}   // namespace f4m_142ae75f0

// @f4 0x142ae7660
// `dynamic initializer for 'hknpMotionPropertiesClass_Members''   hknpmotionpropertiesreflection.cpp:84
namespace f4m_142ae7670 {
extern uint64_t hknpMotionPropertiesFlagsEnumEnum;
extern uint64_t DAT_14383dba8;

void init_hknpMotionPropertiesClass_Members()
{
    DAT_14383dba8 = hknpMotionPropertiesFlagsEnumEnum;
}
}   // namespace f4m_142ae7670
