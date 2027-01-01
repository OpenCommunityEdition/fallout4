#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142afa8c0
// `dynamic initializer for 'hkbCompiledExpressionSetTokenClass''   hkbcompiledexpressionsetreflection.cpp:132
namespace f4m_142afa8d0 {
extern unsigned char hkbCompiledExpressionSetTokenEnums[];
extern unsigned char hkbCompiledExpressionSet_TokenClass_Members_f[];
extern unsigned char hkbCompiledExpressionSetTokenClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCompiledExpressionSetTokenClass()
{
    hkClass_ctor(hkbCompiledExpressionSetTokenClass_f, "hkbCompiledExpressionSetToken", 0, 8, 0, 0, hkbCompiledExpressionSetTokenEnums, 2, hkbCompiledExpressionSet_TokenClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afa8d0
