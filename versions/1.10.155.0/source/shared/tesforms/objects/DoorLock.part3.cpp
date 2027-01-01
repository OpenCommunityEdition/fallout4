#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14030acb0
// ActorLockData::ActorLockData   doorlock.cpp:437
namespace f4m_14030acc0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    return fields;
}
}   // namespace f4m_14030acc0
