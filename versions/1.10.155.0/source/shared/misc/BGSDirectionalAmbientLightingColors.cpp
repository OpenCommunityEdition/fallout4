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

// @f4 0x14018b4e0
// BGSDirectionalAmbientLightingColors::Load   bgsdirectionalambientlightingcolors.cpp:28
namespace f4m_14018b4f0 {
void TESFile_GetChunkData(void*, void*, int);

void BGSDirectionalAmbientLightingColors_Load(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData(apArg2, apArg1, 0x20);
}
}   // namespace f4m_14018b4f0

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

// @f4 0x14018b530
// BGSDirectionalAmbientLightingColors::Compare   bgsdirectionalambientlightingcolors.cpp:48
namespace f4m_14018b540 {
extern "C" {
    int32_t memcmp(const void* param1, const void* param2, size_t param3);
}

bool BGSDirectionalAmbientLightingColors_Compare(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = memcmp(param_rdi, param_rsi, compare_size);
    
    return (result != 0);
}
}   // namespace f4m_14018b540
