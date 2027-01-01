#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aaa040
// hkDisplaySemiCircle::hkDisplaySemiCircle   hkdisplaysemicircle.cpp:35
namespace f4m_141aaa050 {
// src: PC_PDB_2019 0x141aaa050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142dd50d8[];
extern char DAT_142e06610[];

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

class hkDisplaySemiCircle
{
public:
    hkDisplaySemiCircle();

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
    struct { __m128 unk00; } m_normal;   // 70 hkVector4f
    struct { __m128 unk00; } m_perp;   // 80 hkVector4f
    struct { __m128 unk00; } m_center;   // 90 hkVector4f
    float m_thetaMin;   // A0
    float m_thetaMax;   // A4
    float m_radius;   // A8
    int m_numSegments;   // AC
};

hkDisplaySemiCircle::hkDisplaySemiCircle()
{
    unk08 = (uint32_t)0xffff0001;
    unk60 = (uint32_t)0x5;
    unk10 = 0;
    ((void**)this)[0] = (void*)DAT_142dd50d8;
    unk20 = DAT_143828620;
    unk30 = DAT_143828630;
    unk40 = DAT_143828640;
    unk50 = _mm_setzero_ps();
    m_normal.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)DAT_142e06610;
    m_thetaMin = 0.0f;
    m_thetaMax = 0.0f;
    m_radius = 0.0f;
    m_numSegments = 0;
    m_center.unk00 = _mm_setzero_ps();
    m_perp.unk00 = _mm_setzero_ps();
}
}   // namespace f4m_141aaa050

// @f4 0x141aaa0c0
// hkDisplaySemiCircle::buildGeometry   hkdisplaysemicircle.cpp:75
namespace f4m_141aaa0d0 {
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
    char pad_18[0x78];
};

struct hkDisplaySemiCircle : public hkDisplayGeometry {
    hkVector4f m_center;
    int pad_a0[3];
    int m_numSegments;

protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& points);
public:
    void buildGeometry();
};

void hkDisplaySemiCircle::buildGeometry() {
    m_geometry = new hkGeometry();
    generatePoints(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_center);

    int centerIdx = m_geometry->m_vertices.getSize() - 1;
    m_geometry->m_triangles.setSize(m_numSegments);

    for (int i = 0; i < m_numSegments; ++i) {
        hkGeometry::Triangle& t = m_geometry->m_triangles[i];
        t.m_a = centerIdx;
        t.m_b = i + 1;
        t.m_c = i;
        t.m_material = -1;
    }
}
}   // namespace f4m_141aaa0d0
