#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142afa990
// `dynamic initializer for 'hkbCompiledExpressionSet_TokenClass_Members''   hkbcompiledexpressionsetreflection.cpp:115
namespace f4m_142afa9a0 {
extern uint64_t hkbCompiledExpressionSetTokenTokenTypeEnum;
extern uint64_t DAT_143856c08;
extern uint64_t hkbCompiledExpressionSetTokenOperatorEnum;
extern uint64_t DAT_143856c30;

// src: REASONED; Copies two static values in order.
void init_hkbCompiledExpressionSet_TokenClass_Members() {
    DAT_143856c08 = hkbCompiledExpressionSetTokenTokenTypeEnum;
    DAT_143856c30 = hkbCompiledExpressionSetTokenOperatorEnum;
}
}   // namespace f4m_142afa9a0
