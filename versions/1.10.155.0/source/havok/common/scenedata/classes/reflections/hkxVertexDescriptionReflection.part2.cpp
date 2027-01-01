#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x142aea650
// `dynamic initializer for 'hkxVertexDescription_ElementDeclClass_Members''   hkxvertexdescriptionreflection.cpp:79
namespace f4m_142aea660 {
extern uint64_t hkxVertexDescriptionDataTypeEnum;
extern uint64_t DAT_143840c78;
extern uint64_t hkxVertexDescriptionDataUsageEnum;
extern uint64_t DAT_143840ca0;

// src: REASONED; Copies two static values in order.
void init_hkxVertexDescription_ElementDeclClass_Members() {
    DAT_143840c78 = hkxVertexDescriptionDataTypeEnum;
    DAT_143840ca0 = hkxVertexDescriptionDataUsageEnum;
}
}   // namespace f4m_142aea660
