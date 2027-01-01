#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x142aea5e0
// `dynamic initializer for 'hkxVertexDescriptionElementDeclClass''   hkxvertexdescriptionreflection.cpp:99
namespace f4m_142aea5f0 {
extern unsigned char hkxVertexDescription_ElementDeclClass_Members_f[];
extern unsigned char hkxVertexDescriptionElementDeclClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexDescriptionElementDeclClass()
{
    hkClass_ctor(hkxVertexDescriptionElementDeclClass_f, "hkxVertexDescriptionElementDecl", 0, 24, 0, 0, 0, 0, hkxVertexDescription_ElementDeclClass_Members_f, 6, 0, 0, 0, 4);
}
}   // namespace f4m_142aea5f0
