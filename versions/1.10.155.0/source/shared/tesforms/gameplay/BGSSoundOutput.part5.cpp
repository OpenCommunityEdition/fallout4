#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include <string.h>
#include <utility>
#include <stdlib.h>

// @f4 0x1404c0bf0
// TESFile::GetChunkFormID<BGSAudioEffectChain>   tesfile.h:600
namespace f4m_1404c0c00 {
uint64_t TESFile_GetChunkData_2(uint64_t, uint64_t, uint32_t);

uint64_t TESFile_GetChunkFormID(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = TESFile_GetChunkData_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1), 4);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint32_t value3 = outputValue1;
        *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(value3);
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_1404c0c00
