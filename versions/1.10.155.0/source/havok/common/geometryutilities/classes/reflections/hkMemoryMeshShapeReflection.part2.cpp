#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b06020
// `dynamic initializer for 'hkMemoryMeshShape_SectionClass_Members''   hkmemorymeshshapereflection.cpp:49
namespace f4m_142b06030 {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t DAT_14385cc58;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t DAT_14385cca8;

// src: REASONED; Copies two static values in order.
void init_hkMemoryMeshShape_SectionClass_Members() {
    DAT_14385cc58 = hkMeshSectionPrimitiveTypeEnum;
    DAT_14385cca8 = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace f4m_142b06030
