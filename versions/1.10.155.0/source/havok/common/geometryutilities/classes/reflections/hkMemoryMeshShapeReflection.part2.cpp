#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b05f60
// `dynamic initializer for 'hkMemoryMeshShapeSectionClass''   hkmemorymeshshapereflection.cpp:70
namespace f4m_142b05f70 {
extern unsigned char hkMemoryMeshShape_SectionClass_Members_f[];
extern unsigned char hkMemoryMeshShapeSectionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshShapeSectionClass()
{
    hkClass_ctor(hkMemoryMeshShapeSectionClass_f, "hkMemoryMeshShapeSection", 0, 56, 0, 0, 0, 0, hkMemoryMeshShape_SectionClass_Members_f, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b05f70
