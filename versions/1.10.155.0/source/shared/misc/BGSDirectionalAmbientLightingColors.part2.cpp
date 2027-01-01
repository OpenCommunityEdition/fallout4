#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"

// @f4 0x14018b4b0
// BGSDirectionalAmbientLightingColors::BGSDirectionalAmbientLightingColors   bgsdirectionalambientlightingcolors.cpp:17
namespace f4m_14018b4c0 {
uint64_t * BGSDirectionalAmbientLightingColors_ctor(uint64_t *argument1)



{

  *argument1 = 0xffffff00ffffff;

  argument1[1] = 0xffffff00ffffff;

  argument1[2] = 0xffffff00ffffff;

  *(uint32_t *)(argument1 + 3) = 0;

  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x3f800000;

  return argument1;

}
}   // namespace f4m_14018b4c0

// @f4 0x14018b500
// BGSDirectionalAmbientLightingColors::Copy   bgsdirectionalambientlightingcolors.cpp:42
namespace f4m_14018b510 {
struct Record_14018b510
{
    void* first;        // 0x00
    void* second;       // 0x08
    void* third;        // 0x10
    uint32_t value;     // 0x18
};

// Copies the record.
void BGSDirectionalAmbientLightingColors_Copy(Record_14018b510* destination, const Record_14018b510* source)
{
    destination->first = source->first;
    destination->second = source->second;
    destination->third = source->third;
    destination->value = source->value;
}
}   // namespace f4m_14018b510
