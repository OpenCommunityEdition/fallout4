#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include <string.h>
#include <utility>
#include <stdlib.h>

// @f4 0x1404c0210
// BGSSoundOutput::DynamicAttenuationCharacteristics::GetMaxDistance   bgssoundoutput.cpp:306
namespace f4m_1404c0220 {
extern float fAbsoluteMaxDistC_f;

float BGSSoundOutput_DynamicAttenuationCharacteristics_GetMaxDistance(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1f);
    if (!(value1 != 0)) {
        const float value2 = *reinterpret_cast<const float*>(arg1 + 0x14);
        return value2;
    }
    const float value2 = fAbsoluteMaxDistC_f;
    return value2;
}
}   // namespace f4m_1404c0220
