#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aa98b0
// hkDisplayCone::hkDisplayCone   hkdisplaycone.cpp:30
namespace f4m_141aa98c0 {
// src: PC_PDB_2019 0x141aa98c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142dd50d8[];
extern char DAT_142e065d8[];

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

class hkDisplayCone
{
public:
    hkDisplayCone();

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t unk60;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_startPos;   // 70 hkVector4f
    struct { __m128 unk00; } m_coneAxis;   // 80 hkVector4f
    int m_numSegments;   // 90
    float m_coneAngle;   // 94
    float m_coneHeight;   // 98
};

hkDisplayCone::hkDisplayCone()
{
    unk08 = (uint32_t)0xffff0001;
    unk60 = (uint32_t)0x4;
    unk10 = 0;
    ((void**)this)[0] = (void*)DAT_142dd50d8;
    unk20 = DAT_143828620;
    unk30 = DAT_143828630;
    unk40 = DAT_143828640;
    unk50 = _mm_setzero_ps();
    m_startPos.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)DAT_142e065d8;
    m_numSegments = 0;
    m_coneAngle = 0.0f;
    m_coneHeight = 0.0f;
    m_coneAxis.unk00 = _mm_setzero_ps();
}
}   // namespace f4m_141aa98c0

// @f4 0x141aa9930
// hkDisplayCone::setParameters   hkdisplaycone.cpp:42
namespace f4m_141aa9940 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 components;
};

struct hkDisplayCone
{
    uint8_t unknown000[0x70];
    hkVector4f unknown070;
    hkVector4f unknown080;
    int32_t unknown090;
    float unknown094;
    float unknown098;
};

void hkDisplayCone_setParameters(hkDisplayCone* object, float first, float second, int value,
                   const hkVector4f& firstVector, const hkVector4f& secondVector)
{
    object->unknown094 = first;
    object->unknown070.components = secondVector.components;
    object->unknown080.components = firstVector.components;
    object->unknown098 = second;
    object->unknown090 = value;
}
}   // namespace f4m_141aa9940

// @f4 0x141aa9970
// hkDisplayCone::buildGeometry   hkdisplaycone.cpp:84
namespace f4m_141aa9980 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkGeometry() {}
    virtual ~hkGeometry() {}

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkDisplayGeometry : public hkReferencedObject {
    hkGeometry* m_geometry;
    char pad_18[0x58];
};

class hkDisplayCone : public hkDisplayGeometry {
public:
    hkVector4f m_position;
    char pad_80[0x10];
    int m_numSegments;

protected:
    void generateConeVertices(hkArray<hkVector4f, hkContainerHeapAllocator>& verts);

public:
    void buildGeometry();
};

void hkDisplayCone::buildGeometry() {
    m_geometry = new hkGeometry();
    generateConeVertices(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_position);
    m_geometry->m_triangles.setSize(m_numSegments);

    int i = 0;
    for (; i < m_numSegments - 1; ++i) {
        hkGeometry::Triangle& t = m_geometry->m_triangles[i];
        t.m_a = m_numSegments;
        t.m_b = i + 1;
        t.m_c = i;
        t.m_material = -1;
    }

    hkGeometry::Triangle& last = m_geometry->m_triangles[i];
    last.m_a = m_numSegments;
    last.m_b = 0;
    last.m_c = i;
    last.m_material = -1;
}
}   // namespace f4m_141aa9980
