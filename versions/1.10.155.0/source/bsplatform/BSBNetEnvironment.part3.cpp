#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>

// @f4 0x1425b23a0
// BSPlatform::BSBNetEnvironment::SetToProduction   bsbnetenvironment.cpp:441
namespace f4m_1425b23b0 {
uint64_t BSStringT_Set(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_1438b0cf8;
extern uint64_t DAT_1438b0d00;
extern uint64_t DAT_1438b0d08;
extern uint64_t DAT_1438b0d10;
extern uint8_t DAT_1438b0ce3;
extern uint32_t DAT_1438b0d18;
extern uint8_t DAT_1438b0d1c;
extern uint8_t DAT_1438b0d1d;
extern uint64_t DAT_1438b0d20;
extern uint64_t DAT_1438b0d28;

uint64_t BSPlatform_BSBNetEnvironment_SetToProduction(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 7;
    const uint64_t value2 = DAT_1438b0cf8;
    const uint64_t value3 = DAT_1438b0d00;
    BSStringT_Set((arg1 + 8), (static_cast<uint8_t>(arg2) != 0) ? value3 : value2, 0);
    const uint64_t value5 = DAT_1438b0d08;
    BSStringT_Set(arg1 + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 6;
    const uint64_t value9 = DAT_1438b0d10;
    BSStringT_Set(arg1 + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x4c;
    const uint8_t value12 = DAT_1438b0ce3;
    *reinterpret_cast<uint8_t*>(arg1 + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = DAT_1438b0d18;
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value14;
    const uint8_t value16 = DAT_1438b0d1c;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = DAT_1438b0d1d;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = DAT_1438b0d20;
    BSStringT_Set(arg1 + 0x50, value20, 0);
    const uint64_t value22 = DAT_1438b0d28;
    return BSStringT_Set(arg1 + 0x60, value22, 0);
}
}   // namespace f4m_1425b23b0
