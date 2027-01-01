#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1416e6ed0
// BShkFloatController::GetRawValue   bshkfloatcontroller.cpp:34
namespace f4m_1416e6ee0 {
struct FloatValueTable {
    uint8_t pad00[0x62];
    int16_t count;
    int16_t valuesOffset;
};

struct FloatValueContext {
    const FloatValueTable* table;
};

struct FloatController {
    uint8_t pad00[0x8];
    uint32_t valueIndex;
};

float BShkFloatController_GetRawValue(const FloatController* controller, const FloatValueContext* context) {
    const FloatValueTable* table = context->table;
    if (controller->valueIndex < static_cast<uint32_t>(table->count)) {
        const float* values = reinterpret_cast<const float*>(
            reinterpret_cast<const char*>(table) + table->valuesOffset);
        return values[controller->valueIndex];
    }
    return 0.0f;
}
}   // namespace f4m_1416e6ee0
