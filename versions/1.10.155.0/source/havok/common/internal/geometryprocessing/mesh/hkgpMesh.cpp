#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x141947110
// hkMath::quadSinCos   hkssemathfuncs.inl:1721
namespace f4m_141947120 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141947120
void quadSinCos_141947120(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace f4m_141947120

// @f4 0x141947290
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_1419472a0 {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_f;
extern const __m128 coeff4_f;
extern const __m128 coeff3_f;
extern const __m128 coeff2_f;
extern const __m128 coeff1_f;
extern const __m128 coeff0_f;

// src: PC_PDB_2019 0x1419472a0
__m128 hkMath_quadAsin(const __m128& xx)
{
    __m128 signMask = hkMath_hkSse_signMask;
    __m128 value = xx;
    __m128 absValue = _mm_andnot_ps(signMask, value);
    __m128 sign = _mm_and_ps(value, signMask);

    __m128 clamped = _mm_min_ps(hkMath_hkSse_floatOne, absValue);
    __m128 smallMask = _mm_cmplt_ps(clamped, linearLimit_f);
    __m128 halfOneMinus = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, clamped), hkMath_hkSse_floatHalf);
    __m128 root = _mm_sqrt_ps(halfOneMinus);
    __m128 highMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, clamped);

    __m128 selX = _mm_or_ps(_mm_and_ps(root, highMask), _mm_andnot_ps(highMask, clamped));
    __m128 sq = _mm_mul_ps(clamped, clamped);
    __m128 selX2 = _mm_or_ps(_mm_and_ps(highMask, halfOneMinus), _mm_andnot_ps(highMask, sq));

    __m128 poly = coeff4_f;
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff3_f);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff2_f);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff1_f);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff0_f);
    poly = _mm_mul_ps(poly, selX2);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX), selX);

    __m128 highResult = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(poly, poly));
    __m128 selected = _mm_or_ps(_mm_and_ps(highResult, highMask), _mm_andnot_ps(highMask, poly));
    __m128 result = _mm_or_ps(_mm_andnot_ps(smallMask, selected), _mm_and_ps(smallMask, clamped));
    return _mm_xor_ps(result, sign);
}
}   // namespace f4m_1419472a0

// @f4 0x141947390
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_1419473a0 {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_f;
extern "C" const __m128 coeff4_f;
extern "C" const __m128 coeff3_f;
extern "C" const __m128 coeff2_f;
extern "C" const __m128 coeff1_f;
extern "C" const __m128 coeff0_f;

namespace hkMath {

// src: PC_PDB_2019 0x1419473a0
__m128 quadAcos_1419473a0(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_f);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_f);
    p = _mm_add_ps(p, coeff3_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_1419473a0

// @f4 0x141947940
// hkgpMesh::~hkgpMesh   hkgpmesh.cpp:495
namespace f4m_141947950 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de0e58[];
extern unsigned char DAT_142de0f20[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkgpMesh_reset(Object*);
void* hkGeometryProcessing_PoolAllocator_dtor(void*);
void* hkGeometryProcessing_PoolAllocator_dtor_2(void*);
void* hkgpAbstractMeshDefinitions_List_reset(void*);
void* hkgpAbstractMeshDefinitions_List_reset_2(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void* hkgpMesh_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142de0f20;
    hkgpMesh_reset(apArg1);
    void* value7 = apArg1->m48;
    if (apArg1->m48 != 0)
    {
        Object2* value2 = apArg1->m48;
        int value3 = apArg1->m48->mc;
        apArg1->m48->m8 = 0;
        if (value3 >= 0)
        {
            ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(value2->m0, (value3 & 0x3fffffff) * 0x40);
        }
        value2->m0 = 0;
        value2->mc = 0x80000000;
        Object4* result3 = (Object4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(value2, 0x28);
        value7 = value2;
    }
    int value8 = apArg1->m7c;
    apArg1->m78 = 0;
    if (value8 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m70, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    int value10 = (&apArg1->m6c)[0];
    apArg1->m68 = 0;
    if (value10 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m60, (value10 & 0x3fffffff) * 0x10);
    }
    apArg1->m60 = 0;
    apArg1->m6c = 0x80000000;
    int value12 = (&apArg1->m5c)[0];
    apArg1->m58 = 0;
    if (value12 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m50, (value12 & 0x3fffffff) * 0x10);
    }
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m0 = DAT_142de0e58;
    hkgpAbstractMeshDefinitions_List_reset(&apArg1->m28);
    hkGeometryProcessing_PoolAllocator_dtor(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_2(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_2(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141947950

// @f4 0x141947ac0
// hkgpMesh::reset   hkgpmesh.cpp:502
namespace f4m_141947ad0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m48; // +0x48
    uint8_t pad50[0x38];
    unsigned short m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkgpMesh_invalidateConvexHull(void*);
void hkgpAbstractMeshDefinitions_List_reset(void*);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);

void hkgpMesh_reset(Object* apArg1)
{
    hkgpMesh_invalidateConvexHull(apArg1);
    hkgpAbstractMeshDefinitions_List_reset_2(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset(&apArg1->m28);
    Object2* value4 = apArg1->m48;
    int value5 = apArg1->m48->mc;
    apArg1->m48->m8 = 0;
    if (value5 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(value4->m0, (value5 & 0x3fffffff) * 0x40);
    }
    value4->m0 = 0;
    (&value4->mc)[0] = 0x80000000;
    value4->m10 = 0;
    value4->m20 = 0;
    value4->m18 = 0;
    apArg1->m88 = 0;
}
}   // namespace f4m_141947ad0

// @f4 0x141947b50
// hkgpMesh::isClosedManifold   hkgpmesh.cpp:514
namespace f4m_141947b60 {
struct hkgpMesh {
    struct Triangle {
        Triangle* m_next;
        uint8_t pad[0x20];
        uintptr_t m_links[3];
    };
    struct Edge {
        Triangle* m_t;
        int m_i;
        Edge(Triangle* t, int i) : m_t(t), m_i(i) {}
        bool isBound() const { return (m_t->m_links[m_i] & ~uintptr_t(3)) != 0; }
    };
    uint8_t pad0[0x30];
    Triangle* m_triangles;

    // src: PC_PDB_2019 0x141947b60
    bool isClosedManifold() const;
};

bool hkgpMesh::isClosedManifold() const {
    int i;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        for (i = 0; i < 3; ++i) {
            Edge e(t, i);
            if (!e.isBound()) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141947b60

// @f4 0x141947b90
// hkgpMesh::getBoundingBox   hkgpmesh.cpp:527
namespace f4m_141947ba0 {
struct hkVector4f
{
    __m128 m_quad;
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkgpMeshVertex
{
    hkgpMeshVertex* m_next;         // 0x00
    char pad08[0x18];
    hkVector4f m_position;          // 0x20
};

class hkgpMesh
{
public:
    hkAabb getBoundingBox() const;

    char pad00[0x18];
    hkgpMeshVertex* m_vertices;     // 0x18
};

// src: PC_PDB_2019 0x141947ba0
hkAabb hkgpMesh::getBoundingBox() const
{
    hkAabb aabb;
    __m128 first = m_vertices->m_position.m_quad;
    aabb.m_min.m_quad = first;
    aabb.m_max.m_quad = first;
    for (const hkgpMeshVertex* v = m_vertices; v; v = v->m_next)
    {
        aabb.m_min.setMin(aabb.m_min, v->m_position);
        aabb.m_max.setMax(aabb.m_max, v->m_position);
    }
    return aabb;
}
}   // namespace f4m_141947ba0

// @f4 0x141947be0
// hkgpMesh::setPlane   hkgpmesh.cpp:540
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141947bf0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

class hkgpMesh : public hkReferencedObject {
    char m_vertices[24], m_triangles[24];
    void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<void*> m_planeRoots;
    void* m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength, m_epsMinTwiceTriangleArea;
public:
    void reportBadEdgeLength(const hkVector4f&, const hkVector4f&);
    bool setPlane(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkVector4f&, bool);
};
extern void hkgpMesh_reportBadAreaTriangle(hkgpMesh*, const hkVector4f&, const hkVector4f&, const hkVector4f&);

// src: PC_PDB_2019 0x141947bf0
bool hkgpMesh::setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& p, bool check)
{
    bool valid = true;
    const hkSimdFloat32 minLength = hkSimdFloat32::fromFloat(m_epsMinEdgeSqLength);
    hkVector4f ab;
    ab.setSub(b, a);
    if (check && !ab.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, b);
        valid = false;
    }
    hkVector4f ac;
    ac.setSub(c, a);
    if (check && !ac.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, c);
        valid = false;
    }
    hkVector4f bc;
    bc.setSub(c, b);
    if (check && !bc.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(c, b);
        valid = false;
    }
    p.setCross(ab, ac);
    p.setW(p.length<3>());
    if (check && !p.getComponent<3>().isGreaterEqual(hkSimdFloat32::fromFloat(m_epsMinTwiceTriangleArea))) {
        hkgpMesh_reportBadAreaTriangle(this, a, b, c);
        valid = false;
    }
    hkSimdFloat32 inverse;
    inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(p.getComponent<3>());
    p.mul(inverse);
    p.setW(-p.dot<3>(a));
    return valid;
}
}   // namespace f4m_141947bf0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141947e10
// hkgpMesh::setPlane   hkgpmesh.cpp:563
namespace f4m_141947e20 {
struct Payload_141947e20 {
    uint64_t unk00;   
    uint64_t unk08;   
};

struct SubBuffer_141947e20 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    Payload_141947e20 payload;       
};

struct DataHolder_141947e20 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    SubBuffer_141947e20* first;      
    SubBuffer_141947e20* second;     
    SubBuffer_141947e20* third;      
};

void hkgpMesh_setPlane(void* context, Payload_141947e20* a, Payload_141947e20* b, Payload_141947e20* c, void* extra, bool flag);

void hkgpMesh_setPlane_2(void* context, const DataHolder_141947e20* holder, void* extra, bool flag)
{
    hkgpMesh_setPlane(context, &holder->first->payload, &holder->second->payload, &holder->third->payload, extra, flag);
}
}   // namespace f4m_141947e20

// @f4 0x141947e50
// hkgpMesh::updatePlane   hkgpmesh.cpp:569
namespace f4m_141947e60 {
class hkVector4f { public: __m128 m_quad; };

struct hkgpMeshBase
{
    struct Vertex
    {
        char pad[0x20];
        hkVector4f m_position;
    };
    struct Triangle
    {
        char pad00[0x10];
        Vertex* m_vertices[3];
        char pad28[0x40 - 0x28];
        hkVector4f m_plane;
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* triangle);
    bool setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& planeOut, bool normalize = true);
};

// src: PC_PDB_2019 0x141947e60
bool hkgpMesh::updatePlane(hkgpMeshBase::Triangle* triangle)
{
    hkVector4f newplane;
    if (setPlane(triangle->m_vertices[0]->m_position, triangle->m_vertices[1]->m_position, triangle->m_vertices[2]->m_position, newplane, true))
    {
        triangle->m_plane.m_quad = newplane.m_quad;
        return true;
    }
    return false;
}
}   // namespace f4m_141947e60

// @f4 0x141947eb0
// hkgpMesh::fetchPositions   hkgpmesh.cpp:581
namespace f4m_141947ec0 {
// src: PC_PDB_2019 0x141947ec0
struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem); };

class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};

struct hkContainerHeapAllocator {};

template <class T, class A> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    T* expandBy(int n)
    {
        const int oldSize = m_size;
        reserve(oldSize + n);
        m_size += n;
        return m_data + oldSize;
    }
};

struct Vertex_141947ec0
{
    Vertex_141947ec0* m_next;
    char pad08[0x18];
    hkVector4f m_position; // +0x20
};

class hkgpMesh
{
public:
    char pad[0x18];
    Vertex_141947ec0* m_vertexFirst;  // +0x18
    int m_numVertices;                // +0x20
    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

int hkgpMesh::fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* dst = positions.expandBy(m_numVertices);
    for (const Vertex_141947ec0* v = m_vertexFirst; v; v = v->m_next)
        *dst++ = v->m_position;
    return m_numVertices;
}
}   // namespace f4m_141947ec0

// @f4 0x141947f60
// hkgpMesh::floodFillDetachedParts   hkgpmesh.cpp:592
namespace f4m_141947f70 {
struct hkMemoryAllocator_141947f70 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_141947f70 {
    Triangle_141947f70* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_141947f70* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_141947f70*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_141947f70 {
    Triangle_141947f70* m_triangle;
    int32_t m_index;

    __forceinline Edge_141947f70() {}
    __forceinline Edge_141947f70(Triangle_141947f70* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_141947f70 link() const {
        Triangle_141947f70* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_141947f70(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_141947f70* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_141947f70 next() const {
        return Edge_141947f70(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_141947f70 prev() const {
        return Edge_141947f70(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_141947f70 {
    Edge_141947f70* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_141947f70()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_141947f70() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141947f70*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_141947f70)));
        }
    }

    __forceinline void pushBack(const Edge_141947f70& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge_141947f70)));
        }
        new (&m_data[m_size]) Edge_141947f70(e);
        ++m_size;
    }
};

struct Mesh_141947f70 {
    uint8_t pad00[0x30];
    Triangle_141947f70* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x141947f70
int32_t Mesh_141947f70::floodFill() {
    int32_t numParts = 0;
    for (Triangle_141947f70* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_141947f70 stack;
    for (Triangle_141947f70* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_141947f70(t, 0));
            stack.pushBack(Edge_141947f70(t, 1));
            stack.pushBack(Edge_141947f70(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_141947f70 e = stack.m_data[stack.m_size - 1];
                Edge_141947f70 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_141947f70

// @f4 0x141948240
// hkgpMesh::floodFillDetachedOrMaterialBoundariesParts   hkgpmesh.cpp:599
namespace f4m_141948250 {
struct hkMemoryAllocator_141948250 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_141948250 {
    Triangle_141948250* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_141948250* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_141948250*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_141948250 {
    Triangle_141948250* m_triangle;
    int32_t m_index;

    __forceinline Edge_141948250() {}
    __forceinline Edge_141948250(Triangle_141948250* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_141948250 link() const {
        Triangle_141948250* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_141948250(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_141948250* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_141948250 next() const {
        return Edge_141948250(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_141948250 prev() const {
        return Edge_141948250(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_141948250 {
    Edge_141948250* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_141948250()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_141948250() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141948250*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_141948250)));
        }
    }

    __forceinline void pushBack(const Edge_141948250& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge_141948250)));
        }
        new (&m_data[m_size]) Edge_141948250(e);
        ++m_size;
    }
};

struct Mesh_141948250 {
    uint8_t pad00[0x30];
    Triangle_141948250* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open or material boundaries.
// src: PC_PDB_2019 0x141948250
int32_t Mesh_141948250::floodFill() {
    int32_t numParts = 0;
    for (Triangle_141948250* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_141948250 stack;
    for (Triangle_141948250* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_141948250(t, 0));
            stack.pushBack(Edge_141948250(t, 1));
            stack.pushBack(Edge_141948250(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_141948250 e = stack.m_data[stack.m_size - 1];
                Edge_141948250 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1 && !e.isMaterialBoundary()) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_141948250

// @f4 0x141948530
// hkgpMesh::countParts   hkgpmesh.cpp:606
namespace f4m_141948540 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkgpMeshPart
{
    hkgpMeshPart* next;
    uint8_t unknown008[0x48];
    int32_t partCount;
};

struct hkgpMesh
{
    uint8_t unknown000[0x30];
    hkgpMeshPart* part;
};

int hkgpMesh_countParts(const hkgpMesh* object)
{
    hkgpMeshPart* part = object->part;
    int32_t count = -1;
    while (part)
    {
        if (part->partCount > count)
            count = part->partCount;
        part = part->next;
    }
    return count + 1;
}
}   // namespace f4m_141948540

// @f4 0x141948f30
// hkgpMesh::updatePlaneEquations   hkgpmesh.cpp:818
namespace f4m_141948f40 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkgpMesh
{
public:
    struct Triangle
    {
        Triangle* m_next;
        uint8_t pad8[0x38];
        __m128 m_plane;
    };

    void updatePlaneEquations();
    uint8_t pad0[0x30];
    Triangle* m_triangles;
};

void hkgpMesh_updatePlane(hkgpMesh*, hkgpMesh::Triangle*);

// src: PC_PDB_2019 0x141948f40
void hkgpMesh::updatePlaneEquations()
{
    for (Triangle* t = m_triangles; t != 0; t = t->m_next)
    {
        t->m_plane = _mm_setzero_ps();
        hkgpMesh_updatePlane(this, t);
    }
}
}   // namespace f4m_141948f40

// @f4 0x141948f80
// hkgpMesh::collapseEdge   hkgpmesh.cpp:828
namespace f4m_141948f90 {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};
struct hkgpMeshBase::Triangle {
  Triangle *m_prev, *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}
  Edge(Triangle *t, int index) : m_triangle(t), m_index(index) {}
  Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
  static void decode(hkUlong link, Edge &result) {
    result.m_index = unsigned(link) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
  }
  static Edge decode(hkUlong link) {
    Edge result;
    decode(link, result);
    return result;
  }
  hkUlong &linkSlot() const { return m_triangle->m_links[int(m_index)]; }
  Edge twin() const { return decode(linkSlot()); }
  void setLink(hkUlong &slot, const Edge &other) const {
    slot = other.encoded();
    if (other.m_triangle)
      other.linkSlot() = encoded();
  }
  Vertex *&start() const { return m_triangle->m_vertices[int(m_index)]; }
  Vertex *const &end() const {
    return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
  }
  hkUlong encoded() const {
    return reinterpret_cast<hkUlong>(m_triangle) + unsigned(m_index);
  }
  void bind(const Edge &other) const { setLink(linkSlot(), other); }
  __forceinline void twin(Edge &out) const { decode(linkSlot(), out); }
  Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
  static const Edge &null();
  __forceinline void unbind() const {
    if (m_triangle->m_links[int(m_index)] & ~hkUlong(3)) {
      Edge other = twin();
      other.m_triangle->m_links[int(other.m_index)] = 0;
    }
    m_triangle->m_links[int(m_index)] = 0;
  }
};

extern unsigned DAT_145b07e70;
extern hkgpMeshBase::Edge DAT_145b07e60;
__forceinline const hkgpMeshBase::Edge &hkgpMeshBase::Edge::null() {
  if (!(DAT_145b07e70 & 1)) {
    DAT_145b07e70 |= 1;
    DAT_145b07e60.m_triangle = 0;
    DAT_145b07e60.m_index = 0;
  }
  return DAT_145b07e60;
}
struct TriangleList;
extern void hkgpAbstractMeshDefinitions_List_release(TriangleList *, hkgpMeshBase::Triangle *);
struct TriangleList {
  void *m_allocator;
  hkgpMeshBase::Triangle *m_first;
  int m_size;
};
class hkgpMesh : public hkReferencedObject {
  struct VertexList {
    void *m_allocator;
    hkgpMeshBase::Vertex *m_first;
    int m_size;
  };
  VertexList m_vertices;
  TriangleList m_triangles;

public:
  bool updatePlane(hkgpMeshBase::Triangle *);
  void collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes);
};

// src: PC_PDB_2019 0x141948f90
void hkgpMesh::collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes) {
  typedef hkgpMeshBase::Edge Edge;
  hkgpMeshBase::Vertex *vertex = edge.end();
  Edge start(edge.m_triangle, edge.m_index);
  Edge current = start;
  do {
    current.start() = vertex;
    if (updatePlanes)
      updatePlane(current.m_triangle);
    current = current.prev().twin();
  } while (current.m_triangle && current.encoded() != start.encoded());
  if (!current.m_triangle) {
    current = start.twin().next();
    while (current.m_triangle) {
      current.start() = vertex;
      if (updatePlanes)
        updatePlane(current.m_triangle);
      current = current.twin().next();
    }
  }
  Edge opposite = edge.twin();
  if (opposite.m_triangle) {
    Edge after = opposite.next();
    hkUlong &nextSlot = after.linkSlot();
    Edge first = Edge::decode(nextSlot);
    Edge before = opposite.prev();
    hkUlong &prevSlot = before.linkSlot();
    Edge second = Edge::decode(prevSlot);
    if (second.m_triangle) {
      Edge saved = first;
      first = second;
      second = saved;
    }
    if (first.m_triangle) {
      first.bind(second);
      after.setLink(nextSlot, Edge::null());
      before.setLink(prevSlot, Edge::null());
    }
    opposite.unbind();
    hkgpAbstractMeshDefinitions_List_release(&m_triangles, opposite.m_triangle);
  }
  {
    Edge base(edge.m_triangle, edge.m_index);
    Edge second, first;
    base.next().twin(first);
    base.prev().twin(second);
    if (second.m_triangle) {
      Edge saved = first;
      first = second;
      second = saved;
    }
    if (first.m_triangle) {
      first.bind(second);
      edge.next().bind(Edge::null());
      edge.prev().bind(Edge::null());
    }
  }
  hkgpAbstractMeshDefinitions_List_release(&m_triangles, edge.m_triangle);
}
}   // namespace f4m_141948f90

// @f4 0x141949430
// hkgpMesh::splitEdge   hkgpmesh.cpp:848
namespace f4m_141949440 {
// src: PC_PDB_2019 (mesh and allocator symbols)
namespace hkgpMeshBase
{
struct BaseVertex;
struct Vertex;
struct Triangle;
struct Edge;
}

namespace hkGeometryProcessing
{
template <class T, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Pool;
    Pool* m_pools;
    T* m_free;
};
}

namespace hkgpAbstractMeshDefinitions
{
template <class T, class Base, class Allocator>
struct List
{
    struct Item;
    T* allocate(const T& source);

    T* m_head;
    Allocator m_allocator;
};
}

namespace hkgpMeshBase
{
struct Triangle
{
    Triangle* m_next; // src: reasoned from the list links
    Triangle* m_prev;
    Vertex* m_vertices[3]; // src: reasoned from the three triangle corners
    uintptr_t m_links[3]; // src: reasoned from the packed neighboring edges

    void setVertices(Vertex* const& a, Vertex* const& b, Vertex* const& c)
    {
        m_vertices[0] = a;
        m_vertices[1] = b;
        m_vertices[2] = c;
    }
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;

    Edge() : m_triangle(0), m_index(0) {}
    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(uintptr_t link)
    {
        m_index = static_cast<int>(link) & 3;
        m_triangle = reinterpret_cast<Triangle*>(link & ~uintptr_t(3));
    }

    static int nextIndex(int index)
    {
        return (0x12 >> (2 * index)) & 3;
    }

    Edge next() const
    {
        return Edge(m_triangle, nextIndex(m_index));
    }

    Edge link() const
    {
        return Edge(m_triangle->m_links[m_index]);
    }

    Vertex*& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    Vertex*& end() const
    {
        return m_triangle->m_vertices[(hkLong(0x12) >> (2 * m_index)) & 3];
    }

    Vertex*& apex() const
    {
        return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
    }

    uintptr_t packed() const
    {
        return reinterpret_cast<uintptr_t>(m_triangle) + static_cast<unsigned int>(m_index);
    }

    void bind(const Edge& other) const
    {
        m_triangle->m_links[m_index] = other.packed();
        if (other.m_triangle)
            other.m_triangle->m_links[other.m_index] = packed();
    }
};
}

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
    typedef hkgpAbstractMeshDefinitions::List<
        Vertex, hkgpMeshBase::BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator>
    > VertexList;
    typedef hkgpAbstractMeshDefinitions::List<
        Triangle, typename VertexList::Item, hkGeometryProcessing::PoolAllocator<Triangle, 32, Allocator>
    > TriangleList;

public:
    virtual ~hkgpAbstractMesh();

protected:
    Allocator* m_allocator; // src: reasoned from the mesh allocation context
    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator>
{
public:
    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes);
    bool updatePlane(hkgpMeshBase::Triangle* triangle);
};

using hkgpMeshBase::Edge;
using hkgpMeshBase::Triangle;

extern Edge DAT_145b07e60; // src: PC_PDB_2019, empty edge
extern unsigned int DAT_145b07e70; // src: reasoned from the empty edge initialization flag

// src: PC_PDB_2019 0x141949440
Edge hkgpMesh::splitEdge(Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes)
{
    const uintptr_t oppositeLink = edge.m_triangle->m_links[edge.m_index];
    if ((oppositeLink & ~uintptr_t(3)) == 0)
    {
        Triangle* first = m_triangles.allocate(*edge.m_triangle);
        first->setVertices(vertex, edge.end(), edge.start());
        edge.start() = vertex;

        Edge(first, 1).bind(edge.next().link());
        Edge(first, 0).bind(edge.next());
        const unsigned int flags = DAT_145b07e70;
        if ((flags & 1) == 0)
        {
            DAT_145b07e70 = flags | 1;
            DAT_145b07e60.m_triangle = 0;
            DAT_145b07e60.m_index = 0;
        }
        Edge(first, 2).bind(DAT_145b07e60);

        if (updatePlanes)
        {
            updatePlane(first);
            updatePlane(edge.m_triangle);
        }
    }
    else
    {
        Edge opposite;
        opposite.m_index = static_cast<int>(oppositeLink) & 3;
        opposite.m_triangle = reinterpret_cast<Triangle*>(oppositeLink / 4 * 4);
        Triangle* first = m_triangles.allocate(*edge.m_triangle);
        Triangle* second = m_triangles.allocate(*opposite.m_triangle);
        first->setVertices(vertex, edge.end(), opposite.apex());
        second->setVertices(vertex, opposite.end(), edge.apex());
        edge.start() = vertex;
        opposite.start() = vertex;

        Edge(first, 1).bind(edge.next().link());
        const Edge oppositeNext = opposite.next();
        Edge(second, 1).bind(oppositeNext.link());
        Edge(first, 0).bind(edge.next());
        Edge(second, 0).bind(oppositeNext);
        Edge(first, 2).bind(opposite);
        Edge(second, 2).bind(edge);

        if (updatePlanes)
        {
            updatePlane(first);
            updatePlane(second);
            updatePlane(edge.m_triangle);
            updatePlane(opposite.m_triangle);
        }
    }

    return edge.next();
}
}   // namespace f4m_141949440

// @f4 0x141949790
// hkgpMesh::splitEdge   hkgpmesh.cpp:891
namespace f4m_1419497a0 {
namespace hkgpMeshBase
{
    struct Edge
    {
        unsigned __int64 first;
        unsigned __int64 second;
    };

    struct Vertex;
}

struct VertexFields
{
    char pad0[0x20];
    hkVector4f m_position; // src: PDB 1.10.155
    char pad1[0x10];
    hkVector4f m_data; // src: PDB 1.10.155
};

class hkgpMesh
{
public:
    char pad0[0x10];
    char m_vertices[1];

    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge edge, hkVector4f const& position, bool updatePlanes); // src: PC_PDB_2019 0x1419497a0
};

extern "C" hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate(void* vertices);
extern "C" void hkgpMesh_splitEdge(hkgpMesh* mesh, hkgpMeshBase::Edge* result, hkgpMeshBase::Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes);

hkgpMeshBase::Edge hkgpMesh::splitEdge(hkgpMeshBase::Edge edge, hkVector4f const& position, bool updatePlanes)
{
    hkgpMeshBase::Vertex* vertex = hkgpAbstractMeshDefinitions_List_allocate(&this->m_vertices);
    VertexFields* vertexFields = reinterpret_cast<VertexFields*>(vertex);
    vertexFields->m_data.m_quad = _mm_setzero_ps();
    vertexFields->m_position = position;
    hkgpMeshBase::Edge edgeCopy = edge;
    hkgpMeshBase::Edge result;
    hkgpMesh_splitEdge(this, &result, edgeCopy, vertex, updatePlanes);
    return result;
}
}   // namespace f4m_1419497a0

// @f4 0x141949810
// hkgpMesh::splitTriangle   hkgpmesh.cpp:900
namespace f4m_141949820 {
// Havok geometry-processing mesh (Common/Internal/GeometryProcessing/Mesh/hkgpMesh.h) and its topology
// (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h); the Edge is the one verified in bindSides 0x1419664b0.

namespace hkgpMeshBase
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    typedef unsigned __int64 Uid;

    Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: the index is decoded before the triangle (the game keeps the link in the triangle register and copies it for the index)
    Edge(Uid uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(Uid)3); }

    // Q14: the index is widened as unsigned in the uid (the game zero-extends it here, sign-extends it as a subscript)
    Uid uid() const { return (Uid)m_triangle + (unsigned int)m_index; }
    bool isValid() const { return m_triangle != 0; }
    EDGE link() const { return EDGE(m_triangle->m_links[m_index]); }
    void bind(const EDGE& e) const
    {
        m_triangle->m_links[m_index] = e.uid();
        if (e.isValid())
            e.m_triangle->m_links[e.m_index] = uid();
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpMeshBase
{
// src: reasoned layout (list links first; position at +0x20, data at +0x40)
struct Vertex
{
    Vertex* m_prev;
    Vertex* m_next;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
};

// src: PC_PDB_2019 layout (size 112: the base's list links, vertices and edge links, then the fields from +0x40)
struct Triangle
{
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
    hkVector4f m_plane;
    int m_partId;
    int m_planeId;
    int m_material;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    Edge(Triangle* t, int i) : tBase(t, i) {}
    Edge(tBase::Uid uid) : tBase(uid) {}
};
}

// src: reasoned layout (the abstract mesh's pooled vertex and triangle lists)
struct hkgpMeshVertexList
{
    void* m_firstPool;
    hkgpMeshBase::Vertex* m_used;
    int m_numUsed;
    unsigned m_uid;
};

struct hkgpMeshTriangleList
{
    void* m_firstPool;
    hkgpMeshBase::Triangle* m_used;
    int m_numUsed;
    unsigned m_uid;
};

class hkgpMesh : public hkReferencedObject
{
public:
    void splitTriangle(hkgpMeshBase::Triangle* triangle, const hkVector4f& position, bool updatePlanes);

    hkgpMeshVertexList m_vertices;
    hkgpMeshTriangleList m_triangles;
};

// List<Vertex,...>::allocate and List<Triangle,...>::allocate
hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate(hkgpMeshVertexList* list);
hkgpMeshBase::Triangle* hkgpAbstractMeshDefinitions_List_allocate_2(hkgpMeshTriangleList* list, const hkgpMeshBase::Triangle& value);

// src: PC_PDB_2019 0x141949820
void hkgpMesh::splitTriangle(hkgpMeshBase::Triangle* triangle, const hkVector4f& position, bool updatePlanes)
{
    typedef hkgpMeshBase::Edge Edge;
    hkgpMeshBase::Vertex* vertex = hkgpAbstractMeshDefinitions_List_allocate(&m_vertices);
    vertex->m_data.setZero();
    vertex->m_position = position;

    hkgpMeshBase::Triangle* t1 = hkgpAbstractMeshDefinitions_List_allocate_2(&m_triangles, *triangle);
    hkgpMeshBase::Triangle* t2 = hkgpAbstractMeshDefinitions_List_allocate_2(&m_triangles, *triangle);

    triangle->m_vertices[0] = vertex;
    t1->m_vertices[1] = vertex;
    t2->m_vertices[2] = vertex;

    Edge(t1, 2).bind(Edge(triangle, 2).link());
    Edge(t2, 0).bind(Edge(triangle, 0).link());
    Edge(triangle, 0).bind(Edge(t2, 1));
    Edge(t1, 0).bind(Edge(t2, 2));
    Edge(t1, 1).bind(Edge(triangle, 2));
}
}   // namespace f4m_141949820

// @f4 0x14194aa00
// hkgpMesh::squaredDistanceToPoint   hkgpmesh.cpp:1074
namespace f4m_14194aa10 {
extern const __m128 DAT_143828660;
extern const __m128 DAT_143828460;

struct MeshEdge
{
    void* triangle;
    int index;
    static const MeshEdge& Invalid();
};

extern MeshEdge DAT_145b07e60;
extern uint32_t DAT_145b07e70;

inline const MeshEdge& MeshEdge::Invalid()
{
    if ((DAT_145b07e70 & 1) == 0)
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.triangle = 0;
        DAT_145b07e60.index = 0;
    }
    return DAT_145b07e60;
}

class hkgpMesh
{
public:
    struct Location
    {
        hkVector4f normal, point, weights, feature;
        hkSimdFloat32 distanceSquared, signedDistance;
        int type;
        MeshEdge edge;
        Location() : type(0), edge(MeshEdge::Invalid())
        {
            normal.m_quad = _mm_setzero_ps();
            point.m_quad = _mm_setzero_ps();
            weights.m_quad = _mm_setzero_ps();
            distanceSquared.m_real = DAT_143828660;
            signedDistance.m_real = DAT_143828460;
        }
    };
    void locate(const hkVector4f&, Location&, hkBool) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f&, hkVector4f&, hkVector4fComparison&) const;
};

// src: PC_PDB_2019 0x14194aa10
hkSimdFloat32 hkgpMesh::squaredDistanceToPoint(const hkVector4f& x, hkVector4f& normal, hkVector4fComparison& inside) const
{
    Location location;
    locate(x, location, true);
    inside.m_mask = _mm_cmplt_ps(location.signedDistance.m_real, _mm_setzero_ps());
    normal = location.normal;
    return location.distanceSquared;
}
}   // namespace f4m_14194aa10

// @f4 0x14194aaf0
// hkgpMesh::getConvexHull   hkgpmesh.cpp:1084
namespace f4m_14194ab00 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};


void* hkgpMesh_getConvexHull(Object* apArg1)
{
    return apArg1->m80;
}
}   // namespace f4m_14194ab00

// @f4 0x14194ab00
// hkgpMesh::getConvexHullVolume   hkgpmesh.cpp:1089
namespace f4m_14194ab10 {
class hkSimdFloat32 { public: hkSimdFloat32() {} __m128 m_real; };
class hkgpConvexHull { public: hkSimdFloat32 getVolume() const; };
class hkgpMesh {
public:
    hkgpConvexHull* getConvexHull() const;
    hkSimdFloat32 getConvexHullVolume() const;
};

// src: PC_PDB_2019 0x14194ab10
hkSimdFloat32 hkgpMesh::getConvexHullVolume() const {
    return getConvexHull()->getVolume();
}
}   // namespace f4m_14194ab10

// @f4 0x14194b0b0
// hkgpMesh::invalidateConvexHull   hkgpmesh.cpp:1174
namespace f4m_14194b0c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    virtual void vf0(int);
};


void hkgpMesh_invalidateConvexHull(Object* apArg1)
{
    if (apArg1->m80 != 0)
    {
        apArg1->m80->vf0(1);
    }
    apArg1->m80 = 0;
}
}   // namespace f4m_14194b0c0

// @f4 0x14194b240
// hkgpMesh::rebuildTrianglesTree   hkgpmesh.cpp:1202
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14194b250 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

namespace hkAabbUtil
{
void calcAabb(const hkVector4f* const* vertices, int numVertices, hkAabb& aabb);
}

namespace hkcdDynamicTree
{
struct CodecRawUlong
{
    typedef hkUlong Index;

    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];

    __forceinline bool isLeaf() const { return static_cast<int>(m_children[0]) == 0; }

    // The free list reuses the first word of an unused node's bounds.
    __forceinline Index getNextFreeNode() const { return m_aabb.m_min.getQuad().m128_u64[0]; }

    __forceinline static hkAabb unionBounds(const hkAabb& left, const hkAabb& right)
    {
        hkAabb bounds = left;
        bounds.includeAabb(right);
        return bounds;
    }
};

static_assert(sizeof(CodecRawUlong) == 64, "Dynamic tree node stride");

struct AnisotropicMetric
{
    struct MetricData
    {
        hkVector4f m_center2;
        hkVector4f m_extents;
    };

    template <class Codec>
    __forceinline int metricSelect(const MetricData& data, const Codec* __restrict left,
                                    const Codec* __restrict right) const
    {
        const hkAabb leftBounds = left->m_aabb;
        const hkAabb rightBounds = right->m_aabb;
        hkVector4f leftCenter2;
        hkVector4f rightCenter2;
        hkVector4f leftExtents;
        hkVector4f rightExtents;
        leftBounds.getExtents(leftExtents);
        rightBounds.getExtents(rightExtents);
        leftCenter2.setAdd(leftBounds.m_max, leftBounds.m_min);
        rightCenter2.setAdd(rightBounds.m_max, rightBounds.m_min);
        leftCenter2.sub(data.m_center2);
        leftExtents.add(data.m_extents);
        rightCenter2.sub(data.m_center2);
        rightExtents.add(data.m_extents);
        const hkSimdFloat32 leftExtent = leftExtents.horizontalAdd<3>();
        const hkSimdFloat32 rightExtent = rightExtents.horizontalAdd<3>();
        const hkSimdFloat32 leftDistance = leftCenter2.lengthSquared<3>();
        const hkSimdFloat32 rightDistance = rightCenter2.lengthSquared<3>();
        const hkSimdFloat32 leftCost = leftDistance * leftExtent;
        const hkSimdFloat32 rightCost = rightDistance * rightExtent;
        return leftCost > rightCost;
    }
};

template <int Mode, class Metric, class Codec>
struct DynamicStorage
{
    typedef Codec Node;
    typedef typename Codec::Index Index;

    hkResult reserveNodes(int additionalNodes);

    __forceinline Index allocateNode()
    {
        if (!m_firstFreeNode) {
            reserveNodes(1);
        }
        const Index index = m_firstFreeNode;
        m_firstFreeNode = m_nodes[static_cast<int>(index)].getNextFreeNode();
        return index;
    }

    __forceinline Node* getNode(Index index) { return m_nodes.begin() + index; }
    __forceinline Index getIndex(const Node* node) const { return node - m_nodes.begin(); }

    hkArray<Codec> m_nodes;
    Index m_firstFreeNode;
};

struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

template <class Storage>
struct Tree : Storage
{
    typedef typename Storage::Node Node;
    typedef typename Storage::Index Index;

    hkResult rebuildBranchSAH(Index branch, hkBool pack, int numBins, int maxIterations);
    void compactIndices();

    __forceinline void rebuild()
    {
        const hkResult result = rebuildBranchSAH(m_root, true, 32, 16);
        if (result == HK_SUCCESS) {
            compactIndices();
        }
    }

    __forceinline void clear()
    {
        this->m_nodes.clearAndDeallocate();
        this->m_firstFreeNode = 0;
        m_root = 0;
        m_numLeaves = 0;
        m_path = 0;
    }

    __forceinline Index insert(const hkAabb& aabb, hkUlong data)
    {
        const Index leaf = this->allocateNode();
        Node* node = this->getNode(leaf);
        node->m_children[0] = 0;
        node->m_children[1] = data;
        node->m_aabb = aabb;
        internalInsert(leaf);
        ++m_numLeaves;
        return leaf;
    }

    __forceinline void internalInsert(Index leaf)
    {
        Node* node = this->getNode(leaf);
        const hkAabb aabb = node->m_aabb;
        const Index root = m_root;
        if (root) {
            const Index branch = this->allocateNode();
            Node* sibling = this->getNode(root);
            Node* parent = this->getNode(branch);
            if (!sibling->isLeaf()) {
                AnisotropicMetric::MetricData data;
                data.m_center2.setAdd(aabb.m_max, aabb.m_min);
                aabb.getExtents(data.m_extents);
                const AnisotropicMetric metric;
                do {
                    const Index left = sibling->m_children[0];
                    const Index right = sibling->m_children[1];
                    Node* const children[2] = { this->getNode(left), this->getNode(right) };
                    sibling->m_aabb.includeAabb(aabb);
                    sibling = children[static_cast<bool>(metric.metricSelect(data, children[0], children[1]))];
                } while (!sibling->isLeaf());
            }

            const Index parentIndex = this->getIndex(parent);
            const Index oldParent = sibling->m_parent;
            if (oldParent) {
                const bool replaceRight = this->getNode(oldParent)->m_children[1] == this->getIndex(sibling);
                this->getNode(oldParent)->m_children[replaceRight] = parentIndex;
            } else {
                m_root = parentIndex;
            }
            parent->m_parent = sibling->m_parent;
            parent->m_children[0] = this->getIndex(sibling);
            parent->m_children[1] = leaf;
            sibling->m_parent = parentIndex;
            this->getNode(leaf)->m_parent = parentIndex;
            parent->m_aabb = Node::unionBounds(sibling->m_aabb, aabb);
        } else {
            m_root = leaf;
            node->m_parent = 0;
        }
    }

    int m_numLeaves;
    unsigned int m_path;
    Index m_root;
};
}

struct hkgpMeshBase
{
    struct Edge;
    struct Triangle;

    struct MeshVertex
    {
        MeshVertex* m_next;
        MeshVertex* m_prev;
        hkVector4f m_originalPosition;
        hkVector4f m_position;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        MeshVertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
        int m_flags;
        int m_material;
        void* m_userData;
        hkUlong m_treeIndex;
    };
};

template <class Item>
struct hkgpMeshList
{
    struct Pool;
    Pool* m_pool;
    Item* m_first;
    int m_size;
};

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject
{
protected:
    hkgpMeshList<Vertex> m_vertices;
    hkgpMeshList<Triangle> m_triangles;
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::MeshVertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator>
{
public:
    void rebuildTrianglesTree(float margin);

private:
    class IConvexOverlap;
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> TriangleTree;

    const IConvexOverlap* m_iconvexoverlap;
    TriangleTree* m_trianglesTree;
};

// src: PC_PDB_2019 0x14194b250
void hkgpMesh::rebuildTrianglesTree(float margin)
{
    TriangleTree& tree = *m_trianglesTree;
    tree.clear();
    tree.reserveNodes(m_triangles.m_size * 2);

    const hkSimdFloat32 padding = hkSimdFloat32::fromFloat(margin);
    for (hkgpMeshBase::Triangle* triangle = m_triangles.m_first; triangle; triangle = triangle->m_next) {
        const hkVector4f* vertices[3] = {
            &triangle->m_vertices[0]->m_position, &triangle->m_vertices[1]->m_position,
            &triangle->m_vertices[2]->m_position
        };
        if (triangle->m_plane.isNormalized<3>()) {
            hkAabb aabb;
            hkAabbUtil::calcAabb(vertices, 3, aabb);
            if (padding.isGreaterZero()) {
                aabb.expandBy(padding);
            } else {
                const hkSimdFloat32 relativePadding = hkSimdFloat32::fromFloat(0.01f);
                const hkSimdFloat32 diagonal = aabb.m_min.distanceToSquared(aabb.m_max).sqrt();
                const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                aabb.expandBy(diagonal * half * relativePadding);
            }
            triangle->m_treeIndex = tree.insert(aabb, reinterpret_cast<hkUlong>(triangle));
        } else {
            triangle->m_treeIndex = 0;
        }
    }

    tree.rebuild();
}
}   // namespace f4m_14194b250
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14194b9a0
// hkgpMesh::appendFromGeometry   hkgpmesh.cpp:1266
namespace f4m_14194b9b0 {
extern __m128 DAT_143828480;

struct hkGeometry
{
    unsigned char data[0x30];
};

struct Mesh
{
    void hkgpMesh_appendFromGeometry(const hkGeometry& geom, const hkTransformf& xform, int partId, bool flipOrientation, bool removeInvalidTriangles) const;
    void hkgpMesh_appendFromGeometry_2(const hkGeometry& geom, const hkMatrix4f& trs, int partId, bool flipOrientation, bool removeInvalidTriangles) const;
};

void Mesh::hkgpMesh_appendFromGeometry(const hkGeometry& geom, const hkTransformf& xform, int partId, bool flipOrientation, bool removeInvalidTriangles) const
{
    hkMatrix4f trs;
    trs.set(xform);
    hkgpMesh_appendFromGeometry_2(geom, trs, partId, flipOrientation, removeInvalidTriangles);
}
}   // namespace f4m_14194b9b0

// @f4 0x14194d340
// hkgpMesh::removeOrphanVertices   hkgpmesh.cpp:2346
namespace f4m_14194d350 {
struct hkgpMesh_VertexBlock {
    char pad_00[0xe08];
    hkgpMesh_VertexBlock* m_prev;
    hkgpMesh_VertexBlock* m_next;
    int m_used;
    int m_pad;
};

struct hkgpMesh_Vertex {
    hkgpMesh_Vertex* m_next;
    hkgpMesh_Vertex* m_prev;
    char pad_10[0x30];
    hkVector4f m_pos;
    char pad_50[0x10];
    hkgpMesh_VertexBlock* m_block;
};

struct hkgpMesh_Triangle {
    hkgpMesh_Triangle* m_next;
    hkgpMesh_Triangle* m_prev;
    hkgpMesh_Vertex* m_v[3];
};

class hkgpMesh {
public:
    char pad_00[0x10];
    hkgpMesh_VertexBlock* m_blocks;
    hkgpMesh_Vertex* m_vertices;
    int m_numVertices;
    char pad_24[0xc];
    hkgpMesh_Triangle* m_triangles;

    void invalidateConvexHull();
    int removeUnusedVertices();
};

int hkgpMesh::removeUnusedVertices() {
    int removed = 0;
    for (hkgpMesh_Vertex* v = m_vertices; v; v = v->m_next) {
        hkSimdFloat32 zero;
        zero.setZero();
        v->m_pos.setComponent<0>(zero);
    }
    for (hkgpMesh_Triangle* t = m_triangles; t; t = t->m_next) {
        t->m_v[0]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[1]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[2]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    hkgpMesh_Vertex* v = m_vertices;
    while (v) {
        hkgpMesh_Vertex* cur = v;
        v = v->m_next;
        if (cur->m_pos.getComponent<0>().isEqualZero()) {
            hkgpMesh_Vertex* next = cur->m_next;
            hkgpMesh_Vertex* prev = cur->m_prev;
            if (next) {
                next->m_prev = prev;
            }
            if (prev) {
                prev->m_next = next;
            } else {
                m_vertices = next;
            }
            --m_numVertices;
            hkgpMesh_VertexBlock* blk = cur->m_block;
            if (--blk->m_used == 0) {
                if (blk->m_prev) {
                    blk->m_prev->m_next = blk->m_next;
                } else {
                    m_blocks = blk->m_next;
                }
                if (blk->m_next) {
                    blk->m_next->m_prev = blk->m_prev;
                }
                hkContainerHeapAllocator().get(blk).blockFree(blk, 0xe20);
            }
            ++removed;
        }
    }
    if (removed) {
        invalidateConvexHull();
    }
    return removed;
}
}   // namespace f4m_14194d350

// @f4 0x14194d870
// hkgpMesh::setVerticesTag   hkgpmesh.cpp:1509
namespace f4m_14194d880 {
void hkgpMesh_setVerticesTag(int64_t argument1,uint32_t argument2)
{
  uint64_t *value1;

  for (value1 = *(uint64_t **)(argument1 + 0x18); value1 != (uint64_t *)0x0;
      value1 = (uint64_t *)*value1) {
    *(uint32_t *)((int64_t)value1 + 0x54) = argument2;
  }
  return;
}
}   // namespace f4m_14194d880

// @f4 0x14194d8a0
// hkgpMesh::copyPartIdToVerticesW   hkgpmesh.cpp:1518
namespace f4m_14194d8b0 {
struct Target_14194d8b0 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0C;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
    uint32_t unk1C;  
    uint32_t unk20;  
    uint32_t unk24;  
    uint32_t unk28;  
    uint32_t value;  
};

struct Node_14194d8b0 {
    Node_14194d8b0* next;       
    void* unk08;                
    Target_14194d8b0* targetA;  
    Target_14194d8b0* targetB;  
    Target_14194d8b0* targetC;  
    void* unk28;                
    void* unk30;                
    void* unk38;                
    void* unk40;                
    void* unk48;                
    uint32_t flags;             
};

struct Owner_14194d8b0 {
    void* unk00;               
    void* unk08;               
    void* unk10;               
    void* unk18;               
    void* unk20;               
    void* unk28;               
    Node_14194d8b0* head;      
};

void hkgpMesh_copyPartIdToVerticesW(Owner_14194d8b0* owner)
{
    Node_14194d8b0* node = owner->head;
    while (node != 0)
    {
        node->targetA->value = node->flags | 0x3f000000;
        node->targetB->value = node->flags | 0x3f000000;
        node->targetC->value = node->flags | 0x3f000000;
        node = node->next;
    }
}
}   // namespace f4m_14194d8b0

// @f4 0x14194e010
// hkgpMesh::fetchAreaSortedTriangles   hkgpmesh.cpp:1631
namespace f4m_14194e020 {
// src: PC_PDB_2019 0x14194e020
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp: collects every triangle of the mesh (optionally
// resetting its plane id) and sorts them by area.

class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: PC_PDB_2019 (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }
    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
    }
    void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t);
        m_size++;
    }
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkgpMeshBase)
namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        char m_vertexData[0x44];
        int m_planeId;         // 54
    };
}

// src: PC_PDB_2019 (hkgpAbstractMesh<...>::List)
template <class T>
struct hkgpMeshList
{
    T* m_used;                 // 00
    int m_numUsed;             // 08
    T* m_free;                 // 10
    int m_numFree;             // 18
};

// src: PC_PDB_2019 (hkAlgorithm)
namespace hkAlgorithm
{
    template <class T, class L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <class T, class L>
    inline void quickSort(T* pArr, int numElem, L cmpLess)
    {
        if (numElem > 1)
            quickSortRecursive(pArr, 0, numElem - 1, cmpLess);
    }
}

// src: PC_PDB_2019 (hkgpMesh)
class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };

    void fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const;

    void* m_vtable;                                  // 00 hkReferencedObject
    int m_memSizeAndRefCount;                        // 08
    hkgpMeshList<hkgpMeshBase::Triangle> m_vertices; // 10
    hkgpMeshList<hkgpMeshBase::Triangle> m_triangles;// 30
};

void hkgpMesh::fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const
{
    triangles.clear();
    triangles.reserve(m_triangles.m_numUsed);
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        if (resetPlaneId)
            t->m_planeId = -1;
        triangles.pushBackUnchecked(t);
    }
    hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), SortByArea());
}
}   // namespace f4m_14194e020

// @f4 0x14194e7e0
// hkgpMesh::checkOverlap   hkgpmesh.cpp:1708
namespace f4m_14194e7f0 {
struct hkMemoryAllocator_14194e7f0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary(const void* tree, void* stack, void* wrapper);
}

struct __declspec(align(16)) hkAabb_14194e7f0 {
    __m128 m_min;
    __m128 m_max;
};

struct IConvexShape_14194e7f0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb_14194e7f0& getAabb(hkAabb_14194e7f0& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle_14194e7f0 {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape_14194e7f0* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper_14194e7f0 {
    CollideShapeTriangle_14194e7f0* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb_14194e7f0 m_aabb;
};

struct hkLifoAllocator_14194e7f0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_14194e7f0 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_14194e7f0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_14194e7f0* lifo = static_cast<hkLifoAllocator_14194e7f0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_14194e7f0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        hkLifoAllocator_14194e7f0* lifo = static_cast<hkLifoAllocator_14194e7f0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14194e7f0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh_14194e7f0 {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool checkOverlap(IConvexShape_14194e7f0* shape, float margin, bool earlyExit) const;
};

// Checks whether a convex shape overlaps the mesh dynamic tree using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e7f0
bool hkgpMesh_14194e7f0::checkOverlap(IConvexShape_14194e7f0* shape, float margin, bool earlyExit) const {
    CollideShapeTriangle_14194e7f0 query;
    query.m_margin = _mm_shuffle_ps(_mm_load_ss(&margin), _mm_load_ss(&margin), 0);
    query.m_mesh = m_mesh;
    query.m_shape = shape;
    query.m_outTriangles = 0;
    query.m_overlaps = false;
    query.m_earlyExit = earlyExit;

    hkAabb_14194e7f0 tmpAabb;
    const hkAabb_14194e7f0& aabb = shape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper_14194e7f0 wrapper;
        wrapper.m_query = &query;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray_14194e7f0 stack(0x40);
        hkcdTreeQueries_unary(tree, &stack, &wrapper);
    }
    return query.m_overlaps;
}
}   // namespace f4m_14194e7f0

// @f4 0x14194e980
// hkgpMesh::enumerateOverlaps   hkgpmesh.cpp:1720
namespace f4m_14194e990 {
struct hkMemoryAllocator_14194e990 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary(const void* tree, void* stack, void* wrapper);
}

struct __declspec(align(16)) hkAabb_14194e990 {
    __m128 m_min;
    __m128 m_max;
};

struct IConvexShape_14194e990 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb_14194e990& getAabb(hkAabb_14194e990& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle_14194e990 {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape_14194e990* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper_14194e990 {
    CollideShapeTriangle_14194e990* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb_14194e990 m_aabb;
};

struct hkLifoAllocator_14194e990 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_14194e990 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_14194e990(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_14194e990* lifo = static_cast<hkLifoAllocator_14194e990*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_14194e990() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        hkLifoAllocator_14194e990* lifo = static_cast<hkLifoAllocator_14194e990*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14194e990*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh_14194e990 {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool enumerateOverlaps(IConvexShape_14194e990* shape, void* outTriangles, float margin, bool earlyExit) const;
};

// Enumerates mesh triangles overlapping a convex shape using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e990
bool hkgpMesh_14194e990::enumerateOverlaps(IConvexShape_14194e990* shape, void* outTriangles, float margin, bool earlyExit) const {
    CollideShapeTriangle_14194e990 query;
    query.m_margin = _mm_shuffle_ps(_mm_load_ss(&margin), _mm_load_ss(&margin), 0);
    query.m_mesh = m_mesh;
    query.m_shape = shape;
    query.m_earlyExit = earlyExit;
    query.m_overlaps = false;
    query.m_outTriangles = outTriangles;

    hkAabb_14194e990 tmpAabb;
    const hkAabb_14194e990& aabb = shape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper_14194e990 wrapper;
        wrapper.m_query = &query;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray_14194e990 stack(0x40);
        hkcdTreeQueries_unary(tree, &stack, &wrapper);
    }
    return query.m_overlaps;
}
}   // namespace f4m_14194e990

// @f4 0x14194eb20
// hkgpMesh::isConcave   hkgpmesh.cpp:1733
namespace f4m_14194eb30 {
struct hkgpMeshBase
{
    struct Triangle;

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkgpMeshBase
{
public:
    static hkSimdFloat32 tetrahedronVolume6(Edge edge);
    bool isConcave(Edge edge, float tolerance) const;
};

// src: PC_PDB_2019 0x14194eb30
bool hkgpMesh::isConcave(Edge edge, float tolerance) const
{
    return tetrahedronVolume6(edge).isLess(hkSimdFloat32::fromFloat(tolerance));
}
}   // namespace f4m_14194eb30

// @f4 0x14194eb70
// hkgpMesh::tetrahedronVolume6   hkgpmesh.cpp:1739
namespace f4m_14194eb80 {
struct hkgpMeshBaseVertex
{
    char pad00[0x20];
    hkVector4f m_position;      // 0x20
};

struct hkgpMeshBaseTriangle
{
    char pad00[0x10];
    hkgpMeshBaseVertex* m_vertices[3];  // 0x10
    hkUint64 m_links[3];                // 0x28 (pointer + 2 tag bits)
};

namespace hkgpMeshBase
{
struct Edge
{
    hkgpMeshBaseTriangle* m_triangle;
    int m_index;
    static int prev(int i) { return (0x12 >> (i * 2)) & 3; }
};
}

class hkgpMesh
{
public:
    static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge edge);
};

// Havok header helper (real: ?tetrahedronVolume6@hkGeometryProcessing@@SA?AVhkSimdFloat32@@AEBVhkVector4f@@000@Z,
// out-of-line copy at 0x14182ec10 has this exact body); inlined into the target.
class hkGeometryProcessing
{
public:
    static hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        hkMatrix3f m;
        m.getColumn(0).setSub(b, a);
        m.getColumn(1).setSub(c, a);
        m.getColumn(2).setSub(d, a);
        return m.getDeterminant();
    }
};

// src: PC_PDB_2019 0x14194eb80
hkSimdFloat32 hkgpMesh::tetrahedronVolume6(hkgpMeshBase::Edge edge)
{
    hkUint64 link = edge.m_triangle->m_links[edge.m_index];
    int otherIndex = (int)(link & 3);
    hkgpMeshBaseTriangle* other = (hkgpMeshBaseTriangle*)(link & ~(hkUint64)3);
    if (!other)
        return hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    const hkVector4f& a = edge.m_triangle->m_vertices[edge.m_index]->m_position;
    const hkVector4f& b = other->m_vertices[otherIndex]->m_position;
    const hkVector4f& c = edge.m_triangle->m_vertices[hkgpMeshBase::Edge::prev(edge.m_index)]->m_position;
    const hkVector4f& d = other->m_vertices[hkgpMeshBase::Edge::prev(otherIndex)]->m_position;
    return hkGeometryProcessing::tetrahedronVolume6(a, b, c, d);
}
}   // namespace f4m_14194eb80

// @f4 0x14194ec20
// hkgpMesh::createTriangle   hkgpmesh.cpp:1750
namespace f4m_14194ec30 {
struct Payload_141947e20;

struct Vec3_14194ec30 {
    float x;
    float y;
    float z;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Node_14194ec30 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int32_t unk50;
};

Node_14194ec30* hkgpAbstractMeshDefinitions_List_allocate_3(void* owner);
void hkgpMesh_setPlane(void*,Payload_141947e20*,Payload_141947e20*,Payload_141947e20*,void*,bool);

Node_14194ec30* hkgpMesh_createTriangle(void* owner, Vec3_14194ec30* a, Vec3_14194ec30* b, Vec3_14194ec30* c)
{
    Node_14194ec30* node = hkgpAbstractMeshDefinitions_List_allocate_3((uint8_t*)owner + 0x28);
    node->unk50 = -1;

    uint64_t* zeroSlots = &node->unk28;
    zeroSlots[0] = 0;
    zeroSlots[1] = 0;
    zeroSlots[2] = 0;

    node->unk10 = a;
    node->unk18 = b;
    node->unk20 = c;
    hkgpMesh_setPlane(owner, (Payload_141947e20*)((Vec3_14194ec30*)((uint8_t*)a + 0x20)), (Payload_141947e20*)((Vec3_14194ec30*)((uint8_t*)b + 0x20)),
                  (Payload_141947e20*)((Vec3_14194ec30*)((uint8_t*)c + 0x20)), (void*)&node->unk40, 1);
    return node;
}
}   // namespace f4m_14194ec30

// @f4 0x14194ecc0
// hkgpMesh::findEdge   hkgpmesh.cpp:1763
namespace f4m_14194ecd0 {
struct Node_14194ecd0 {
    Node_14194ecd0* next;
    void* prev;
    uint64_t vertices[3];
};

static inline const uint64_t* slotPtr_14194ecd0(const Node_14194ecd0* node, uint64_t offset)
{
    return reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(node) + 16 + offset);
}

struct Context_14194ecd0 {
    uint8_t pad00[0x30];
    Node_14194ecd0* head;
};

struct Result_14194ecd0 {
    Node_14194ecd0* node;
    union {
        struct {
            uint32_t index;
            uint32_t unk0c;
        } pair;
        uint64_t raw;
    } data;
};

namespace hkgpMeshBase {
struct Vertex;
struct Edge {
    void* triangle;
    uint32_t index;
    uint32_t pad;
};
}
struct hkgpMesh {
    hkgpMeshBase::Edge findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const;
};

extern "C" {
extern Result_14194ecd0 DAT_145b07e60;
extern uint32_t DAT_145b07e70;
}

// src: PC_PDB_2019 0x14194ecd0
hkgpMeshBase::Edge hkgpMesh::findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const
{
    const Context_14194ecd0* context = reinterpret_cast<const Context_14194ecd0*>(this);
    const uint64_t first = reinterpret_cast<uint64_t>(s);
    const uint64_t second = reinterpret_cast<uint64_t>(e);
    hkgpMeshBase::Edge edge;
    Result_14194ecd0* result = reinterpret_cast<Result_14194ecd0*>(&edge);
    for (Node_14194ecd0* node = context->head; node; node = node->next) {
        int j = 2;
        for (int i = 0; i < 3; ++i) {
            if (node->vertices[j] == first && node->vertices[i] == second) {
                result->node = node;
                result->data.pair.index = j;
                return edge;
            }
            j = i;
        }
    }
    Result_14194ecd0* out = result;
    uint32_t guard = DAT_145b07e70;
    Node_14194ecd0* fallbackNode;
    if ((guard & 1u) == 0) {
        DAT_145b07e60.node = 0;
        DAT_145b07e60.data.pair.index = 0;
        DAT_145b07e70 = guard | 1u;
        fallbackNode = 0;
    } else {
        fallbackNode = DAT_145b07e60.node;
    }
    uint64_t cachedRaw = DAT_145b07e60.data.raw;
    out->node = fallbackNode;
    out->data.raw = cachedRaw;
    return edge;
}
}   // namespace f4m_14194ecd0

// @f4 0x14194ed80
// hkgpMesh::flipEdge   hkgpmesh.cpp:1776
namespace f4m_14194ed90 {
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
typedef unsigned __int64 Uid;

class hkgpMeshBase
{
public:
    class Vertex;
    class Triangle;
    struct Edge;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (vertices and links after the list item)
class hkgpMeshBase::Triangle
{
public:
    hkgpMeshBase::Triangle* m_next;
    hkgpMeshBase::Triangle* m_prev;
    hkgpMeshBase::Vertex* m_vertices[3];
    Uid m_links[3];

    hkgpMeshBase::Vertex*& vertex(int i) { return m_vertices[i]; }
    Uid& link(int i) { return m_links[i]; }
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and hkgpTopology.inl
struct hkgpMeshBase::Edge
{
public:
    Edge(hkgpMeshBase::Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    Edge(Uid uid)
    {
        m_index = (unsigned)(uid & 3);
        m_triangle = (hkgpMeshBase::Triangle*)(uid & ~(Uid)3);
    }

    bool isValid() const { return m_triangle != 0; }

    Edge link() const { return Edge(m_triangle->link(m_index)); }
    Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
    Edge prev() const { return Edge(m_triangle, ip2mod3(m_index)); }

    hkgpMeshBase::Vertex*& start() const { return m_triangle->vertex(m_index); }
    hkgpMeshBase::Vertex*& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
    Uid uid() const { return (Uid)m_triangle + m_index; }

    void bind(const Edge& edge) const
    {
        m_triangle->link(m_index) = edge.uid();
        if (edge.isValid())
            edge.m_triangle->link(edge.m_index) = uid();
    }

    static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
    static unsigned ip2mod3(unsigned i) { return (0x12 >> (i << 1)) & 3; }

    hkgpMeshBase::Triangle* m_triangle;
    unsigned m_index;
};

// The empty edge of Edge::null() and its initialization guard, shared with the other users of that helper,
// written out here as the compiler generates them (guard test, zero construction), because the checker
// binds only placeholders for them. The human form, with the static inside null(), does not bind to the
// shared static and guard, so it cannot be used here.
extern hkgpMeshBase::Edge DAT_145b07e60; // ?e@?6??removePartFromClassification@hkgpMesh@@QEAAXHAEBVhkTransformf@@PEBV2@_N@Z@4UEdge@hkgpMeshBase@@A
extern unsigned int DAT_145b07e70;

class hkgpConvexHull;

// src: PDB 1.10.155 (member layout of hkgpMesh)
class hkgpMesh
{
public:
    struct IConvexOverlap;

    hkgpMeshBase::Edge flipEdge(hkgpMeshBase::Edge e) const;

    uint8_t unknown000[0x40];
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x14194ed90
hkgpMeshBase::Edge hkgpMesh::flipEdge(hkgpMeshBase::Edge e) const
{
    const hkgpMeshBase::Edge lk = e.link();
    if (lk.isValid())
    {
        const hkgpMeshBase::Edge sideA = e.next().link(); // Q14: link across the next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge sideB = e.prev().link(); // link across the previous edge, read before the first rebinding changes it
        const hkgpMeshBase::Edge farA = lk.next().link(); // Q14: link across the linked edge's next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge farB = lk.prev().link(); // link across the linked edge's previous edge, read before the first rebinding changes it
        e.start() = lk.apex();
        lk.start() = e.apex();
        e.prev().bind(lk.prev());
        e.next().bind(sideA);
        e.bind(farB);
        lk.next().bind(farA);
        lk.bind(sideB);
        return e.prev();
    }

    if ((DAT_145b07e70 & 1) == 0)
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}
}   // namespace f4m_14194ed90

// @f4 0x14194f530
// hkgpMesh::removeTriangle   hkgpmesh.cpp:1871
namespace f4m_14194f540 {
struct hkgpMeshBase
{
    struct Vertex;

    // A mesh triangle: list links, its three vertices, and for each edge the link to the neighbouring triangle's edge
    // (that triangle's address with the edge index, 0-2, in the low two bits; 0 when the edge is open).
    struct Triangle
    {
        Triangle* m_prev;           // 0x00
        Triangle* m_next;           // 0x08
        Vertex*   m_vertices[3];    // 0x10
        hkUlong   m_links[3];       // 0x28
    };

    // A triangle edge: the triangle and the edge index (0-2), decoded from a link.
    struct Edge
    {
        Edge(hkUlong link)
        {
            m_index = int(link & 3);
            m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        }

        Triangle* m_triangle;
        int       m_index;
    };
};

// One of the mesh's element lists (hkgpAbstractMesh keeps one for vertices and one for triangles); its insides are not
// modelled here.
struct hkgpMeshList
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void hkgpAbstractMeshDefinitions_List_release(hkgpMeshList* triangles, hkgpMeshBase::Triangle* triangle);   // returns a triangle to the list

class hkgpMesh
{
public:
    void removeTriangle(hkgpMeshBase::Triangle* t);

    hkgpMeshList m_vertices;    // 0x00
    hkgpMeshList m_triangles;   // 0x28
};

// src: PC_PDB_2019 0x14194f540
void hkgpMesh::removeTriangle(hkgpMeshBase::Triangle* t)
{
    // Unlink each edge from its neighbour, then clear the triangle's own link.
    for (int i = 0; i < 3; ++i)
    {
        hkUlong& link = t->m_links[i];
        if ((link >> 2) != 0)
        {
            hkgpMeshBase::Edge neighbour(link);
            neighbour.m_triangle->m_links[neighbour.m_index] = 0;
        }
        link = 0;
    }
    hkgpAbstractMeshDefinitions_List_release(&m_triangles, t);
}
}   // namespace f4m_14194f540

// @f4 0x14194f5b0
// hkgpMesh::sortTrianglesByArea   hkgpmesh.cpp:1880
namespace f4m_14194f5c0 {
// src: PC_PDB_2019 0x14194f5c0

extern const __m128 hkMath_hkSse_floatThree;  // three
extern const __m128 hkMath_hkSse_floatHalf;  // half

struct hkgpMeshVertex_14194f5c0
{
    char pad00[32];
    hkVector4f m_position;
};

struct hkgpMeshTriangle_14194f5c0
{
    hkgpMeshTriangle_14194f5c0* m_next;
    hkgpMeshTriangle_14194f5c0* m_prev;
    hkgpMeshVertex_14194f5c0* m_vertices[3];
};

class hkgpMesh
{
    char pad00[48];
    hkgpMeshTriangle_14194f5c0* m_firstTriangle;
public:
    void sortTrianglesByArea(float fsign);
};

// Compute length<3> with quadReciprocalSquareRoot using DAT constants directly,
// then multiply by the sign broadcast. This is hkgpMesh::sortTrianglesByArea's
// per-triangle signed area helper.
static inline hkSimdFloat32 signedTriangleArea(const hkgpMeshTriangle_14194f5c0* tri, const hkQuadFloat32& signQuad)
{
    hkVector4f e0;
    hkVector4f e1;
    hkVector4f n;
    e0.setSub(tri->m_vertices[1]->m_position, tri->m_vertices[0]->m_position);
    e1.setSub(tri->m_vertices[2]->m_position, tri->m_vertices[0]->m_position);
    n.setCross(e0, e1);

    // length<3>() with HK_ACC_MID (quadReciprocalSquareRoot) + HK_SQRT_SET_ZERO
    const __m128 half = hkMath_hkSse_floatHalf;
    const __m128 three = hkMath_hkSse_floatThree;
    const __m128 sq = _mm_mul_ps(n.m_quad, n.m_quad);
    const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0x00));
    const __m128 sum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0xaa), xySum);
    const __m128 zeroMask = _mm_cmple_ps(sum, _mm_setzero_ps());
    const __m128 est = _mm_rsqrt_ps(sum);
    const __m128 estSq = _mm_mul_ps(_mm_mul_ps(est, sum), est);
    const __m128 halfEst = _mm_mul_ps(est, half);
    const __m128 refined = _mm_mul_ps(_mm_mul_ps(_mm_sub_ps(three, estSq), halfEst), sum);
    const __m128 invSqrt = _mm_andnot_ps(zeroMask, refined);
    const __m128 signedLen = _mm_mul_ps(invSqrt, signQuad);
    return hkSimdFloat32::convert(signedLen);
}

void hkgpMesh::sortTrianglesByArea(float fsign)
{
    const hkQuadFloat32 signQuad = _mm_shuffle_ps(_mm_load_ss(&fsign), _mm_load_ss(&fsign), 0);
    bool changed;
    do
    {
        changed = false;
        hkgpMeshTriangle_14194f5c0* cur = m_firstTriangle;
        hkSimdFloat32 curArea = signedTriangleArea(cur, signQuad);
        for (;;)
        {
            if (!cur->m_next)
                break;
            hkgpMeshTriangle_14194f5c0* t = cur->m_next;
            hkSimdFloat32 area = signedTriangleArea(t, signQuad);
            if (area.isGreater(curArea))
            {
                hkgpMeshTriangle_14194f5c0* p = t->m_prev;
                if (p)
                {
                    hkgpMeshTriangle_14194f5c0* a = t->m_next;
                    hkgpMeshTriangle_14194f5c0* b = p->m_prev;
                    if (a)
                    {
                        a->m_prev = p;
                        p->m_next = a;
                    }
                    else
                    {
                        p->m_next = 0;
                    }
                    if (b)
                    {
                        b->m_next = t;
                        t->m_prev = b;
                    }
                    else
                    {
                        m_firstTriangle = t;
                        t->m_prev = 0;
                    }
                    p->m_prev = t;
                    t->m_next = p;
                }
                changed = true;
            }
            curArea = area;
            cur = t;
        }
    } while (changed);
}
}   // namespace f4m_14194f5c0

// @f4 0x14194fa00
// hkgpMesh::projectPointOnSurface   hkgpmesh.cpp:1934
namespace f4m_14194fa10 {
// hkgpMesh::projectPointOnSurface (0x14194fa10); minimal class copy, only the two members used
extern const hkSimdFloat32 DAT_143828570;
class hkgpMesh
{
public:
    hkSimdFloat32 projectPointOnSurface(float offset, const hkVector4f& projection, hkVector4f& point, int iterations) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f& p, hkVector4f& normal, hkVector4fComparison& inside) const;
};

hkSimdFloat32 hkgpMesh::projectPointOnSurface(float offset, const hkVector4f& projection, hkVector4f& point, int iterations) const
{
    hkSimdFloat32 result;
    hkVector4f normal;
    hkVector4fComparison inside;
    hkSimdFloat32 sq;
    hkSimdFloat32 off;
    off.setFromFloat(offset);
    normal.setZero();
    result.setZero();
    hkSimdFloat32 maxDist;
    maxDist = off * DAT_143828570;
    for (int i = 0; i < iterations; ++i)
    {
        sq = squaredDistanceToPoint(point, normal, inside);
        result = sq.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        result.setClamped(result, -maxDist, maxDist);
        result.setFlipSign(result, inside);
        hkSimdFloat32 delta;
        delta = off - result;
        hkVector4f t;
        t.setMul(normal, delta);
        t.mul(projection);
        hkSimdFloat32 s = t.horizontalAdd<3>();
        point.addMul(s, projection);
    }
    return result;
}
}   // namespace f4m_14194fa10

// @f4 0x141951410
// hkgpMesh::reportBadAreaTriangle   hkgpmesh.cpp:2417
namespace f4m_141951420 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportBadAreaTriangle(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951420

// @f4 0x141951420
// hkgpMesh::reportBadEdgeLength   hkgpmesh.cpp:2422
namespace f4m_141951430 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportBadEdgeLength(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951430

// @f4 0x141951430
// hkgpMesh::reportDuplicatedEdge   hkgpmesh.cpp:2427
namespace f4m_141951440 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportDuplicatedEdge(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951440

// @f4 0x141951440
// hkgpMesh::reportInvalidEdgeWinding   hkgpmesh.cpp:2432
namespace f4m_141951450 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportInvalidEdgeWinding(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951450

// @f4 0x141951450
// hkgpMesh::hasValidTopology   hkgpmesh.cpp:2438
namespace f4m_141951460 {
struct StringBuilder_141951460
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    char text[0x200];           
};

extern const char DAT_142c4c16c[];

int hkgpAbstractMesh_checkTopology(void* object, bool flag);
void hkErrStream_ctor(StringBuilder_141951460* builder, char* buffer, uint32_t capacity);
StringBuilder_141951460* hkOstream_op_shift_left(StringBuilder_141951460* message, const char* text);
StringBuilder_141951460* hkOstream_op_shift_left_2(StringBuilder_141951460* message, int value);
int hkError_messageError(uint32_t id, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(StringBuilder_141951460* builder);

bool hkgpMesh_hasValidTopology(void* object, bool verbose)
{
    int result = hkgpAbstractMesh_checkTopology(object, true);
    if (verbose && result)
    {
        StringBuilder_141951460 builder;
        hkErrStream_ctor(&builder, builder.text, 0x200);
        hkOstream_op_shift_left(hkOstream_op_shift_left_2(hkOstream_op_shift_left(&builder, "Invalid mesh topology ("), result), DAT_142c4c16c);
        if (hkError_messageError(0x4c5c2afa, builder.text, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0x98a))
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    return result == 0;
}
}   // namespace f4m_141951460

// @f4 0x141951640
// hkgpMesh::bindEdgeList   hkgpmesh.cpp:2481
namespace f4m_141951650 {
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        uint64_t unk00;
        uint64_t unk08;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        inline hkUlong uid() const
        {
            return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index);
        }

        inline int nextIndex() const
        {
            return static_cast<int>((static_cast<hkInt64>(9) >> (m_index * 2)) & 3);
        }

        inline Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        inline Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex()];
        }
    };
};

class hkgpMesh
{
public:
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);
};

// src: PC_PDB_2019 0x141951650
void hkgpMesh::bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges)
{
    for (int i = 0; i < edges.getSize(); ++i)
    {
        for (int j = i + 1; j < edges.getSize(); ++j)
        {
            const hkgpMeshBase::Edge& ei = edges[i];
            const hkgpMeshBase::Edge& ej = edges[j];
            bool bound = false;
            if (!ej.m_triangle || (ei.start() == ej.end() && ei.end() == ej.start()))
            {
                ei.m_triangle->m_links[ei.m_index] = ej.uid();
                if (ej.m_triangle)
                {
                    ej.m_triangle->m_links[ej.m_index] = ei.uid();
                }
                bound = true;
            }
            if (bound)
            {
                edges.removeAt(j);
                edges.removeAt(i);
                --i;
                break;
            }
        }
    }
}
}   // namespace f4m_141951650

// @f4 0x141953e90
// hkgpMesh::removePartTriangles   hkgpmesh.cpp:2888
namespace f4m_141953ea0 {
namespace hkgpMeshBase { struct Triangle { Triangle* m_next; uint8_t m_data[0x48]; int m_partId; }; }
class hkgpMesh {
public:
    void removeTriangle(hkgpMeshBase::Triangle* t);
    void removePartTriangles(int id);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkgpMeshBase::Triangle* m_triangles;   // 30 (list head)
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint8_t unk88;
    bool m_hasPartIds;                     // 89
};

// src: PC_PDB_2019 0x141953ea0
void hkgpMesh::removePartTriangles(int id) {
    for (hkgpMeshBase::Triangle* t = m_triangles; t;) {
        hkgpMeshBase::Triangle* next = t->m_next;
        if (t->m_partId == id)
            removeTriangle(t);
        t = next;
    }
    m_hasPartIds = false;
}
}   // namespace f4m_141953ea0

// @f4 0x141953f00
// hkgpMesh::removePlaneTriangles   hkgpmesh.cpp:2900
namespace f4m_141953f10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* next;
        uint8_t unknown008[0x4C];
        int32_t plane;
    };
}

class hkgpMesh
{
public:
    void removeTriangle(hkgpMeshBase::Triangle* triangle);

    uint8_t unknown000[0x30];
    hkgpMeshBase::Triangle* planeTriangles;
    uint8_t unknown038[0x51];
    uint8_t unknown089;
};

void hkgpMesh_removePlaneTriangles(hkgpMesh* object, int32_t plane)
{
    hkgpMeshBase::Triangle* triangle = object->planeTriangles;
    if (triangle != NULL)
    {
        while (triangle != NULL)
        {
            hkgpMeshBase::Triangle* next = triangle->next;
            if (triangle->plane == plane)
                object->removeTriangle(triangle);
            triangle = next;
        }
        object->unknown089 = (uint8_t)triangle;
    }
    else
    {
        object->unknown089 = 0;
    }
}
}   // namespace f4m_141953f10

// @f4 0x141953f70
// hkgpMesh::remapPlaneIndex   hkgpmesh.cpp:2912
namespace f4m_141953f80 {
void hkgpMesh_remapPlaneIndex(int64_t argument1,int argument2,uint32_t argument3)
{
  uint64_t *value1;
  uint64_t *value2;

  value2 = *(uint64_t **)(argument1 + 0x30);
  while (value1 = value2, value1 != (uint64_t *)0x0) {
    value2 = (uint64_t *)*value1;
    if (*(int *)((int64_t)value1 + 0x54) == argument2) {
      *(uint32_t *)((int64_t)value1 + 0x54) = argument3;
    }
  }
  return;
}
}   // namespace f4m_141953f80

// @f4 0x141953fa0
// hkgpMesh::removePartFromClassification   hkgpmesh.cpp:2923
namespace f4m_141953fb0 {
extern uint32_t DAT_145b07e70;
extern uint64_t DAT_145b07e68;
struct Edge_141953fb0 { uint64_t m_triangle; uint32_t m_index; };
extern Edge_141953fb0 DAT_145b07e60;
extern const __m128 DAT_143828580;
extern const __m128 DAT_143828660;
extern const __m128 DAT_143828460;

__declspec(align(16)) struct Vec4_141953fb0
{
    float x;                          
    float y;                          
    float z;                          
    float w;                          
};

struct Transform_141953fb0
{
    Vec4_141953fb0 col0;              
    Vec4_141953fb0 col1;              
    Vec4_141953fb0 col2;              
    Vec4_141953fb0 col3;              
};

struct VertexHolder_141953fb0
{
    uint8_t unk00[0x20];              
    Vec4_141953fb0 position;          
};

struct Triangle_141953fb0
{
    Triangle_141953fb0* next;         
    uint8_t unk08[0x08];              
    VertexHolder_141953fb0* vertexA;  
    VertexHolder_141953fb0* vertexB;  
    VertexHolder_141953fb0* vertexC;  
    uint8_t unk28[0x28];              
    int32_t classification;           
};

struct Mesh_141953fb0
{
    uint8_t unk00[0x30];              
    Triangle_141953fb0* triangles;    
    uint8_t unk38[0x51];              
    uint8_t flag89;                   
};

struct Location_141953fb0
{
    Vec4_141953fb0 field00;           
    Vec4_141953fb0 field10;           
    Vec4_141953fb0 field20;           
    Vec4_141953fb0 field30;           
    Vec4_141953fb0 field40;           
    Vec4_141953fb0 field50;           
    uint32_t field60;                 
    uint64_t field68;                 
    uint64_t field70;                 
};

void hkgpMesh_locate(const Mesh_141953fb0* mesh, const Vec4_141953fb0& point, Location_141953fb0& location, bool check);
void hkgpMesh_removeTriangle(Mesh_141953fb0* mesh, Triangle_141953fb0* triangle);

void hkgpMesh_removePartFromClassification(Mesh_141953fb0* self, int classification, const Transform_141953fb0& transform,
                   const Mesh_141953fb0* other, bool check)
{
    Triangle_141953fb0* triangle = self->triangles;
    if (triangle != 0)
    {
        const bool input = check;
        Location_141953fb0 location;

        while (triangle != 0)
        {
            Triangle_141953fb0* next = triangle->next;
            if (triangle->classification == classification)
            {
                VertexHolder_141953fb0* vertexA = triangle->vertexA;
                VertexHolder_141953fb0* vertexB = triangle->vertexB;
                location.field60 = 0;
                __m128 bpos = _mm_load_ps(&vertexB->position.x);
                __m128 sum = _mm_add_ps(bpos, _mm_load_ps(&vertexA->position.x));
                Vec4_141953fb0 point;
                _mm_store_ps(&point.x, sum);
                __m128 cpos = _mm_load_ps(&triangle->vertexC->position.x);
                __m128 centroid = _mm_mul_ps(_mm_add_ps(cpos, sum), DAT_143828580);
                uint32_t flags = DAT_145b07e70;

                __m128 yv = _mm_shuffle_ps(centroid, centroid, 0x55);
                __m128 xv = _mm_shuffle_ps(centroid, centroid, 0x00);
                __m128 zv = _mm_shuffle_ps(centroid, centroid, 0xaa);
                __m128 transformed = _mm_mul_ps(yv, _mm_load_ps(&transform.col1.x));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(xv, _mm_load_ps(&transform.col0.x)));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(zv, _mm_load_ps(&transform.col2.x)));
                transformed = _mm_add_ps(transformed, _mm_load_ps(&transform.col3.x));
                _mm_store_ps(&point.x, transformed);

                if ((flags & 1) == 0)
                {
                    *(uint32_t*)&DAT_145b07e68 = 0;
                    DAT_145b07e70 = flags | 1;
                    DAT_145b07e60.m_triangle = 0;
                }
                uint64_t context = DAT_145b07e60.m_triangle;

                __m128 constant0 = DAT_143828660;
                __m128 constant1 = DAT_143828460;
                __m128 zero = _mm_setzero_ps();
                location.field68 = context;
                uint64_t extra = DAT_145b07e68;
                _mm_store_ps(&location.field00.x, zero);
                _mm_store_ps(&location.field10.x, zero);
                _mm_store_ps(&location.field20.x, zero);
                _mm_store_ps(&location.field40.x, constant0);
                _mm_store_ps(&location.field50.x, constant1);
                location.field70 = extra;

                hkgpMesh_locate(other, point, location, true);

                bool less = _mm_ucomilt_ss(_mm_load_ps(&location.field50.x), zero) != 0;
                if (less == input)
                    hkgpMesh_removeTriangle(self, triangle);
            }
            triangle = next;
        }
        self->flag89 = 0;
        return;
    }
    self->flag89 = 0;
}
}   // namespace f4m_141953fb0

// @f4 0x141955bf0
// hkgpMesh::checkEdgeCollapseConvex   hkgpmesh.cpp:3252
namespace f4m_141955c00 {
// hkgpMesh::checkEdgeCollapseConvex (0x141955c00); minimal class copy (PDB layouts: Triangle vertex ptrs at 0x10, links at 0x28; Vertex position at 0x20)
// ref: Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid), :54-100 (Edge next/link), hkgpTopology.inl:14,22 (ip1mod3/ip2mod3)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        char m_rest[0x48];
        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
    };
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong uid) { m_index = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(Triangle**)&uid; }
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Vertex* start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex* end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
    };
    hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const;
};

hkBool hkgpMesh::checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const
{
    const hkgpMeshBase::Triangle* t0 = edge.m_triangle;
    const hkgpMeshBase::Triangle* t1 = edge.link().m_triangle;
    const hkVector4f& p = edge.end()->m_position;
    for (int i = 0; i < fan.m_edges.getSize(); ++i)
    {
        hkgpMeshBase::Edge e = fan.m_edges[i];
        if (e.m_triangle == t0 || e.m_triangle == t1) continue;
        const hkVector4f& a = e.start()->m_position;
        const hkVector4f& b = e.m_triangle->vertex(hkgpMeshBase::Edge::ip1mod3(e.m_index))->m_position;
        const hkVector4f& c = e.m_triangle->vertex(hkgpMeshBase::Edge::ip2mod3(e.m_index))->m_position;
        hkVector4f e0, e1, n0, f0, f1, n1;
        e0.setSub(b, a);
        e1.setSub(c, a);
        n0.setCross(e0, e1);
        f0.setSub(b, p);
        f1.setSub(c, p);
        n1.setCross(f0, f1);
        hkSimdFloat32 z; z.setZero();
        if (n1.dot<3>(n0).isLess(z)) return false;
    }
    return true;
}
}   // namespace f4m_141955c00

// @f4 0x1419575c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsWithEarlyExit<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,CollideShapeTriangle>   hkcdtreequeries.inl:230
namespace f4m_1419575d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1419575d0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1419575d0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1419575d0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot_1419575d0;

struct DynamicStack_1419575d0 {
    Slot_1419575d0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1419575d0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1419575d0(int32_t cap);
    __forceinline ~DynamicStack_1419575d0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1419575d0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1419575d0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1419575d0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1419575d0(hkLifoAllocator_1419575d0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1419575d0(hkLifoAllocator_1419575d0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1419575d0::DynamicStack_1419575d0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1419575d0* alloc = (hkLifoAllocator_1419575d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1419575d0) + 0x7f) & ~0x7f;
    Slot_1419575d0* p = (Slot_1419575d0*)FastBlockAlloc_1419575d0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1419575d0::~DynamicStack_1419575d0() {
    Slot_1419575d0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1419575d0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1419575d0* alloc = (hkLifoAllocator_1419575d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1419575d0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1419575d0));
    }
}

struct hkAabb_1419575d0 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_1419575d0 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_1419575d0 aabb;
};

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_1419575d0& stack, AabbEarlyExitWrap_1419575d0& wrap);

// src: PC_PDB_2019 0x1419575d0
void aabbOverlapsWithEarlyExit_1419575d0(const void* tree, const hkAabb_1419575d0& aabb, void* query) {
    AabbEarlyExitWrap_1419575d0 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_1419575d0 stack(64);
    hkcdTreeQueries_unary(tree, stack, wrap);
}
}   // namespace f4m_1419575d0

// @f4 0x141957710
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsWithEarlyExit<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkgpMeshInternals::SimpleCollector>   hkcdtreequeries.inl:230
namespace f4m_141957720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141957720 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141957720 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141957720*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot_141957720;

struct DynamicStack_141957720 {
    Slot_141957720* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141957720* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141957720(int32_t cap);
    __forceinline ~DynamicStack_141957720();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141957720 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141957720* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141957720* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141957720(hkLifoAllocator_141957720* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141957720(hkLifoAllocator_141957720* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141957720::DynamicStack_141957720(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141957720* alloc = (hkLifoAllocator_141957720*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141957720) + 0x7f) & ~0x7f;
    Slot_141957720* p = (Slot_141957720*)FastBlockAlloc_141957720(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141957720::~DynamicStack_141957720() {
    Slot_141957720* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141957720) + 0x7f) & ~0x7f;
    hkLifoAllocator_141957720* alloc = (hkLifoAllocator_141957720*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141957720(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141957720));
    }
}

struct hkAabb_141957720 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141957720 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141957720 aabb;
};

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_141957720& stack, AabbEarlyExitWrap_141957720& wrap);

// src: PC_PDB_2019 0x141957720
void aabbOverlapsWithEarlyExit_141957720(const void* tree, const hkAabb_141957720& aabb, void* query) {
    AabbEarlyExitWrap_141957720 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141957720 stack(64);
    hkcdTreeQueries_unary_2(tree, stack, wrap);
}
}   // namespace f4m_141957720

// @f4 0x141957860
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsWithEarlyExit<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkgpMeshInternals::TriangleOverlap>   hkcdtreequeries.inl:230
namespace f4m_141957870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141957870 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141957870 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141957870*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot_141957870;

struct DynamicStack_141957870 {
    Slot_141957870* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141957870* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141957870(int32_t cap);
    __forceinline ~DynamicStack_141957870();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141957870 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141957870* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141957870* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141957870(hkLifoAllocator_141957870* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141957870(hkLifoAllocator_141957870* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141957870::DynamicStack_141957870(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141957870* alloc = (hkLifoAllocator_141957870*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141957870) + 0x7f) & ~0x7f;
    Slot_141957870* p = (Slot_141957870*)FastBlockAlloc_141957870(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141957870::~DynamicStack_141957870() {
    Slot_141957870* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141957870) + 0x7f) & ~0x7f;
    hkLifoAllocator_141957870* alloc = (hkLifoAllocator_141957870*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141957870(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141957870));
    }
}

struct hkAabb_141957870 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141957870 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141957870 aabb;
};

extern "C" void hkcdTreeQueries_unary_3(const void* tree, DynamicStack_141957870& stack, AabbEarlyExitWrap_141957870& wrap);

// src: PC_PDB_2019 0x141957870
void aabbOverlapsWithEarlyExit_141957870(const void* tree, const hkAabb_141957870& aabb, void* query) {
    AabbEarlyExitWrap_141957870 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141957870 stack(64);
    hkcdTreeQueries_unary_3(tree, stack, wrap);
}
}   // namespace f4m_141957870

// @f4 0x141957b00
// hkgpJobQueue::appendJob<hkgpMeshInternals::ConcaveEdgeJob::Handle>   hkgpjobqueue.h:78
namespace f4m_141957b10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t DAT_142de1300[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkgpJobQueue_push(uint64_t, uint64_t);

void hkgpJobQueue_appendJob(uint64_t argument1,uint64_t *argument2,uint32_t argument3)
{
  int64_t value1;
  uint64_t *value2;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value2 = (uint64_t *)
           ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value2 != (uint64_t *)0x0) {
    *(uint32_t *)(value2 + 1) = 0xffffffff;
    *(uint32_t *)((int64_t)value2 + 0xc) = argument3;
    *(uint32_t *)(value2 + 3) = 0;
    *(uint32_t *)((int64_t)value2 + 0x1c) = 0x80000008;
    value2[2] = (uint64_t)(value2 + 4);
    *value2 = reinterpret_cast<uint64_t>(DAT_142de1300);
    value2[8] = *argument2;
  }
  hkgpJobQueue_push((uint64_t)(argument1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_141957b10

// @f4 0x141957b90
// hkgpTopology::Edge<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkgpMeshBase::Vertex *>::applyFan<hkgpMesh::CollapseEdgePolicy>   hkgptopology.inl:103
namespace f4m_141957ba0 {
// hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy&) const
// src: PC_PDB_2019 0x141957ba0 (function and parameter names)
// src: PDB 1.10.155 (hkgpMeshBase::Edge, Vertex, Triangle and hkgpMesh::CollapseEdgePolicy: members and layouts; reduced stand-ins, no header of hkgpMesh ships)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology, Edge, applyFan)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, the same files (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE turnCcw() const { return (link().next()); }
        __forceinline EDGE turnCw() const { return (prev().link()); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline EDGE self() const { return (EDGE(m_triangle, m_index)); }
        __forceinline bool operator==(const EDGE& e) const { return (uid() == e.uid()); }
        __forceinline bool operator!=(const EDGE& e) const { return (uid() != e.uid()); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };};

struct hkgpMeshBase
{
    struct Vertex
    {
    };

    struct Triangle;
    struct Edge;

    struct EmptyBase
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, EmptyBase, Vertex*>
    {
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, unsigned i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
        Edge(const hkgpTopology::Uid& id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* t);

    struct CollapseEdgePolicy
    {
        bool operator()(const hkgpMeshBase::Edge& e)
        {
            e.start() = m_vertex;
            if (m_updatePlanes)
            {
                m_mesh->updatePlane(e.triangle());
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkgpMeshBase::Vertex* m_vertex;
        bool m_updatePlanes;
    };
};

// The SDK's applyFan, the library-template body, for this instance.
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy& fnc) const
{
    hkgpMeshBase::Edge base(self());
    hkgpMeshBase::Edge curr(base);
    do
    {
        if (fnc(curr))
            curr = curr.turnCw();
        else
            return false;
    } while (curr.isValid() && (curr != base));
    if (!curr.isValid())
    {
        curr = base.turnCcw();
        while (curr.isValid())
        {
            if (fnc(curr))
                curr = curr.turnCcw();
            else
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141957ba0

// @f4 0x141957cf0
// hkgpTopology::Edge<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkgpMeshBase::Vertex *>::applyFan<hkgpMesh::CollapseMetric>   hkgptopology.inl:103
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141957d00 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const hkSimdFloat32 DAT_143828680; // Float epsilon, broadcast to all lanes.

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        Vertex* m_vertices[3];
        hkUlong m_links[3]; // Adjacent triangle pointer plus its two-bit edge index.
    };

    struct Edge;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_previous;
    char m_attributes[0x10];
    hkVector4f m_position;
};

namespace hkgpTopology
{
template <class Derived, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef Derived MeshEdge;

    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong link)
    {
        m_index = int(link) & 3;
        m_triangle = linkedTriangle(link);
    }

    // Two bits per edge store the next and previous indices in a triangle.
    static int nextIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    bool isValid() const { return m_triangle != 0; }
    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    MeshEdge inverse() const { return MeshEdge(m_triangle->m_links[m_index]); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        MeshEdge opposite = inverse();
        opposite.m_index = nextIndex(opposite.m_index);
        return opposite;
    }

    template <class Operation>
    bool applyFan(Operation& operation) const;

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*> Base;

    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong link) : Base(link) {}
};

class hkgpMesh
{
public:
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);

    struct CollapseMetric
    {
        __forceinline bool operator()(const hkgpMeshBase::Edge& edge)
        {
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            hkVector4f sideA, sideB, normal;
            {
                sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
                sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
                normal.setCross(sideA, sideB);
                hkSimdFloat32 oldArea;
                oldArea = normal.length<3>();
                m_oldArea.add(oldArea);
            }
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            // Measure the proposed collapse without leaving the vertex moved.
            const hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            hkSimdFloat32 newArea;
            newArea = normal.length<3>();
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(DAT_143828680))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };
};

// src: shared symbol map 0x141957d00
template <class Derived, class Vertex, class Triangle, class VertexHandle>
template <class Operation>
bool hkgpTopology::Edge<Derived, Vertex, Triangle, VertexHandle>::applyFan(Operation& operation) const
{
    const MeshEdge first(m_triangle, m_index);
    MeshEdge edge = first;
    do
    {
        if (!operation(edge))
            return false;
        edge = edge.nextAroundStart();
    } while (edge.isValid() && edge.key() != first.key());

    if (edge.isValid())
        return true;

    // At an open boundary, visit the rest of the fan in the other direction.
    for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
    {
        if (!operation(edge))
            return false;
    }
    return true;
}

template bool hkgpMeshBase::Edge::Base::applyFan<hkgpMesh::CollapseMetric>(hkgpMesh::CollapseMetric&) const;
}   // namespace f4m_141957d00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141958140
// hkgpTopology::Edge<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkgpMeshBase::Vertex *>::applyFan<hkgpMesh::FanEdgeCollector>   hkgptopology.inl:103
namespace f4m_141958150 {
namespace hkgpTopology
{
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEXREF>
    struct Edge
    {
        TRIANGLE* m_triangle;
        int m_index;

        Edge() {}
        Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}

        static int next(int i) { return (9 >> (i << 1)) & 3; }
        static int prev(int i) { return (18 >> (i << 1)) & 3; }

        hkUlong uid() const { return (hkUlong)m_triangle + (hkUlong)(unsigned)m_index; }
        bool operator!=(const Edge& o) const { return uid() != o.uid(); }
        bool isValid() const { return m_triangle != 0; }

        EDGE link() const
        {
            EDGE e;
            const hkUlong l = m_triangle->m_links[m_index];
            e.m_index = (int)(l & 3);
            e.m_triangle = (TRIANGLE*)(l & ~(hkUlong)3);
            return e;
        }
        EDGE next() const { return EDGE(m_triangle, next(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, prev(m_index)); }
        EDGE turnCw() const { EDGE l = link(); l.m_index = next(l.m_index); return l; }
        EDGE turnCcw() const { return prev().link(); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;
    };
}

namespace hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
    };
    struct Triangle
    {
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        hkUlong m_links[3];
    };
}

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
        void operator()(const hkgpMeshBase::Edge& e) { m_edges.pushBack(e); }
    };
}

// src: PC_PDB_2019 0x141958150
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::FanEdgeCollector>(hkgpMesh::FanEdgeCollector& fnc) const
{
    const hkgpMeshBase::Edge base(m_triangle, m_index);
    hkgpMeshBase::Edge curr = base;
    do
    {
        fnc(curr);
        curr = curr.turnCcw();
        if (!curr.isValid())
        {
            for (curr = base.turnCw(); curr.isValid(); curr = curr.turnCw())
            {
                fnc(curr);
            }
            return true;
        }
    } while (curr != base);
    return true;
}
}   // namespace f4m_141958150

// @f4 0x1419582c0
// hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::backupBothEdgeData<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBas   hkgptriangulator.inl:2296
namespace f4m_1419582d0 {
// src: PC_PDB_2019 (class and member names, layouts).  Havok geometry processing.
struct hkgpTriangulatorBase {
    struct VertexBase {
    };
    struct TriangleBase {
    };

    template <typename ALLOCATOR>
    struct DefaultEdgeData {
        DefaultEdgeData& operator=(const DefaultEdgeData& other);

        void* m_storage[4];
    };

    template <typename EDGE_DATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy {
    };

    template <typename EDGE_DATA>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            bool m_hasData;    // 00
            EDGE_DATA m_data;  // 08
        };

        struct EdgeDataState {
            EdgeDataValue m_values[2];
        };

        template <typename TRIANGULATOR, typename EDGE>
        void backupBothEdgeData(TRIANGULATOR& triangulator, EDGE edge, EdgeDataState& state);
    };
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout: a triangle's three packed links (triangle | index).
template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA, typename EDGE_DATA_POLICY,
          int A, int B, int C, int D>
class hkgpTriangulatorType {
public:
    struct Triangle {
        uint8_t pad00[0x28];
        hkUlong m_links[3];  // 28
    };

    struct Edge {
        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}

        hkUlong getLink() const { return m_triangle->m_links[m_index]; }
        bool isNaked() const { return (getLink() & ~(hkUlong)3) == 0; }
        Edge link() const
        {
            Edge e;
            const hkUlong l = getLink();
            e.m_index = static_cast<int>(l & 3);
            e.m_triangle = reinterpret_cast<Triangle*>(l & ~(hkUlong)3);
            return e;
        }

        Triangle* m_triangle;  // 00
        int m_index;           // 08
    };

    const EDGE_DATA* getEdgeData(const Edge& edge) const;
    void clearEdgeData(const Edge& edge);
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> hkgpEdgeData;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpEdgeData,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpEdgeData, hkContainerHeapAllocator>, -1, 4, 15, 0>
    hkgpTriangulator;

// src: PC_PDB_2019 0x1419582d0
template <>
template <>
void hkgpTriangulatorBase::EdgeDataPolicy<hkgpEdgeData>::backupBothEdgeData<hkgpTriangulator, hkgpTriangulator::Edge>(
    hkgpTriangulator& triangulator, hkgpTriangulator::Edge edge, EdgeDataState& state)
{
    state.m_values[0].m_hasData = false;
    state.m_values[1].m_hasData = false;
    for (int i = 0; i < 2; ++i) {
        const hkgpEdgeData* data = triangulator.getEdgeData(edge);
        if (data) {
            state.m_values[i].m_data = *data;
            state.m_values[i].m_hasData = true;
            triangulator.clearEdgeData(edge);
        }
        if (edge.isNaked())
            break;
        edge = edge.link();
    }
}
}   // namespace f4m_1419582d0

// @f4 0x141958380
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::binary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTre   hkcdtreequeries.inl:221
namespace f4m_141958390 {
struct hkMemoryAllocator_141958390 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141958390 {
    uint8_t raw[16];
};

struct hkLifoAllocator_141958390 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141958390 {
    Elem_141958390* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141958390* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141958390(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141958390* lifo = static_cast<hkLifoAllocator_141958390*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141958390))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141958390* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141958390*>(cur);
        } else {
            mem = static_cast<Elem_141958390*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141958390() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141958390* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141958390))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141958390* lifo = static_cast<hkLifoAllocator_141958390*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141958390*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141958390)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141958390
void hkcdDynamicTree_binary_141958390(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray_141958390 stack(0x40);
    hkcdTreeQueries_binary(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace f4m_141958390

// @f4 0x141959450
// hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearEdgeData<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTr   hkgptriangulator.inl:2387
namespace f4m_141959460 {
// hkgpTriangulatorBase::SparseEdgeDataPolicy<...>::clearEdgeData<hkgpTriangulatorType<...>::Edge>(const Edge&)
// src: PC_PDB_2019 0x141959460 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, EdgeDataPolicy,
//      SparseEdgeDataPolicy with its EdgeDataBox, m_edgeData and m_edgeDataAllocator; hkgpTriangulatorType with its nested
//      Vertex (and its pack member), Triangle and Edge; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (clearEdgeData)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl
//      (HashTable, PoolAllocator and its release, makeHash)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, hkGeometryProcessing.h,
//      hkGeometryProcessing.inl, Topology/hkgpTopology.h, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same
//      in both SDKs)

struct hkGeometryProcessing
{
    template <typename Entry, typename TableAlloc = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        __forceinline hkArray<Entry, TableAlloc>& lookupBucket(int hash)
        {
            return (m_buckets[((unsigned)hash) % m_buckets.getSize()]);
        }

        __forceinline Entry* find(int hash, const Entry& value);

        __forceinline void remove(int hash, const Entry& value);

        __forceinline Entry* find(const Entry& value) { return (find((int)value.getHash(), value)); }

        __forceinline void remove(const Entry& value) { return (remove((int)value.getHash(), value)); }

    public:
        hkArray<hkArray<Entry, TableAlloc>, TableAlloc> m_buckets;
        int m_numItems;
    };

    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

        void release(T* item);

    private:
        Pool* m_firstPool;
    };

    template <typename KeyA, typename KeyB>
    static __forceinline hkUlong makeHash(KeyA ia, KeyB ib);
};

template <typename Entry, typename TableAlloc>
__forceinline Entry* hkGeometryProcessing::HashTable<Entry, TableAlloc>::find(int hash, const Entry& value)
{
    hkArray<Entry, TableAlloc>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index == -1)
        return (0);
    else
        return (&values[index]);
}

template <typename Entry, typename TableAlloc>
__forceinline void hkGeometryProcessing::HashTable<Entry, TableAlloc>::remove(int hash, const Entry& value)
{
    --m_numItems;
    hkArray<Entry, TableAlloc>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index >= 0) values.removeAt(values.indexOf(value));
}

template <typename KeyA, typename KeyB>
__forceinline hkUlong hkGeometryProcessing::makeHash(KeyA ia, KeyB ib)
{
    hkUlong va = 3424933;
    (*(KeyA*)&va) = ia;
    hkUlong vb = 1661161;
    (*(KeyB*)&vb) = ib;
    return ((va * 3424933) ^ (vb * 1661161));
}

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
        hkInplaceArray<hkUlong, 2, Alloc> m_tags;
    };

    template <typename StoredData>
    struct EdgeDataPolicy
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<StoredData>
    {
        struct TriangleExtras
        {
        };

        // One edge's entry in the hash table: the edge's start and end vertices, their hash and the edge's data.
        struct EdgeDataBox
        {
            EdgeDataBox() {}

            template <typename EDGE>
            EdgeDataBox(EDGE edge)
            {
                m_vertices[0] = edge.start();
                m_vertices[1] = edge.end();
                m_hash = hkGeometryProcessing::makeHash(edge.start()->pack(), edge.end()->pack());
            }

            hkUlong getHash() const { return (m_hash); }

            hkBool32 operator==(const EdgeDataBox& other) const
            {
                return (m_vertices[0] == other.m_vertices[0] && m_vertices[1] == other.m_vertices[1]);
            }

            void* m_vertices[2];
            hkUlong m_hash;
            StoredData* m_data;
        };

        typedef hkGeometryProcessing::HashTable<EdgeDataBox, Alloc> EdgeDataHashTable;

        template <typename EDGE>
        void clearEdgeData(const EDGE& edge);

        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<StoredData, 32, Alloc> m_edgeDataAllocator;
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
    };
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // The vertex's coordinates packed into one key: x shifted by the coordinate bit count, plus y.
    hkUlong pack() const { return ((m_x << BITS) + m_y); }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> TriangulatorEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<TriangulatorEdgeData, hkContainerHeapAllocator> TriangulatorEdgeDataPolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             TriangulatorEdgeData, TriangulatorEdgeDataPolicy, -1, 4, 15, 0>
    TriangulatorType;

// Clears an edge's data: if the edge has an entry in the hash table, its data goes back to the pool and the entry is
// removed.
template <>
template <>
void TriangulatorEdgeDataPolicy::clearEdgeData<TriangulatorType::Edge>(const TriangulatorType::Edge& edge)
{
    if (m_edgeData)
    {
        EdgeDataBox box(edge);
        EdgeDataBox* edgeData = m_edgeData->find(box);
        if (edgeData)
        {
            m_edgeDataAllocator.release(edgeData->m_data);
            m_edgeData->remove(box);
        }
    }
}
}   // namespace f4m_141959460

// @f4 0x141959c50
// hkArrayUtil::destruct<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_141959c60 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkTrait { template <int N> struct TraitBool {}; }
struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
struct hkArrayUtil {
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x141959c60
template <>
void hkArrayUtil::destruct<EdgeArray>(EdgeArray* t, int n, hkTrait::TraitBool<0>) {
    for (int64_t i = n - 1; i >= 0; --i)
        t[i].~EdgeArray();
}
}   // namespace f4m_141959c60

// @f4 0x141959cd0
// hkArrayUtil::destruct<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator   hkarrayutil.inl:66
namespace f4m_141959ce0 {
class Object_141959ce0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Item_141959ce0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ItemList_141959ce0 {
    Item_141959ce0* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Object_141959ce0* GlobalAllocator_141959ce0()
{
    return reinterpret_cast<Object_141959ce0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayUtil_destruct(ItemList_141959ce0* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_141959ce0& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141959ce0()->unk20(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_141959ce0

// @f4 0x141959d50
// hkArrayUtil::destruct<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_141959d60 {
class Object_141959d60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_141959d60 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_destruct_2(ItemList_141959d60* lists, uint32_t count)
{
    Object_141959d60* allocator = reinterpret_cast<Object_141959d60*>(hkContainerHeapAllocator_s_alloc);
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_141959d60& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            allocator->unk20(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_141959d60

// @f4 0x141959dd0
// hkArrayUtil::destruct<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_141959de0 {
// src: PC_PDB_2019 0x141959de0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct VertexPointer
{
	char m_pad[16];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141959de0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<VertexPointer, hkContainerHeapAllocator> >(
	hkArray<VertexPointer, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141959de0

// @f4 0x141959ed0
// hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::flipEdge<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangu   hkgptriangulator.h:147
namespace f4m_141959ee0 {
namespace hkGeometryProcessing
{
template <class Value, class Allocator>
struct HashTable;

template <class Value, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Block;
    Block* m_blocks;
};
}

// src: PC_PDB_2019
class hkgpTriangulatorBase
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <class Allocator>
    struct DefaultEdgeData;

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox;
        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;

        template <class Edge>
        Edge flipEdge(const Edge& edge) const;
    };
};

// src: reasoned names based on the directed triangle topology
namespace hkgpTopology
{
__forceinline int previousIndex(int index)
{
    return (0x12 >> (2 * index)) & 3;
}

__forceinline int nextIndex(int index)
{
    return (0x09 >> (2 * index)) & 3;
}

template <class Derived, class TriangulationVertex, class TriangulationTriangle, class VertexRef>
struct Edge
{
    TriangulationTriangle* m_triangle;
    int m_index;

    __forceinline Edge(TriangulationTriangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    __forceinline explicit Edge(uintptr_t packed)
    {
        m_index = static_cast<int>(packed) & 3;
        m_triangle = reinterpret_cast<TriangulationTriangle*>(packed & ~uintptr_t(3));
    }

    __forceinline Derived previous() const
    {
        const int index = previousIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived next() const
    {
        const int index = nextIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived link() const
    {
        return m_triangle->m_neighbors[m_index].getEdge();
    }

    // src: PC_PDB_2019 0x141973630
    __forceinline Derived master() const
    {
        const int index = m_index;
        const VertexRef destination = end();
        const VertexRef origin = start();
        TriangulationTriangle* const triangle = m_triangle;
        if (origin->compare(*destination) > 0)
        {
            const auto opposite = triangle->m_neighbors[index];
            if (opposite.isValid())
            {
                return opposite.getEdge();
            }
        }
        return Derived(triangle, index);
    }

    __forceinline VertexRef& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    __forceinline VertexRef& end() const
    {
        return m_triangle->m_vertices[nextIndex(m_index)];
    }

    __forceinline void bind(const Edge& opposite) const
    {
        m_triangle->m_neighbors[m_index].setEdge(static_cast<const Derived&>(opposite));
        if (opposite.m_triangle)
        {
            opposite.m_triangle->m_neighbors[opposite.m_index].setEdge(
                static_cast<const Derived&>(*this));
        }
    }

    // src: PC_PDB_2019 0x14196b370
    __forceinline Derived flip() const
    {
        const Derived opposite = link();
        const Derived previousEdge = previous();
        const Derived oppositePrevious = opposite.previous();
        start() = oppositePrevious.start();
        opposite.start() = previousEdge.start();

        opposite.bind(previousEdge.link());
        bind(oppositePrevious.link());
        previousEdge.bind(oppositePrevious);

        return previous();
    }
};
}

// src: PC_PDB_2019
template <class Allocator, class VertexData, class TriangleData, class EdgeData,
          class EdgePolicy, int VertexLimit, int VertexAlignment, int Options, int Mode>
class hkgpTriangulatorType
{
public:
    struct TriangulationVertex;
    struct TriangulationTriangle;

    struct Edge : hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*>
    {
        typedef hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*> Base;

        __forceinline Edge(TriangulationTriangle* triangle, int index) : Base(triangle, index)
        {
        }

        __forceinline explicit Edge(uintptr_t packed) : Base(packed)
        {
        }

        __forceinline int getAndClearConstraint() const
        {
            const Edge edge = this->master();
            const int bit = 1 << edge.m_index;
            const unsigned int mask = static_cast<unsigned int>(bit) & edge.m_triangle->m_constraints;
            edge.m_triangle->m_constraints &= ~mask;
            return static_cast<int>(mask);
        }

        __forceinline void setConstrained() const
        {
            const Edge edge = this->master();
            edge.m_triangle->m_constraints |= 1 << edge.m_index;
        }

        // src: PC_PDB_2019 0x14196b4a0
        __forceinline Edge flip() const
        {
            const int constrained = this->previous().getAndClearConstraint();
            const int oppositeConstrained = this->link().previous().getAndClearConstraint();
            const Edge edge = Base::flip();
            if (constrained)
            {
                edge.link().next().setConstrained();
            }
            if (oppositeConstrained)
            {
                edge.next().setConstrained();
            }
            return edge;
        }
    };

    struct EdgeLink
    {
        uintptr_t m_packedEdge;

        __forceinline bool isValid() const
        {
            return (m_packedEdge >> 2) != 0;
        }

        __forceinline Edge getEdge() const
        {
            return Edge(m_packedEdge);
        }

        __forceinline void setEdge(const Edge& edge)
        {
            m_packedEdge = reinterpret_cast<uintptr_t>(edge.m_triangle) +
                           static_cast<unsigned int>(edge.m_index);
        }
    };

    // src: reasoned names based on the planar coordinates and list links
    struct TriangulationVertex : VertexData
    {
        TriangulationVertex* m_next;
        TriangulationVertex* m_prev;
        int m_x;
        int m_y;

        __forceinline int compare(const TriangulationVertex& other) const
        {
            if (m_x < other.m_x)
            {
                return -1;
            }
            if (m_x > other.m_x)
            {
                return 1;
            }
            if (m_y < other.m_y)
            {
                return -1;
            }
            if (m_y > other.m_y)
            {
                return 1;
            }
            return 0;
        }

    };

    // src: reasoned names based on triangle connectivity and constraint flags
    struct TriangulationTriangle : TriangleData
    {
        TriangulationTriangle* m_next;
        TriangulationTriangle* m_prev;
        TriangulationVertex* m_vertices[3];
        EdgeLink m_neighbors[3];
        unsigned short m_tag;
        unsigned short m_constraints : 3;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> MeshEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<MeshEdgeData, hkContainerHeapAllocator> MeshEdgePolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                            hkgpTriangulatorBase::TriangleBase, MeshEdgeData, MeshEdgePolicy,
                            -1, 4, 15, 0>::Edge MeshEdge;

// src: PC_PDB_2019 0x141959ee0
template <>
template <>
MeshEdge MeshEdgePolicy::flipEdge<MeshEdge>(const MeshEdge& edge) const
{
    return edge.flip();
}
}   // namespace f4m_141959ee0

// @f4 0x14195a250
// hkgpMesh::floodFill<hkgpMesh::FloodFillDetachedOrMaterialBoundariesPartsPolicy>   hkgpmesh.inl:170
namespace f4m_14195a260 {
struct hkMemoryAllocator_14195a260 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_14195a260 {
    Triangle_14195a260* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_14195a260* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_14195a260*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_14195a260 {
    Triangle_14195a260* m_triangle;
    int32_t m_index;

    __forceinline Edge_14195a260() {}
    __forceinline Edge_14195a260(Triangle_14195a260* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_14195a260 link() const {
        Triangle_14195a260* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_14195a260(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_14195a260* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_14195a260 next() const {
        return Edge_14195a260(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_14195a260 prev() const {
        return Edge_14195a260(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_14195a260 {
    Edge_14195a260* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_14195a260()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_14195a260() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14195a260*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_14195a260)));
        }
    }

    __forceinline void pushBack(const Edge_14195a260& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge_14195a260)));
        }
        new (&m_data[m_size]) Edge_14195a260(e);
        ++m_size;
    }
};

struct Mesh_14195a260 {
    uint8_t pad00[0x30];
    Triangle_14195a260* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open or material boundaries.
// src: PC_PDB_2019 0x14195a260
int32_t Mesh_14195a260::floodFill() {
    int32_t numParts = 0;
    for (Triangle_14195a260* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_14195a260 stack;
    for (Triangle_14195a260* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_14195a260(t, 0));
            stack.pushBack(Edge_14195a260(t, 1));
            stack.pushBack(Edge_14195a260(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_14195a260 e = stack.m_data[stack.m_size - 1];
                Edge_14195a260 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1 && !e.isMaterialBoundary()) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_14195a260

// @f4 0x14195a540
// hkgpMesh::floodFill<hkgpMesh::FloodFillDetachedPartsPolicy>   hkgpmesh.inl:170
namespace f4m_14195a550 {
struct hkMemoryAllocator_14195a550 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_14195a550 {
    Triangle_14195a550* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_14195a550* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_14195a550*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_14195a550 {
    Triangle_14195a550* m_triangle;
    int32_t m_index;

    __forceinline Edge_14195a550() {}
    __forceinline Edge_14195a550(Triangle_14195a550* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_14195a550 link() const {
        Triangle_14195a550* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_14195a550(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_14195a550* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_14195a550 next() const {
        return Edge_14195a550(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_14195a550 prev() const {
        return Edge_14195a550(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_14195a550 {
    Edge_14195a550* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_14195a550()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_14195a550() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14195a550*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_14195a550)));
        }
    }

    __forceinline void pushBack(const Edge_14195a550& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge_14195a550)));
        }
        new (&m_data[m_size]) Edge_14195a550(e);
        ++m_size;
    }
};

struct Mesh_14195a550 {
    uint8_t pad00[0x30];
    Triangle_14195a550* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x14195a550
int32_t Mesh_14195a550::floodFill() {
    int32_t numParts = 0;
    for (Triangle_14195a550* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_14195a550 stack;
    for (Triangle_14195a550* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_14195a550(t, 0));
            stack.pushBack(Edge_14195a550(t, 1));
            stack.pushBack(Edge_14195a550(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_14195a550 e = stack.m_data[stack.m_size - 1];
                Edge_14195a550 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_14195a550

// @f4 0x14195a820
// hkcdGskImpl<IConvexOverlapImpl::ShapeInterface>::getClosestPoint<IConvexOverlapImpl::ShapeInterface>   hkcdgskimpl.inl:1109
namespace f4m_14195a830 {
// The game's Havok build has no math constructors and no implicit SIMD to float conversions, and its hkSimdFloat32
// compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and hkMonitorStream.inl
class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }

		hkUint32 m_time0;
		hkUint32 m_time1;
	};

	static hkMonitorStream* getInstancePtr()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return hkMonitorStream__m_instance.getData();
	}

	static hkMonitorStream& getInstance() { return *getInstancePtr(); }

	char* getEnd() { return m_end.val(); }
	char* getCapacityMinus16() { return m_capacityMinus16.val(); }
	hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	void setEnd( char* ptr ) { m_end = ptr; }

protected:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (without its unused OBJECT parameter)
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd(reinterpret_cast<char*>(h + 1)); } }

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdVertex.h
class hkcdVertex : public hkVector4
{
};

namespace hkcdGsk
{
	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h and hkcdGskData.inl
	// The two simplices between calls: the ids of their vertices, and their sizes and the last status in m_dimAb.
	struct Cache
	{
		void setDims( int dimA, int dimB, int userData )
		{
			m_dimAb = static_cast<hkUint8>( ( dimA << 6 ) | dimB | ( userData << 2 ) );
		}

		// Keeps the vertex ids (the W of each vertex), A's first and then B's. Every id is written, the used ones last.
		// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 8584 B with plain inline with 7209 bytes differing.
		__forceinline void pack( int dimA, int dimB, int status, const hkcdVertex* __restrict verticesOfAinA,
				const hkcdVertex* __restrict verticesOfBinA )
		{
			hkUint8 a0 = static_cast<hkUint8>( verticesOfAinA[0].getInt16W() );
			hkUint8 a1 = static_cast<hkUint8>( verticesOfAinA[1].getInt16W() );
			hkUint8 a2 = static_cast<hkUint8>( verticesOfAinA[2].getInt16W() );
			hkUint8 b0 = static_cast<hkUint8>( verticesOfBinA[0].getInt16W() );
			hkUint8 b1 = static_cast<hkUint8>( verticesOfBinA[1].getInt16W() );
			hkUint8 b2 = static_cast<hkUint8>( verticesOfBinA[2].getInt16W() );

			m_vertexIds[0x3 & ( dimA + 2 )] = b2;

			m_vertexIds[0] = a0;
			m_vertexIds[1] = a1;
			m_vertexIds[2] = a2;

			m_vertexIds[dimA] = b0;
			m_vertexIds[dimA + 1] = b1;

			setDims( dimA, dimB, status );
		}

	protected:
		hkUint8 m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	struct GetClosestPointInput
	{
		hkTransform m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdReal m_coreCollisionTolerance;
		hkPadSpu<hkReal> m_terminationGrowthRate;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	struct GetClosestPointOutput
	{
		hkSimdReal m_distance;
		hkVector4 m_normalInA;
		hkVector4 m_pointAinA;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING,
		STATUS_PD_OUT_OF_MEMORY,
		STATUS_OK_FLAG,
		STATUS_PD_DISTANCE_TOO_BIG,
		STATUS_PENETRATING,
		STATUS_PD_UNSOLVABLE
	};
}

namespace hkcdTriangleUtil
{
	// src: Havok 2014.1.0 SDK, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
	inline void __cdecl calcNonUnitNormal( hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal )
	{
		hkVector4 vAB; vAB.setSub( vB, vA );
		hkVector4 vAC; vAC.setSub( vC, vA );
		normal.setCross( vAB, vAC );
	}
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 8600 B with plain inline with 7554 bytes differing.
__forceinline hkBool32 __cdecl hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB,
		hkVector4Parameter vC, hkVector4Parameter vN, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vDots;
	{
		hkVector4 vPA; vPA.setSub( vA, vP );
		hkVector4 vPB; vPB.setSub( vB, vP );
		hkVector4 vPC; vPC.setSub( vC, vP );

		hkVector4 nPAB, nPBC, nPCA;
		hkVector4Util::cross_3vs1( vPB, vPC, vPA, vN, nPAB, nPBC, nPCA );
		hkVector4Util::dot3_3vs3( vPB, nPBC, vPC, nPCA, vPA, nPAB, vDots );
	}

	if ( baryOut )
	{
		hkSimdReal baryInvSum;
		baryInvSum.setReciprocal( vDots.horizontalAdd<3>() );
		baryOut->setMul( vDots, baryInvSum );
	}

	hkVector4 tolerance4; tolerance4.setAll( tolerance );
	return vDots.greater( tolerance4 ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 8548 B with plain inline with 7432 bytes differing.
__forceinline hkBool32 __cdecl hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB,
		hkVector4Parameter vC, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vN;
	hkcdTriangleUtil::calcNonUnitNormal( vA, vB, vC, vN );

	return hkcdIntersectPointTriangle( vP, vA, vB, vC, vN, tolerance, baryOut );
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 7344 B with plain inline with 6506 bytes differing.
__forceinline void hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B,
		hkVector4Parameter dB, hkSimdReal& tOut, hkSimdReal& uOut )
{
	hkVector4 d12; d12.setSub( B, A );

	hkSimdReal R = dA.dot<3>( dB );
	hkSimdReal S1 = dA.dot<3>( d12 );
	hkSimdReal S2 = dB.dot<3>( d12 );
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();

	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax( denom, eps );

	hkSimdReal invDenom; invDenom.setReciprocal( denom );
	hkSimdReal invD2; invD2.setReciprocal( D2 );
	hkSimdReal invD1; invD1.setReciprocal( D1 );

	hkSimdReal t;
	{
		t = ( S1 * D2 - S2 * R );
		t.setClamped( t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom );
		t.mul( invDenom );
	}

	t.setSelect( denom.lessEqual( eps ), hkSimdReal::getConstant<HK_QUADREAL_1>(), t );

	hkSimdReal u;
	{
		u = t * ( invD2 * R ) - ( invD2 * S2 );
		u.setClampedZeroOne( u );
	}

	{
		t = u * ( invD1 * R ) + ( invD1 * S1 );
		t.setClampedZeroOne( t );
	}
	uOut = u;
	tOut = t;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 7172 B with plain inline with 6354 bytes differing.
__forceinline hkVector4Comparison hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B,
		hkVector4Parameter dB, hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut )
{
	hkSimdReal t, u;
	hkcdClosestPointSegmentSegment( A, dA, B, dB, t, u );

	hkVector4 closestPointA; closestPointA.setAddMul( A, dA, t );
	hkVector4 closestPointB; closestPointB.setAddMul( B, dB, u );

	hkVector4 AminusB; AminusB.setSub( closestPointA, closestPointB );

	hkVector4 ttuu; ttuu.set( t, t, u, u );
	const hkVector4 c1010 = hkVector4::getConstant<HK_QUADREAL_1010>();

	closestPointAout = closestPointA;
	closestAminusClosestBout = AminusB;
	distanceSquaredOut = AminusB.lengthSquared<3>();

	return ttuu.equal( c1010 );
}

extern const hkVector4ComparisonMask::Mask DAT_142dcaa40[4];   // hkcdGskBase::dimToMaskY
extern const hkVector4ComparisonMask::Mask DAT_142dcaa50[4];   // hkcdGskBase::dimToMaskZ
extern const hkInt8 hkcdGskBase_maskToIndex[];   // hkcdGskBase::maskToIndex
extern const hkInt8 hkcdGskBase_vertexToEdgeLut[];   // hkcdGskBase::vertexToEdgeLut

// Q14: every __restrict below that is on a function of the game stands on a pointer parameter that the shared map's decorated name of that function carries (this function, the
// helpers, handlePenetration, getSupportingVertices, pack). No byte of this function needs them but the interface's; without them the helpers no longer bind to their game
// copies, and without the interface's the text is refused (the override no longer matches the base).
// src: PC_PDB_2019 0x14196c570 (class and members)
class hkcdGskBase
{
public:
	class ShapeInterface
	{
	public:
		virtual ~ShapeInterface();
		virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB,
				const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut,
				hkVector4* vertexBinAOut ) const = 0;
	};

	enum ReduceDimensionResult
	{
		REDUCE_DIMENSION_OK,
		REDUCE_DIMENSION_PENETRATION
	};

	enum NextCase
	{
		NEXT_IS_POINT_TRIANGLE,
		NEXT_IS_PENETRATION,
		NEXT_IS_EDGE_EDGE
	};

protected:
	template <int CHECK_ORIENTATION>
	int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut );

	template <int SIGN>
	static int __cdecl process_point_edge( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, int dimB,
			hkVector4* __restrict support );

	NextCase _processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, hkBool32 comingFromEdgeEdge,
			hkVector4* __restrict supportOut );

	ReduceDimensionResult reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& support, bool assumeStaticOjbects );

	static int __cdecl findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots,
			const hkSimdReal& sign );

	static int __cdecl findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign,
			bool assumeStaticOjbects );

	hkcdGsk::GetClosestPointStatus handlePenetration( const ShapeInterface* shapeInterface, const void* shapeA, const void* shapeB,
			const hkTransform& aTb, hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkcdGsk::GetClosestPointOutput& output,
			hkVector4* __restrict supportOut );

	hkVector4 m_checkTriangleDots;
	hkPadSpu<int> m_lastDimB;
	hkcdVertex m_verticesA[4];
	hkcdVertex m_verticesBinA[4];
	hkVector4 m_support;
	hkVector4 m_closestPointOnEdgeA;
};

// src: PC_PDB_2019 0x1415178b0 (function and parameter names)
// The search behind findClosestTriangle: of the faces the point is not behind, keeps dropping the farther one of each
// neighbouring pair and returns the first one left, or -1.
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 8440 B with plain inline with 7193 bytes differing.
__forceinline int __cdecl hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots,
		const hkSimdReal& sign )
{
	int second = 1;
	int last = 2;

	int mask = oldDots.greaterEqualZero().getMask();

	for ( int first = 0; first < 3; second = last, last = first, first++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( first ) & mask ) && ( hkVector4Comparison::getMaskForComponent( second ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[first], tetra[last] );
			hkVector4 edge1; edge1.setSub( tetra[second], tetra[last] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[last] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[last] );

			hkSimdReal dotA0 = diffA0.dot<3>( edge0 );
			hkSimdReal dotA1 = diffA0.dot<3>( edge1 );

			hkSimdReal dotApex0 = diffT3.dot<3>( edge0 );
			hkSimdReal dotApex1 = diffT3.dot<3>( edge1 );

			if ( dotA0 * dotApex1 < dotA1 * dotApex0 )
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( second );
			}
			else
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( first );
			}
		}
	}

	if ( mask & hkVector4ComparisonMask::MASK_XYZ ) return hkVector4Comparison_maskToFirstIndex[mask];

	return -1;
}

// src: PC_PDB_2019 0x141517420 (function, parameter and local names)
// Finds which of the three faces around the apex tetra[3] the point a0 is closest to: -1 when a0 is too close to all of
// them, and 3 (keep the base) when the objects may move and a0 does not project into the base.
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 7940 B with plain inline with 7112 bytes differing.
__forceinline int __cdecl hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra,
		const hkSimdReal& sign, bool assumeStaticOjbects )
{
	hkVector4 edge0; edge0.setSub( tetra[2], tetra[1] );
	hkVector4 edge1; edge1.setSub( tetra[0], tetra[2] );
	hkVector4 edge2; edge2.setSub( tetra[1], tetra[0] );

	if ( !assumeStaticOjbects )
	{
		hkVector4 support; support.setCross( edge0, edge1 );
		hkVector4 dots;
		{
			hkVector4 pt0; pt0.setSub( a0, tetra[1] );
			hkVector4 pt1; pt1.setSub( a0, tetra[2] );
			hkVector4 pt2; pt2.setSub( a0, tetra[0] );
			hkVector4 n0; n0.setCross( pt0, edge0 );
			hkVector4 n1; n1.setCross( pt1, edge1 );
			hkVector4 n2; n2.setCross( pt2, edge2 );

			hkVector4Util::dot3_3vs3( n0, support, n1, support, n2, support, dots );
		}
		if ( !dots.allLessZero<3>() )
		{
			return 3;
		}
	}

	hkVector4 ne0; ne0.setSub( tetra[3], tetra[0] );
	hkVector4 ne1; ne1.setSub( tetra[3], tetra[1] );
	hkVector4 ne2; ne2.setSub( tetra[3], tetra[2] );

	hkVector4 normal0; normal0.setCross( edge0, ne1 );
	hkVector4 normal1; normal1.setCross( edge1, ne2 );
	hkVector4 normal2; normal2.setCross( edge2, ne0 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );
	hkVector4 dots; hkVector4Util::dot3_3vs3( normal0, relA, normal1, relA, normal2, relA, dots );
	hkVector4 normalLengths2; hkVector4Util::dot3_3vs3( normal0, normal0, normal1, normal1, normal2, normal2, normalLengths2 );

	hkVector4Comparison isZero = normalLengths2.equalZero();

	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );

	hkVector4 absDots; absDots.setAbs( dots );
	hkVector4 dotsSquared; dotsSquared.setMul( dots, absDots );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	hkSimdReal maxDistanceSquared; maxDistanceSquared.setFromFloat( 0.001f * 0.001f );

	if ( bestDot.isLess( maxDistanceSquared ) )
	{
		return -1;
	}

	hkSimdReal scale; scale.setFromFloat( 1.1f );
	dotsSquared.setComponent( bestIndex, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>() );
	if ( bestDot.isGreater( dotsSquared.horizontalMax<3>() * scale ) )
	{
		return bestIndex;
	}

	hkVector4 dotsCopy = dots;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 8628 B with it (exact), 8628 B without it with 35 bytes differing.
	int bestTri = findClosestTriangleBackup( a0, tetra, dotsCopy, sign );
	return bestTri;
}

// src: PC_PDB_2019 0x14150e7d0 (function, parameter and local names)
// Tests the point a against the three edges of the triangle b and returns the mask of the edges it lies inside of. With the
// orientation check on it also gives the normal, turned towards A, in supportOut.
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 7584 B with plain inline with 6670 bytes differing.
template <int CHECK_ORIENTATION>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut )
{
	hkVector4 edge0; edge0.setSub( b[2], b[1] );
	hkVector4 edge1; edge1.setSub( b[0], b[2] );
	hkVector4 edge2; edge2.setSub( b[1], b[0] );

	hkVector4 support; support.setCross( edge0, edge1 );

	hkVector4 dots;
	{
		hkVector4 pt0; pt0.setSub( a, b[1] );
		hkVector4 pt1; pt1.setSub( a, b[2] );
		hkVector4 pt2; pt2.setSub( a, b[0] );
		hkVector4 a0; a0.setCross( pt0, edge0 );
		hkVector4 a1; a1.setCross( pt1, edge1 );
		hkVector4 a2; a2.setCross( pt2, edge2 );

		hkVector4Util::dot3_3vs3( a0, support, a1, support, a2, support, dots );
	}

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();

	if ( CHECK_ORIENTATION )
	{
		hkVector4 pt0; pt0.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( support.dot<3>( pt0 ).isLessZero() )
			{
				support.setNeg<4>( support );
				hkMath::swapAligned( b[0], b[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*supportOut = support;
	}

	m_checkTriangleDots = dots;
	return mask;
}

// src: PC_PDB_2019 0x141515e70 (function, parameter and local names)
// Point against edge: returns how many vertices of the edge are still needed and gives the support direction.
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 8140 B with plain inline with 7003 bytes differing.
template <int SIGN>
__forceinline int __cdecl hkcdGskBase::process_point_edge( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, int dimB,
		hkVector4* __restrict support )
{
	hkVector4 edge; edge.setSub( vertexB[1], vertexB[0] );
	hkVector4 a; a.setSub( vertexB[1], vertexA[0] );
	hkVector4 b; b.setSub( vertexB[0], vertexA[0] );
	hkSimdReal adot = a.dot<3>( edge );
	hkSimdReal bdot = b.dot<3>( edge );

	if ( ( adot * bdot ).isLessZero() )
	{
		hkVector4 s; s.setMul( b, adot );
		hkSimdReal edgeLen2 = edge.lengthSquared<3>();
		s.subMul( a, bdot );
		hkVector4 c; c.setCross( edge, s );
		hkSimdReal invEdgeLen2; invEdgeLen2.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>( edgeLen2 );
		if ( SIGN > 0 )
		{
			support->setCross( edge, c );
		}
		else
		{
			support->setCross( c, edge );
		}
		support->mul( invEdgeLen2 );
		return 2;
	}
	else
	{
		hkVector4 newVertexB; newVertexB.setSelect( adot.lessEqualZero(), vertexB[1], vertexB[0] );
		dimB = 1;   // Q14: never read again, kept for the bytes of the carried getClosestPointImpl: this function is 8628 B either way, but without it that function's own copy differs from its game copy in 43 of 8632 bytes.
		if ( SIGN > 0 )
		{
			support->setSub( vertexA[0], newVertexB );
		}
		else
		{
			support->setSub( newVertexB, vertexA[0] );
		}
		vertexB[0] = newVertexB;
		return 1;
	}
}

// src: PC_PDB_2019 0x1415165b0 (function, parameter and local names)
// Edge against triangle: either the edge goes through the triangle, or one point of it is closest to the inside of the
// triangle, or one edge of the triangle is dropped and an edge / edge case is left.
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 5860 B with plain inline with 5089 bytes differing.
__forceinline hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB,
		hkBool32 comingFromEdgeEdge, hkVector4* __restrict supportOut )
{
	if ( comingFromEdgeEdge )
	{
		hkVector4 edge0; edge0.setSub( vertexB[1], vertexB[2] );
		hkVector4 edge1; edge1.setSub( vertexB[0], vertexB[2] );

		hkVector4 normal; normal.setCross( edge0, edge1 );

		hkVector4 diff0; diff0.setSub( vertexA[0], vertexB[0] );
		hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );

		hkSimdReal dot0 = normal.dot<3>( diff0 );
		hkSimdReal dot1 = normal.dot<3>( diff1 );
		hkSimdReal dot0Sqrd = dot0 * dot0;
		hkSimdReal dot1Sqrd = dot1 * dot1;
		if ( ( dot0 * dot1 ).isLessZero() )
		{
			{
				hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( vertexA[0], vertexA[1], a );
				hkSimdReal noTolerance; noTolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], noTolerance, 0 ) )
				{
					return NEXT_IS_PENETRATION;
				}
			}

			// Q14: the point against triangle test below jumps back here, as in the library object. As an if / else the
			// function is 8616 B with 5972 bytes differing (8628 B, exact, with the jump).
closest_edge:
			{
				hkVector4 edgeA; edgeA.setSub( vertexA[1], vertexA[0] );
				hkVector4 unusedPoint;
				hkSimdReal distSqr0;
				hkSimdReal distSqrEdge1;
				hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge0, unusedPoint, unusedPoint, distSqr0 );
				hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge1, unusedPoint, unusedPoint, distSqrEdge1 );

				hkVector4Comparison edge1Closer = distSqr0.greater( distSqrEdge1 );
				hkVector4 newVertexB0; newVertexB0.setSelect( edge1Closer, vertexB[0], vertexB[1] );
				hkVector4 newVertexB1; newVertexB1 = vertexB[2];
				vertexB[0] = newVertexB0;
				vertexB[1] = newVertexB1;
				return NEXT_IS_EDGE_EDGE;
			}
		}

		hkVector4 closerVertexA; closerVertexA.setSelect( dot0Sqrd.less( dot1Sqrd ), vertexA[0], vertexA[1] );

		int edgeMask = _checkTriangleBoundaries<1>( closerVertexA, &vertexB[0], supportOut );   // Q14: spelled as the library object computes it; 8628 B with it (exact), 8596 B with plain vertexB with 7213 bytes differing
		if ( edgeMask == hkVector4ComparisonMask::MASK_XYZ )
		{
			vertexA[0] = closerVertexA;
			return NEXT_IS_POINT_TRIANGLE;
		}
		goto closest_edge;
	}
	else
	{
		hkVector4 oldDots = m_checkTriangleDots;
		{
			hkVector4 va0; va0.setSub( vertexA[0], vertexB[0] );
			hkVector4 va1; va1.setSub( vertexA[1], vertexB[0] );

			hkSimdReal dot0 = supportOut->dot<3>( va0 );
			hkSimdReal dot1 = supportOut->dot<3>( va1 );

			if ( ( dot0 * dot1 ).isLessZero() )
			{
				hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( vertexA[0], vertexA[1], a );
				hkSimdReal noTolerance; noTolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], noTolerance, 0 ) )
				{
					return NEXT_IS_PENETRATION;
				}
			}
		}

		int edgeMask = _checkTriangleBoundaries<0>( vertexA[1], &vertexB[0], supportOut );   // Q14: spelled as the library object computes it; 8628 B with it (exact), 8628 B with plain vertexB with 37 bytes differing
		if ( edgeMask == hkVector4ComparisonMask::MASK_XYZ )
		{
			vertexA[0] = vertexA[1];
			return NEXT_IS_POINT_TRIANGLE;
		}

		if ( edgeMask == hkVector4ComparisonMask::MASK_YZ ) goto remove_b0;
		if ( edgeMask == hkVector4ComparisonMask::MASK_XZ ) goto remove_b1;
		if ( edgeMask == hkVector4ComparisonMask::MASK_XY ) goto keep_first_two;

		if ( edgeMask == hkVector4ComparisonMask::MASK_X )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<1>();
			hkSimdReal oldDot1 = oldDots.getComponent<2>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<1>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<2>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto keep_first_two; else goto remove_b1;
		}
		if ( edgeMask == hkVector4ComparisonMask::MASK_Y )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<2>();
			hkSimdReal oldDot1 = oldDots.getComponent<0>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<2>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<0>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto remove_b0; else goto keep_first_two;
		}
		if ( edgeMask == hkVector4ComparisonMask::MASK_Z )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<0>();
			hkSimdReal oldDot1 = oldDots.getComponent<1>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<0>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<1>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto remove_b1;
		}

remove_b0:
		vertexB[0] = vertexB[2];
		return NEXT_IS_EDGE_EDGE;

remove_b1:
		vertexB[1] = vertexB[2];

keep_first_two:
		return NEXT_IS_EDGE_EDGE;
	}
}

// src: PC_PDB_2019 0x14151c8e0 (function name)
// Drops the vertices of both simplices that do not support the closest points and gives the direction between these.
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 1852 B with plain inline with 1652 bytes differing.
__forceinline hkcdGskBase::ReduceDimensionResult hkcdGskBase::reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB,
		hkVector4& support, bool assumeStaticOjbects )
{
	hkVector4* vertsA;
	hkVector4* vertsB;
	hkVector4 vertA;
	hkSimdReal factor;

	while ( 1 )
	{
		switch ( ( dimA << 3 ) | dimB )
		{
			case ( 1 << 3 ) | 1:
point_point:
			{
				support.setSub( m_verticesA[0], m_verticesBinA[0] );
				break;
			}

			case ( 1 << 3 ) | 2:
point_edge:
			{
				dimB = process_point_edge<1>( m_verticesA, m_verticesBinA, dimB, &support );
				break;
			}

			case ( 2 << 3 ) | 1:
edge_point:
			{
				dimA = process_point_edge<-1>( m_verticesBinA, m_verticesA, dimA, &support );
				break;
			}

			case ( 1 << 3 ) | 3:
point_triangle:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesA[0], &m_verticesBinA[0], &support );
				if ( mask == hkVector4ComparisonMask::MASK_XYZ )
				{
					break;
				}

				int CI = hkcdGskBase_maskToIndex[mask];
				dimB = 2;

				if ( CI < 0 )
				{
					CI += 8;
					if ( CI >= 3 )
					{
						dimA = 1;
						dimB = 1;
						goto point_point;
					}
					m_verticesBinA[CI] = m_verticesBinA[2];
					goto point_edge;
				}

				int LI = hkcdGskBase_vertexToEdgeLut[CI];
				int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];

				hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[CI] );
				hkVector4 ledge; ledge.setSub( m_verticesBinA[LI], m_verticesBinA[CI] );
				hkVector4 uedge; uedge.setSub( m_verticesBinA[UI], m_verticesBinA[CI] );

				if ( diff.dot<3>( ledge ).isLessZero() )
				{
					m_verticesBinA[LI] = m_verticesBinA[2];
					if ( diff.dot<3>( uedge ).isLessZero() )
					{
						if ( UI == dimB )
						{
							UI = LI;
						}
						dimB = 1;
						m_verticesBinA[UI] = m_verticesBinA[1];
						goto point_point;
					}
				}
				else
				{
					m_verticesBinA[UI] = m_verticesBinA[2];
				}
				goto point_edge;
			}

			case ( 3 << 3 ) | 1:
triangle_point:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesBinA[0], &m_verticesA[0], &support );
				if ( mask == hkVector4ComparisonMask::MASK_XYZ )
				{
					break;
				}

				int CI = hkcdGskBase_maskToIndex[mask];
				dimA = 2;

				if ( CI < 0 )
				{
					CI += 8;
					if ( CI >= 3 )
					{
						dimA = 1;
						dimB = 1;
						goto point_point;
					}
					m_verticesA[CI] = m_verticesA[2];
					goto edge_point;
				}

				int LI = hkcdGskBase_vertexToEdgeLut[CI];
				int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];

				hkVector4 diff; diff.setSub( m_verticesBinA[0], m_verticesA[CI] );
				hkVector4 ledge; ledge.setSub( m_verticesA[LI], m_verticesA[CI] );
				hkVector4 uedge; uedge.setSub( m_verticesA[UI], m_verticesA[CI] );

				if ( diff.dot<3>( ledge ).isLessZero() )
				{
					m_verticesA[LI] = m_verticesA[2];
					if ( diff.dot<3>( uedge ).isLessZero() )
					{
						if ( UI == dimA )
						{
							UI = LI;
						}
						dimA = 1;
						m_verticesA[UI] = m_verticesA[1];
						goto point_point;
					}
				}
				else
				{
					m_verticesA[UI] = m_verticesA[2];
				}
				goto edge_point;
			}

			case ( 3 << 3 ) | 2:
			{
				vertsA = m_verticesBinA;
				vertsB = m_verticesA;
				goto process_edge_triangle;
			}

			case ( 2 << 3 ) | 3:
			{
				vertsA = m_verticesA;
				vertsB = m_verticesBinA;

process_edge_triangle:
				NextCase nextcase = _processEdgeTriangle( vertsA, vertsB, m_lastDimB == 2, &support );
				switch ( nextcase )
				{
					case NEXT_IS_EDGE_EDGE:
						dimA = 2;
						dimB = 2;
						goto edge_edge;
					case NEXT_IS_PENETRATION:
						goto penetration;
					case NEXT_IS_POINT_TRIANGLE:
						if ( dimA == 2 )
						{
							dimA = 1;
						}
						else
						{
							dimB = 1;
						}
				}
				break;
			}

			case ( 2 << 3 ) | 2:
edge_edge:
			{
				hkVector4 a0 = m_verticesA[0];
				hkVector4 a1 = m_verticesA[1];
				hkVector4 b0 = m_verticesBinA[0];
				hkVector4 b1 = m_verticesBinA[1];
				hkVector4 edgeA; edgeA.setSub( a1, a0 );
				hkVector4 edgeB; edgeB.setSub( b1, b0 );

				support.setCross( edgeA, edgeB );
				hkVector4 planeB; planeB.setCross( support, edgeA );
				hkVector4 planeA; planeA.setCross( support, edgeB );

				hkVector4 a0minusB0; a0minusB0.setSub( a0, b0 );
				hkVector4 b1minusA0; b1minusA0.setSub( b1, a0 );
				hkVector4 b0minusA1; b0minusA1.setSub( b0, a1 );

				hkVector4 dots; hkVector4Util::dot3_4vs4( a0minusB0, planeA, b0minusA1, planeA, a0minusB0, planeB, b1minusA0, planeB,
						dots );
				hkVector4Comparison comp = dots.greaterZero();

				if ( comp.allAreSet() )
				{
					hkSimdReal a = dots.getComponent<0>();
					hkSimdReal b = dots.getComponent<1>();
					hkSimdReal r = a / ( a + b );
					hkSimdReal side = support.dot<3>( a0minusB0 );
					support.setFlipSign( support, side );
					m_closestPointOnEdgeA.setInterpolate( a0, a1, r );
					break;
				}

				int mask = comp.getMask();
				switch ( mask )
				{
					case hkVector4ComparisonMask::MASK_XZW:
						m_verticesA[0] = m_verticesA[1];
					case hkVector4ComparisonMask::MASK_YZW:
						dimA = 1;
						goto point_edge;
					case hkVector4ComparisonMask::MASK_XYZ:
						m_verticesBinA[0] = m_verticesBinA[1];
					case hkVector4ComparisonMask::MASK_XYW:
						dimB = 1;
						goto edge_point;
				}

				hkVector4 unusedOffset;
				hkSimdReal unusedDistance;
				hkVector4Comparison clampedEnds = hkcdClosestPointSegmentSegment( a0, edgeA, b0, edgeB, m_closestPointOnEdgeA,
						unusedOffset, unusedDistance );
				int result = clampedEnds.getMask();
				if ( result == 0 )
				{
					hkSimdReal side = support.dot<3>( a0minusB0 );
					support.setFlipSign( support, side );
					break;
				}

				if ( result & hkVector4ComparisonMask::MASK_X )
				{
					hkcdVertex v1 = m_verticesA[1];
					m_verticesA[0] = v1;
					dimA = 1;
				}
				else if ( result & hkVector4ComparisonMask::MASK_Y )
				{
					dimA = 1;
				}

				if ( result & hkVector4ComparisonMask::MASK_Z )
				{
					m_verticesBinA[0] = m_verticesBinA[1];
					dimB = 1;
				}
				else if ( result & hkVector4ComparisonMask::MASK_W )
				{
					dimB = 1;
				}
				continue;
			}

			case ( 1 << 3 ) | 4:
			{
				factor = hkSimdReal::getConstant( HK_QUADREAL_1 );
				vertA = m_verticesA[0];
				vertsB = &m_verticesBinA[0];
				goto process_tetra;
			}

			case ( 4 << 3 ) | 1:
			{
				factor = hkSimdReal::getConstant( HK_QUADREAL_MINUS1 );
				vertA = m_verticesBinA[0];
				vertsB = &m_verticesA[0];

process_tetra:
				int maxIndex = findClosestTriangle( vertA, vertsB, factor, assumeStaticOjbects );
				if ( maxIndex >= 0 )
				{
					vertsB[maxIndex] = vertsB[3];
					if ( dimA == 4 )
					{
						dimA = 3;
						goto triangle_point;
					}
					dimB = 3;
					goto point_triangle;
				}
				goto penetration;
			}

			default:
penetration:
				return REDUCE_DIMENSION_PENETRATION;
		}
		break;
	}

	m_lastDimB = dimB;
	return REDUCE_DIMENSION_OK;
}

// src: PDB 1.10.155 (class and members)
class hkgpMesh
{
public:
	class IConvexOverlap
	{
	public:
		class IConvexShape
		{
		public:
			virtual ~IConvexShape();
			virtual int getMaxIndex() const;
			virtual void getSupportingVertex( const hkVector4& direction, hkVector4& out ) const = 0;
			virtual hkAabb getBoundingBox() const = 0;
		};

		virtual ~IConvexOverlap();
		virtual hkReal distance( const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration ) const = 0;
		virtual bool checkOverlap( const IConvexShape* shapeA, const IConvexShape* shapeB, hkReal minDist ) const = 0;
	};
};

// src: PDB 1.10.155 (class and members)
struct IConvexOverlapImpl : public hkgpMesh::IConvexOverlap
{
	struct ShapeInterface : public hkcdGskBase::ShapeInterface, public hkcdGsk::Cache
	{
		// src: PC_PDB_2019 0x14196ed50
		// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 8552 B with plain inline with 7214 bytes differing.
		virtual __forceinline void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA,
				const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut,
				hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const
		{
			hkVector4 negDir; negDir.setNeg<4>( directionA );
			hkVector4 directionB; directionB._setRotatedInverseDir( aTb.getRotation(), negDir );

			const hkgpMesh::IConvexOverlap::IConvexShape* convexA = static_cast<const hkgpMesh::IConvexOverlap::IConvexShape*>( shapeA );
			const hkgpMesh::IConvexOverlap::IConvexShape* convexB = static_cast<const hkgpMesh::IConvexOverlap::IConvexShape*>( shapeB );
			convexA->getSupportingVertex( directionA, *vertexAinAOut );
			convexB->getSupportingVertex( directionB, *vertexBinBOut );
			vertexBinAOut->_setTransformedPos( aTb, *vertexBinBOut );
		}

		// src: PDB 1.10.155 0x1419656f0
		// Starts from one vertex of each shape: the ids in the cache are not used.
		void _unpackCache( const hkcdGsk::Cache* cache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA,
				hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB ) const
		{
			hkVector4 d = hkVector4::getConstant<HK_QUADREAL_1000>();

			dimA = 1;
			dimB = 1;
			const hkgpMesh::IConvexOverlap::IConvexShape* csA = static_cast<const hkgpMesh::IConvexOverlap::IConvexShape*>( shapeA );
			const hkgpMesh::IConvexOverlap::IConvexShape* csB = static_cast<const hkgpMesh::IConvexOverlap::IConvexShape*>( shapeB );

			csA->getSupportingVertex( d, verticesOfAinA[0] );
			csB->getSupportingVertex( d, verticesOfBinB[0] );
		}
	};
};

// src: PC_PDB_2019 0x14196c570 (class and member); the template parameter's name is ours
template <typename SHAPE_INTERFACE>
class hkcdGskImpl : public hkcdGskBase
{
protected:
	hkcdGsk::GetClosestPointStatus getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB,
			const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict vertsBinB, hkPadSpu<int>& dimAInout,
			hkPadSpu<int>& dimBInout, hkcdGsk::GetClosestPointOutput& output );

public:
	template <typename GSK_CACHE>
	hkcdGsk::GetClosestPointStatus getClosestPoint( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB,
			const hkcdGsk::GetClosestPointInput& input, GSK_CACHE* __restrict cache, hkcdGsk::GetClosestPointOutput& output );
};

// src: PC_PDB_2019 0x14196c570
// The closest points of two convex shapes (GJK): starting from the cached simplices, reduces them to the closest features,
// asks both shapes for the vertices farthest along the direction between these and adds them, until no vertex brings the
// shapes closer. Overlapping shapes go to handlePenetration.
// Q14: forced inline, kept for the bytes; 8628 B with it (exact), 310 B with plain inline with 290 bytes differing.
template <>
__forceinline hkcdGsk::GetClosestPointStatus hkcdGskImpl<IConvexOverlapImpl::ShapeInterface>::getClosestPointImpl( const IConvexOverlapImpl::ShapeInterface* shapeInterface,
		const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict vertsBinB,
		hkPadSpu<int>& dimAInout, hkPadSpu<int>& dimBInout, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA = dimAInout;
	hkPadSpu<int> dimB = dimBInout;
	hkVector4 closestPointSupport; closestPointSupport.setZero();

	hkVector4Util::transformPoints( input.m_aTb, &vertsBinB[0], dimB, &m_verticesBinA[0] );
	m_verticesBinA[0].setW( vertsBinB[0] );
	m_verticesBinA[1].setW( vertsBinB[1] );
	m_verticesBinA[2].setW( vertsBinB[2] );

	hkSimdReal terminationEps; terminationEps.setFromFloat( 1e-5f );
	hkcdGsk::GetClosestPointStatus result = hkcdGsk::STATUS_OK_NOT_PENTRATING;

	while ( 1 )
	{
		hkcdVertex newVertexA;
		hkcdVertex newVertexBinB;
		hkcdVertex newVertexBinA;
		hkVector4 supportA;

		hkSimdReal terminationGrowthRate; terminationGrowthRate.setFromFloat( input.m_terminationGrowthRate );
		terminationEps = terminationEps * terminationGrowthRate;

		ReduceDimensionResult reduceDimensionResult = reduceDimension( dimA, dimB, closestPointSupport, true );

		{
			hkSimdReal supportLengthSquared = closestPointSupport.dot<3>( closestPointSupport );
			hkSimdReal invSupportLength = supportLengthSquared.sqrtInverse();
			hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[0] );
			hkSimdReal unscaledDist = diff.dot<3>( closestPointSupport );

			closestPointSupport.mul( invSupportLength );
			hkSimdReal dist = unscaledDist * invSupportLength;
			hkSimdReal terminationEpsQuad = terminationEps * terminationEps; terminationEpsQuad = terminationEpsQuad * terminationEpsQuad;

			if ( reduceDimensionResult != REDUCE_DIMENSION_OK || dist < terminationEps || supportLengthSquared < terminationEpsQuad )
			{
				if ( input.m_handlePenetration.val() )
				{
					hkVector4 handlePenetrationSupportOut;
					hkMonitorStream& stream = hkMonitorStream::getInstance();
					HK_TIMER_INTERN( stream, "Penetration", "T" );
					result = handlePenetration( shapeInterface, shapeA, shapeB, input.m_aTb, dimA, dimB, output,
							&handlePenetrationSupportOut );
					closestPointSupport = handlePenetrationSupportOut;
					HK_TIMER_INTERN( stream, "", "E" );
				}
				else
				{
					if ( dimA + dimB > 4 )
					{
						if ( dimA > dimB ) { dimA = 3; dimB = 1; }
						else { dimA = 1; dimB = 3; }
					}
					result = hkcdGsk::STATUS_PENETRATING;
				}
				goto end;
			}
		}

		supportA.setNeg<4>( closestPointSupport );

		shapeInterface->IConvexOverlapImpl::ShapeInterface::getSupportingVertices( shapeA, supportA, shapeB, input.m_aTb, &newVertexA,
				&newVertexBinB, &newVertexBinA );
		newVertexBinA.setW( newVertexBinB );

		{
			hkVector4 ref; ref.set( input.m_coreCollisionTolerance, terminationEps, terminationEps, terminationEps );
			hkVector4 epsVector; epsVector.setAll( terminationEps );
			hkVector4 diff; diff.setSub( newVertexA, newVertexBinA );
			hkVector4 diffA0; diffA0.setSub( newVertexA, m_verticesA[0] );
			hkVector4 diffA1; diffA1.setSub( newVertexA, m_verticesA[1] );
			hkVector4 diffA2; diffA2.setSub( newVertexA, m_verticesA[2] );
			hkVector4 diffB0; diffB0.setSub( newVertexBinA, m_verticesBinA[0] );
			hkVector4 diffB1; diffB1.setSub( newVertexBinA, m_verticesBinA[1] );
			hkVector4 diffB2; diffB2.setSub( newVertexBinA, m_verticesBinA[2] );

			hkVector4 supportCopy = closestPointSupport;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 8628 B with it (exact), 8628 B without it with 9 bytes differing.
			hkVector4 dots; hkVector4Util::dot3_3vs3( supportCopy, diff, supportA, diffA0, supportCopy, diffB0, dots );
			hkVector4 dots2; hkVector4Util::dot3_4vs4( supportA, diffA1, supportA, diffA2, supportCopy, diffB1, supportCopy, diffB2,
					dots2 );

			hkVector4Comparison c = dots.greater( ref );
			hkVector4Comparison shouldIgnore = dots2.less( epsVector );
			int mask = c.getMask<hkVector4ComparisonMask::MASK_XYZ>();

			switch ( mask )
			{
				case 0:
					break;

				case hkVector4ComparisonMask::MASK_X:
				case hkVector4ComparisonMask::MASK_XY:
				case hkVector4ComparisonMask::MASK_XZ:
				case hkVector4ComparisonMask::MASK_XYZ:
				{
					output.m_distance = dots.getComponent<0>();
					output.m_normalInA = closestPointSupport;
					result = hkcdGsk::STATUS_PD_DISTANCE_TOO_BIG;
					goto end;
				}

				case hkVector4ComparisonMask::MASK_YZ:
					if ( dots.getComponent<2>() > dots.getComponent<1>() )
					{
						goto add_vertex_B;
					}

				case hkVector4ComparisonMask::MASK_Y:
					if ( !shouldIgnore.anyIsSet( DAT_142dcaa40[dimA] ) )
					{
						m_verticesA[dimA] = newVertexA;
						dimA = dimA + 1;
						continue;
					}
					break;

				case hkVector4ComparisonMask::MASK_Z:
add_vertex_B:
					if ( !shouldIgnore.anyIsSet( DAT_142dcaa50[dimB] ) )
					{
						m_verticesBinA[dimB] = newVertexBinA;
						dimB = dimB + 1;
						continue;
					}
					break;
			}
		}
		break;
	}

	{
		hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[0] );
		hkVector4 normalCopy = closestPointSupport;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 8628 B with it (exact), 8628 B without it with 9 bytes differing.
		hkSimdReal dist = diff.dot<3>( closestPointSupport );
		output.m_normalInA = closestPointSupport;
		output.m_distance = dist;

		hkVector4 pointAinA;
		if ( dimA == 1 )
		{
			pointAinA = m_verticesA[0];
		}
		else if ( dimB == 1 )
		{
			pointAinA.setAddMul( m_verticesBinA[0], normalCopy, dist );
		}
		else
		{
			pointAinA = m_closestPointOnEdgeA;
		}
		output.m_pointAinA = pointAinA;
	}

end:
	dimAInout = dimA;
	dimBInout = dimB;
	return result;
}

// src: PC_PDB_2019 0x14195a830
// Reads the simplices from the cache, finds the closest points and writes the simplices back.
template <>
template <>
hkcdGsk::GetClosestPointStatus hkcdGskImpl<IConvexOverlapImpl::ShapeInterface>::getClosestPoint<IConvexOverlapImpl::ShapeInterface>( const IConvexOverlapImpl::ShapeInterface* shapeInterface,
		const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input,
		IConvexOverlapImpl::ShapeInterface* __restrict cache, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA( 0 );
	hkPadSpu<int> dimB( 0 );
	hkcdVertex verticesBinB[3];

	shapeInterface->_unpackCache( cache, shapeA, shapeB, dimA, m_verticesA, dimB, verticesBinB );

	hkcdGsk::GetClosestPointStatus status = getClosestPointImpl( shapeInterface, shapeA, shapeB, input, verticesBinB, dimA, dimB, output );

	cache->pack( dimA, dimB, status, m_verticesA, m_verticesBinA );
	return status;
}
}   // namespace f4m_14195a830

// @f4 0x14195c9e0
// hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::getEdgeData<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTria   hkgptriangulator.inl:2355
namespace f4m_14195c9f0 {
// hkgpTriangulatorBase::SparseEdgeDataPolicy<...>::getEdgeData<hkgpTriangulatorType<...>::Edge>(const Edge&) const
// src: PC_PDB_2019 0x14195c9f0 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, EdgeDataPolicy,
//      SparseEdgeDataPolicy with its EdgeDataBox, m_edgeData and m_edgeDataAllocator; hkgpTriangulatorType with its nested
//      Vertex (and its pack member), Triangle and Edge; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (getEdgeData)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl
//      (HashTable, PoolAllocator, makeHash)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, hkGeometryProcessing.h,
//      hkGeometryProcessing.inl, Topology/hkgpTopology.h, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same
//      in both SDKs)

struct hkGeometryProcessing
{
    enum Primes
    {
        NEXT_PRIME_AFTER_1024 = 1031
    };

    template <typename Entry, typename TableAlloc = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        __forceinline const hkArray<Entry, TableAlloc>& lookupBucket(int hash) const
        {
            return (m_buckets[((unsigned)hash) % m_buckets.getSize()]);
        }

        __forceinline const Entry* find(int hash, const Entry& value) const;

        __forceinline const Entry* find(const Entry& value) const { return (find((int)value.getHash(), value)); }

    public:
        hkArray<hkArray<Entry, TableAlloc>, TableAlloc> m_buckets;
        int m_numItems;
    };

    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };

    template <typename KeyA, typename KeyB>
    static __forceinline hkUlong makeHash(KeyA ia, KeyB ib);
};

template <typename Entry, typename TableAlloc>
__forceinline const Entry* hkGeometryProcessing::HashTable<Entry, TableAlloc>::find(int hash, const Entry& value) const
{
    const hkArray<Entry, TableAlloc>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index == -1)
        return (0);
    else
        return (&values[index]);
}

template <typename KeyA, typename KeyB>
__forceinline hkUlong hkGeometryProcessing::makeHash(KeyA ia, KeyB ib)
{
    hkUlong va = 3424933;
    (*(KeyA*)&va) = ia;
    hkUlong vb = 1661161;
    (*(KeyB*)&vb) = ib;
    return ((va * 3424933) ^ (vb * 1661161));
}

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
        hkInplaceArray<hkUlong, 2, Alloc> m_tags;
    };

    template <typename StoredData>
    struct EdgeDataPolicy
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<StoredData>
    {
        struct TriangleExtras
        {
        };

        // One edge's entry in the hash table: the edge's start and end vertices, their hash and the edge's data.
        struct EdgeDataBox
        {
            EdgeDataBox() {}

            template <typename EDGE>
            EdgeDataBox(EDGE edge)
            {
                m_vertices[0] = edge.start();
                m_vertices[1] = edge.end();
                m_hash = hkGeometryProcessing::makeHash(edge.start()->pack(), edge.end()->pack());
            }

            hkUlong getHash() const { return (m_hash); }

            hkBool32 operator==(const EdgeDataBox& other) const
            {
                return (m_vertices[0] == other.m_vertices[0] && m_vertices[1] == other.m_vertices[1]);
            }

            void* m_vertices[2];
            hkUlong m_hash;
            StoredData* m_data;
        };

        typedef hkGeometryProcessing::HashTable<EdgeDataBox, Alloc> EdgeDataHashTable;

        template <typename EDGE>
        const StoredData* getEdgeData(const EDGE& edge) const;

        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<StoredData, 32, Alloc> m_edgeDataAllocator;
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
    };
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // The vertex's coordinates packed into one key: x shifted by the coordinate bit count, plus y.
    hkUlong pack() const { return ((m_x << BITS) + m_y); }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> TriangulatorEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<TriangulatorEdgeData, hkContainerHeapAllocator> TriangulatorEdgeDataPolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             TriangulatorEdgeData, TriangulatorEdgeDataPolicy, -1, 4, 15, 0>
    TriangulatorType;

// The data attached to an edge: looked up by the edge's box in the hash table, if the edge is valid and the table exists.
template <>
template <>
const TriangulatorEdgeData* TriangulatorEdgeDataPolicy::getEdgeData<TriangulatorType::Edge>(const TriangulatorType::Edge& edge) const
{
    if (edge.isValid() && m_edgeData)
    {
        EdgeDataBox box(edge);
        const EdgeDataBox* item = m_edgeData->find(box);
        return item ? item->m_data : 0;
    }
    return 0;
}
}   // namespace f4m_14195c9f0

// @f4 0x14195cb00
// hkAllocateStack<hkgpMeshBase::Triangle *>   hkmemoryrouter.h:370
namespace f4m_14195cb10 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14195cb10)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14195cb10 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_14195cb10* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_14195cb10* s = reinterpret_cast<StackAlloc_14195cb10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_14195cb10

// @f4 0x14195cb50
// hkAllocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >   hkmemoryrouter.h:370
namespace f4m_14195cb60 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_14195cb60 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_2(int count)
{
    hkLifoAllocator_14195cb60* stack = (hkLifoAllocator_14195cb60*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_14195cb60

// @f4 0x14195cba0
// hkDeallocateStack<hkgpMeshBase::Triangle *>   hkmemoryrouter.h:383
namespace f4m_14195cbb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
class hkgpMeshBase { public: struct Triangle { uint64_t data[14]; }; };
template <typename T> void hkDeallocateStack(T* p, int n);

// src: PC_PDB_2019 0x14195cbb0
template <>
void hkDeallocateStack<hkgpMeshBase::Triangle*>(hkgpMeshBase::Triangle** p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(hkgpMeshBase::Triangle*)) + 127) & ~127);
}
}   // namespace f4m_14195cbb0

// @f4 0x14195cc10
// hkDeallocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >   hkmemoryrouter.h:383
namespace f4m_14195cc20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_14195cc20 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x14195cc20 (hkDeallocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_f(Element_14195cc20* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_14195cc20) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_14195cc20

// @f4 0x14195cc80
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::insert<hkgpMeshBase::Triangle *>   hkcddynamictree.inl:19
namespace f4m_14195cc90 {
struct hkgpMeshBase {
    struct Triangle;
};
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void setChild(int side, Index value) { m_children[side] = value; }
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const {
        return static_cast<hkUlong>(n - m_nodes.begin());
    }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *children[2] = {getNode(sibling->getChild(0)),
                                              getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> hkUlong insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14195cc90
hkUlong Tree<DynamicStoragePtr>::insert<hkgpMeshBase::Triangle *>(const hkAabb &aabb,
                                                                  hkgpMeshBase::Triangle *data) {
    hkUlong leaf = allocateNode();
    CodecRawUlong *added = getNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, reinterpret_cast<hkUlong>(data));
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14195cc90

// @f4 0x14195cf40
// hkgpTriangulatorConformPredicate<1>::isConform<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<h   hkgptriangulator.h:291
namespace f4m_14195cf50 {
// hkgpTriangulatorConformPredicate<1>::isConform<hkgpTriangulatorType<...>, hkgpTriangulatorType<...>::Vertex>
// src: PC_PDB_2019 0x14195cf50 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorConformPredicate<1>; hkgpTriangulatorBase and its VertexBase, TriangleBase,
//      DefaultEdgeData, SparseEdgeDataPolicy; hkgpTriangulatorType with its nested Vertex; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (notInCircle)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl,
//      AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
    };
};

// The triangulator's in-circle (Delaunay) conformity test of a triangle a, b, c against a point p.
template <int Mode>
struct hkgpTriangulatorConformPredicate
{
    template <typename Triangulator, typename MeshVertex>
    static hkBool32 isConform(Triangulator*, const MeshVertex* a, const MeshVertex* b, const MeshVertex* c,
                              const MeshVertex* p);
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef hkInt64 tBigInt;

    struct Vertex;

    static __forceinline hkBool32 notInCircle(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy,
                                              hkInt32 dx, hkInt32 dy)
    {
        ax -= dx;
        ay -= dy;
        bx -= dx;
        by -= dy;
        cx -= dx;
        cy -= dy;
        const tBigInt d0 = (tBigInt)(ax * by - bx * ay);
        const tBigInt d1 = (tBigInt)(bx * cy - cx * by);
        const tBigInt d2 = (tBigInt)(cx * ay - ax * cy);
        const tBigInt l0 = (tBigInt)(ax * ax + ay * ay);
        const tBigInt l1 = (tBigInt)(bx * bx + by * by);
        const tBigInt l2 = (tBigInt)(cx * cx + cy * cy);
        return (hkBool32)(((l0 * d1 + l1 * d2 + l2 * d0) * (tBigInt)ORIENTATION) >= 0);
    }
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// a, b, c conform against p when p is not inside their circumcircle: the triangulator's in-circle test of the four points.
template <>
template <>
hkBool32 hkgpTriangulatorConformPredicate<1>::isConform<TriangulatorType, TriangulatorType::Vertex>(
    TriangulatorType*, const TriangulatorType::Vertex* a, const TriangulatorType::Vertex* b, const TriangulatorType::Vertex* c,
    const TriangulatorType::Vertex* p)
{
    return TriangulatorType::notInCircle(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y, p->m_x, p->m_y);
}
}   // namespace f4m_14195cf50

// @f4 0x14195d0d0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle> >   hkcddynamictree.inl:1682
namespace f4m_14195d0e0 {
extern float DAT_142c4b190;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void* DAT_142de0ed0[];

// src: RTTI
class hkMemoryAllocator;

void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Shape_14195d0e0
{
    uint8_t unk00[0x40];                      
    float direction[4];                       
};

struct ShapeInfo_14195d0e0
{
    uint8_t unk00[0x30];                      
    Shape_14195d0e0* shape;                   
};

struct Leaf_14195d0e0
{
    uint8_t unk00[0x20];                      
    ShapeInfo_14195d0e0* shapeInfo;           
};

struct ShapeArray_14195d0e0
{
    Shape_14195d0e0** data;                   
    int32_t count;                            
    uint32_t capacityAndFlags;                
};

struct ProjectionProvider_14195d0e0
{
    virtual void unk00() = 0;                 
    virtual void unk08() = 0;                 
    virtual void unk10(const float* axis, float* result) = 0;  
};

struct CollideHandler_14195d0e0
{
    virtual void unk00() = 0;                 
    virtual float unk08(void* context, const void* info, uint8_t flag) = 0;  
};

struct Collider_14195d0e0
{
    float aabbMin[4];                         
    CollideHandler_14195d0e0* handler;        
    ProjectionProvider_14195d0e0* provider;   
    ShapeArray_14195d0e0* shapes;             
    uint8_t flag28;                           
    uint8_t flag29;                           
};

struct Query_14195d0e0
{
    Collider_14195d0e0* collider;             
    int32_t status;                           
};

struct TriangleInfo_14195d0e0
{
    void** vtable;                            
    Shape_14195d0e0* shape;                   
};

static inline __m128 Dot4_14195d0e0(const float* direction, const __m128& result)
{
    __m128 dir = _mm_load_ps(direction);
    __m128 prod = _mm_mul_ps(dir, result);
    __m128 high = _mm_unpackhi_ps(prod, _mm_load_ps(direction));
    prod = _mm_shuffle_ps(prod, high, 0xc4);
    __m128 sum = _mm_shuffle_ps(prod, prod, 0x4e);
    sum = _mm_add_ps(sum, prod);
    __m128 paired = _mm_shuffle_ps(sum, sum, 0xb1);
    return _mm_add_ps(paired, sum);
}

// src: PC_PDB_2019 0x14195d0e0
void hkcdDynamicTree_Tree_processLeaf(void* tree, Query_14195d0e0* query, Leaf_14195d0e0* leaf)
{
    __m128 axisVec;
    __m128 negAxisVec;
    __m128 result;
    __m128 tolerance;
    __m128 negTolerance;
    TriangleInfo_14195d0e0 info;
    Collider_14195d0e0* collider;
    Shape_14195d0e0* shape;
    ProjectionProvider_14195d0e0* provider;

    if (query->status == 0)
        goto setZero;

    collider = query->collider;
    shape = leaf->shapeInfo->shape;
    provider = (&collider->provider)[0];

    {
        __m128 dir = _mm_load_ps(shape->direction);
        _mm_store_si128((__m128i*)&axisVec, _mm_castps_si128(dir));
        __m128i bits = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 sign = _mm_castsi128_ps(_mm_shuffle_epi32(bits, 0));
        _mm_store_ps((float*)&negAxisVec, _mm_xor_ps(_mm_load_ps(shape->direction), sign));
    }

    {
        float epsilon;
        (&epsilon)[0] = DAT_142c4b190;
        __m128 eps = _mm_load_ss(&epsilon);
        __m128 negAabb = _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(collider->aabbMin));
        tolerance = _mm_max_ps(_mm_shuffle_ps(eps, eps, 0), negAabb);
    }

    provider->unk10((float*)&axisVec, (float*)&result);
    if (_mm_ucomilt_ss(Dot4_14195d0e0(shape->direction, result), tolerance))
        goto setOne;

    collider->provider->unk10((float*)&negAxisVec, (float*)&result);
    negTolerance = _mm_sub_ps(_mm_setzero_ps(), tolerance);
    if (_mm_ucomigt_ss(Dot4_14195d0e0(shape->direction, result), negTolerance))
        goto setOne;

    {
        CollideHandler_14195d0e0* handler = collider->handler;
        uint8_t flag = collider->flag29;
        void* context = (&collider->provider)[0];
        void** vtable = &DAT_142de0ed0[0];
        info.vtable = vtable;
        info.shape = shape;
        float distance = handler->unk08(context, &info, flag);
        __m128 broadcast = _mm_load_ss(&distance);
        broadcast = _mm_shuffle_ps(broadcast, broadcast, 0);
        if (_mm_ucomigt_ss(broadcast, *(const __m128*)collider->aabbMin))
            goto setOne;
    }

    collider->flag28 = 1;
    {
        ShapeArray_14195d0e0* array = collider->shapes;
        if (array == 0)
            goto setZero;
        if ((uint32_t)array->count == (array->capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, array, 8);
        array->data[array->count] = shape;
        ++array->count;
    }
setOne:
    query->status = 1;
    return;
setZero:
    query->status = 0;
}
}   // namespace f4m_14195d0e0

// @f4 0x14195d290
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> >   hkcddynamictree.inl:1682
namespace f4m_14195d2a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    unsigned int m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint32_t mc; // +0xc
};

struct Object3
{
    char pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    char pad0[0x30];
    void* volatile m30; // +0x30
};

struct Object5
{
    void* m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, void*, int) throw();

void hkcdDynamicTree_Tree_processLeaf_2(void* apArg1, Object* apArg2, Object3* apArg3)
{
    if (apArg2->m8)
    {
        Object4* value5 = apArg3->m20;
        Object2* value4 = apArg2->m0;
        if (value4->m8 == (0x3fffffff & value4->mc))
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, value4, 8);
        }
        Object5* slot = (Object5*)((uint8_t*)value4->m0 + (__int64)value4->m8 * 8);
        slot->m0 = value5->m30;
        ++value4->m8;
        apArg2->m8 = 1;
        return;
    }
    apArg2->m8 = 0;
}
}   // namespace f4m_14195d2a0

// @f4 0x14195d310
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap> >   hkcddynamictree.inl:1682
namespace f4m_14195d320 {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct TriangleOverlap
{
    unsigned int m_result;
    unsigned int pad;
    hkVector4f m_tri[3];
};

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

struct Wrapper
{
    TriangleOverlap* m_base;
    unsigned int m_continue;
};

struct Tree
{
    void processLeaf(Wrapper& q, const NodeContext& leaf) const;
};

// src: PC_PDB_2019 0x14195d320
void Tree::processLeaf(Wrapper& q, const NodeContext& leaf) const
{
    if (q.m_continue)
    {
        const Triangle* t = leaf.m_node->tri;
        hkVector4f tri[3];
        tri[0] = t->v0->pos;
        tri[1] = t->v1->pos;
        tri[2] = t->v2->pos;
        TriangleOverlap* base = q.m_base;
        base->m_result |= hkcdIntersectTriangleTriangle(base->m_tri, tri);
        if (!base->m_result)
        {
            q.m_continue = 1;
            return;
        }
    }
    q.m_continue = 0;
}
}   // namespace f4m_14195d320

// @f4 0x14195d610
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkc   hkcdtreequeriesinternals.inl:319
namespace f4m_14195d620 {
// Copies one value into each of n slots.
template <typename T>
inline void construct_14195d620(T* t, int n, const T& tcopy)
{
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

// Growable array of leaf keys.
struct LeafArray_14195d620
{
    hkUlong* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const hkUlong& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF)) {
            hkArrayUtil_reserveMore(*reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc), this, sizeof(hkUlong));
        }
        construct_14195d620(m_data + m_size, 1, t);
        m_size++;
    }
};

struct Collector_14195d620
{
    LeafArray_14195d620 m_leaves;

    bool processLeaf(const hkUlong& leaf)
    {
        m_leaves.pushBack(leaf);
        return true;
    }
};

struct Node_14195d620
{
    float m_aabb[8];
    hkUlong m_parent;
    hkUlong m_children[2];
};

struct Object_14195d620
{
    void* m_storage[3];
    unsigned int m_numLeaves;
    unsigned int m_path;
    hkUlong m_root;
};

struct Stack_14195d620;

struct Query_14195d620
{
    Collector_14195d620* m_collector;
    unsigned int m_continue;
    float m_aabb[8];
};

struct NodeContext_14195d620
{
    float m_aabb[8];
    const Node_14195d620* m_node;
    hkUlong m_index;
};

// Adds a leaf's key to the collector while the query has not been told to stop.
void hkcdTreeQueries_UnaryTrampoline_processLeaf(const Object_14195d620& tree, Stack_14195d620&, Query_14195d620& query,
                   const NodeContext_14195d620& context)
{
    query.m_continue = (query.m_continue && query.m_collector->processLeaf(context.m_node->m_children[1])) ? 1 : 0;
}
}   // namespace f4m_14195d620

// @f4 0x14195d690
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkc   hkcdtreequeriesinternals.inl:319
namespace f4m_14195d6a0 {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class hkcdDynamicTree_CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const hkcdDynamicTree_CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

// src: PDB 1.10.155
__declspec(align(16)) class TriangleOverlap
{
public:
	unsigned int m_found;
	char pad0[0xC];
	hkVector4f m_vertices[3];
};

// src: PDB 1.10.155
class AabbOverlapsWithEarlyExitWrapper
{
public:
	TriangleOverlap* m_query;
	unsigned int m_continue;
	char pad0[4];
	char m_aabb[0x20];
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,AabbOverlapsWithEarlyExitWrapper>
// src: PC_PDB_2019 0x14195d6a0
// Visits one leaf triangle and keeps searching while no triangle has been found yet.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_2(const void* tree, void* stack, AabbOverlapsWithEarlyExitWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	if (query->m_continue != 0)
	{
		TriangleOverlap* overlap = query->m_query;
		hkgpMeshBase_Triangle* triangle = context->m_node->m_children[1];
		hkVector4f triangleB[3];
		hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
		triangleB[0] = vertex->m_position;
		vertex = triangle->m_vertices[1];
		triangleB[1] = vertex->m_position;
		vertex = triangle->m_vertices[2];
		triangleB[2] = vertex->m_position;

		unsigned int hit = hkcdIntersectTriangleTriangle(overlap->m_vertices, triangleB);
		overlap->m_found |= hit;
		if (overlap->m_found == 0)
		{
			query->m_continue = 1;
			return;
		}
	}

	query->m_continue = 0;
}
}   // namespace f4m_14195d6a0

// @f4 0x14195d710
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkc   hkcdtreequeriesinternals.inl:319
namespace f4m_14195d720 {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

__declspec(align(16)) class hkSimdFloat32
{
public:
	__m128 m_real;
};

__declspec(align(16)) class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class hkcdDynamicTree_CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const hkcdDynamicTree_CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

__declspec(align(16)) class NearestFeaturePolicy
{
public:
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase_Triangle* m_nearestTriangle;
};

__declspec(align(16)) class ClosestFromPointWrapper
{
public:
	NearestFeaturePolicy* m_query;
	char pad0[8];
	hkVector4f m_point;
	hkSimdFloat32 m_distanceSquared;
	int m_selectResult;
};

extern "C" void hkGeometryProcessing_squaredDistanceFromPointToTriangle(hkSimdFloat32& result, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2, const hkVector4f& p3, hkVector4f& p4, hkVector4f* p5);

__declspec(align(16)) struct LeafFrame
{
	hkVector4f normal;
	hkVector4f coordinates;
	hkVector4f a;
	hkVector4f b;
	hkVector4f c;
};

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,ClosestFromPointWrapper> // src: PC_PDB_2019 0x14195d720
// Visits one leaf triangle and keeps it when it is closer than the current best.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_3(const void* tree, void* stack, ClosestFromPointWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	NearestFeaturePolicy* policy = query->m_query;
	hkgpMeshBase_Triangle* __restrict triangle = context->m_node->m_children[1];
	LeafFrame frame;
	hkSimdFloat32 distance;

	hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
	frame.a = vertex->m_position;
	vertex = triangle->m_vertices[1];
	frame.b = vertex->m_position;
	vertex = triangle->m_vertices[2];
	frame.c = vertex->m_position;

	hkGeometryProcessing_squaredDistanceFromPointToTriangle(distance, query->m_point, frame.a, frame.b, frame.c, frame.normal, &frame.coordinates);

	if (_mm_ucomilt_ss(distance.m_real, query->m_distanceSquared.m_real))
	{
		__m128 coordinates = frame.coordinates.m_quad;
		query->m_distanceSquared.m_real = distance.m_real;
		__m128 normal = frame.normal.m_quad;
		policy->m_nearestTriangle = triangle;
		policy->m_normal.m_quad = normal;
		policy->m_coordinates.m_quad = coordinates;
	}
}
}   // namespace f4m_14195d720

// @f4 0x14195d990
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeC   hkcdtreequeriesinternals.inl:539
namespace f4m_14195d9a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        hkArrayUtilC::construct(m_data + m_size, 1, t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdDynamicTree {
struct DynamicStoragePtr {};
template <class S> struct Tree {
    struct Node { uint8_t m_aabb[0x20]; uint64_t m_parent; uint64_t m_child; void* m_data; };   // data 30
    struct NodeContext { uint8_t m_aabb[0x20]; const Node* m_node; unsigned m_index; };          // node 20
};
}
namespace hkcdTreeQueriesStacks { struct Dynamic {}; }
namespace hkgpMeshInternals {
struct SimpleCollector {
    template <class NODE> bool processLeaf(const NODE* node) { m_hits.pushBack(node->m_data); return true; }
    hkArray<void*, hkContainerHeapAllocator> m_hits;
};
}
template <class STACK, int SIZE, int FLAGS>
class hkcdTreeQueries {
public:
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        template <class NODE> void processLeaf(const NODE& leaf);
        QUERY* m_query;     // 00
        int m_continue;     // 08
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> Wrap;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext DNodeCtx;

// src: PC_PDB_2019 0x14195d9a0
template <>
template <>
template <>
void Wrap::processLeaf<DNodeCtx>(const DNodeCtx& leaf) {
    m_continue = m_continue && m_query->processLeaf(leaf.m_node);
}
}   // namespace f4m_14195d9a0

// @f4 0x14195da10
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeC   hkcdtreequeriesinternals.inl:539
namespace f4m_14195da20 {
// src: PC_PDB_2019 0x14195da20

class __declspec(align(16)) hkVector4f {
public:
    __m128 m_vec;
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&triangleA)[3], const hkVector4f (&triangleB)[3]);

struct VertexHolder {
    unsigned char m_padding[0x20];
    hkVector4f m_vertex;
};

struct ShapeVertexRefs {
    unsigned char m_padding[0x10];
    const VertexHolder* m_vertex0;
    const VertexHolder* m_vertex1;
    const VertexHolder* m_vertex2;
};

struct TreeNode {
    unsigned char m_padding[0x30];
    ShapeVertexRefs* m_shape;
};

struct NodeContext {
    unsigned char m_aabb[0x20];
    TreeNode* m_node;
};

struct OverlapContext {
    unsigned int m_result;
    unsigned char m_padding[12];
    hkVector4f m_triangle[3];
};

struct QueryWrapper {
    OverlapContext* m_overlap;
    unsigned int m_continue;
};

void hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf(QueryWrapper* self, const NodeContext& leaf)
{
    if (self->m_continue)
    {
        OverlapContext* overlap = self->m_overlap;
        ShapeVertexRefs* refs = leaf.m_node->m_shape;

        hkVector4f triangle[3];
        triangle[0] = refs->m_vertex0->m_vertex;
        triangle[1] = refs->m_vertex1->m_vertex;
        triangle[2] = refs->m_vertex2->m_vertex;

        const unsigned int result = hkcdIntersectTriangleTriangle(overlap->m_triangle, triangle);
        overlap->m_result |= result;
        if (overlap->m_result == 0)
        {
            self->m_continue = 1;
            return;
        }
    }
    self->m_continue = 0;
}
}   // namespace f4m_14195da20

// @f4 0x14195db50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BinaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0,0>::processLeaves<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr   hkcdtreequeriesinternals.inl:378
namespace f4m_14195db60 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_BinaryTrampoline_processLeaves(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,uint64_t * argument5,int64_t argument6,int64_t argument7)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*argument5;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(argument6 + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(argument7 + 0x20) + 0x30);
  return;
}
}   // namespace f4m_14195db60

// @f4 0x14195dbc0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AllPairsWrapper<TrianglePairCollector>::processLeaves<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext,hkcdDynamicTree::Tree   hkcdtreequeriesinternals.inl:1265
namespace f4m_14195dbd0 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_AllPairsWrapper_processLeaves(uint64_t *argument1,int64_t argument2,int64_t argument3)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*argument1;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(argument2 + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(argument3 + 0x20) + 0x30);
  return;
}
}   // namespace f4m_14195dbd0

// @f4 0x14195dd80
// hkAlgorithm::quickSort<hkgpMeshBase::Triangle *,hkgpMesh::SortByArea>   hksort.inl:143
namespace f4m_14195dd90 {
class hkgpMeshBase {
public:
    struct Triangle;
};

class hkgpMesh {
public:
    struct SortByArea {};
};

namespace hkAlgorithm {

template <class T, class Compare>
void quickSortRecursive(T* pArr, int lb, int ub, Compare cmpLess);

template <class T, class Compare>
void quickSort(T* pArr, int iSize, Compare cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x14195dd90
template void hkAlgorithm::quickSort<hkgpMeshBase::Triangle*, hkgpMesh::SortByArea>(
    hkgpMeshBase::Triangle** pArr, int iSize, hkgpMesh::SortByArea cmpLess);
}   // namespace f4m_14195dd90

// @f4 0x14195dda0
// hkAlgorithm::quickSort<hkgpMesh *,hkgpMeshInternals::CompareSetSize>   hksort.inl:143
namespace f4m_14195ddb0 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14195ddb0
void hkAlgorithm_quickSort(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive(apData, 0, count - 1, less);
}
}   // namespace f4m_14195ddb0

// @f4 0x14195ddc0
// hkAlgorithm::quickSortRecursive<hkgpMeshBase::Triangle *,hkgpMesh::SortByArea>   hksort.inl:92
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14195ddd0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_originalPosition;
    hkVector4f m_position;
};

struct hkgpMeshBase::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];

    __forceinline hkSimdFloat32 twiceArea() const
    {
        const Vertex* origin = m_vertices[0];
        const Vertex* second = m_vertices[1];
        const Vertex* third = m_vertices[2];
        hkVector4f edgeA;
        hkVector4f edgeB;
        edgeA.setSub(second->m_position, origin->m_position);
        edgeB.setSub(third->m_position, origin->m_position);
        hkVector4f normal;
        normal.setCross(edgeA, edgeB);
        return normal.length<3>();
    }
};

class hkgpMesh : public hkgpMeshBase
{
public:
    struct SortByArea
    {
        __forceinline bool operator()(const Triangle* left, const Triangle* right) const
        {
            const hkSimdFloat32 rightArea = right->twiceArea();
            const hkSimdFloat32 leftArea = left->twiceArea();
            return leftArea.isGreater(rightArea) != 0;
        }
    };
};

namespace hkAlgorithm
{
// src: PC_PDB_2019 0x14195ddd0
template <typename T, typename Compare>
void quickSortRecursive(T* values, int first, int last, Compare compare)
{
sortPartition:
    {
        int right = last;
        const int middle = (first + last) >> 1;
        int left = first;
        const T pivot = values[middle];

        do
        {
            while (compare(values[left], pivot))
                ++left;
            while (compare(pivot, values[right]))
                --right;

            if (right < left)
                break;
            if (right != left)
                hkMath::swap(values[right], values[left]);
            --right;
            ++left;
        } while (left <= right);

        if (first < right)
            quickSortRecursive(values, first, right, compare);
        if (left >= last)
            return;
        first = left;
        goto sortPartition;
    }
}

template void quickSortRecursive(hkgpMeshBase::Triangle**, int, int, hkgpMesh::SortByArea);
}
}   // namespace f4m_14195ddd0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14195e2b0
// hkAlgorithm::quickSortRecursive<hkgpMesh *,hkgpMeshInternals::CompareSetSize>   hksort.inl:92
namespace f4m_14195e2c0 {
// src: PC_PDB_2019 0x14195e2c0

class hkgpMesh
{
public:
	void* m_pad0[6];                    // 0x00: base-class state
	void* m_verticesData;               // 0x30
	int m_verticesSize;                 // 0x38: number of vertices in the set
	unsigned int m_verticesCapacity;    // 0x3c
	int getNumVertices() const { return m_verticesSize; }
};

namespace hkgpMeshInternals
{
	struct CompareSetSize
	{
		bool operator()(const hkgpMesh* a, const hkgpMesh* b) const
		{
			return a->getNumVertices() < b->getNumVertices();
		}
	};
}

namespace hkAlgorithm
{
	// Hoare partition of pArr[d..h]: the lower part is recursed into, the upper part is
	// handled by the loop, which restarts at the pivot of the remaining range.
	template<typename T, typename LESS>
	void quickSortRecursive(T* pArr, int d, int h, LESS cmpLess)
	{
		int i, j;
		T pivot;
	loop:
		j = h;
		pivot = pArr[(d + h) >> 1];
		i = d;
		do
		{
			while (cmpLess(pArr[i], pivot))
				i++;
			while (cmpLess(pivot, pArr[j]))
				j--;
			if (j >= i)
			{
				if (j != i)
				{
					T tmp = pArr[j];
					pArr[j] = pArr[i];
					pArr[i] = tmp;
				}
				j--;
				i++;
			}
		} while (i <= j);
		if (d < j)
			quickSortRecursive(pArr, d, j, cmpLess);
		if (i >= h)
			return;
		d = i;
		goto loop;
	}

	template void quickSortRecursive<hkgpMesh*, hkgpMeshInternals::CompareSetSize>(hkgpMesh** pArr, int d, int h, hkgpMeshInternals::CompareSetSize cmpLess);
}
}   // namespace f4m_14195e2c0

// @f4 0x14195e390
// hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::restoreBothEdgeData<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBa   hkgptriangulator.inl:2316
namespace f4m_14195e3a0 {
struct TriangulatorTriangle;

// A half-edge: a triangle and the index (0-2) of the edge within it.
struct TriangulatorEdge
{
    TriangulatorEdge() {}
    TriangulatorEdge(TriangulatorTriangle* apTriangle, int aIndex) : m_triangle(apTriangle), m_index(aIndex) {}

    uintptr_t linkValue() const;
    bool isNaked() const { return (linkValue() & ~uintptr_t(3)) == 0; }
    TriangulatorEdge link() const
    {
        const uintptr_t value = linkValue();
        TriangulatorEdge twin;
        twin.m_index = static_cast<int>(value & 3);
        twin.m_triangle = reinterpret_cast<TriangulatorTriangle*>(value & ~uintptr_t(3));
        return twin;
    }

    TriangulatorTriangle* m_triangle;
    int m_index;
};

// Each link packs the neighbouring triangle pointer with the neighbour's edge index in the low two bits.
struct TriangulatorTriangle
{
    void* m_vertices[3];
    TriangulatorTriangle* m_next;
    TriangulatorTriangle* m_prev;
    uintptr_t m_links[3];
};

inline uintptr_t TriangulatorEdge::linkValue() const { return m_triangle->m_links[m_index]; }

struct DefaultEdgeData
{
    uint64_t m_values[4];
};

struct Triangulator
{
    void hkgpTriangulatorType_setEdgeData(const TriangulatorEdge& arEdge, const DefaultEdgeData& arData);
};

struct EdgeDataPolicy
{
    struct EdgeDataValue
    {
        bool m_hasData;
        DefaultEdgeData m_data;
    };

    struct EdgeDataState
    {
        EdgeDataValue m_values[2];
    };

    void hkgpTriangulatorBase_EdgeDataPolicy_restoreBothEdgeData(Triangulator& arTriangulator, TriangulatorEdge aEdge, const EdgeDataState& arState);
};

// Restores the saved data of an edge and of its twin across the shared side.
void EdgeDataPolicy::hkgpTriangulatorBase_EdgeDataPolicy_restoreBothEdgeData(Triangulator& arTriangulator, TriangulatorEdge aEdge, const EdgeDataState& arState)
{
    for (int i = 0; i < 2; ++i)
    {
        if (arState.m_values[i].m_hasData)
            arTriangulator.hkgpTriangulatorType_setEdgeData(aEdge, arState.m_values[i].m_data);
        if (aEdge.isNaked())
            break;
        aEdge = aEdge.link();
    }
}
}   // namespace f4m_14195e3a0

// @f4 0x14195e490
// hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::setEdgeData<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTria   hkgptriangulator.inl:2369
namespace f4m_14195e4a0 {
// hkgpTriangulatorBase::SparseEdgeDataPolicy<...>::setEdgeData<hkgpTriangulatorType<...>::Edge>(const Edge&, const DefaultEdgeData&)
// src: PC_PDB_2019 0x14195e4a0 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData with m_tags and
//      appendOrReplace, EdgeDataPolicy, SparseEdgeDataPolicy with its EdgeDataBox, m_edgeData and m_edgeDataAllocator;
//      hkgpTriangulatorType with its nested Vertex (and its pack member), Triangle and Edge; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (setEdgeData)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl
//      (HashTable, PoolAllocator with allocate / allocateItem, makeHash)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, hkGeometryProcessing.h,
//      hkGeometryProcessing.inl, Topology/hkgpTopology.h, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same
//      in both SDKs)

struct hkGeometryProcessing
{
    template <typename Entry, typename TableAlloc = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        __forceinline hkArray<Entry, TableAlloc>& lookupBucket(int hash)
        {
            return (m_buckets[((unsigned)hash) % m_buckets.getSize()]);
        }

        __forceinline Entry* find(int hash, const Entry& value);

        __forceinline Entry* insert(int hash, const Entry& value);

        __forceinline Entry* find(const Entry& value) { return (find((int)value.getHash(), value)); }

        __forceinline Entry* insert(const Entry& value) { return (insert((int)value.getHash(), value)); }

    public:
        hkArray<hkArray<Entry, TableAlloc>, TableAlloc> m_buckets;
        int m_numItems;
    };

    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(16)) hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[PoolSize];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };

        __forceinline T* allocate() { return (new (allocateItem()) T()); }

    private:
        inline Item* allocateItem();
        Pool* allocateNewPool();

    private:
        Pool* m_firstPool;
    };

    template <typename KeyA, typename KeyB>
    static __forceinline hkUlong makeHash(KeyA ia, KeyB ib);
};

template <typename Entry, typename TableAlloc>
__forceinline Entry* hkGeometryProcessing::HashTable<Entry, TableAlloc>::find(int hash, const Entry& value)
{
    hkArray<Entry, TableAlloc>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index == -1)
        return (0);
    else
        return (&values[index]);
}

template <typename Entry, typename TableAlloc>
__forceinline Entry* hkGeometryProcessing::HashTable<Entry, TableAlloc>::insert(int hash, const Entry& value)
{
    ++m_numItems;
    hkArray<Entry, TableAlloc>& values = lookupBucket(hash);
    values.expandOne() = value;
    return (&values[values.getSize() - 1]);
}

template <typename T, const int PoolSize, typename ItemAlloc>
inline typename hkGeometryProcessing::PoolAllocator<T, PoolSize, ItemAlloc>::Item*
hkGeometryProcessing::PoolAllocator<T, PoolSize, ItemAlloc>::allocateItem()
{
    Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
    if (pool)
    {
        Item* item = pool->m_free;
        pool->m_free = *(Item**)item;
        item->m_pool = pool;
        ++pool->m_used;
        return (item);
    }
    else
    {
        return 0;
    }
}

template <typename KeyA, typename KeyB>
__forceinline hkUlong hkGeometryProcessing::makeHash(KeyA ia, KeyB ib)
{
    hkUlong va = 3424933;
    (*(KeyA*)&va) = ia;
    hkUlong vb = 1661161;
    (*(KeyB*)&vb) = ib;
    return ((va * 3424933) ^ (vb * 1661161));
}

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
        // The class allocator (the SDK's HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, as the shared header expands it).
        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(DefaultEdgeData));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(DefaultEdgeData));
            }
        }
        __forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
        __forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
        __forceinline void __cdecl operator delete(void*, void*) {}
        __forceinline void __cdecl operator delete[](void*, void*) {}

        DefaultEdgeData() {}

        // Appends each of the other data's tags that this data does not hold yet.
        __forceinline void appendOrReplace(const DefaultEdgeData& other)
        {
            for (int i = 0; i < other.m_tags.getSize(); ++i)
            {
                if (m_tags.indexOf(other.m_tags[i]) == -1) m_tags.pushBack(other.m_tags[i]);
            }
        }

        hkInplaceArray<hkUlong, 2, Alloc> m_tags;
    };

    template <typename StoredData>
    struct EdgeDataPolicy
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<StoredData>
    {
        struct TriangleExtras
        {
        };

        // One edge's entry in the hash table: the edge's start and end vertices, their hash and the edge's data.
        struct EdgeDataBox
        {
            EdgeDataBox() : m_data(0) { m_vertices[0] = m_vertices[1] = 0; }

            template <typename EDGE>
            EdgeDataBox(EDGE edge) : m_data(0)
            {
                m_vertices[0] = edge.start();
                m_vertices[1] = edge.end();
                m_hash = hkGeometryProcessing::makeHash(edge.start()->pack(), edge.end()->pack());
            }

            hkUlong getHash() const { return (m_hash); }

            hkBool32 operator==(const EdgeDataBox& other) const
            {
                return (m_vertices[0] == other.m_vertices[0] && m_vertices[1] == other.m_vertices[1]);
            }

            void* m_vertices[2];
            hkUlong m_hash;
            StoredData* m_data;
        };

        typedef hkGeometryProcessing::HashTable<EdgeDataBox, Alloc> EdgeDataHashTable;

        void createEdgeDataHashTable();

        template <typename EDGE>
        void setEdgeData(const EDGE& edge, const StoredData& data);

        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<StoredData, 32, Alloc> m_edgeDataAllocator;
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
    };
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // The vertex's coordinates packed into one key: x shifted by the coordinate bit count, plus y.
    hkUlong pack() const { return ((m_x << BITS) + m_y); }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> TriangulatorEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<TriangulatorEdgeData, hkContainerHeapAllocator> TriangulatorEdgeDataPolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             TriangulatorEdgeData, TriangulatorEdgeDataPolicy, -1, 4, 15, 0>
    TriangulatorType;

// Attaches data to an edge: the edge's entry in the hash table (created with the table if needed) gets a data block from
// the pool, and the given data's tags are added to it.
template <>
template <>
void TriangulatorEdgeDataPolicy::setEdgeData<TriangulatorType::Edge>(const TriangulatorType::Edge& edge, const TriangulatorEdgeData& data)
{
    if (!m_edgeData) createEdgeDataHashTable();

    EdgeDataBox box(edge);
    EdgeDataBox* edgeData = m_edgeData->find(box);

    if (!edgeData)
    {
        edgeData = m_edgeData->insert(box);
        edgeData->m_data = m_edgeDataAllocator.allocate();
    }
    edgeData->m_data->appendOrReplace(data);
}
}   // namespace f4m_14195e4a0

// @f4 0x14195e7a0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWra   hkcdtreequeries.inl:84
namespace f4m_14195e7b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195e7b0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195e7b0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195e7b0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195e7b0 { uint8_t data[8]; };

struct DynamicStack_14195e7b0 {
    Slot_14195e7b0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195e7b0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195e7b0(int32_t cap);
    __forceinline ~DynamicStack_14195e7b0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_14195e7b0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14195e7b0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14195e7b0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195e7b0(hkLifoAllocator_14195e7b0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195e7b0(hkLifoAllocator_14195e7b0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_14195e7b0::DynamicStack_14195e7b0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195e7b0* alloc = (hkLifoAllocator_14195e7b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195e7b0) + 0x7f) & ~0x7f;
    Slot_14195e7b0* p = (Slot_14195e7b0*)FastBlockAlloc_14195e7b0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195e7b0::~DynamicStack_14195e7b0() {
    Slot_14195e7b0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195e7b0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195e7b0* alloc = (hkLifoAllocator_14195e7b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_14195e7b0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_14195e7b0));
    }
}

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_14195e7b0& stack, void* query);

// src: PC_PDB_2019 0x14195e7b0
void unary_14195e7b0(const void* tree, void* query) {
    DynamicStack_14195e7b0 stack(64);
    hkcdTreeQueries_unary(tree, stack, query);
}
}   // namespace f4m_14195e7b0

// @f4 0x14195e8d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWra   hkcdtreequeries.inl:84
namespace f4m_14195e8e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195e8e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195e8e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195e8e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195e8e0 { uint8_t data[8]; };

struct DynamicStack_14195e8e0 {
    Slot_14195e8e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195e8e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195e8e0(int32_t cap);
    __forceinline ~DynamicStack_14195e8e0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_14195e8e0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14195e8e0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14195e8e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195e8e0(hkLifoAllocator_14195e8e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195e8e0(hkLifoAllocator_14195e8e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_14195e8e0::DynamicStack_14195e8e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195e8e0* alloc = (hkLifoAllocator_14195e8e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195e8e0) + 0x7f) & ~0x7f;
    Slot_14195e8e0* p = (Slot_14195e8e0*)FastBlockAlloc_14195e8e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195e8e0::~DynamicStack_14195e8e0() {
    Slot_14195e8e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195e8e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195e8e0* alloc = (hkLifoAllocator_14195e8e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_14195e8e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_14195e8e0));
    }
}

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_14195e8e0& stack, void* query);

// src: PC_PDB_2019 0x14195e8e0
void unary_14195e8e0(const void* tree, void* query) {
    DynamicStack_14195e8e0 stack(64);
    hkcdTreeQueries_unary_2(tree, stack, query);
}
}   // namespace f4m_14195e8e0

// @f4 0x14195ea00
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWra   hkcdtreequeries.inl:84
namespace f4m_14195ea10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195ea10 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195ea10 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195ea10*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195ea10 { uint8_t data[8]; };

struct DynamicStack_14195ea10 {
    Slot_14195ea10* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195ea10* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195ea10(int32_t cap);
    __forceinline ~DynamicStack_14195ea10();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_14195ea10 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14195ea10* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14195ea10* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195ea10(hkLifoAllocator_14195ea10* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195ea10(hkLifoAllocator_14195ea10* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_14195ea10::DynamicStack_14195ea10(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195ea10* alloc = (hkLifoAllocator_14195ea10*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195ea10) + 0x7f) & ~0x7f;
    Slot_14195ea10* p = (Slot_14195ea10*)FastBlockAlloc_14195ea10(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195ea10::~DynamicStack_14195ea10() {
    Slot_14195ea10* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195ea10) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195ea10* alloc = (hkLifoAllocator_14195ea10*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_14195ea10(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_14195ea10));
    }
}

extern "C" void hkcdTreeQueries_unary_3(const void* tree, DynamicStack_14195ea10& stack, void* query);

// src: PC_PDB_2019 0x14195ea10
void unary_14195ea10(const void* tree, void* query) {
    DynamicStack_14195ea10 stack(64);
    hkcdTreeQueries_unary_3(tree, stack, query);
}
}   // namespace f4m_14195ea10

// @f4 0x14195eb30
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<Near   hkcdtreequeries.inl:84
namespace f4m_14195eb40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195eb40 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195eb40 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195eb40*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195eb40 { uint8_t data[8]; };

struct DynamicStack_14195eb40 {
    Slot_14195eb40* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195eb40* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195eb40(int32_t cap);
    __forceinline ~DynamicStack_14195eb40();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_14195eb40 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14195eb40* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14195eb40* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195eb40(hkLifoAllocator_14195eb40* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195eb40(hkLifoAllocator_14195eb40* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_14195eb40::DynamicStack_14195eb40(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195eb40* alloc = (hkLifoAllocator_14195eb40*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195eb40) + 0x7f) & ~0x7f;
    Slot_14195eb40* p = (Slot_14195eb40*)FastBlockAlloc_14195eb40(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195eb40::~DynamicStack_14195eb40() {
    Slot_14195eb40* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195eb40) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195eb40* alloc = (hkLifoAllocator_14195eb40*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_14195eb40(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_14195eb40));
    }
}

extern "C" void hkcdTreeQueries_unary_4(const void* tree, DynamicStack_14195eb40& stack, void* query);

// src: PC_PDB_2019 0x14195eb40
void unary_14195eb40(const void* tree, void* query) {
    DynamicStack_14195eb40 stack(64);
    hkcdTreeQueries_unary_4(tree, stack, query);
}
}   // namespace f4m_14195eb40

// @f4 0x14195f7c0
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::Dynami   hkcdtreequeriesstacks.inl:61
namespace f4m_14195f7d0 {
// hkcdTreeQueriesStacks::Dynamic<64, SlotPair<...> >::Dynamic(int), 133 bytes.
// src: PDB 1.10.155

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot

// A query slot: the pair of tree pointers the stack hands out (16 bytes).
struct hkcdTreeQueriesSlotPair
{
    void* m_treeA;
    void* m_treeB;
};

// The dynamic stack object: an hkArray-shaped header, the current slot and the slot count.
struct hkcdTreeQueriesDynamicStack
{
    hkcdTreeQueriesSlotPair* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkcdTreeQueriesSlotPair* m_cur;
    int m_capacity;
};

void* hkcdTreeQueriesStacks_Dynamic_ctor(hkcdTreeQueriesDynamicStack* self, int numSlots)
{
    int capacity = numSlots > 64 ? numSlots : 64;

    hkcdTreeQueriesSlotPair* slots = 0;
    self->m_data = slots;
    self->m_size = 0;
    self->m_capacityAndFlags = hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    self->m_capacity = capacity;

    if (capacity != 0)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int numBytes = (capacity * static_cast<int>(sizeof(hkcdTreeQueriesSlotPair)) + 127) & ~127;
        slots = static_cast<hkcdTreeQueriesSlotPair*>(router->stack().fastBlockAlloc(numBytes));
    }

    self->m_data = slots;
    self->m_cur = slots;
    self->m_capacityAndFlags = capacity | hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    return self;
}
}   // namespace f4m_14195f7d0

// @f4 0x1419602a0
// hkLocalArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >::hkL   hklocalarray.h:35
namespace f4m_1419602b0 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArraySlotPair_1419602b0;
};

struct SlotPair_1419602b0 { float a, b, c, d; };

struct hkLocalArraySlotPair_1419602b0
{
    hkLocalArraySlotPair_1419602b0(int capacity);

    SlotPair_1419602b0* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    SlotPair_1419602b0* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x1419602b0
hkLocalArraySlotPair_1419602b0::hkLocalArraySlotPair_1419602b0(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(SlotPair_1419602b0) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (SlotPair_1419602b0*)memory;
    m_localMemory = (SlotPair_1419602b0*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_1419602b0

// @f4 0x1419603f0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:14
namespace f4m_141960400 {
// src: PC_PDB_2019 0x141960400 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142dd1ef0;
extern __m128 DAT_142de1340;
extern uint8_t DAT_142de0ff0[];
extern uint8_t DAT_142de1020[];
void hkgpTriangulatorType_setDomain(uint8_t*, uint8_t*, uint8_t*, float, bool);

uint64_t hkgpTriangulatorType_ctor(uint8_t* a0)
{
    __m128 l28;
    __m128 l18;
    __m128 t0;
    __m128 t1;
    t0 = DAT_142de1340;
    t1 = DAT_142dd1ef0;
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142de1020;
    ((uint32_t*)(a0 + 0x18))[0] = 0xffff0001u;
    l18 = t0;
    l28 = t1;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142de0ff0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x30) = 0;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x58) = 0;
    ((uint64_t*)(a0 + 0x50))[0] = (uint64_t)(a0 + 0x60);
    ((uint32_t*)(a0 + 0x5c))[0] = 0x80000040u;
    *(uint64_t*)(a0 + 0x460) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x468) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xc74) = (uint8_t)0x0;
    hkgpTriangulatorType_setDomain(a0, (uint8_t*)&l18, (uint8_t*)&l28, 0.0f, true);
    return (uint64_t)a0;
}
}   // namespace f4m_141960400

// @f4 0x141960bb0
// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::~DefaultEdgeData<hkContainerHeapAllocator>
namespace f4m_141960bc0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141960bc0)

struct hkMemoryAllocator_141960bc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141960bc0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141960bc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141960bc0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141960bc0<Elem_141960bc0>;
}   // namespace f4m_141960bc0

// @f4 0x141960c10
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::Dynami   hkcdtreequeriesstacks.inl:62
namespace f4m_141960c20 {
// src: placeholder name for hkLocalArray destructor hkcdTreeQueriesStacks_Dynamic_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141960c20 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141960c20();
};
hkLocalArrayStub_141960c20::~hkLocalArrayStub_141960c20()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141960c20

// @f4 0x141960cd0
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.h:101
namespace f4m_141960ce0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141960ce0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141960ce0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141960ce0 {
    ItemList_141960ce0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141960ce0* Allocator_141960ce0()
{
    return reinterpret_cast<MemoryAllocator_141960ce0*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor(ListArray_141960ce0* array)
{
    ItemList_141960ce0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141960ce0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141960ce0()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141960ce0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141960ce0

// @f4 0x141960d90
// hkGeometryProcessing::HashTable<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::~HashTable<hkgpMesh::SingleEdge,hkContainerHeapAllocator>   hkgeometryprocessing.h:101
namespace f4m_141960da0 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x141960da0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141960da0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141960da0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_141960da0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141960da0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 40);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141960da0 {
    InnerArr_141960da0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141960da0();
};

hkArray_141960da0::~hkArray_141960da0() {
    InnerArr_141960da0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141960da0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141960da0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141960da0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141960da0

// @f4 0x141960e50
// hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::~HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>   hkgeometryprocessing.h:101
namespace f4m_141960e60 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141960e60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141960e60 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141960e60 {
    ItemList_141960e60* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141960e60* Allocator_141960e60()
{
    return reinterpret_cast<MemoryAllocator_141960e60*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor_2(ListArray_141960e60* array)
{
    ItemList_141960e60* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141960e60& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141960e60()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141960e60()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141960e60

// @f4 0x141960f10
// hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHea   hkgpabstractmesh.inl:11
namespace f4m_141960f20 {
void hkGeometryProcessing_PoolAllocator_dtor_3(void*);
void hkgpAbstractMeshDefinitions_List_reset_3(void*);

void hkgpAbstractMeshDefinitions_List_dtor(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_3(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_3(apArg1);
}
}   // namespace f4m_141960f20

// @f4 0x141960f30
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkC   hkgpabstractmesh.inl:11
namespace f4m_141960f40 {
void hkGeometryProcessing_PoolAllocator_dtor(void*);
void hkgpAbstractMeshDefinitions_List_reset(void*);

void hkgpAbstractMeshDefinitions_List_dtor_2(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor(apArg1);
}
}   // namespace f4m_141960f40

// @f4 0x141960f50
// hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHea   hkgpabstractmesh.inl:11
namespace f4m_141960f60 {
void hkGeometryProcessing_PoolAllocator_dtor_4(void*);
void hkgpAbstractMeshDefinitions_List_reset_4(void*);

void hkgpAbstractMeshDefinitions_List_dtor_3(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_4(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_4(apArg1);
}
}   // namespace f4m_141960f60

// @f4 0x141960f70
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkCon   hkgpabstractmesh.inl:11
namespace f4m_141960f80 {
void hkGeometryProcessing_PoolAllocator_dtor_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);

void hkgpAbstractMeshDefinitions_List_dtor_4(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_2(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_2(apArg1);
}
}   // namespace f4m_141960f80

// @f4 0x141960f90
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,32,hkContainerHeapAllocator>::~PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAl   hkgeometryprocessing.inl:101
namespace f4m_141960fa0 {
// src: PC_PDB_2019 0x141960fa0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool_141960fa0
{
public:
	PoolBlock* m_pFreeList;

	~Pool_141960fa0();
};

// src: PC_PDB_2019 0x141960fa0
Pool_141960fa0::~Pool_141960fa0()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_141960fa0

// @f4 0x141961000
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:101
namespace f4m_141961010 {
// src: PC_PDB_2019 0x141961010

class PoolMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Deallocate(void* apData, unsigned int auiSize);
};

extern PoolMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
    unsigned char m_data[0xC08];
    PoolBlock* m_pPrev;
    PoolBlock* m_pNext;
    unsigned char m_tail[8];
};

template <unsigned int kBlockSize>
class PoolAllocator
{
public:
    ~PoolAllocator()
    {
        while (m_pFirst)
        {
            PoolBlock* pNode = m_pFirst;

            if (pNode->m_pPrev)
                pNode->m_pPrev->m_pNext = pNode->m_pNext;
            else
                m_pFirst = pNode->m_pNext;

            if (pNode->m_pNext)
                pNode->m_pNext->m_pPrev = pNode->m_pPrev;

            PoolMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
            alloc.Deallocate(pNode, 0xC20);
        }
    }

    PoolBlock* m_pFirst;
};

template class PoolAllocator<0xC20>;
}   // namespace f4m_141961010

// @f4 0x141961070
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::~PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>   hkgeometryprocessing.inl:101
namespace f4m_141961080 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkgpMeshBase { struct Triangle; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x1008];
        Block* m_prev;        // 1008
        Block* m_next;        // 1010
        uint64_t m_numUsed;   // 1018
    };
    ~PoolAllocator();
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x141961080
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace f4m_141961080

// @f4 0x1419610e0
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:101
namespace f4m_1419610f0 {
// src: PC_PDB_2019 0x1419610f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool_1419610f0
{
public:
	PoolBlock* m_pFreeList;

	~Pool_1419610f0();
};

// src: PC_PDB_2019 0x1419610f0
Pool_1419610f0::~Pool_1419610f0()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_1419610f0

// @f4 0x141961150
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkContainerHeapAllocator>::~PoolAllocator<hkgpMeshBase::Vertex,32,hkContainerHeapAllocator>   hkgeometryprocessing.inl:101
namespace f4m_141961160 {
// src: PC_PDB_2019 0x141961160
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD_141961160
{
public:
	PoolBlock* m_pFreeList;

	~PoolD_141961160();
};

// src: PC_PDB_2019 0x141961160
PoolD_141961160::~PoolD_141961160()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_141961160

// @f4 0x1419611c0
// hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::~SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkCont   hkgptriangulator.inl:2331
namespace f4m_1419611d0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkGeometryProcessing_PoolAllocator_dtor_5(uint64_t);
extern void hkGeometryProcessing_HashTable_scalar_deleting_destructor(uint64_t, uint64_t);

void hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(int64_t *argument1)
{
  if (*argument1 != 0) {
    hkGeometryProcessing_HashTable_scalar_deleting_destructor((uint64_t)(*argument1), (uint64_t)(0));
    ((Callback3V)(*(uint64_t *)(hkContainerHeapAllocator_s_alloc + 0x10)))((uint64_t)(&hkContainerHeapAllocator_s_alloc), (uint64_t)(*argument1), (uint64_t)(0x18));
    *argument1 = 0;
  }
  hkGeometryProcessing_PoolAllocator_dtor_5((uint64_t)(argument1 + 1));
  return;
}
}   // namespace f4m_1419611d0

// @f4 0x141961210
// hkArray<unsigned __int64 [2],hkContainerHeapAllocator>::~hkArray<unsigned __int64 [2],hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961220 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961220)

struct hkMemoryAllocator_141961220 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961220 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961220 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961220*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961220<Elem_141961220>;
}   // namespace f4m_141961220

// @f4 0x141961270
// hkArray<hkgpMeshInternals::ConcaveEdgeJob *,hkContainerHeapAllocator>::~hkArray<hkgpMeshInternals::ConcaveEdgeJob *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961280 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961280)

struct hkMemoryAllocator_141961280 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961280 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961280 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961280*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961280<Elem_141961280>;
}   // namespace f4m_141961280

// @f4 0x1419612d0
// hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator>::~hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419612e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419612e0)

struct hkMemoryAllocator_1419612e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419612e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419612e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419612e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419612e0<Elem_1419612e0>;
}   // namespace f4m_1419612e0

// @f4 0x141961330
// hkArray<hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::~hkArray<hkgpMeshBase::Vertex *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961340 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961340)

struct hkMemoryAllocator_141961340 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961340 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961340 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961340*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961340<Elem_141961340>;
}   // namespace f4m_141961340

// @f4 0x141961390
// hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::~hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419613a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x1419613a0
template <>
hkArray<EdgeArray*, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1419613a0

// @f4 0x1419613f0
// hkArray<hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::~hkArray<hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContaine   hkarray.inl:533
namespace f4m_141961400 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961400)

struct hkMemoryAllocator_141961400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961400 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961400*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961400<Elem_141961400>;
}   // namespace f4m_141961400

// @f4 0x141961450
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> >,hkContainer   hkarray.inl:533
namespace f4m_141961460 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961460)

struct hkMemoryAllocator_141961460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961460 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961460<Elem_141961460>;
}   // namespace f4m_141961460

// @f4 0x1419614b0
// hkArray<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulat   hkarray.inl:533
namespace f4m_1419614c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hkContainerHeapAllocatorTag;
template <class A, class V, class T, class E, class P, int I, int J, int K, int L>
struct hkgpTriangulatorType {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
namespace hkgpTriangulatorBase {
struct VertexBase;
struct TriangleBase;
template <class A> struct DefaultEdgeData;
template <class D, class A> struct SparseEdgeDataPolicy;
}
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge TriEdge;

// src: PC_PDB_2019 0x1419614c0
template <>
hkArray<TriEdge, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1419614c0

// @f4 0x141961510
// hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>::~hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961520 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961520)

struct hkMemoryAllocator_141961520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961520 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961520*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961520<Elem_141961520>;
}   // namespace f4m_141961520

// @f4 0x141961570
// hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>::~hkArray<hkgpTriang   hkarray.inl:533
namespace f4m_141961580 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961580)

struct hkMemoryAllocator_141961580 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961580 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141961580 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961580*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961580<Elem_141961580>;
}   // namespace f4m_141961580

// @f4 0x1419615d0
// hkArray<hkgpMeshInternals::Ring::Segment,hkContainerHeapAllocator>::~hkArray<hkgpMeshInternals::Ring::Segment,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419615e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419615e0)

struct hkMemoryAllocator_1419615e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419615e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_1419615e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419615e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419615e0<Elem_1419615e0>;
}   // namespace f4m_1419615e0

// @f4 0x141961630
// hkArray<hkgpMeshInternals::Segment,hkContainerHeapAllocator>::~hkArray<hkgpMeshInternals::Segment,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961640 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141961640)

struct hkMemoryAllocator_141961640 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961640 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141961640 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141961640() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961640*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961640<Elem_141961640>;
}   // namespace f4m_141961640

// @f4 0x141961690
// hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::~hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419616a0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419616a0)

struct hkMemoryAllocator_1419616a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419616a0 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_1419616a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419616a0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419616a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419616a0<Elem_1419616a0>;
}   // namespace f4m_1419616a0

// @f4 0x1419616f0
// hkArray<hkgpMesh::TrianglePair,hkContainerHeapAllocator>::~hkArray<hkgpMesh::TrianglePair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961700 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961700)

struct hkMemoryAllocator_141961700 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961700 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961700 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961700*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961700<Elem_141961700>;
}   // namespace f4m_141961700

// @f4 0x141961750
// hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::~hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961760 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961760)

struct hkMemoryAllocator_141961760 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961760 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961760 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961760*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961760<Elem_141961760>;
}   // namespace f4m_141961760

// @f4 0x1419617b0
// hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419617c0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_1419617c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_1419617c0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_1419617c0 {
    ItemList_1419617c0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_1419617c0* Allocator_1419617c0()
{
    return reinterpret_cast<MemoryAllocator_1419617c0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor(ListArray_1419617c0* array)
{
    ItemList_1419617c0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_1419617c0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_1419617c0()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_1419617c0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_1419617c0

// @f4 0x141961870
// hkArray<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>,hkContainerH   hkarray.inl:533
namespace f4m_141961880 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141961880 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141961880 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141961880 {
    ItemList_141961880* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141961880* Allocator_141961880()
{
    return reinterpret_cast<MemoryAllocator_141961880*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_2(ListArray_141961880* array)
{
    ItemList_141961880* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141961880& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141961880()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141961880()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141961880

// @f4 0x141961930
// hkArray<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141961940 {
// src: PC_PDB_2019 0x141961940

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkgpMesh {
public:
    struct SingleEdge {
        uint8_t data[40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        for (int i = m_size - 1; i >= 0; --i) {
            m_data[i].~T();
        }
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

template <>
inline hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>::~hkArray() {
    this->_clearAndDeallocate(hkContainerHeapAllocator::get(this));
}

template <>
hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray() {
    hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>* data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>& elem = data[i];
        elem.m_size = 0;
        if ((elem.m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            hkContainerHeapAllocator::get(&elem).bufFree(
                elem.m_data,
                (elem.m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkgpMesh::SingleEdge)));
        }
        elem.m_data = 0;
        elem.m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        hkContainerHeapAllocator::get(this).bufFree(
            m_data,
            (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}
}   // namespace f4m_141961940

// @f4 0x1419619f0
// hkArray<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>,hkContainerHeapAllocat   hkarray.inl:533
namespace f4m_141961a00 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141961a00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141961a00 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141961a00 {
    ItemList_141961a00* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141961a00* Allocator_141961a00()
{
    return reinterpret_cast<MemoryAllocator_141961a00*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_3(ListArray_141961a00* array)
{
    ItemList_141961a00* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141961a00& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141961a00()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141961a00()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141961a00

// @f4 0x141961be0
// hkInplaceArray<int,8,hkContainerHeapAllocator>::~hkInplaceArray<int,8,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141961bf0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141961bf0

// @f4 0x141961c40
// hkInplaceArray<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTri   hkarray.h:389
namespace f4m_141961c50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961c50)

struct hkMemoryAllocator_141961c50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961c50 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961c50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961c50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961c50<Elem_141961c50>;
}   // namespace f4m_141961c50

// @f4 0x141961ca0
// hkInplaceArray<hkgpMeshBase::Edge,16,hkContainerHeapAllocator>::~hkInplaceArray<hkgpMeshBase::Edge,16,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141961cb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961cb0)

struct hkMemoryAllocator_141961cb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961cb0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961cb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961cb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961cb0<Elem_141961cb0>;
}   // namespace f4m_141961cb0

// @f4 0x141961d00
// hkInplaceArray<hkVector4f,32,hkContainerHeapAllocator>::~hkInplaceArray<hkVector4f,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141961d10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d10)

struct hkMemoryAllocator_141961d10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961d10 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961d10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961d10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961d10<Elem_141961d10>;
}   // namespace f4m_141961d10

// @f4 0x141961d60
// hkInplaceArray<unsigned __int64,2,hkContainerHeapAllocator>::~hkInplaceArray<unsigned __int64,2,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141961d70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d70)

struct hkMemoryAllocator_141961d70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141961d70 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961d70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961d70*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961d70<Elem_141961d70>;
}   // namespace f4m_141961d70

// @f4 0x141961e80
// hkLocalArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >::~hk   hklocalarray.h:54
namespace f4m_141961e90 {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141961e90 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141961e90();
};
hkLocalArrayStub_141961e90::~hkLocalArrayStub_141961e90()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141961e90

// @f4 0x141961f40
// hkPointerMap<hkgpMeshBase::Triangle *,hkgpMeshBase::Triangle *,hkContainerHeapAllocator>::~hkPointerMap<hkgpMeshBase::Triangle *,hkgpMeshBase::Triangle *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141961f50 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141961f50

// @f4 0x141961f70
// hkPointerMap<hkgpMeshBase::Vertex *,int,hkContainerHeapAllocator>::~hkPointerMap<hkgpMeshBase::Vertex *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141961f80 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141961f80

// @f4 0x141961fa0
// hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::~hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141961fb0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_3(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141961fb0

// @f4 0x141961fd0
// hkgpAbstractMesh<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpT   hkgpabstractmesh.inl:118
namespace f4m_141961fe0 {
extern void* DAT_142de0ff0;
extern void* DAT_142c4a7c0;

struct MeshPartA_141961fe0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct MeshPartB_141961fe0
{
    uint64_t unk00;      
};

struct MeshObject_141961fe0
{
    void** vtable;                   
    uint64_t unk08;                  
    MeshPartA_141961fe0 partA;       
    MeshPartB_141961fe0 partB;       
};

void hkgpAbstractMeshDefinitions_List_reset_3(MeshPartB_141961fe0* part);
void hkGeometryProcessing_PoolAllocator_dtor_3(MeshPartB_141961fe0* part);
void hkgpAbstractMeshDefinitions_List_reset_4(MeshPartA_141961fe0* part);
void hkGeometryProcessing_PoolAllocator_dtor_4(MeshPartA_141961fe0* part);

void hkgpAbstractMesh_dtor(MeshObject_141961fe0* self)
{
    self->vtable = &DAT_142de0ff0;
    hkgpAbstractMeshDefinitions_List_reset_3(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_3(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_4(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_4(&self->partA);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141961fe0

// @f4 0x141962030
// hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerHeapAllocator>::~hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerH   hkgpabstractmesh.inl:118
namespace f4m_141962040 {
extern void* DAT_142de0e58;
extern void* DAT_142c4a7c0;

struct MeshPartA_141962040
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct MeshPartB_141962040
{
    uint64_t unk00;      
};

struct MeshObject_141962040
{
    void** vtable;                   
    uint64_t unk08;                  
    MeshPartA_141962040 partA;       
    MeshPartB_141962040 partB;       
};

void hkgpAbstractMeshDefinitions_List_reset(MeshPartB_141962040* part);
void hkGeometryProcessing_PoolAllocator_dtor(MeshPartB_141962040* part);
void hkgpAbstractMeshDefinitions_List_reset_2(MeshPartA_141962040* part);
void hkGeometryProcessing_PoolAllocator_dtor_2(MeshPartA_141962040* part);

void hkgpAbstractMesh_dtor_2(MeshObject_141962040* self)
{
    self->vtable = &DAT_142de0e58;
    hkgpAbstractMeshDefinitions_List_reset(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_2(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_2(&self->partA);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141962040

// @f4 0x141962240
// hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataValue::~EdgeDataValue
namespace f4m_141962250 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void EdgeDataPolicy_EdgeDataValue_dtor(Object* apArg1)
{
    int value = apArg1->m14;
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) * 8);
        apArg1->m8 = 0;
        apArg1->m14 = 0x80000000;
        return;
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
}
}   // namespace f4m_141962250

// @f4 0x1419622c0
// hkgpMesh::FanEdgeCollector::~FanEdgeCollector
namespace f4m_1419622d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419622d0)

struct hkMemoryAllocator_1419622d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419622d0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419622d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419622d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419622d0<Elem_1419622d0>;
}   // namespace f4m_1419622d0

// @f4 0x141962350
// hkgpJobQueue::IJob::~IJob   hkgpjobqueue.h:25
namespace f4m_141962360 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() { releaseMemory(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void releaseMemory()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkInplaceArray<T, N, Allocator>)
template <class T, unsigned int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

// src: PC_PDB_2019 (hkgpJobQueue)
class hkgpJobQueue
{
public:
    // src: PC_PDB_2019 (hkgpJobQueue::IJob)
    class IJob
    {
    public:
        virtual ~IJob();

        int m_id;                                                               // 08
        int m_multiplicity;                                                     // 0c
        hkInplaceArray<int, 8, hkContainerHeapAllocator> m_dependencies;        // 10
    };
};

// src: PC_PDB_2019 0x141962360
hkgpJobQueue::IJob::~IJob()
{
}
}   // namespace f4m_141962360

// @f4 0x1419623c0
// hkgpMeshInternals::Ring::~Ring
namespace f4m_1419623d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419623d0)

struct hkMemoryAllocator_1419623d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419623d0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_1419623d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419623d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419623d0<Elem_1419623d0>;
}   // namespace f4m_1419623d0

// @f4 0x141962430
// hkgpMeshInternals::SimpleCollector::~SimpleCollector
namespace f4m_141962440 {
// src: PC_PDB_2019 0x140060630 (twin 0x141962440)

struct hkMemoryAllocator_141962440 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141962440 {
    uint64_t f;
};

template <typename T>
struct hkArray_141962440 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141962440*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141962440<Elem_141962440>;
}   // namespace f4m_141962440

// @f4 0x1419624b0
// hkgpJobQueue::Box<hkgpMeshInternals::ConcaveEdgeJob::Handle>::operator new   hkgpjobqueue.h:55
namespace f4m_1419624c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpJobQueue_Box_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  return;
}
}   // namespace f4m_1419624c0

// @f4 0x141962500
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::operator new   hkcddynamictree.h:87
namespace f4m_141962510 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_Tree_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_141962510

// @f4 0x141962530
// hkArrayBase<hkgpMeshBase::Edge>::operator new   hkarray.h:74
namespace f4m_141962540 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkArrayBase_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141962540

// @f4 0x141962560
// hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::operator new   hkpointermap.h:85
namespace f4m_141962570 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141962570

// @f4 0x141962590
// hkgpMeshInternals::ConcaveEdgeJob::operator new   hkgpmesh.cpp:271
namespace f4m_1419625a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpMeshInternals_ConcaveEdgeJob_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_1419625a0

// @f4 0x141962610
// hkgpMeshInternals::Ring::operator new   hkgpmesh.cpp:187
namespace f4m_141962620 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkgpMeshInternals_Ring_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141962620

// @f4 0x141962680
// hkgpMesh::operator new   hkgpmesh.h:105
namespace f4m_141962690 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkgpMesh_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141962690

// @f4 0x1419626b0
// hkgpJobQueue::Box<hkgpMeshInternals::ConcaveEdgeJob::Handle>::operator delete   hkgpjobqueue.h:55
namespace f4m_1419626c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpJobQueue_Box_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x48));
  }
  return;
}
}   // namespace f4m_1419626c0

// @f4 0x1419626f0
// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::operator delete   hkgptriangulator.h:56
namespace f4m_141962700 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpTriangulatorBase_DefaultEdgeData_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141962700

// @f4 0x141962730
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.h:71
namespace f4m_141962740 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkGeometryProcessing_HashTable_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141962740

// @f4 0x141962770
// hkArrayBase<hkgpMeshBase::Edge>::operator delete   hkarray.h:74
namespace f4m_141962780 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141962780

// @f4 0x1419627b0
// hkArrayBase<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox>::operator delete   hkarray.h:74
namespace f4m_1419627c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete_2(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419627c0

// @f4 0x1419627f0
// hkArrayBase<hkgpMesh::SingleEdge>::operator delete   hkarray.h:74
namespace f4m_141962800 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete_3(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141962800

// @f4 0x141962830
// hkArrayBase<hkgpMeshInternals::VertexPointer>::operator delete   hkarray.h:74
namespace f4m_141962840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete_4(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141962840

// @f4 0x141962870
// hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::operator delete   hkpointermap.h:85
namespace f4m_141962880 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141962880

// @f4 0x1419628b0
// hkgpAbstractMesh<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpT   hkgpabstractmesh.h:147
namespace f4m_1419628c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpAbstractMesh_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419628c0

// @f4 0x141962900
// hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerHeapAllocator>::operator delete   hkgpabstractmesh.h:147
namespace f4m_141962910 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpAbstractMesh_op_delete_2(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141962910

// @f4 0x141962950
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.h:335
namespace f4m_141962960 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpTriangulatorType_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141962960

// @f4 0x1419629a0
// hkgpMeshInternals::ConcaveEdgeJob::operator delete   hkgpmesh.cpp:271
namespace f4m_1419629b0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1419629b0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1419629b0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkgpMeshInternals_ConcaveEdgeJob_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_1419629b0* threadData = (ThreadData_1419629b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1419629b0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1419629b0

// @f4 0x1419629e0
// hkgpMesh::ExternShape::operator delete   hkgpmesh.h:349
namespace f4m_1419629f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkgpMesh_ExternShape_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419629f0

// @f4 0x141962a20
// hkgpMeshInternals::Ring::operator delete   hkgpmesh.cpp:187
namespace f4m_141962a30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkgpMeshInternals_Ring_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141962a30

// @f4 0x141962a60
// hkgpMesh::TriangleShape::operator delete   hkgpmesh.h:339
namespace f4m_141962a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkgpMesh_TriangleShape_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141962a70

// @f4 0x141962aa0
// hkgpMesh::operator delete   hkgpmesh.h:105
namespace f4m_141962ab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpMesh_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141962ab0

// @f4 0x141962af0
// hkgpTriangulatorBase::operator delete   hkgptriangulator.h:41
namespace f4m_141962b00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpTriangulatorBase_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141962b00

// @f4 0x141962b40
// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::operator=
namespace f4m_141962b50 {
struct hkMemoryAllocator_141962b50 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141962b50 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141962b50& operator=(const hkArray_141962b50& a);
};

// src: PC_PDB_2019 0x141962b50
hkArray_141962b50& hkArray_141962b50::operator=(const hkArray_141962b50& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141962b50*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141962b50*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141962b50

// @f4 0x141962c00
// hkInplaceArray<unsigned __int64,2,hkContainerHeapAllocator>::operator=   hkarray.inl:648
namespace f4m_141962c10 {
struct hkMemoryAllocator_141962c10 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141962c10 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141962c10& operator=(const hkArray_141962c10& a);
};

// src: PC_PDB_2019 0x141962c10
hkArray_141962c10& hkArray_141962c10::operator=(const hkArray_141962c10& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141962c10*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141962c10*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141962c10

// @f4 0x141962f70
// hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerHeapAllocator>::EdgeIterator::operator++   hkgpabstractmesh.h:196
namespace f4m_141962f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkgpAbstractMesh_EdgeIterator_next(Object*);

Object* hkgpAbstractMesh_EdgeIterator_op_increment(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkgpAbstractMesh_EdgeIterator_next(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141962f80

// @f4 0x141962fb0
// hkgpMesh::CollapseEdgePolicy::operator()   hkgpmesh.inl:39
namespace f4m_141962fc0 {
void hkgpMesh_updatePlane(void* target, void* source);

struct Source_141962fc0 {
    void* unk00;        
    void* value;        
    uint8_t flag;       
};

struct Target_141962fc0 {
    void* array;        
    int32_t index;      
};

bool hkgpMesh_CollapseEdgePolicy_op_call(Source_141962fc0* source, Target_141962fc0* target)
{
    int64_t index = target->index;
    void** array = (void**)target->array;
    array[index + 2] = source->value;

    if (source->flag != 0)
        hkgpMesh_updatePlane(source->unk00, target->array);

    return true;
}
}   // namespace f4m_141962fc0

// @f4 0x141962fe0
// hkgpMesh::CollapseMetric::operator()   hkgpmesh.inl:134
namespace f4m_141962ff0 {
namespace hkgpMeshBase
{

// src: reasoned layout (hkgpMeshBase::Vertex: list links, then the source and current positions)
struct Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
};

// src: reasoned layout (hkgpMeshBase::Triangle: list links, the three vertices and their edge links, the plane)
struct Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
    hkVector4f m_plane;
    int m_partId;
    int m_planeId;
    int m_material;
    int m_reserved;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;
};

// src: PC_PDB_2019 (hkgpMeshBase::Edge, 16 bytes: a triangle and the index of the edge in it)
struct Edge
{
    Triangle* m_triangle;
    int m_index;
};

}

// src: PC_PDB_2019 (hkgpMesh::CollapseMetric layout; hkgpMesh::setPlane 0x141947e20)
class hkgpMesh
{
public:
    struct CollapseMetric
    {
        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minDot;
        hkSimdFloat32 m_srcArea;
        hkSimdFloat32 m_dstArea;

        bool operator()(hkgpMeshBase::Edge edge);
    };

    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& planeOut, bool normalize);
};

// src: reasoned name (twice the area of a triangle: the length of the cross product of two of its edges)
static inline hkSimdFloat32 triangleArea2(const hkgpMeshBase::Triangle* triangle)
{
    const hkVector4f v0 = triangle->m_vertices[0]->m_position;
    hkVector4f e1;
    e1.setSub(triangle->m_vertices[1]->m_position, v0);
    hkVector4f e2;
    e2.setSub(triangle->m_vertices[2]->m_position, v0);
    hkVector4f normal;
    normal.setCross(e1, e2);
    return normal.length<3>();
}

// src: PC_PDB_2019 0x141962ff0
bool hkgpMesh::CollapseMetric::operator()(hkgpMeshBase::Edge edge)
{
    hkVector4f srcPlane;
    hkVector4f dstPlane;

    const hkSimdFloat32 srcArea = triangleArea2(edge.m_triangle);
    m_srcArea = srcArea + m_srcArea;

    m_mesh->setPlane(edge.m_triangle, srcPlane, true);

    hkgpMeshBase::Vertex* vertex = edge.m_triangle->m_vertices[edge.m_index];
    const hkVector4f oldPosition = vertex->m_position;
    vertex->m_position = m_position;

    const hkSimdFloat32 dstArea = triangleArea2(edge.m_triangle);

    m_mesh->setPlane(edge.m_triangle, dstPlane, true);

    edge.m_triangle->m_vertices[edge.m_index]->m_position = oldPosition;

    if (dstArea.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        m_minDot.setMin(m_minDot, srcPlane.dot<3>(dstPlane));
        m_dstArea.add(dstArea);
    }

    return true;
}
}   // namespace f4m_141962ff0

// @f4 0x1419631f0
// hkgpMesh::FanEdgeCollector::operator()   hkgpmesh.inl:47
namespace f4m_141963200 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

namespace hkgpMeshBase
{
    struct Edge
    {
        uint64_t unk00;
        uint64_t unk08;
    };
}

template <class T, class Allocator>
class hkInplaceArray
{
public:
    void pushBack(const T& e);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkContainerHeapAllocator& alloc, void* array, int elementSize);

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> m_edges;

        bool operator()(const hkgpMeshBase::Edge& e);
    };
}

// src: PC_PDB_2019 0x141963200
bool hkgpMesh::FanEdgeCollector::operator()(const hkgpMeshBase::Edge& e)
{
    if (m_edges.m_size == (m_edges.m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(*(hkContainerHeapAllocator*)hkContainerHeapAllocator_s_alloc, &m_edges, sizeof(hkgpMeshBase::Edge));
    }

    hkgpMeshBase::Edge* slot = m_edges.m_data + m_edges.m_size;
    if (slot != 0)
    {
        *slot = e;
    }
    ++m_edges.m_size;
    return true;
}
}   // namespace f4m_141963200

// @f4 0x141963250
// hkgpMesh::SortByArea::operator()   hkgpmesh.h:373
namespace f4m_141963260 {
// hkgpMesh::SortByArea::operator() (0x141963260); minimal class copy, only the members used (PDB layouts: Triangle vertex ptrs at 0x10, Vertex position at 0x20)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        char m_rest[0x50];
    };
};

class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };
};

static __forceinline hkSimdFloat32 area(const hkgpMeshBase::Triangle* t)
{
    hkVector4f e0, e1, c;
    e0.setSub(t->m_vertices[1]->m_position, t->m_vertices[0]->m_position);
    e1.setSub(t->m_vertices[2]->m_position, t->m_vertices[0]->m_position);
    c.setCross(e0, e1);
    return c.length<3>();
}

bool hkgpMesh::SortByArea::operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const
{
    hkSimdFloat32 ab, aa;
    ab = area(b);
    aa = area(a);
    return aa.isGreater(ab);
}
}   // namespace f4m_141963260

// @f4 0x141963380
// hkgpJobQueue::Box<hkgpMeshInternals::ConcaveEdgeJob::Handle>::`scalar deleting destructor'
namespace f4m_141963390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpJobQueue_IJob_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141963390(void* self, uint32_t flags) {
    hkgpJobQueue_IJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x48);
    }
    return self;
}
}   // namespace f4m_141963390

// @f4 0x1419633d0
// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_1419633e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_1419633e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1419633e0

// @f4 0x141963450
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat
namespace f4m_141963460 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t auiTlsIndex);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t aiNumBytes);
    virtual void BlockFree(void* apPtr, int32_t aiNumBytes);
    virtual void* BufAlloc(int32_t& ariReqNumBytesInOut);
    virtual void BufFree(void* apPtr, int32_t aiNumBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& GetHeapAllocator() {
    return hkContainerHeapAllocator_s_alloc;
}

struct hkMemoryRouter {
    uint8_t ucPad00[0x58];
    hkMemoryAllocator* pHeap;
};

struct EdgeDataBox {
    uint8_t ucData[0x20];
};

struct InnerBucketArray {
    EdgeDataBox* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;

    void ClearAndDeallocate() {
        iSize = 0;
        if ((uiCapacityAndFlags & 0x80000000u) == 0) {
            GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(EdgeDataBox)));
        }
        pData = 0;
        uiCapacityAndFlags = 0x80000000u;
    }
};

template <class T>
inline void DestructArray(T* apData, int32_t aiCount) {
    for (int32_t i = aiCount - 1; i >= 0; --i) {
        apData[i].ClearAndDeallocate();
    }
}

struct HashTableBuckets {
    InnerBucketArray* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;
    uint64_t uiPad10;

    void* hkGeometryProcessing_HashTable_scalar_deleting_destructor(uint32_t auiFlags);
};

void* HashTableBuckets::hkGeometryProcessing_HashTable_scalar_deleting_destructor(uint32_t auiFlags) {
    InnerBucketArray* pBuckets = pData;
    for (int32_t i = iSize - 1; i >= 0; --i) {
        pBuckets[i].ClearAndDeallocate();
    }
    iSize = 0;
    if ((uiCapacityAndFlags & 0x80000000u) == 0) {
        GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(InnerBucketArray)));
    }
    pData = 0;
    uiCapacityAndFlags = 0x80000000u;
    if (auiFlags & 1) {
        hkMemoryRouter* pRouter = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        pRouter->pHeap->BlockFree(this, sizeof(HashTableBuckets));
    }
    return this;
}
}   // namespace f4m_141963460

// @f4 0x141963550
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::`scalar deleting destructor'
namespace f4m_141963560 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141963560(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141963560

// @f4 0x1419635d0
// hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_1419635e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkgpMeshBase {
    struct Edge {
        uint8_t data[0x10];
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {};

// src: PC_PDB_2019 0x1419635e0
void* hkArray_scalar_deleting_destructor(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>* self, unsigned int flags) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(self).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkgpMeshBase::Edge)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, static_cast<int>(sizeof(*self)));
    }
    return self;
}
}   // namespace f4m_1419635e0

// @f4 0x141963650
// hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>::`scalar deleting de
namespace f4m_141963660 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141963660(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141963660

// @f4 0x1419636d0
// hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_1419636e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryRouterAllocator
{
public:
    virtual ~hkMemoryRouterAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryRouterAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryRouterAllocator* m_heap;          // 0x58
};

namespace hkgpMesh {
struct SingleEdge
{
    char data[40];
};
}

template <class T, class Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray() throw()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    void operator delete(void* p, size_t) throw()
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 16);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

typedef hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> EdgeArray_1419636e0;

// src: PC_PDB_2019 0x1419636e0
void* hkArray_scalar_deleting_destructor_2(EdgeArray_1419636e0* self, unsigned int flags) throw()
{
    self->~EdgeArray_1419636e0();
    if (flags & 1)
        EdgeArray_1419636e0::operator delete(self, sizeof(*self));
    return self;
}
}   // namespace f4m_1419636e0

// @f4 0x141963750
// hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_141963760 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141963760(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141963760

// @f4 0x1419637d0
// hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_1419637e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor(uint64_t);
extern void hkMapBase_clearAndDeallocate(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_destructor(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1419637e0

// @f4 0x141963830
// hkgpAbstractMesh<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpT
namespace f4m_141963840 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de0ff0[];
void hkGeometryProcessing_PoolAllocator_dtor_3(void*);
void hkGeometryProcessing_PoolAllocator_dtor_4(void*);
void hkgpAbstractMeshDefinitions_List_reset_3(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_4(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142de0ff0;
    hkgpAbstractMeshDefinitions_List_reset_3(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor_3(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_4(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_4(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->vf2(apArg1, value5);
    }
    return apArg1;
}
}   // namespace f4m_141963840

// @f4 0x141963970
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::
namespace f4m_141963980 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x17];
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
    uint8_t pad60[0x400];
    unsigned char m460; // +0x460
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de0ff0[];
extern unsigned char DAT_142de1020[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkGeometryProcessing_PoolAllocator_dtor_3(void*);
void* hkGeometryProcessing_PoolAllocator_dtor_4(void*);
void* hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(void*);
void* hkgpAbstractMeshDefinitions_List_reset_3(void*);
void* hkgpAbstractMeshDefinitions_List_reset_4(void*);
void* hkgpTriangulatorType_reset(Object*, unsigned char);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkgpTriangulatorType_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142de1020;
    hkgpTriangulatorType_reset(apArg1, 1);
    hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(&apArg1->m460);
    int value3 = apArg1->m5c;
    apArg1->m58 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m50, (value3 & 0x3fffffff) * 0x10);
    }
    apArg1->m50 = 0;
    apArg1->m5c = 0x80000000;
    (&apArg1->m10)[0] = DAT_142de0ff0;
    hkgpAbstractMeshDefinitions_List_reset_3(&apArg1->m38);
    hkGeometryProcessing_PoolAllocator_dtor_3(&apArg1->m38);
    hkgpAbstractMeshDefinitions_List_reset_4(&apArg1->m20);
    hkGeometryProcessing_PoolAllocator_dtor_4(&apArg1->m20);
    apArg1->m10 = DAT_142c4a7c0;
    apArg1->m0 = DAT_142c4a7c0;
    int value12 = 0;
    if ((apArg2 & 1) != 0)
    {
        int value9 = 0xd00;
        if (apArg1->ma != 0xffff)
        {
            value9 = apArg1->ma;
        }
        Object3* result8 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result8->m58->vf2(apArg1, value9);
        value12 = value9;
    }
    return apArg1;
}
}   // namespace f4m_141963980

// @f4 0x141963a70
// hkgpMeshInternals::ConcaveEdgeJob::`scalar deleting destructor'
namespace f4m_141963a80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpMeshInternals_ConcaveEdgeJob_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141963a80(void* self, uint32_t flags) {
    hkgpMeshInternals_ConcaveEdgeJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141963a80

// @f4 0x141963ac0
// hkgpMesh::ExternShape::`scalar deleting destructor'
namespace f4m_141963ad0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de0e88[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpMesh_ExternShape_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de0e88);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_141963ad0

// @f4 0x141963b00
// hkgpMesh::IConvexOverlap::`scalar deleting destructor'
namespace f4m_141963b10 {
void op_delete(void *object);

extern void *DAT_142de0eb0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkgpMesh_IConvexOverlap_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142de0eb0;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_141963b10

// @f4 0x141963b30
// IConvexOverlapImpl::`scalar deleting destructor'
namespace f4m_141963b40 {
extern const void* const DAT_142de0eb0[];
void op_delete(void* storage);

// src: RTTI IConvexOverlapImpl; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImpl(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142de0eb0;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_141963b40

// @f4 0x141963b60
// hkgpMesh::IConvexOverlap::IConvexShape::`scalar deleting destructor'
namespace f4m_141963b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de0e88[];
void op_delete(Object*, unsigned char);

void* IConvexOverlap_IConvexShape_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142de0e88;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141963b70

// @f4 0x141963b90
// hkgpJobQueue::IJob::`scalar deleting destructor'
namespace f4m_141963ba0 {
void op_delete(void*);
void hkgpJobQueue_IJob_dtor(void*, int);

void* hkgpJobQueue_IJob_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    hkgpJobQueue_IJob_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141963ba0

// @f4 0x141963bc0
// hkgpMeshInternals::Ring::`scalar deleting destructor'
namespace f4m_141963bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter TLS slot

// src: Havok SDK
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char               pad00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// The 64-byte element of this array.
struct hkArrayElement141963bd0
{
    float m_values[16];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: compiler-generated scalar deleting destructor of hkArray<hkArrayElement141963bd0>
void* ScalarDeletingDestructor(hkArray<hkArrayElement141963bd0>* array, unsigned int flags)
{
    array->~hkArray();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(array, sizeof(*array));
    return array;
}
}   // namespace f4m_141963bd0

// @f4 0x141963c40
// IConvexOverlapImpl::ShapeInterface::`scalar deleting destructor'
namespace f4m_141963c50 {
extern const void* const DAT_142dbd3f8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI IConvexOverlapImplShapeInterface; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImplShapeInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142dbd3f8;
    if (flags & 1) {
        const uint32_t size = 8;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141963c50

// @f4 0x141963c80
// hkgpMesh::TriangleShape::`scalar deleting destructor'
namespace f4m_141963c90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de0e88[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpMesh_TriangleShape_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de0e88);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141963c90

// @f4 0x141963cc0
// hkgpMesh::`scalar deleting destructor'
namespace f4m_141963cd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpMesh_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141963cd0(hkObj* self, uint32_t flags) {
    hkgpMesh_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141963cd0

// @f4 0x141963d20
// hkgpTriangulatorBase::`scalar deleting destructor'
namespace f4m_141963d30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141963d30(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141963d30

// @f4 0x141963db0
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *>::_append   hkarray.inl:406
namespace f4m_141963dc0 {
// src: Havok (hkArrayBase<T>::_append(alloc, a, numElems) for a 8-byte element): reserves room (max(new size, twice
// the capacity) through hkArrayUtil::_reserve) when needed, copies the elements to the end and grows the size.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141963dc0
{
    char data[0x8];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::copy)
template <class T>
inline void Copy141963dc0(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141963dc0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase141963dc0<T>::_append(hkMemoryAllocator& alloc, const T* a, int numElems)
{
    int newSize = m_size + numElems;
    if (newSize > getCapacity())
        _reserve(alloc, newSize);
    Copy141963dc0(m_data + m_size, a, numElems);
    m_size = newSize;
}

template class hkArrayBase141963dc0<Element141963dc0>;
}   // namespace f4m_141963dc0

// @f4 0x141963e50
// hkArrayBase<hkgpMeshBase::Edge>::_append   hkarray.inl:406
namespace f4m_141963e60 {
class hkMemoryAllocator {
public:
    void* vftable;
};

namespace hkgpMeshBase {
struct Edge {
    void* m_triangle;
    uint64_t m_index;
};
}

extern "C" void hkArrayUtil_reserve(void* result, hkMemoryAllocator* alloc, void* array, int reqElem, int sizeElem);

template <typename T> class hkArrayBase;

template <> class hkArrayBase<hkgpMeshBase::Edge> {
public:
    hkgpMeshBase::Edge* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & 0x3fffffff;
    }

    void reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int cap2 = 2 * capacity;
            const int newCapacity = (n < cap2) ? cap2 : n;
            int result;
            hkArrayUtil_reserve(&result, &alloc, this, newCapacity, sizeof(hkgpMeshBase::Edge));
        }
    }

    // Appends numtoinsert elements copied from a.
    void _append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert);
};

// src: PC_PDB_2019 0x141963e60
void hkArrayBase<hkgpMeshBase::Edge>::_append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity()) {
        reserve(alloc, newsize);
    }
    int64_t count = numtoinsert;
    hkgpMeshBase::Edge* const dest = m_data + m_size;
    if (numtoinsert > 0) {
        int64_t i = 0;
        do {
            if (dest + i) {
                dest[i] = a[i];
            }
            ++i;
            --count;
        } while (count != 0);
    }
    m_size = newsize;
}
}   // namespace f4m_141963e60

// @f4 0x141963f00
// hkArrayBase<unsigned __int64 [2]>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141963f10 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141963f10

// @f4 0x141963f60
// hkArrayBase<hkgpMeshInternals::ConcaveEdgeJob *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141963f70 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141963f70

// @f4 0x141963fc0
// hkArrayBase<hkgpMeshBase::Triangle *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141963fd0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141963fd0

// @f4 0x141964020
// hkArrayBase<hkgpMeshBase::Vertex *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964030 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964030

// @f4 0x141964080
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964090 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_5(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_5(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964090

// @f4 0x1419640e0
// hkArrayBase<hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator> *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419640f0 {
struct Allocator_1419640f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

// An array of pointers.
struct Array_1419640f0
{
    void hkArrayBase_clearAndDeallocate_6(Allocator_1419640f0& allocator);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and returns its storage to the allocator.
void Array_1419640f0::hkArrayBase_clearAndDeallocate_6(Allocator_1419640f0& allocator)
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        allocator.Free(data, (capacityAndFlags & 0x3FFFFFFF) * 8);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419640f0

// @f4 0x141964140
// hkArrayBase<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >::_cle   hkarray.inl:169
namespace f4m_141964150 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_7(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_7(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964150

// @f4 0x1419641a0
// hkArrayBase<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriang   hkarray.inl:169
namespace f4m_1419641b0 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_8(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_8(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1419641b0

// @f4 0x141964200
// hkArrayBase<hkgpMeshBase::Edge>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964210 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_9(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_9(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964210

// @f4 0x141964260
// hkArrayBase<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964270 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_10(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_10(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964270

// @f4 0x1419642c0
// hkArrayBase<hkgpMeshInternals::Ring::Segment>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419642d0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_11(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_11(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1419642d0

// @f4 0x141964320
// hkArrayBase<hkgpMeshInternals::Segment>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964330 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_12(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_12(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141964330

// @f4 0x141964370
// hkArrayBase<hkgpMesh::SingleEdge>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964380 {
struct Element { unsigned int values[10]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_13(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_clearAndDeallocate_13(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964380

// @f4 0x1419643c0
// hkArrayBase<hkgpMesh::TrianglePair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419643d0 {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

// hkArray<Element16> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element16Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArrayBase_clearAndDeallocate_14(hkMemoryAllocator& allocator);
};

// Empties the array and frees its buffer unless the buffer is not owned.
void Element16Array::hkArrayBase_clearAndDeallocate_14(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element16));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1419643d0

// @f4 0x141964420
// hkArrayBase<hkgpMeshInternals::VertexPointer>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964430 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_15(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_15(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964430

// @f4 0x141964480
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964490 {
class Allocator_141964490 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964490 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_141964490 {
    Item_141964490* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964490 {
    ItemList_141964490* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_141964490* GlobalAllocator_141964490()
{
    return reinterpret_cast<Allocator_141964490*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_16(ListArray_141964490* array, Allocator_141964490* allocator)
{
    ItemList_141964490* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964490& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964490()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964490

// @f4 0x141964550
// hkArrayBase<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator> >::_clea   hkarray.inl:169
namespace f4m_141964560 {
class Allocator_141964560 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964560 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ItemList_141964560 {
    Item_141964560* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964560 {
    ItemList_141964560* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_141964560* GlobalAllocator_141964560()
{
    return reinterpret_cast<Allocator_141964560*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_17(ListArray_141964560* array, Allocator_141964560* allocator)
{
    ItemList_141964560* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964560& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964560()->Free(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964560

// @f4 0x141964620
// hkArrayBase<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964630 {
class Allocator_141964630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ItemList_141964630 {
    Item_141964630* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964630 {
    ItemList_141964630* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_141964630* GlobalAllocator_141964630()
{
    return reinterpret_cast<Allocator_141964630*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_18(ListArray_141964630* array, Allocator_141964630* allocator)
{
    ItemList_141964630* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964630& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964630()->Free(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964630

// @f4 0x1419646f0
// hkArrayBase<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141964700 {
class Allocator_141964700 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964700 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_141964700 {
    Item_141964700* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964700 {
    ItemList_141964700* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_141964700* GlobalAllocator_141964700()
{
    return reinterpret_cast<Allocator_141964700*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_19(ListArray_141964700* array, Allocator_141964700* allocator)
{
    ItemList_141964700* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964700& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964700()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964700

// @f4 0x1419647c0
// hkArrayBase<hkgpMesh *>::_expandBy   hkarray.inl:351
namespace f4m_1419647d0 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_1419647d0

// @f4 0x141964830
// hkArrayBase<unsigned __int64 [2]>::_expandOne   hkarray.inl:361
namespace f4m_141964840 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964840

// @f4 0x141964880
// hkArrayBase<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >::_exp   hkarray.inl:361
namespace f4m_141964890 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_2(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_2(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964890

// @f4 0x1419648d0
// hkArrayBase<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox>::_expandOne   hkarray.inl:361
namespace f4m_1419648e0 {
// src: Havok (hkArrayBase<T>::_expandOne(alloc): grows the array when full (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore),
// default-constructs the new last element and returns it.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element1419648e0
{
    Element1419648e0()
    {
        third = 0;
        first = 0;
        firstData = 0;
    }

    void* firstData;   // 00
    void* first;       // 08
    void* unk10;       // 10
    void* third;       // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1419648e0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArrayBase1419648e0<Element1419648e0>;
}   // namespace f4m_1419648e0

// @f4 0x141964930
// hkArrayBase<hkgpMeshInternals::Ring::Segment>::_expandOne   hkarray.inl:361
namespace f4m_141964940 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_3(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_3(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964940

// @f4 0x141964980
// hkArrayBase<hkgpMeshInternals::Segment>::_expandOne   hkarray.inl:361
namespace f4m_141964990 {
// Stand-in for the 144-byte element type stored in the array; only its stride
// matters to this routine.  Fields are named at their byte offsets.
struct PushElement {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

// A growable array: element pointer, current count and a capacity word whose
// upper bits are flags.
struct PushArray {
    PushElement* data;   // +0x00
    int32_t size;        // +0x08
    uint32_t capacity;   // +0x0C
};

// Grows the backing block of the array.  src: callee 0x1414d7200
void hkArrayUtil_reserveMore(void* allocator, PushArray* array, uint32_t itemSize);

// Reserves the next element slot, growing the array when it is full.
void* hkArrayBase_expandOne_4(PushArray* self, void* allocator) {
    if (self->size == (int32_t)(self->capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, self, 0x90);
    }
    return &self->data[self->size++];
}
}   // namespace f4m_141964990

// @f4 0x1419649d0
// hkArrayBase<hkgpMesh::SingleEdge>::_expandOne   hkarray.inl:361
namespace f4m_1419649e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1419649e0 (the real name: struct hkgpMesh::SingleEdge & hkArrayBase<struct hkgpMesh::SingleEdge>::hkArrayBase_expandOne_5(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

// src: PDB 1.10.155 (the members of hkgpMesh::SingleEdge and hkgpMeshBase::Edge)
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Edge() : m_triangle(0), m_index(0) {}

        Triangle* m_triangle;
        unsigned int m_index;
    };
};

class hkgpMesh
{
public:
    struct SingleEdge
    {
        SingleEdge() : m_a(0), m_b(0), m_refs(0) {}

        const hkgpMeshBase::Vertex* m_a;
        const hkgpMeshBase::Vertex* m_b;
        hkgpMeshBase::Edge m_e;
        int m_refs;
    };
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& hkArrayBase_expandOne_5(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x1419649e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::hkArrayBase_expandOne_5(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

template hkgpMesh::SingleEdge& hkArrayBase<hkgpMesh::SingleEdge>::hkArrayBase_expandOne_5(hkMemoryAllocator& alloc);
}   // namespace f4m_1419649e0

// @f4 0x141964a40
// hkArrayBase<hkgpMesh::TrianglePair>::_expandOne   hkarray.inl:361
namespace f4m_141964a50 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_6(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_6(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964a50

// @f4 0x141964a90
// hkArrayBase<hkgpMeshInternals::VertexPointer>::_expandOne   hkarray.inl:361
namespace f4m_141964aa0 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_7(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_7(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964aa0

// @f4 0x141964ae0
// hkArrayBase<hkAabb>::_expandOne   hkarray.inl:361
namespace f4m_141964af0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct hkAabb {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
hkAabb& hkArrayBase<hkAabb>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(allocator, this, sizeof(hkAabb));
    }
    return m_data[m_size++];
}
}   // namespace f4m_141964af0

// @f4 0x141964b30
// hkArrayBase<hkgpMeshInternals::ConcaveEdgeJob *>::_pushBack   hkarray.inl:274
namespace f4m_141964b40 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964b40

// @f4 0x141964b80
// hkArrayBase<hkgpMeshBase::Triangle *>::_pushBack   hkarray.inl:274
namespace f4m_141964b90 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964b90

// @f4 0x141964bd0
// hkArrayBase<hkgpMeshBase::Vertex *>::_pushBack   hkarray.inl:274
namespace f4m_141964be0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_3(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_3(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964be0

// @f4 0x141964c20
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *>::_pushBack   hkarray.inl:274
namespace f4m_141964c30 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_4(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_4(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964c30

// @f4 0x141964c70
// hkArrayBase<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriang   hkarray.inl:274
namespace f4m_141964c80 {
extern "C" void hkArrayUtil_reserveMore(void* self, void* param_rdx, uint32_t param_r8);

struct FUN_141883ae0_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_pushBack_5(FUN_141883ae0_Struct* self, void* param_rdx, uint64_t* param_r8)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        hkArrayUtil_reserveMore(param_rdx, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = param_r8[0];
        slot[1] = param_r8[1];
    }
    ++self->size;
}
}   // namespace f4m_141964c80

// @f4 0x141964cd0
// hkArrayBase<hkgpMeshBase::Edge>::_pushBack   hkarray.inl:274
namespace f4m_141964ce0 {
extern "C" void hkArrayUtil_reserveMore(void* self, void* param_rdx, uint32_t param_r8);

struct FUN_141883ae0_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_pushBack_6(FUN_141883ae0_Struct* self, void* param_rdx, uint64_t* param_r8)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        hkArrayUtil_reserveMore(param_rdx, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = param_r8[0];
        slot[1] = param_r8[1];
    }
    ++self->size;
}
}   // namespace f4m_141964ce0

// @f4 0x141964d30
// hkArrayBase<hkgpMeshInternals::Segment>::_pushBack   hkarray.inl:274
namespace f4m_141964d40 {
struct Allocator;struct Element{__m128 field0;__m128 field10;__m128 field20;__m128 field30;__m128 field40;__m128 field50;__m128 field60;__m128 field70;__m128 field80;Element(const Element& e){field0=e.field0;field10=e.field10;field20=e.field20;field30=e.field30;field40=e.field40;field50=e.field50;field60=e.field60;field70=e.field70;field80=e.field80;}};struct Array;void hkArrayUtil_reserveMore(Allocator*,Array*,int);struct Array{Element* data;int count,capacity;void hkArrayBase_pushBack_7(Allocator&,const Element&);};void Array::hkArrayBase_pushBack_7(Allocator& alloc,const Element& e){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&alloc,this,144);new(data+count)Element(e);++count;}
}   // namespace f4m_141964d40

// @f4 0x141964dd0
// hkArrayBase<unsigned __int64 [2]>::_reserve   hkarray.inl:76
namespace f4m_141964de0 {
struct hkArray_141964de0
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray_141964de0* array, int newCapacity, int elemSize);

int* hkArrayBase_reserve(hkArray_141964de0* array, int* result, void* allocator, int n)
{
    int cap = array->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(result, allocator, array, newCap, 16);
    }
    else
    {
        *result = 0;
    }
    return result;
}
}   // namespace f4m_141964de0

// @f4 0x141964e20
// hkArrayBase<hkgpMeshBase::Vertex *>::_reserve   hkarray.inl:76
namespace f4m_141964e30 {
struct HavokAllocator;

struct HavokResult
{
    enum Code { Success, Failure };
    Code code;
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    HavokResult* hkArrayBase_reserve_2(HavokResult* result, HavokAllocator* allocator, int32_t required);
};

void hkArrayUtil_reserve(HavokResult* result, HavokAllocator* allocator, HavokPointerArray* array, int32_t capacity, int32_t elementSize);

HavokResult* HavokPointerArray::hkArrayBase_reserve_2(HavokResult* result, HavokAllocator* allocator, int32_t required)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < required)
    {
        const int32_t doubled = capacity * 2;
        hkArrayUtil_reserve(result, allocator, this, required < doubled ? doubled : required, sizeof(*data));
    }
    else
    {
        result->code = HavokResult::Success;
    }
    return result;
}
}   // namespace f4m_141964e30

// @f4 0x141964e70
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *>::_reserve   hkarray.inl:76
namespace f4m_141964e80 {
struct ArrayAllocator;
struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
    PointerArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* hkArrayBase_reserve_3(PointerArray* array, ReserveResult* result,
    ArrayAllocator* allocator, int32_t requestedCapacity)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, allocator, array,
            requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity,
            sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace f4m_141964e80

// @f4 0x141964ec0
// hkArrayBase<hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator> *>::_reserve   hkarray.inl:76
namespace f4m_141964ed0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_4(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141964ed0

// @f4 0x141964f10
// hkArrayBase<hkgpMesh *>::_reserve   hkarray.inl:76
namespace f4m_141964f20 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_5(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141964f20

// @f4 0x141964f60
// hkArrayBase<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriang   hkarray.inl:76
namespace f4m_141964f70 {
class hkMemoryAllocator;

// Havok operation result (hkResult).
struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResult(Enum value) : m_enum(value) {}

    Enum m_enum;
};

struct hkArrayBase16;

hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, hkArrayBase16* array, int numElements, int elementSize);

// hkArray of 16-byte elements (hkArrayBase layout).
struct hkArrayBase16
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    void* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult hkArrayBase_reserve_6(hkMemoryAllocator& allocator, int n);
};

// Makes room for at least n elements, at least doubling the capacity when it grows.
hkResult hkArrayBase16::hkArrayBase_reserve_6(hkMemoryAllocator& allocator, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int doubled = 2 * capacity;
        int newSize = (n < doubled) ? doubled : n;
        return hkArrayUtil_reserve(allocator, this, newSize, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace f4m_141964f70

// @f4 0x141964fb0
// hkArrayBase<hkgpMeshBase::Edge>::_reserve   hkarray.inl:76
namespace f4m_141964fc0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_7(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141964fc0

// @f4 0x141965000
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> >::_reserve   hkarray.inl:76
namespace f4m_141965010 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_8(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965010

// @f4 0x141965050
// hkArrayBase<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator> >::_rese   hkarray.inl:76
namespace f4m_141965060 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_9(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965060

// @f4 0x1419650a0
// hkArrayBase<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator> >::_reserve   hkarray.inl:76
namespace f4m_1419650b0 {
// Storage of a dynamic array as this function sees it: the element block pointer, the element count and the
// allocated capacity, whose top two bits hold flags.
struct BSTArrayStorage {
    void* items;
    uint32_t count;
    uint32_t capacity;
};

void hkArrayUtil_reserve(uint32_t* result, void* allocator, BSTArrayStorage* storage, int32_t newCapacity,
                   int32_t alignment);

// Makes room for at least `count` elements, growing to at least twice the current capacity.
uint32_t* hkArrayBase_reserve_10(BSTArrayStorage* storage, uint32_t* result, void* allocator, int32_t count) {
    int32_t capacity = storage->capacity & 0x3fffffff;
    if (capacity < count) {
        capacity = capacity + capacity;
        if (count < capacity) {
            count = capacity;
        }
        hkArrayUtil_reserve(result, allocator, storage, count, 16);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_1419650b0

// @f4 0x1419650f0
// hkArrayBase<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator> >::_reserve   hkarray.inl:76
namespace f4m_141965100 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_11(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965100

// @f4 0x141965140
// hkArrayBase<hkgpMeshBase::Triangle *>::_reserveExactly   hkarray.inl:65
namespace f4m_141965150 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965150

// @f4 0x141965190
// hkArrayBase<hkgpMeshBase::Vertex *>::_setSize   hkarray.inl:310
namespace f4m_1419651a0 {
class hkMemoryAllocator;

struct hkResult {
    int value;
};

struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace f4m_1419651a0

// @f4 0x1419651f0
// hkArrayBase<hkgpMeshBase::Vertex *>::_setSize   hkarray.inl:319
namespace f4m_141965200 {
struct ArrayAllocator;

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

void hkArrayBase_setSize(PointerArray* array, ArrayAllocator* allocator, int32_t size, void* const& fill)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubled = capacity * 2;
        const int32_t requested = size < doubled ? doubled : size;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array, requested, sizeof(*array->entries));
    }

    const int32_t appendedCount = size - array->size;
    void** appended = array->entries + array->size;
    for (int64_t index = 0; index < appendedCount; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace f4m_141965200

// @f4 0x141965280
// hkArrayBase<hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator> *>::_setSize   hkarray.inl:310
namespace f4m_141965290 {
class hkMemoryAllocator;

struct hkResult141965290 {
    int value;
};

struct HavokPointerArray141965290 {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult141965290* hkArrayUtil_reserve(hkResult141965290* result, hkMemoryAllocator* allocator, HavokPointerArray141965290* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray_141965290(HavokPointerArray141965290* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult141965290 result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace f4m_141965290

// @f4 0x1419652e0
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_1419652f0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419652f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_1419652f0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1419652f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1419652f0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1419652f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419652f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1419652f0 {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult_1419652f0* out, hkMemoryAllocator_1419652f0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1419652f0 {
    CellData_1419652f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_2(hkMemoryAllocator_1419652f0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1419652f0 res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1419652f0));
        }
        int numDestruct = m_size - n;
        CellData_1419652f0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1419652f0();
        }
        int numConstruct = n - m_size;
        CellData_1419652f0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1419652f0();
        }
        m_size = n;
    }
};

void call_1419652f0(hkArrayBase_1419652f0* a, hkMemoryAllocator_1419652f0& alloc, int n) {
    a->hkArrayBase_setSize_2(alloc, n);
}
}   // namespace f4m_1419652f0

// @f4 0x1419653e0
// hkArrayBase<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator> >::_setS   hkarray.inl:310
namespace f4m_1419653f0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419653f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_1419653f0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1419653f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1419653f0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1419653f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419653f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 32);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1419653f0 {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult_1419653f0* out, hkMemoryAllocator_1419653f0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1419653f0 {
    CellData_1419653f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_3(hkMemoryAllocator_1419653f0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1419653f0 res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1419653f0));
        }
        int numDestruct = m_size - n;
        CellData_1419653f0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1419653f0();
        }
        int numConstruct = n - m_size;
        CellData_1419653f0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1419653f0();
        }
        m_size = n;
    }
};

void call_1419653f0(hkArrayBase_1419653f0* a, hkMemoryAllocator_1419653f0& alloc, int n) {
    a->hkArrayBase_setSize_3(alloc, n);
}
}   // namespace f4m_1419653f0

// @f4 0x1419654e0
// hkArrayBase<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_1419654f0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1419654f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArrayBase<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419654f0

// @f4 0x1419655e0
// hkArrayBase<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_1419655f0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419655f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_1419655f0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1419655f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1419655f0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1419655f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419655f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1419655f0 {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult_1419655f0* out, hkMemoryAllocator_1419655f0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1419655f0 {
    CellData_1419655f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_4(hkMemoryAllocator_1419655f0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1419655f0 res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1419655f0));
        }
        int numDestruct = m_size - n;
        CellData_1419655f0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1419655f0();
        }
        int numConstruct = n - m_size;
        CellData_1419655f0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1419655f0();
        }
        m_size = n;
    }
};

void call_1419655f0(hkArrayBase_1419655f0* a, hkMemoryAllocator_1419655f0& alloc, int n) {
    a->hkArrayBase_setSize_4(alloc, n);
}
}   // namespace f4m_1419655f0

// @f4 0x1419656e0
// IConvexOverlapImpl::ShapeInterface::_unpackCache   hkgpmesh.cpp:411
namespace f4m_1419656f0 {
struct __declspec(align(16)) Temp {
    uint32_t v[4];
};

extern Temp DAT_143828620;

struct Sink {
    virtual void a0();
    virtual void a1();
    virtual void Put(const Temp *t, void *p);
};

void IConvexOverlapImpl_ShapeInterface_unpackCache(void *, void *, Sink *first, Sink *second,
                   int *flagA, void *pA, int *flagB, void *pB)
{
    Temp t = DAT_143828620;
    *flagA = 1;
    *flagB = 1;
    first->Put(&t, pA);
    second->Put(&t, pB);
}
}   // namespace f4m_1419656f0

// @f4 0x141965740
// hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHea   hkgpabstractmesh.inl:50
namespace f4m_141965750 {
struct MeshTriangleBlock;
struct MeshTriangleSlot {
  MeshTriangleSlot *next;
  MeshTriangleSlot *previous;
  uint8_t geometry[80 - 2 * sizeof(void *)];
  MeshTriangleBlock *block;
  uint8_t slotTail[96 - 80 - sizeof(void *)];
};
struct MeshTriangleBlock {
  MeshTriangleSlot slots[32];
  MeshTriangleSlot *freeList;
  MeshTriangleBlock *previous;
  MeshTriangleBlock *next;
  int used;
};
struct MeshTrianglePool {
  MeshTriangleBlock *firstBlock;
  MeshTriangleSlot *first;
  int count;
};
static_assert(sizeof(MeshTriangleSlot) == 96, "Mesh pool slot stride");
MeshTriangleBlock *hkGeometryProcessing_PoolAllocator_allocateNewPool(MeshTrianglePool *pool);

// src: the triangulator takes a triangle slot from the free list and links it
// into the active list.
MeshTriangleSlot *AcquireMeshTriangle(MeshTrianglePool *pool) {
  MeshTriangleBlock *block = pool->firstBlock;
  if (!block || !block->freeList)
    block = hkGeometryProcessing_PoolAllocator_allocateNewPool(pool);
  if (block) {
    MeshTriangleSlot *slot = block->freeList;
    block->freeList = slot->next;
    slot->block = block;
    ++block->used;
    slot->previous = 0;
    slot->next = pool->first;
    if (pool->first)
      pool->first->previous = slot;
    ++pool->count;
    pool->first = slot;
    return slot;
  }
  return 0;
}
}   // namespace f4m_141965750

// @f4 0x1419657c0
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkC   hkgpabstractmesh.inl:34
namespace f4m_1419657d0 {
struct NodeColor
{
    float r;
    float g;
    float b;
    float a;

    NodeColor& operator=(const NodeColor& other)
    {
        _mm_storeu_ps(&r, _mm_load_ps(&other.r));
        return *this;
    }
};

struct NodePayload
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NodeColor color;
    float unk40;
    float unk44;
    float unk48;
    void* unk50;
    void* unk58;
};

struct PoolBlock;

struct PoolNode
{
    PoolNode* next;
    PoolNode* prev;
    NodePayload payload;
    PoolBlock* block;
};

struct PoolBlock
{
    uint8_t storage[0x1000];
    PoolNode* freeList;
    uint8_t unk1008[0x10];
    uint32_t usedCount;
};

struct PooledList
{
    PoolBlock* block;
    PoolNode* head;
    uint32_t count;

    PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_2();
    PoolNode* hkgpAbstractMeshDefinitions_List_allocate_2(const PoolNode& source);
};

PoolNode* PooledList::hkgpAbstractMeshDefinitions_List_allocate_2(const PoolNode& source)
{
    PoolBlock* current = block;
    if (!current || !current->freeList)
        current = hkGeometryProcessing_PoolAllocator_allocateNewPool_2();
    if (current)
    {
        PoolNode* node = current->freeList;
        current->freeList = node->next;
        node->block = current;
        ++current->usedCount;
        node->payload = source.payload;
        node->prev = 0;
        node->next = head;
        if (head)
            head->prev = node;
        ++count;
        head = node;
        return node;
    }
    return 0;
}
}   // namespace f4m_1419657d0

// @f4 0x1419658b0
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkC   hkgpabstractmesh.inl:50
namespace f4m_1419658c0 {
// src: PC_PDB_2019 0x1419658c0
// Take a node off the allocator's free list (or ask the allocator for a new
// pool), splice it in at the tail of the list and return it.

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_pPrev;          // +0x00, also the free-list link
        Triangle* m_pNext;          // +0x08
        uint8_t   m_pad10[0x60];    // +0x10
        void*     m_pPool;          // +0x70
    };
}

struct hkContainerHeapAllocator
{
};

struct MeshList;

namespace hkGeometryProcessing
{
    template <class T, int N, class TAllocator>
    struct PoolAllocator
    {
        struct Pool
        {
            uint8_t m_pad0000[0x1000];  // +0x0000
            T*      m_pFreeList;        // +0x1000
            uint8_t m_pad1008[0x10];    // +0x1008
            int     m_nUsed;            // +0x1018
        };

        Pool* m_pPool;                  // +0x0000

    private:
        Pool* allocateNewPool();

        friend struct MeshList;
    };
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> TrianglePoolAllocator;

struct MeshList : TrianglePoolAllocator
{
    hkgpMeshBase::Triangle* m_pTail;    // +0x08
    int                     m_nCount;   // +0x10

    hkgpMeshBase::Triangle* hkgpAbstractMeshDefinitions_List_allocate_3();
};

hkgpMeshBase::Triangle* MeshList::hkgpAbstractMeshDefinitions_List_allocate_3()
{
    typedef TrianglePoolAllocator::Pool Pool;

    Pool* pool = this->m_pPool;
    if (pool == 0 || pool->m_pFreeList == 0)
        pool = this->allocateNewPool();

    if (pool != 0)
    {
        hkgpMeshBase::Triangle* item = pool->m_pFreeList;
        pool->m_pFreeList = item->m_pPrev;
        item->m_pPool = pool;
        ++pool->m_nUsed;
        item->m_pNext = 0;
        item->m_pPrev = this->m_pTail;
        if (this->m_pTail != 0)
            this->m_pTail->m_pNext = item;
        ++this->m_nCount;
        this->m_pTail = item;
        return item;
    }
    return 0;
}
}   // namespace f4m_1419658c0

// @f4 0x141965930
// hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHea   hkgpabstractmesh.inl:50
namespace f4m_141965940 {
struct NodeBlock;
struct PooledNode
{
    PooledNode* next;
    PooledNode* previous;
    void* payload;
    void* payloadContext;
    NodeBlock* block;
    uint64_t payloadState;
};

struct NodeBlock
{
    PooledNode nodes[32];
    PooledNode* freeHead;
    NodeBlock* previous;
    NodeBlock* next;
    uint32_t liveCount;
};

struct NodePool
{
    NodeBlock* block;
    PooledNode* activeHead;
    uint32_t activeCount;
};

NodeBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_3(NodePool* pool);

PooledNode* hkgpAbstractMeshDefinitions_List_allocate_4(NodePool* pool)
{
    NodeBlock* block = pool->block;
    if (!block || !block->freeHead)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_3(pool);

    PooledNode* result = 0;
    if (block)
    {
        PooledNode* node = block->freeHead;
        block->freeHead = node->next;
        node->block = block;
        ++block->liveCount;

        node->previous = 0;
        node->next = pool->activeHead;
        if (pool->activeHead)
            pool->activeHead->previous = node;
        ++pool->activeCount;
        pool->activeHead = node;
        result = node;
    }
    return result;
}
}   // namespace f4m_141965940

// @f4 0x1419659b0
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkCon   hkgpabstractmesh.inl:34
namespace f4m_1419659c0 {
struct __declspec(align(16)) hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkContainerHeapAllocator
{
};

namespace hkgpMeshBase
{
struct Vertex
{
    Vertex* m_next;
    Vertex* volatile m_prev;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
    char m_padding[8];
};
}

struct VertexList;

hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_5(VertexList* self, const hkgpMeshBase::Vertex& value);

namespace hkGeometryProcessing
{
template <typename T, int Capacity, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char m_items[0xe00];
        T* m_free;
        char m_padding[0x10];
        int m_used;
    };

private:
    Pool* allocateNewPool();
    friend hkgpMeshBase::Vertex* f4m_1419659c0::hkgpAbstractMeshDefinitions_List_allocate_5(VertexList*, const hkgpMeshBase::Vertex&);

public:
    Pool* m_pool;
};
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexAllocator;

struct VertexList
{
    VertexAllocator m_allocator;
    hkgpMeshBase::Vertex* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

// src: PC_PDB_2019 0x1419659c0
hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_5(VertexList* self, const hkgpMeshBase::Vertex& value)
{
    VertexAllocator::Pool* result = self->m_allocator.m_pool;
    if (result == nullptr || result->m_free == nullptr)
        result = self->m_allocator.allocateNewPool();

    if (result != nullptr)
    {
        hkgpMeshBase::Vertex* vertex = result->m_free;
        result->m_free = vertex->m_next;
        vertex[1].m_next = reinterpret_cast<hkgpMeshBase::Vertex*>(result);
        ++result->m_used;

        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_source), _mm_load_ps(reinterpret_cast<const float*>(&value.m_source)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_position), _mm_load_ps(reinterpret_cast<const float*>(&value.m_position)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_normal), _mm_load_ps(reinterpret_cast<const float*>(&value.m_normal)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_data), _mm_load_ps(reinterpret_cast<const float*>(&value.m_data)));
        vertex->m_refs = value.m_refs;
        vertex->m_tag = value.m_tag;
        vertex->m_prev = nullptr;
        vertex->m_next = self->m_used;
        hkgpMeshBase::Vertex* used = self->m_used;
        if (used != nullptr)
            used->m_prev = vertex;
        ++self->m_numUsed;
        self->m_used = vertex;
        return vertex;
    }
    return reinterpret_cast<hkgpMeshBase::Vertex*>(result);
}
}   // namespace f4m_1419659c0

// @f4 0x141965a60
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkCon   hkgpabstractmesh.inl:50
namespace f4m_141965a70 {
struct NodePool;

struct PooledNode {
    PooledNode* next;
    PooledNode* previous;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int64_t id;
    uint64_t unk58;
    NodePool* pool;
};

struct NodePool;
inline PooledNode*& FreeList(NodePool* pool) {
    return *reinterpret_cast<PooledNode**>(reinterpret_cast<char*>(pool) + 0xE00);
}
inline uint32_t& UsedCount(NodePool* pool) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(pool) + 0xE18);
}

struct NodeList {
    NodePool* pool;
    PooledNode* head;
    uint32_t count;
};

NodePool* hkGeometryProcessing_PoolAllocator_allocateNewPool_4(NodeList* list);

// Takes a node from the list's pool (growing it when empty) and pushes it at the front.
PooledNode* hkgpAbstractMeshDefinitions_List_allocate(NodeList* list) {
    NodePool* pool = list->pool;
    if (!pool || !FreeList(pool)) {
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_4(list);
    }
    PooledNode* node = 0;
    if (pool) {
    node = FreeList(pool);
    FreeList(pool) = node->next;
    node->pool = pool;
    ++UsedCount(pool);
    node->id = -1;
    node->previous = 0;
    node->next = list->head;
    if (list->head) {
        list->head->previous = node;
    }
    ++list->count;
    list->head = node;
    }
    return node;
}
}   // namespace f4m_141965a70

// @f4 0x141965ae0
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:178
namespace f4m_141965af0 {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_5();

int64_t * hkGeometryProcessing_PoolAllocator_allocate(int64_t *argument1)



{

  int64_t *destination1;

  int64_t value2;

  

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0x600) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_5();

  }

  if (value2 != 0) {

    destination1 = *(int64_t **)(value2 + 0x600);

    *(int64_t *)(value2 + 0x600) = *destination1;

    destination1[4] = value2;

    *(int *)(value2 + 0x618) = *(int *)(value2 + 0x618) + 1;

    *(uint32_t *)(destination1 + 1) = 0;

    *(uint32_t *)((int64_t)destination1 + 0xc) = 0x80000002;

    *destination1 = (int64_t)(destination1 + 2);

    return destination1;

  }

  return (int64_t *)0x0;

}
}   // namespace f4m_141965af0

// @f4 0x141965b40
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.h:178
namespace f4m_141965b50 {
struct PoolBlock;

// Pooled item: free-list link, payload, and the block that owns it.
struct PoolItem
{
    PoolItem* nextFree;
    uint8_t itemData[0x48];
    PoolBlock* block;  // 0x50
};

// Block of pooled items with its free list and use count.
struct PoolBlock
{
    uint8_t items[0xc00];
    PoolItem* freeList;  // 0xc00
    uint8_t padc08[0x10];
    uint32_t usedCount;  // 0xc18
};

// Item pool: the block currently handing out items.
struct ItemPool
{
    PoolBlock* current;
};

PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool(ItemPool* pool);

// Takes a free item from the current block, getting a block with room first when needed.
PoolItem* hkGeometryProcessing_PoolAllocator_allocate_2(ItemPool* pool)
{
    PoolBlock* block = pool->current;
    if (!block || !block->freeList)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool(pool);
    if (block)
    {
        PoolItem* item = block->freeList;
        block->freeList = item->nextFree;
        item->block = block;
        ++block->usedCount;
        return item;
    }
    return 0;
}
}   // namespace f4m_141965b50

// @f4 0x141965b90
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:179
namespace f4m_141965ba0 {
struct hkContainerHeapAllocator;

namespace hkgpMeshBase
{
    struct Triangle;
}

namespace hkGeometryProcessing
{

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool;

    struct __declspec(align(16)) Item
    {
        unsigned char m_data[sizeof(T)];
        Pool* m_pool;
    };

    struct Pool
    {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

    T* allocate(const T& value);

    Item* allocateItem()
    {
        Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : hkGeometryProcessing_PoolAllocator_allocateNewPool_2(this);
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = *(Item**)item;
            item->m_pool = pool;
            ++pool->m_used;
            return item;
        }
        return 0;
    }

private:
    Pool* m_firstPool;
};

}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator> Allocator_141965ba0;
Allocator_141965ba0::Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_2(Allocator_141965ba0* allocator);

struct ListItem_141965ba0
{
    ListItem_141965ba0() {}
    ListItem_141965ba0(const ListItem_141965ba0&) {}
    void* m_next;
    void* m_prev;
};

namespace hkgpMeshBase
{

struct Triangle : ListItem_141965ba0
{
    void* m_vertices[3];
    unsigned __int64 m_links[3];
    float m_plane[4];
    int m_partId;
    int m_planeId;
    int m_material;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;

    Triangle() {}
    Triangle(const Triangle& other)
    {
        m_vertices[0] = other.m_vertices[0];
        m_vertices[1] = other.m_vertices[1];
        m_vertices[2] = other.m_vertices[2];
        m_links[0] = other.m_links[0];
        m_links[1] = other.m_links[1];
        m_links[2] = other.m_links[2];
        _mm_storeu_ps(m_plane, _mm_load_ps(other.m_plane));
        m_partId = other.m_partId;
        m_planeId = other.m_planeId;
        m_material = other.m_material;
        m_tag = other.m_tag;
        m_leafIdx = other.m_leafIdx;
    }
};

}

hkgpMeshBase::Triangle* hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocate(const hkgpMeshBase::Triangle& value) // src: PC_PDB_2019 0x141965ba0
{
    return new (allocateItem()) hkgpMeshBase::Triangle(value);
}
}   // namespace f4m_141965ba0

// @f4 0x141965c40
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:178
namespace f4m_141965c50 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_2();

Link* hkGeometryProcessing_PoolAllocator_allocate_3(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_2();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace f4m_141965c50

// @f4 0x141965c90
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.h:178
namespace f4m_141965ca0 {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_3();

Node* hkGeometryProcessing_PoolAllocator_allocate_4(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_3();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace f4m_141965ca0

// @f4 0x141965ce0
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:179
namespace f4m_141965cf0 {
struct Entry_141965cf0;

struct State_141965cf0
{
    uint8_t unk000[0xe00];
    Entry_141965cf0* freeEntry;
    uint8_t unke08[0x10];
    uint32_t count;
};

struct Holder_141965cf0
{
    State_141965cf0* state;
};

struct Source_141965cf0
{
    void* unk00;
    uint64_t unk08;
    __m128 data10;
    __m128 data20;
    __m128 data30;
    __m128 data40;
    uint32_t data50;
    uint32_t data54;
};

struct Entry_141965cf0
{
    Entry_141965cf0* next;
    uint64_t unk08;
    uint8_t data10[0x10];
    uint8_t data20[0x10];
    uint8_t data30[0x10];
    uint8_t data40[0x10];
    uint32_t data50;
    uint32_t data54;
    uint64_t unk58;
    void* owner;
};

State_141965cf0* hkGeometryProcessing_PoolAllocator_allocateNewPool_4(Holder_141965cf0* holder, Source_141965cf0* source);

Entry_141965cf0* hkGeometryProcessing_PoolAllocator_allocate_5(Holder_141965cf0* holder, Source_141965cf0* source)
{
    State_141965cf0* state = holder->state;
    if (state == 0 || state->freeEntry == 0)
        state = hkGeometryProcessing_PoolAllocator_allocateNewPool_4(holder, source);

    if (state != 0)
    {
        Entry_141965cf0* entry = state->freeEntry;
        state->freeEntry = entry->next;
        entry->owner = state;
        ++state->count;

        __m128 value;
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data10));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data10), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data20));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data20), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data30));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data30), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data40));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data40), value);
        entry->data50 = source->data50;
        entry->data54 = source->data54;
        return entry;
    }
    return 0;
}
}   // namespace f4m_141965cf0

// @f4 0x141965d60
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:178
namespace f4m_141965d70 {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_4();

uint64_t * hkGeometryProcessing_PoolAllocator_allocate_6(int64_t *argument1)



{

  uint64_t *value1;

  int64_t value2;

  

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_4();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    value1[10] = 0xffffffffffffffff;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace f4m_141965d70

// @f4 0x141965dc0
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,32,hkContainerHeapAllocator>::allocateItem   hkgeometryprocessing.inl:108
namespace f4m_141965dd0 {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_5();

Node* hkGeometryProcessing_PoolAllocator_allocateItem(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_5();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace f4m_141965dd0

// @f4 0x141965e10
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:108
namespace f4m_141965e20 {
// Creates or returns the object pool.  src: traced callee
extern "C" void* hkGeometryProcessing_PoolAllocator_allocateNewPool(void* owner);

// The node pool; the free-list head and the live count are at +0xc00 / +0xc18.
// src: reasoned name
struct NodePool {
    uint8_t m_pad000[0xc00];
    void* m_pFreeList;  // +0xc00
    uint8_t m_padC08[0x10];
    int32_t m_iCount;   // +0xc18
};

// One node; the next link is at +0 and the owning pool at +0x50.
// src: reasoned name
struct Node {
    Node* m_pNext;       // +0x00
    uint8_t m_pad08[0x48];
    NodePool* m_pPool50; // +0x50
};

// The owner object: only the pool pointer is read.  src: reasoned name
struct Owner {
    NodePool* m_pPool;  // +0x00
};

// src: reasoned name — takes one node from the pool's free list.
Node* hkGeometryProcessing_PoolAllocator_allocateItem_2(Owner* self)
{
    NodePool* pool = self->m_pPool;
    if (pool == NULL || pool->m_pFreeList == NULL)
        pool = (NodePool*)hkGeometryProcessing_PoolAllocator_allocateNewPool(self);

    if (pool != NULL) {
        Node* node = (Node*)pool->m_pFreeList;
        pool->m_pFreeList = node->m_pNext;
        node->m_pPool50 = pool;
        ++pool->m_iCount;
        return node;
    }

    return NULL;
}
}   // namespace f4m_141965e20

// @f4 0x141965e60
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocateItem   hkgeometryprocessing.inl:108
namespace f4m_141965e70 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_2();

Link* hkGeometryProcessing_PoolAllocator_allocateItem_3(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_2();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace f4m_141965e70

// @f4 0x141965eb0
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:108
namespace f4m_141965ec0 {
// src: reasoned name. A pool of fixed-size 0x30-byte elements kept in blocks of 32 (block layout from
// hkGeometryProcessing_PoolAllocator_allocateNewPool_3, which carves a new 0x620-byte block into a free list and links it at the head).
struct PoolBlock;

struct PoolElement
{
    PoolElement* nextFree;  // 00 (while free)
    char         data[0x18];
    PoolBlock*   block;     // 20 owning block (while allocated)
    char         tail[0x8];
};

struct PoolBlock
{
    PoolElement  elements[32];  // 000
    PoolElement* freeList;      // 600
    PoolBlock*   prev;          // 608
    PoolBlock*   next;          // 610
    int          numAllocated;  // 618
};

struct BlockPool;
PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_3(BlockPool* pool);

struct BlockPool
{
    PoolElement* Allocate();

    PoolBlock* head;  // 00
};

// src: reasoned name (takes the first free element of the head block, adding a block when it is full)
PoolElement* BlockPool::Allocate()
{
    PoolBlock* block = head;
    if (!block || !block->freeList)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_3(this);
    if (block)
    {
        PoolElement* element = block->freeList;
        block->freeList = element->nextFree;
        element->block = block;
        ++block->numAllocated;
        return element;
    }
    return 0;
}
}   // namespace f4m_141965ec0

// @f4 0x141965f00
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkContainerHeapAllocator>::allocateItem   hkgeometryprocessing.inl:108
namespace f4m_141965f10 {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_4();

uint64_t * hkGeometryProcessing_PoolAllocator_allocateItem_4(int64_t *argument1)



{

  uint64_t *value1;

  int64_t value2;

  

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_4();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace f4m_141965f10

// @f4 0x141965f50
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,32,hkContainerHeapAllocator>::allocateNewPool   hkgeometryprocessing.inl:127
namespace f4m_141965f60 {
// Heap allocator singleton and its vtable.  // src: PDB 1.10.155
struct AllocatorVTable
{
    void* destructor;
    void* (*blockAlloc)(void* self, unsigned __int64 size);
};

struct AllocatorSingleton
{
    AllocatorVTable* vtable;
};

extern AllocatorSingleton hkContainerHeapAllocator_s_alloc; // src: PDB 1.10.155

// Free-list item and pool of the edge-data pool allocator.  // src: PDB 1.10.155
struct __declspec(align(16)) Item
{
    unsigned char m_data[32];
    void* m_pool;
};

struct Pool
{
    Item m_items[32];
    Item* m_free;
    Pool* m_links[2];
    int m_used;
};

struct PoolAllocator
{
    Pool* m_firstPool;

    // hkGeometryProcessing::PoolAllocator<DefaultEdgeData, 32>::allocateNewPool  // src: PDB 1.10.155
    Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_5();
};

Pool* PoolAllocator::hkGeometryProcessing_PoolAllocator_allocateNewPool_5()
{
    Item* prev = nullptr;
    Pool* pool = (Pool*)hkContainerHeapAllocator_s_alloc.vtable->blockAlloc(&hkContainerHeapAllocator_s_alloc, sizeof(Pool));
    if (pool != nullptr)
    {
        for (int64_t i = 31; i >= 0; --i)
        {
            Item** current = (Item**)&pool->m_items[i];
            *current = prev;
            prev = (Item*)current;
        }
        pool->m_used = 0;
        pool->m_free = prev;
        pool->m_links[0] = nullptr;
        pool->m_links[1] = m_firstPool;
        m_firstPool = pool;
        if (pool->m_links[1] != nullptr)
            pool->m_links[1]->m_links[0] = pool;
    }
    return pool;
}
}   // namespace f4m_141965f60

// @f4 0x141965ff0
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:127
namespace f4m_141966000 {
struct MeshTriangleBlock;
struct MeshTriangleSlot {
  MeshTriangleSlot *next;
  MeshTriangleSlot *previous;
  uint8_t geometry[80 - 2 * sizeof(void *)];
  MeshTriangleBlock *block;
  uint8_t slotTail[96 - 80 - sizeof(void *)];
};
struct MeshTriangleBlock {
  MeshTriangleSlot slots[32];
  MeshTriangleSlot *freeList;
  MeshTriangleBlock *previous;
  MeshTriangleBlock *next;
  int used;
};
struct MeshTrianglePool {
  MeshTriangleBlock *firstBlock;
  MeshTriangleSlot *first;
  int count;
};
static_assert(sizeof(MeshTriangleSlot) == 96, "Mesh pool slot stride");
struct MeshHeap {
  const void *const *dispatch;
  void *Allocate(int bytes) {
    typedef void *(*AllocateFn)(MeshHeap *, int);
    return reinterpret_cast<AllocateFn>(dispatch[1])(this, bytes);
  }
};
extern MeshHeap hkContainerHeapAllocator_s_alloc;

// src: allocates a triangulator block and links its 32 triangle slots in
// address order.
MeshTriangleBlock *AllocateMeshTriangleBlock(MeshTrianglePool *pool) {
  MeshTriangleSlot *head = 0;
  MeshTriangleBlock *block = static_cast<MeshTriangleBlock *>(
      hkContainerHeapAllocator_s_alloc.Allocate(sizeof(MeshTriangleBlock)));
  if (block) {
    for (int i = 31; i >= 0; --i) {
      MeshTriangleSlot *slot = &block->slots[i];
      slot->next = head;
      head = slot;
    }
    block->used = 0;
    block->freeList = head;
    block->previous = 0;
    block->next = pool->firstBlock;
    pool->firstBlock = block;
    if (block->next)
      block->next->previous = block;
  }
  return block;
}
}   // namespace f4m_141966000

// @f4 0x141966090
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocateNewPool   hkgeometryprocessing.inl:127
namespace f4m_1419660a0 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Triangle_1419660a0
{
	Triangle_1419660a0* m_nextFree;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
};

struct Pool_1419660a0
{
	Triangle_1419660a0 m_items[32];
	Triangle_1419660a0* m_free;
	Pool_1419660a0* m_next;
	Pool_1419660a0* m_prev;
	int m_used;
};

struct PoolAllocator_1419660a0
{
	Pool_1419660a0* m_pools;
	Pool_1419660a0* hkGeometryProcessing_PoolAllocator_allocateNewPool_2();
};

// src: PC_PDB_2019 0x1419660a0
Pool_1419660a0* PoolAllocator_1419660a0::hkGeometryProcessing_PoolAllocator_allocateNewPool_2()
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	Triangle_1419660a0* head = 0;
	Pool_1419660a0* pool = static_cast<Pool_1419660a0*>(allocator.blockAlloc(sizeof(Pool_1419660a0)));
	if (pool) {
		for (__int64 i = 31; i >= 0; --i) {
			Triangle_1419660a0* tri = &pool->m_items[i];
			tri->m_nextFree = head;
			head = tri;
		}
		pool->m_used = 0;
		pool->m_free = head;
		pool->m_next = 0;
		pool->m_prev = m_pools;
		m_pools = pool;
		if (pool->m_prev)
			pool->m_prev->m_next = pool;
	}
	return pool;
}
}   // namespace f4m_1419660a0

// @f4 0x141966130
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:127
namespace f4m_141966140 {
struct MeshVertexBlock;
struct MeshVertexSlot {
  MeshVertexSlot *next;
  MeshVertexSlot *previous;
  uint8_t geometry[32 - 2 * sizeof(void *)];
  MeshVertexBlock *block;
  uint8_t slotTail[48 - 32 - sizeof(void *)];
};
struct MeshVertexBlock {
  MeshVertexSlot slots[32];
  MeshVertexSlot *freeList;
  MeshVertexBlock *previous;
  MeshVertexBlock *next;
  int used;
};
struct MeshVertexPool {
  MeshVertexBlock *firstBlock;
  MeshVertexSlot *first;
  int count;
};
static_assert(sizeof(MeshVertexSlot) == 48, "Mesh pool slot stride");
struct MeshHeap {
  const void *const *dispatch;
  void *Allocate(int bytes) {
    typedef void *(*AllocateFn)(MeshHeap *, int);
    return reinterpret_cast<AllocateFn>(dispatch[1])(this, bytes);
  }
};
extern MeshHeap hkContainerHeapAllocator_s_alloc;

// src: allocates a triangulator block and links its 32 vertex slots in address
// order.
MeshVertexBlock *AllocateMeshVertexBlock(MeshVertexPool *pool) {
  MeshVertexSlot *head = 0;
  MeshVertexBlock *block = static_cast<MeshVertexBlock *>(
      hkContainerHeapAllocator_s_alloc.Allocate(sizeof(MeshVertexBlock)));
  if (block) {
    for (int i = 31; i >= 0; --i) {
      MeshVertexSlot *slot = &block->slots[i];
      slot->next = head;
      head = slot;
    }
    block->used = 0;
    block->freeList = head;
    block->previous = 0;
    block->next = pool->firstBlock;
    pool->firstBlock = block;
    if (block->next)
      block->next->previous = block;
  }
  return block;
}
}   // namespace f4m_141966140

// @f4 0x1419661d0
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkContainerHeapAllocator>::allocateNewPool   hkgeometryprocessing.inl:127
namespace f4m_1419661e0 {
class Allocator {
public:
    virtual void Slot0();
    virtual void *Allocate(int size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Slot {
    Slot *next;
    char data[0x68];
};

struct Page {
    Slot slots[32];
    Slot *freeList;
    Page *previous;
    Page *next;
    uint32_t used;
    char pad[4];
};

struct PageList {
    Page *head;
    Page *hkGeometryProcessing_PoolAllocator_allocateNewPool_4();
};

Page *PageList::hkGeometryProcessing_PoolAllocator_allocateNewPool_4() {
    Allocator &allocator = hkContainerHeapAllocator_s_alloc;
    Slot *free = 0;
    Page *page = (Page *)allocator.Allocate(sizeof(Page));
    if (page) {
        for (int index = 31; index >= 0; --index) {
            Slot* slot = &page->slots[index];
            slot->next = free;
            free = slot;
        }
        page->used = 0;
        page->freeList = free;
        page->previous = 0;
        page->next = head;
        head = page;
        if (page->next)
            page->next->previous = page;
    }
    return page;
}
}   // namespace f4m_1419661e0

// @f4 0x1419662f0
// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::appendOrReplace   hkgptriangulator.h:60
namespace f4m_141966300 {
// hkContainerHeapAllocator::s_alloc, passed to hkArrayUtil::_reserveMore as the hkMemoryAllocator.  // src: PDB 1.10.155
struct hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);  // hkArrayUtil::_reserveMore  // src: PDB 1.10.155

typedef unsigned __int64 hkUlong;  // src: PDB 1.10.155

// hkIsPodType tags a trivially copyable element type.  // src: PDB 1.10.155
struct hkTypeIsPod
{
};

template <typename T>
struct hkIsPodType
{
    typedef hkTypeIsPod type;
};

namespace hkArrayUtil
{
// Copies n elements into uninitialised storage.  // src: PDB 1.10.155
template <typename T>
void constructWithCopy(T* t, int n, const T& tcopy, hkTypeIsPod)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}

// hkArray<T> storage and the indexOf/pushBack inlines it uses.  // src: PDB 1.10.155
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const
    {
        return m_size;
    }

    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3FFFFFFF;
    }

    const T& operator[](int i) const
    {
        return m_data[i];
    }

    int indexOf(const T& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0)
            endIdx = m_size;
        for (int i = startIdx; i < endIdx; ++i)
        {
            if (m_data[i] == t)
                return i;
        }
        return -1;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        ++m_size;
    }
};

// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>  // src: PDB 1.10.155
struct DefaultEdgeData
{
    hkArray<hkUlong> m_tags;
};

// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::appendOrReplace  // src: PDB 1.10.155
void hkgpTriangulatorBase_DefaultEdgeData_appendOrReplace(DefaultEdgeData* self, const DefaultEdgeData* newData)
{
    for (int i = 0; i < newData->m_tags.getSize(); ++i)
    {
        if (self->m_tags.indexOf(newData->m_tags[i]) == -1)
            self->m_tags.pushBack(newData->m_tags[i]);
    }
}
}   // namespace f4m_141966300

// @f4 0x1419664a0
// hkgpTopology::Edge<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkgpMeshBase::Vertex *>::bindSides   hkgptopology.inl:63
namespace f4m_1419664b0 {
// Havok geometry-processing topology (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h).

namespace hkgpMeshBase
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkAlgorithm
{
template <typename T>
__forceinline void swap(T& x, T& y)
{
    T t(x);
    x = y;
    y = t;
}
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    typedef EDGE tEdge;
    typedef VERTEX tVertex;
    typedef TRIANGLE tTriangle;
    typedef unsigned __int64 Uid;

    __forceinline Edge() {}
    __forceinline Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: the index is decoded before the triangle (the game keeps the link in the triangle register and copies it for the index)
    __forceinline Edge(Uid uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(Uid)3); }

    static __forceinline int next(int i) { return (9 >> (i << 1)) & 3; }
    static __forceinline int prev(int i) { return (18 >> (i << 1)) & 3; }
    static __forceinline const EDGE& null();

    // Q14: the index is widened as unsigned in the uid (the game zero-extends it here, sign-extends it as a subscript)
    __forceinline Uid uid() const { return (Uid)m_triangle + (unsigned int)m_index; }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline EDGE next() const { return EDGE(m_triangle, next(m_index)); }
    __forceinline EDGE prev() const { return EDGE(m_triangle, prev(m_index)); }
    __forceinline EDGE link() const { return EDGE(m_triangle->m_links[m_index]); }
    __forceinline void bind(const EDGE& e) const
    {
        m_triangle->m_links[m_index] = e.uid();
        if (e.isValid())
            e.m_triangle->m_links[e.m_index] = uid();
    }
    void bindSides() const;

    TRIANGLE* m_triangle;
    int m_index;
};

}

namespace hkgpMeshBase
{
// src: reasoned layout (list links first; the edge links are read at +0x28)
struct Triangle
{
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    __forceinline Edge() {}
    __forceinline Edge(Triangle* t, int i) : tBase(t, i) {}
    __forceinline Edge(tBase::Uid uid) : tBase(uid) {}
};
}

// The null edge is a function-local static of null() at the game's address; it is written with the game's guard by hand.
extern hkgpMeshBase::Edge DAT_145b07e60;
extern unsigned int DAT_145b07e70;

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline const EDGE& hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::null()
{
    if (!(DAT_145b07e70 & 1))
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}

// src: PC_PDB_2019 0x1419664b0
template <>
void hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::bindSides() const
{
    tEdge n = next().link();
    tEdge p = prev().link();
    if (p.isValid())
        hkAlgorithm::swap(n, p);
    if (n.isValid())
    {
        n.bind(p);
        next().bind(null());
        prev().bind(null());
    }
}
}   // namespace f4m_1419664b0

// @f4 0x141966720
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:46
namespace f4m_141966730 {
// hkgpTriangulatorType<...>::Edge::canFlip() const
// src: PC_PDB_2019 0x141966730 (function name)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle and Edge and their compare / isConstrained members; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (canFlip, orientation)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, Topology/hkgpTopology.h,
//      Topology/hkgpTopology.inl, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE master() const
        {
            if (isMaster())
                return (EDGE(m_triangle, m_index));
            else
                return (link());
        }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline bool isNaked() const { return (!link().isValid()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef hkInt32 tExtInt;

    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        __forceinline Edge(hkgpTopology::Uid uid) : tBase(uid) {}

        // The constraint bit of the edge's master: the master's triangle keeps one constraint bit per edge index.
        hkBool32 isConstrained() const
        {
            const Edge e(tBase::master());
            return (e.triangle()->m_constraints & (1 << e.index()));
        }

        hkBool32 canFlip() const;
    };

    static __forceinline tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return (tExtInt(ORIENTATION) * (bby * ccx - bbx * ccy));
    }

    static __forceinline tExtInt orientation(const Vertex* a, const Vertex* b, const Vertex* c)
    {
        return (orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y));
    }
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // Orders vertices by x, then by y.
    int compare(const Vertex& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// A bound, unconstrained edge can be flipped when the quadrilateral of its two triangles is strictly convex: both new
// triangles (previous start, start, linked previous start) and (linked previous start, linked start, previous start)
// keep the positive orientation.
template <>
hkBool32 TriangulatorType::Edge::canFlip() const
{
    if (!tBase::isNaked() && !isConstrained())
    {
        const Edge lk = tBase::link();
        const Edge ep = tBase::prev();
        const Edge lp = lk.prev();
        return ((orientation(ep.start(), tBase::start(), lp.start()) > 0) && (orientation(lp.start(), lk.start(), ep.start()) > 0));
    }
    return (false);
}
}   // namespace f4m_141966730

// @f4 0x1419668b0
// IConvexOverlapImpl::checkOverlap   hkgpmesh.cpp:441
namespace f4m_1419668c0 {
class IConvexOverlapImpl
{
public:
    virtual void Dummy00();
    virtual float GetDistance(void* a, void* b, bool flag);
    virtual bool IConvexOverlapImpl_checkOverlap(void* a, void* b, float threshold);
};

bool IConvexOverlapImpl::IConvexOverlapImpl_checkOverlap(void* a, void* b, float threshold)
{
    return threshold >= GetDistance(a, b, true);
}
}   // namespace f4m_1419668c0

// @f4 0x141966b40
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.h:107
namespace f4m_141966b50 {
// hkGeometryProcessing_HashTable_clear: clears a Havok-style array of arrays. Destroys the inner arrays from last to
// first (freeing the 32-byte-element storage they own to the global allocator), then empties the
// outer array.

class HavokAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void BlockFree(void* a_block, unsigned int a_bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct Element32
{
    unsigned char pad00[0x20];
};

struct InnerArray
{
    ~InnerArray()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->BlockFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Element32));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    Element32* data;
    int size;
    int capacityAndFlags;
};

struct OuterArray
{
    void hkGeometryProcessing_HashTable_clear();

    InnerArray* data;
    int size;
    int capacityAndFlags;
    int unk10;
};

void OuterArray::hkGeometryProcessing_HashTable_clear()
{
    InnerArray* elements = data;
    for (int i = size - 1; i >= 0; --i) {
        elements[i].~InnerArray();
    }
    unk10 = 0;
    size = 0;
}
}   // namespace f4m_141966b50

// @f4 0x141966be0
// hkGeometryProcessing::HashTable<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::clear   hkgeometryprocessing.h:107
namespace f4m_141966bf0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Item_141966bf0 {
    char data[0x28];
};

struct hkItemArray_141966bf0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Item_141966bf0));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    Item_141966bf0* m_data;     // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct Owner_141966bf0
{
    hkItemArray_141966bf0* m_data;      // 0x00
    int m_size;                         // 0x08
    int pad0c;
    int m_count;                        // 0x10

    void hkGeometryProcessing_HashTable_clear_2();
};

void Owner_141966bf0::hkGeometryProcessing_HashTable_clear_2()
{
    hkItemArray_141966bf0* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i]._clearAndDeallocate();
    m_count = 0;
    m_size = 0;
}
}   // namespace f4m_141966bf0

// @f4 0x141966c80
// hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::clear   hkgeometryprocessing.h:107
namespace f4m_141966c90 {
class hkMemoryAllocator_141966c90
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator_141966c90 hkContainerHeapAllocator_s_alloc;   // container heap allocator

struct Element_141966c90
{
    char data[0x10];
};

struct InnerArray_141966c90
{
    Element_141966c90* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator_141966c90& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_141966c90));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OuterArray_141966c90
{
    InnerArray_141966c90* data;   // 0x00
    int size;                     // 0x08
    int capacityAndFlags;         // 0x0C
    int count10;                  // 0x10

    void hkGeometryProcessing_HashTable_clear_3();
};

// Deallocates every inner array (last to first) and empties the outer array.
void OuterArray_141966c90::hkGeometryProcessing_HashTable_clear_3()
{
    InnerArray_141966c90* items = data;
    for (__int64 i = size - 1; i >= 0; --i)
        items[i].ClearAndDeallocate();
    count10 = 0;
    size = 0;
}
}   // namespace f4m_141966c90

// @f4 0x141966d20
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,32,hkContainerHeapAllocator>::clear   hkgeometryprocessing.inl:185
namespace f4m_141966d30 {
// Havok geometry processing: empties a pool allocator of triangulator edge data by releasing its pools one by one
// (each pool is unlinked from the pool list and its block given back to the container heap allocator).
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkGeometryProcessing.h/.inl,
// hkContainerAllocators.h, hkMemoryAllocator.h); the instance's names and the allocator global's name from the PDB
// (src: PDB 1.10.155). The global keeps its placeholder; the edge data is a private stand-in of its size.

typedef unsigned char hkUint8;   // src: Havok 2014.1.0 SDK, hkBaseTypes.h

// src: Havok 2014.1.0 SDK, hkMemoryAllocator.h (the first slots)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// src: Havok 2014.1.0 SDK, hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
    };

    hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc (src: PDB 1.10.155)

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: PDB 1.10.155 (name and size)
struct hkgpTriangulatorBase
{
    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkUint8 unknown000[0x20];
    };
};

namespace hkGeometryProcessing {

// src: Havok 2014.1.0 SDK, hkGeometryProcessing.h/.inl
template <typename T, const int N, typename ALLOCATOR>
struct PoolAllocator
{
    struct Item
    {
        __declspec(align(16)) hkUint8 m_data[sizeof(T)];
        __declspec(align(16)) void*   m_pool;
    };

    struct Pool
    {
        Item  m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int   m_used;
    };

    void clear();

    void releasePool(Pool* pool)
    {
        ALLOCATOR allocatorType;
        hkMemoryAllocator& allocator(allocatorType.get(0));
        if (pool->m_links[0])
            pool->m_links[0]->m_links[1] = pool->m_links[1];
        else
            m_firstPool = pool->m_links[1];
        if (pool->m_links[1])
            pool->m_links[1]->m_links[0] = pool->m_links[0];
        allocator.blockFree(pool, sizeof(Pool));
    }

    Pool* m_firstPool;
};

}

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;

template <>
void hkGeometryProcessing::PoolAllocator<EdgeData, 32, hkContainerHeapAllocator>::clear()
{
    while (m_firstPool)
        releasePool(m_firstPool);
}
}   // namespace f4m_141966d30

// @f4 0x141966d90
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:185
namespace f4m_141966da0 {
struct Alloc_141966da0 {
    virtual void V0();
    virtual void V1();
    virtual void Free(void* p, uint32_t size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Node_141966da0 {
    uint8_t unk00[0xC08];
    Node_141966da0* prev;
    Node_141966da0* next;
};

struct List_141966da0 {
    Node_141966da0* head;
};

void target_141966da0(List_141966da0* self) {
    while (self->head) {
        Node_141966da0* n = self->head;
        Node_141966da0* prev = n->prev;
        Node_141966da0* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((Alloc_141966da0*)&hkContainerHeapAllocator_s_alloc)->Free(n, 0xC20);
    }
}
}   // namespace f4m_141966da0

// @f4 0x141966e00
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::clear   hkgeometryprocessing.inl:185
namespace f4m_141966e10 {
struct Alloc_141966e10 {
    virtual void V0();
    virtual void V1();
    virtual void Free(void* p, uint32_t size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Node_141966e10 {
    uint8_t unk00[0x1008];
    Node_141966e10* prev;
    Node_141966e10* next;
};

struct List_141966e10 {
    Node_141966e10* head;
};

void target_141966e10(List_141966e10* self) {
    while (self->head) {
        Node_141966e10* n = self->head;
        Node_141966e10* prev = n->prev;
        Node_141966e10* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((Alloc_141966e10*)&hkContainerHeapAllocator_s_alloc)->Free(n, 0x1020);
    }
}
}   // namespace f4m_141966e10

// @f4 0x141966e70
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerH   hkgeometryprocessing.inl:185
namespace f4m_141966e80 {
struct __declspec(align(16)) MeshPoolBlock
{
    unsigned char elementStorage[0x608];
    MeshPoolBlock* previous;
    MeshPoolBlock* next;
};

struct MeshAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t bytes);
    virtual void Free(void* block, int32_t bytes);
};

extern MeshAllocator hkContainerHeapAllocator_s_alloc;

struct MeshBlockList
{
    MeshPoolBlock* head;

    void hkGeometryProcessing_PoolAllocator_clear();
};

void MeshBlockList::hkGeometryProcessing_PoolAllocator_clear()
{
    MeshAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    while (head)
    {
        MeshPoolBlock* block = head;
        MeshPoolBlock* previous = block->previous;
        MeshPoolBlock* next = block->next;
        if (previous)
            previous->next = next;
        else
            head = next;
        if (block->next)
            block->next->previous = block->previous;
        allocator->Free(block, sizeof(MeshPoolBlock));
    }
}
}   // namespace f4m_141966e80

// @f4 0x141966ee0
// hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkContainerHeapAllocator>::clear   hkgeometryprocessing.inl:185
namespace f4m_141966ef0 {
struct Alloc_141966ef0 {
    virtual void V0();
    virtual void V1();
    virtual void Free(void* p, uint32_t size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Node_141966ef0 {
    uint8_t unk00[0xE08];
    Node_141966ef0* prev;
    Node_141966ef0* next;
};

struct List_141966ef0 {
    Node_141966ef0* head;
};

void target_141966ef0(List_141966ef0* self) {
    while (self->head) {
        Node_141966ef0* n = self->head;
        Node_141966ef0* prev = n->prev;
        Node_141966ef0* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((Alloc_141966ef0*)&hkContainerHeapAllocator_s_alloc)->Free(n, 0xE20);
    }
}
}   // namespace f4m_141966ef0

// @f4 0x141967040
// hkArrayBase<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_141967050 {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_clear(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace f4m_141967050

// @f4 0x1419670e0
// hkArrayBase<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_1419670f0 {
class MemoryAllocator_1419670f0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct ItemList_1419670f0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct ListArray_1419670f0 {
    ItemList_1419670f0* data;   
    uint32_t size;              
    uint32_t capacity;          
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_1419670f0* Allocator_1419670f0()
{
    return reinterpret_cast<MemoryAllocator_1419670f0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clear_2(ListArray_1419670f0* array)
{
    ItemList_1419670f0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_1419670f0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_1419670f0()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    array->size = 0;
}
}   // namespace f4m_1419670f0

// @f4 0x141967180
// hkArrayBase<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_141967190 {
class hkMemoryAllocator_141967190
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator_141967190 hkContainerHeapAllocator_s_alloc;   // container heap allocator

struct Element_141967190
{
    char data[0x28];
};

struct InnerArray_141967190
{
    Element_141967190* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator_141967190& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_141967190));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OuterArray_141967190
{
    InnerArray_141967190* data;   // 0x00
    int size;                     // 0x08
    int capacityAndFlags;         // 0x0C

    void hkArrayBase_clear_3();
};

// Deallocates every inner array (last to first) and empties the outer array.
void OuterArray_141967190::hkArrayBase_clear_3()
{
    InnerArray_141967190* items = data;
    for (__int64 i = size - 1; i >= 0; --i)
        items[i].ClearAndDeallocate();
    size = 0;
}
}   // namespace f4m_141967190

// @f4 0x141967220
// hkArrayBase<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_141967230 {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_clear_4(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace f4m_141967230

// @f4 0x1419672c0
// hkArray<unsigned __int64 [2],hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419672d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1419672d0

// @f4 0x141967320
// hkArray<hkgpMeshInternals::ConcaveEdgeJob *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967330 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141967330

// @f4 0x141967380
// hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967390 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_3();
};

void BufferStub::hkArray_clearAndDeallocate_3()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141967390

// @f4 0x1419673e0
// hkArray<hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419673f0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_4();
};

void BufferStub::hkArray_clearAndDeallocate_4()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1419673f0

// @f4 0x141967440
// hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967450 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_5();
};

void BufferStub::hkArray_clearAndDeallocate_5()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141967450

// @f4 0x1419674a0
// hkArray<hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419674b0 {
// Empties an hkArray of 8-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_clearAndDeallocate_6();

    uint64_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_clearAndDeallocate_6()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint64_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_1419674b0

// @f4 0x141967500
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> >,hkContainer   hkarray.h:343
namespace f4m_141967510 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_7(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141967510

// @f4 0x141967560
// hkArray<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulat   hkarray.h:343
namespace f4m_141967570 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141967570 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141967570 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141967570 {
    Item141967570* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_8();
};

// hkArray::clearAndDeallocate.
void HavokArray141967570::hkArray_clearAndDeallocate_8()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141967570*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141967570)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141967570

// @f4 0x1419675c0
// hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419675d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_9(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1419675d0

// @f4 0x141967620
// hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967630 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141967630
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141967630 hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator_141967630& GetAllocator_141967630()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A Havok-style array of 0x30-byte items: capacityAndFlags is negative when the storage is not owned.
struct Array_141967630
{
    void hkArray_clearAndDeallocate_10();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Empties the array and frees its storage.
void Array_141967630::hkArray_clearAndDeallocate_10()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_141967630().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 0x20);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141967630

// @f4 0x141967680
// hkArray<hkgpMeshInternals::Ring::Segment,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967690 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_11(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141967690

// @f4 0x1419676e0
// hkArray<hkgpMeshInternals::Segment,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419676f0 {
struct _1419676f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1419676f0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1419676f0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1419676f0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1419676f0

// @f4 0x141967740
// hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967750 {
struct _141967750_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141967750_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _141967750_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141967750_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x28);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_141967750

// @f4 0x1419677a0
// hkArray<hkgpMesh::TrianglePair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419677b0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1419677b0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1419677b0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1419677b0 {
    Item1419677b0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_12();
};

// hkArray::clearAndDeallocate.
void HavokArray1419677b0::hkArray_clearAndDeallocate_12()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1419677b0*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1419677b0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1419677b0

// @f4 0x141967800
// hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967810 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_13(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141967810

// @f4 0x141967860
// hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967870 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141967870 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141967870 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141967870 {
    ItemList_141967870* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141967870* Allocator_141967870()
{
    return reinterpret_cast<MemoryAllocator_141967870*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_14(ListArray_141967870* array)
{
    ItemList_141967870* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141967870& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141967870()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141967870()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141967870

// @f4 0x141967920
// hkArray<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>,hkContainerH   hkarray.h:343
namespace f4m_141967930 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141967930 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141967930 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141967930 {
    ItemList_141967930* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141967930* Allocator_141967930()
{
    return reinterpret_cast<MemoryAllocator_141967930*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_15(ListArray_141967930* array)
{
    ItemList_141967930* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141967930& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141967930()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141967930()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141967930

// @f4 0x1419679e0
// hkArray<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419679f0 {
class ScrapAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

template <class T>
struct ScrapArray {
    void Free() {
        size = 0;
        int32_t current = capacity;
        if (current >= 0) {
            reinterpret_cast<ScrapAllocator*>(&hkContainerHeapAllocator_s_alloc)->Deallocate(data, (current & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacity = 0x80000000;
    }

    T* data;
    uint32_t size;
    int32_t capacity;
};

struct PathNode {
    uint8_t unk00[0x28];
};

struct PathGroups {
    void hkArray_clearAndDeallocate_16();

    ScrapArray<ScrapArray<PathNode> > groups;
};

// Frees every group and then the group list.
void PathGroups::hkArray_clearAndDeallocate_16() {
    ScrapArray<PathNode>* items = groups.data;
    for (int32_t i = static_cast<int32_t>(groups.size) - 1; i >= 0; --i) {
        items[i].Free();
    }
    groups.Free();
}
}   // namespace f4m_1419679f0

// @f4 0x141967aa0
// hkArray<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141967ab0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141967ab0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141967ab0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141967ab0 {
    ItemList_141967ab0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141967ab0* Allocator_141967ab0()
{
    return reinterpret_cast<MemoryAllocator_141967ab0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_17(ListArray_141967ab0* array)
{
    ItemList_141967ab0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141967ab0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141967ab0()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141967ab0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141967ab0

// @f4 0x141967b60
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:377
namespace f4m_141967b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_clearEdgeData(void*);

void hkgpTriangulatorType_clearEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_clearEdgeData(&apArg1->m460);
}
}   // namespace f4m_141967b70

// @f4 0x141967b70
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.h:396
namespace f4m_141967b80 {
struct Key_141967b80 {
    char unk00[0x10];
    int major;  // 10
    int minor;  // 14
};

// src: reasoned; three-way comparison of two keys (major, then minor). Name unknown.
int hkgpTriangulatorType_Vertex_compare(const Key_141967b80* a, const Key_141967b80* b)
{
    if (a->major < b->major) {
        return -1;
    }
    if (a->major > b->major) {
        return 1;
    }
    if (a->minor < b->minor) {
        return -1;
    }
    return a->minor > b->minor;
}
}   // namespace f4m_141967b80

// @f4 0x141967be0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:850
namespace f4m_141967bf0 {
union GlobalPair_141967bf0
{
    hkUlong value;
    struct
    {
        hkUint32 low;
        hkUint32 high;
    } parts;
};
struct NullStorage_141967bf0
{
    hkUlong m_triangle;
    GlobalPair_141967bf0 m_index;
    hkUint32 m_guard;
};
extern NullStorage_141967bf0 DAT_145b07e78;

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;
        typedef hkUlong Uid;

        static __forceinline unsigned ip1mod3(unsigned i)
        {
            return (0x09 >> (i << 1)) & 3;
        }
        static __forceinline unsigned ip2mod3(unsigned i)
        {
            return (0x12 >> (i << 1)) & 3;
        }
        static __forceinline hkUlong uid2ulong(void* t, hkUint32 i)
        {
            return (*(const hkUlong*)&t) + (hkUlong)i;
        }
        template <typename T>
        static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
        {
            i = (hkUint32)(uid & 3);
            uid = hkClearBits(uid, 3);
            t = *(T**)&uid;
        }
        static __forceinline Uid nullUid() { return 0; }
        static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
        template <typename T>
        static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

        __forceinline static const EDGE& null()
        {
            hkUint32 guard = DAT_145b07e78.m_guard;
            if ((guard & 1) == 0)
            {
                DAT_145b07e78.m_index.parts.low = 0;
                DAT_145b07e78.m_guard = guard | 1;
                DAT_145b07e78.m_triangle = 0;
            }
            return *reinterpret_cast<const EDGE*>(&DAT_145b07e78);
        }

        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline TRIANGLE* triangle() const { return m_triangle; }
        __forceinline int index() const { return (int)m_index; }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }

        __forceinline EDGE link() const { return EDGE(m_triangle->link((int)m_index)); }
        __forceinline bool isValid() const { return triangle() != 0; }
        __forceinline bool isNaked() const { return !link().isValid(); }

        __forceinline void setNext(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip1mod3(edge.m_index);
        }
        __forceinline void setPrev(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip2mod3(edge.m_index);
        }
        __forceinline void setNextCcw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link((int)edge.m_index), m_triangle, linkIndex);
            m_index = ip1mod3(linkIndex);
        }
        __forceinline void setNextCw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link((int)edge.m_index), m_triangle, linkIndex);
            m_index = ip2mod3(linkIndex);
        }

        __forceinline tMVertex& start() const { return m_triangle->vertex((int)m_index); }
        __forceinline tMVertex& end() const { return m_triangle->vertex((int)ip1mod3(m_index)); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    struct VertexList
    {
        void* m_firstPool;
        VERTEX* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };
    struct TriangleList
    {
        void* m_firstPool;
        TRIANGLE* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };
    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase {};
    struct TriangleBase {};

    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkInplaceArray<hkUlong, 2, ALLOCATOR> m_tags;
    };

    template <typename EDGEDATA>
    struct EdgeDataPolicy
    {
    };

    template <typename EDGEDATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EDGEDATA>
    {
        void* m_edgeData;
        void* m_edgeDataAllocator;
    };
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEPOLICY, int ORIENTATION, int BITS, int GRIDBITS, int UNUSED>
struct hkgpTriangulatorType : hkgpTriangulatorBase
{
    enum Status
    {
        STATUS_OK,
        STATUS_OUT_OF_MEMORY
    };

    struct Vertex;
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
        __forceinline hkUlong& link(int i) { return m_links[i]; }
    };
    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
        __forceinline Edge() : tBase() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        __forceinline Edge(hkUlong id) : tBase(id) {}
    };

    typedef Edge tEdge;
    typedef Vertex tVertex;
    typedef Triangle tTriangle;

    Edge conformEdge(const Edge& edge);
    void flushConform();
    Edge locateExistingEdge(const Edge& edge, const Vertex* v0, const Vertex* v1) const;

    hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOCATOR> m_mesh;
    hkInplaceArray<Edge, 64, ALLOCATOR> m_stack;
    EDGEPOLICY m_edgeDataPolicy;
    Triangle* m_roots[256];
    int m_margin;
    hkEnum<Status, unsigned char> m_status;
    hkMatrix4f m_localToWorld;
    hkMatrix4f m_worldToLocal;
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEPOLICY, int ORIENTATION, int BITS, int GRIDBITS, int UNUSED>
struct hkgpTriangulatorType<ALLOCATOR, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEPOLICY, ORIENTATION, BITS, GRIDBITS, UNUSED>::Vertex : VERTEXBASE
{
    Vertex* m_next;
    Vertex* m_prev;
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

// src: PC_PDB_2019 0x141967bf0
hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::conformEdge(hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge const& edge)
{
    const Vertex* v0 = edge.start();
    const Vertex* v1 = edge.end();
    hkBool32 isNaked = edge.isNaked();

    const int expandSize = isNaked ? 2 : 4;
    hkResult expandRes = m_stack.reserve(m_stack.getSize() + expandSize);
    if (expandRes == HK_FAILURE)
    {
        m_status = STATUS_OUT_OF_MEMORY;
        hkUint32 globalFlags = DAT_145b07e78.m_guard;
        if ((globalFlags & 1) == 0)
        {
            DAT_145b07e78.m_index.parts.low = 0;
            DAT_145b07e78.m_guard = globalFlags | 1;
            DAT_145b07e78.m_triangle = 0;
        }
        return *reinterpret_cast<const Edge*>(&DAT_145b07e78);
    }

    Edge* stackEnd = m_stack.expandByUnchecked(expandSize);
    stackEnd[0].setNext(edge);
    stackEnd[1].setPrev(edge);

    if (!isNaked)
    {
        stackEnd[2].setNextCcw(edge);
        stackEnd[3].setNextCw(edge);
    }

    flushConform();
    return locateExistingEdge(edge, v0, v1);
}
}   // namespace f4m_141967bf0

// @f4 0x141968480
// hkgpMesh::FanEdgeCollector::countPlanes   hkgpmesh.inl:82
namespace f4m_141968490 {
struct Object_141968490
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    uint64_t unk48;                
    uint32_t unk50;                
    int32_t value54;               
};

struct Element_141968490
{
    Object_141968490* object;      
    uint64_t unk08;                
};

struct Container_141968490
{
    Element_141968490* elements;   
    int32_t count;                 
};

struct Context_141968490
{
    uint64_t unk00;                
    int32_t result;                
    int32_t unk0C;                 
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve(Context_141968490* context, void* data, uint32_t capacity);
int hkMapBase_getWithDefault(Context_141968490* context, int64_t value, int flag);
void hkMapBase_insert(Context_141968490* context, void* data, int64_t value, int flag);
void hkMapBase_clearAndDeallocate(Context_141968490* context, void* data);
void hkMapBase_dtor(Context_141968490* context);

int hkgpMesh_FanEdgeCollector_countPlanes(Container_141968490* container)
{
    Context_141968490 context;
    context.unk0C = -1;
    context.unk00 = 0;
    context.result = 0;
    hkMapBase_reserve(&context, &hkContainerHeapAllocator_s_alloc, 16);

    for (int i = 0; i < container->count; ++i)
    {
        if (hkMapBase_getWithDefault(&context, container->elements[i].object->value54, 0) == 0)
            hkMapBase_insert(&context, &hkContainerHeapAllocator_s_alloc, container->elements[i].object->value54, 1);
    }

    int result = context.result;
    result &= ~(1u << 31);
    hkMapBase_clearAndDeallocate(&context, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&context);
    return result;
}
}   // namespace f4m_141968490

// @f4 0x141968760
// hkgpMeshInternals::createRing   hkgpmesh.cpp:219
namespace f4m_141968770 {
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        Edge() {}
        Edge(int index, Triangle* triangle) : m_triangle(triangle), m_index(index) {}

        bool hasLink() const;
        bool operator!=(const Edge& other) const { return key() != other.key(); }
        Vertex* start() const;
        Vertex* end() const;
        bool closesWith(const Edge& leading) const;

    private:
        hkUlong key() const { return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index); }
    };

    struct Triangle
    {
        char m_privateHeader[0x10];
        Vertex* m_vertices[3];
        hkUlong m_links[3];   // The low two bits hold the adjacent edge index.
    };
};

inline bool hkgpMeshBase::Edge::hasLink() const
{
    return (m_triangle->m_links[m_index] & ~hkUlong(3)) != 0;
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::start() const
{
    return m_triangle->m_vertices[m_index];
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::end() const
{
    // The two-bit fields of 9 encode the next edge: 1, 2, 0.
    return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
}

__forceinline bool hkgpMeshBase::Edge::closesWith(const Edge& leading) const
{
    const Triangle* triangle = m_triangle;
    if (!triangle) {
        return true;
    }
    const int trailingIndex = m_index;
    const int leadingIndex = leading.m_index;
    const Triangle* leadingTriangle = leading.m_triangle;
    return leadingTriangle->m_vertices[leadingIndex] == triangle->m_vertices[(hkLong(9) >> (2 * trailingIndex)) & 3] &&
           leadingTriangle->m_vertices[(hkLong(9) >> (2 * leadingIndex)) & 3] == triangle->m_vertices[trailingIndex];
}

class hkgpMeshInternals
{
public:
    struct Ring
    {
        __forceinline void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        __forceinline void operator delete(void* ring, hk_size_t size)
        {
            hkMemoryRouter::getInstance().heap().blockFree(ring, static_cast<int>(size));
        }
        __forceinline ~Ring() {}

        struct Element
        {
            hkgpMeshBase::Edge m_edge;
            char m_privateData[0x30];
        };

        hkArray<Element> m_edges;
    };

    static Ring* createRing(hkgpMeshBase::Edge edge);
};

// src: PC_PDB_2019 0x141968770
hkgpMeshInternals::Ring* hkgpMeshInternals::createRing(hkgpMeshBase::Edge edge)
{
    Ring* ring = 0;
    if (!edge.hasLink()) {
        const hkgpMeshBase::Edge first = edge;
        ring = new Ring;
        do {
            ring->m_edges.expandOne().m_edge = edge;
            const int index = edge.m_index;
            const int shift = index + index;
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            if (triangle->m_vertices[(hkLong(9) >> static_cast<hkUint8>(shift)) & 3] == first.start()) {
                break;
            }
            edge = hkgpMeshBase::Edge((9 >> shift) & 3, triangle);
            while (edge.hasLink()) {
                hkUlong packed = edge.m_triangle->m_links[edge.m_index];
                int linkedIndex = static_cast<int>(packed);
                packed &= ~hkUlong(3);
                linkedIndex &= 3;
                hkgpMeshBase::Triangle* linkedTriangle = reinterpret_cast<hkgpMeshBase::Triangle*>(packed);
                edge = hkgpMeshBase::Edge((9 >> (linkedIndex + linkedIndex)) & 3, linkedTriangle);
            }
        } while (edge != first);

        if (ring->m_edges.getSize() > 0 && ring->m_edges[0].m_edge.start() != ring->m_edges.back().m_edge.end()) {
            ring->m_edges.clear();
        }
        if (ring->m_edges.getSize() < 3) {
            if (ring->m_edges.getSize() != 2 || !ring->m_edges[1].m_edge.closesWith(ring->m_edges[0].m_edge)) {
                ring->~Ring();
                Ring::operator delete(ring, sizeof(Ring));
                ring = 0;
            }
        }
    }
    return ring;
}
}   // namespace f4m_141968770

// @f4 0x14196ad10
// hkArray<hkgpMesh *,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14196ad20 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element14196ad20
{
    char data[0x8];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14196ad20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14196ad20<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray14196ad20 : public hkArrayBase14196ad20<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class hkArray14196ad20<Element14196ad20>;
}   // namespace f4m_14196ad20

// @f4 0x14196ada0
// hkArray<unsigned __int64 [2],hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196adb0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196adb0

// @f4 0x14196adf0
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> >,hkContainer   hkarray.h:351
namespace f4m_14196ae00 {
// Havok memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

struct Element16Array;

void hkArrayUtil_reserveMore(hkMemoryAllocator* allocator, Element16Array* array, int itemSize);

// hkArray<Element16> (data, size, capacity with flags in the top two bits).
struct Element16Array
{
    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    Element16& hkArray_expandOne_2();
};

// Appends one uninitialised element, growing the buffer from the container heap when full.
Element16& Element16Array::hkArray_expandOne_2()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Element16));
    return m_data[m_size++];
}
}   // namespace f4m_14196ae00

// @f4 0x14196ae40
// hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196ae50 {
struct FieldEntry_14196ae50
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct FieldEntryArray_14196ae50
{
    FieldEntry_14196ae50* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, FieldEntryArray_14196ae50* array, uint32_t count);

FieldEntry_14196ae50* hkArray_expandOne_3(FieldEntryArray_14196ae50* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    FieldEntry_14196ae50* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk18 = 0;
        entry->unk08 = 0;
        entry->unk00 = 0;
    }

    return array->data + array->size++;
}
}   // namespace f4m_14196ae50

// @f4 0x14196aea0
// hkArray<hkgpMeshInternals::Ring::Segment,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196aeb0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_4(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196aeb0

// @f4 0x14196aef0
// hkArray<hkgpMeshInternals::Segment,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196af00 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Grows the array storage by at least one element of the given size.
void hkArrayUtil_reserveMore(hkMemoryAllocator* allocator, void* array, int elementSize);

// 0x90-byte element; only its size matters here.
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct EntryArray
{
    Entry* data;
    int size;
    int capacityAndFlags;

    Entry& hkArray_expandOne_5();
};

// Appends one uninitialised element, growing the storage when it is full.
Entry& EntryArray::hkArray_expandOne_5()
{
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Entry));
    return data[size++];
}
}   // namespace f4m_14196af00

// @f4 0x14196af40
// hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196af50 {
// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandOne) for a 40-byte element: grows the array when full
// (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore), default-constructs the new last element and returns it.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element14196af50
{
    Element14196af50() : first(0), second(0), third(0), count(0), flags(0) {}

    void* first;      // 00
    void* second;     // 08
    void* third;      // 10
    int32_t count;    // 18
    int32_t unk1c;    // 1c
    int32_t flags;    // 20
    int32_t unk24;    // 24
};

// src: Havok (hkArray<T>)
template <class T>
class hkArray14196af50
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& expandOne()
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArray14196af50<Element14196af50>;
}   // namespace f4m_14196af50

// @f4 0x14196afb0
// hkArray<hkgpMesh::TrianglePair,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196afc0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_6(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196afc0

// @f4 0x14196b000
// hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196b010 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_7(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_14196b010

// @f4 0x14196b050
// hkArray<hkAabb,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14196b060 {
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);
extern char hkContainerHeapAllocator_s_alloc;

struct Element_14196b060
{
    char data[0x20];
};

struct Array_14196b060
{
    Element_14196b060* hkArray_expandOne_8();

    Element_14196b060* data;    // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

Element_14196b060* Array_14196b060::hkArray_expandOne_8()
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x20);
    return &data[size++];
}
}   // namespace f4m_14196b060

// @f4 0x14196b0a0
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.h:143
namespace f4m_14196b0b0 {
class hkgpTriangulatorBase {
public:
 template<class Allocator> struct DefaultEdgeData;
 template<class Data,class Allocator> struct SparseEdgeDataPolicy {
     struct EdgeDataBox {
         void* m_vertices[2];
         unsigned __int64 m_hash;
         Data* m_data;
         unsigned int getHash() const { return static_cast<unsigned int>(m_hash); }
         bool operator==(const EdgeDataBox& other) const {
             return m_vertices[0]==other.m_vertices[0] && m_vertices[1]==other.m_vertices[1];
         }
     };
 };
};
namespace hkGeometryProcessing {
template<class T,class Allocator> class HashTable {
public:
 hkArray<hkArray<T,Allocator>,Allocator> m_buckets;
 int m_numItems;
 T* find(const T& value);
};
// src: PC_PDB_2019 0x14196b0b0
template<>
hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox*
HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>::find(const hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox& value) {
 int bucketIndex = value.getHash() % m_buckets.getSize();
 hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocator>& bucket=m_buckets[bucketIndex];
 int index=bucket.indexOf(value);
 return index==-1 ? 0 : &bucket[index];
}
}
}   // namespace f4m_14196b0b0

// @f4 0x14196b110
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.inl:46
namespace f4m_14196b120 {
struct HashKey {
    uint64_t low;
    uint64_t high;
};

struct HashItem {
    HashKey key;
    uint64_t value;
    uint64_t unk18;
};

struct HashBucket {
    HashItem* items;
    int32_t count;
    int32_t pad0c;
};

struct HashTable {
    HashItem* hkGeometryProcessing_HashTable_find(uint32_t hash, const HashKey& key);

    HashBucket* buckets;
    uint32_t bucketCount;
};

// Finds the item with the key.
HashItem* HashTable::hkGeometryProcessing_HashTable_find(uint32_t hash, const HashKey& key) {
    HashBucket& bucket = buckets[static_cast<int32_t>(hash % bucketCount)];
    int32_t found = -1;
    for (int32_t i = 0; i < bucket.count; ++i) {
        if (bucket.items[i].key.low == key.low && bucket.items[i].key.high == key.high) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        return 0;
    }
    return &bucket.items[found];
}
}   // namespace f4m_14196b120

// @f4 0x14196b180
// hkGeometryProcessing::HashTable<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::find   hkgeometryprocessing.inl:46
namespace f4m_14196b190 {
namespace hkgpMesh {

struct Vertex;

struct SingleEdge
{
    bool operator==(const SingleEdge& o) const
    {
        return (m_a == o.m_a && m_b == o.m_b) || (m_a == o.m_b && m_b == o.m_a);
    }

    const Vertex* m_a;
    const Vertex* m_b;
    char m_e[16];
    int m_refs;
    int pad;
};

}

struct EdgeArray
{
    int indexOf(const hkgpMesh::SingleEdge& t) const
    {
        for (int i = 0; i < m_size; i++)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    hkgpMesh::SingleEdge* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BucketArray
{
    EdgeArray* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing {

template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    BucketArray m_buckets;
    int m_numItems;
};

template <>
hkgpMesh::SingleEdge* HashTable<hkgpMesh::SingleEdge, void>::find(int hash, const hkgpMesh::SingleEdge& value)
{
    int b = (unsigned int)hash % (unsigned int)m_buckets.m_size;
    EdgeArray& bucket = m_buckets.m_data[b];
    int index = bucket.indexOf(value);
    if (index != -1)
        return &bucket.m_data[index];
    return 0;
}

}
}   // namespace f4m_14196b190

// @f4 0x14196b210
// hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::find   hkgeometryprocessing.h:143
namespace f4m_14196b220 {
struct hkVector4f { __m128 m_quad; };
namespace hkgpMeshInternals { struct VertexPointer { const hkVector4f* m_vertex; void* m_data; }; }
struct VPArray { hkgpMeshInternals::VertexPointer* m_data; int m_size; int m_cap; };
struct VPArrayArray { VPArray* m_data; int m_size; int m_cap; };
static inline int indexOfVertex(const VPArray& arr, const hkVector4f& v)
{
    for (int i = 0; i < arr.m_size; i++)
    {
        if ((_mm_movemask_ps(_mm_cmpeq_ps(arr.m_data[i].m_vertex->m_quad, v.m_quad)) & 7) == 7)
            return i;
    }
    return -1;
}
namespace hkGeometryProcessing {
class HashTable
{
public:
    VPArrayArray m_buckets;
    int m_numItems;
    hkgpMeshInternals::VertexPointer* hkGeometryProcessing_HashTable_find_2(const hkgpMeshInternals::VertexPointer& value);
};
// src: PC_PDB_2019 0x14196b220
hkgpMeshInternals::VertexPointer* HashTable::hkGeometryProcessing_HashTable_find_2(const hkgpMeshInternals::VertexPointer& value)
{
    const hkVector4f& v = *value.m_vertex;
    float f[3];
    f[0] = ((const float*)&v)[0];
    f[1] = ((const float*)&v)[1];
    f[2] = ((const float*)&v)[2];
    unsigned int h = (*(unsigned int*)&f[0]) * 0x402e2f4bu ^ (*(unsigned int*)&f[1]) * 0x4037bad5u;
    h ^= (*(unsigned int*)&f[2]) * 0x728eebf3u;
    int bi = (int)(h % (unsigned int)m_buckets.m_size);
    VPArray& b = m_buckets.m_data[bi];
    int idx = indexOfVertex(b, v);
    return idx != -1 ? &b.m_data[idx] : 0;
}
}
}   // namespace f4m_14196b220

// @f4 0x14196b2d0
// hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::find   hkgeometryprocessing.inl:46
namespace f4m_14196b2e0 {
namespace hkgpMeshInternals {
struct VertexPointer {
	const hkVector4f* m_vertex;
	void* m_data;
};
}

namespace hkGeometryProcessing {
template <typename T, typename A>
class HashTable {
public:
	T* find(int hash, const T& value);
	hkArray<hkArray<T, A>, A> m_buckets;
	int m_numItems;
};

// src: PC_PDB_2019 0x14196b2e0
template <>
hkgpMeshInternals::VertexPointer*
HashTable<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>::find(int hash, const hkgpMeshInternals::VertexPointer& value)
{
	hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.getSize()];
	int index = -1;
	for (int i = 0; i < bucket.getSize(); i++) {
		if (bucket[i].m_vertex->equal(*value.m_vertex).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		return 0;
	}
	return &bucket[index];
}
}
}   // namespace f4m_14196b2e0

// @f4 0x14196b360
// hkgpTopology::Edge<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkg   hkgptopology.inl:87
namespace f4m_14196b370 {
// hkgpTopology::Edge<hkgpTriangulatorType<...>::Edge, ...>::flip() const
// src: PC_PDB_2019 0x14196b370 (function name)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle and Edge; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology,
//      Edge::flip, bind)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, Topology/hkgpTopology.inl,
//      AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline bool isValid() const { return (triangle() != 0); }

        __forceinline void bind(const Edge& edge) const;

        EDGE flip() const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::bind(const Edge& edge) const
{
    m_triangle->link(m_index) = edge.uid();
    if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
}

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid uid) : tBase(uid) {}
    };
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// Flips the edge inside the quad of its two triangles: both triangles take the other diagonal, the four side edges are
// re-bound to the triangles that now hold them, and the flipped edge is returned.
template <>
TriangulatorType::Edge hkgpTopology::Edge<TriangulatorType::Edge, TriangulatorType::Vertex, TriangulatorType::Triangle,
                                          TriangulatorType::Vertex*>::flip() const
{
    const Edge lk = link();
    const Edge ep = prev();
    const Edge lp = lk.prev();
    start() = lp.start();
    lk.start() = ep.start();
    lk.bind(ep.link());
    bind(lp.link());
    ep.bind(lp);
    return (prev());
}
}   // namespace f4m_14196b370

// @f4 0x14196b490
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:60
namespace f4m_14196b4a0 {
// hkgpTriangulatorType<...>::Edge::flip() const
// src: PC_PDB_2019 0x14196b4a0 (function name)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle and Edge and their compare / setConstrained members; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (Edge::flip,
//      getAndClearConstraint)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology,
//      Edge::flip, bind)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, Topology/hkgpTopology.h,
//      Topology/hkgpTopology.inl, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE master() const
        {
            if (isMaster())
                return (EDGE(m_triangle, m_index));
            else
                return (link());
        }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline bool isNaked() const { return (!link().isValid()); }

        __forceinline void bind(const Edge& edge) const;
        __forceinline EDGE flip() const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::bind(const Edge& edge) const
{
    m_triangle->link(m_index) = edge.uid();
    if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
}

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline EDGE hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::flip() const
{
    const Edge lk = link();
    const Edge ep = prev();
    const Edge lp = lk.prev();
    start() = lp.start();
    lk.start() = ep.start();
    lk.bind(ep.link());
    bind(lp.link());
    ep.bind(lp);
    return (prev());
}

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid uid) : tBase(uid) {}

        // Sets the constraint bit of the edge's master: the master's triangle keeps one constraint bit per edge index.
        void setConstrained() const
        {
            const Edge e(tBase::master());
            e.triangle()->m_constraints |= 1 << e.index();
        }

        __forceinline hkBool32 getAndClearConstraint() const;

        Edge flip() const;
    };
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // Orders vertices by x, then by y.
    int compare(const Vertex& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
__forceinline hkBool32 hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType,
                                            ORIENTATION, Param6, BITS, Param8>::Edge::getAndClearConstraint() const
{
    const Edge e(tBase::master());
    const hkUint32 m(1 << e.index());
    const hkUint32 v(e.triangle()->m_constraints & m);
    e.triangle()->m_constraints &= ~v;
    return v;
}

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// Flips the edge (hkgpTopology::Edge::flip) and carries the constraints of the two side edges that change triangles
// over to the edges that hold them after the flip.
template <>
TriangulatorType::Edge TriangulatorType::Edge::flip() const
{
    const hkBool32 c0 = tBase::prev().getAndClearConstraint();
    const hkBool32 c1 = tBase::link().prev().getAndClearConstraint();
    Edge edge = tBase::flip();
    if (c0) edge.link().next().setConstrained();
    if (c1) edge.next().setConstrained();
    return (edge);
}
}   // namespace f4m_14196b4a0

// @f4 0x14196b810
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:403
namespace f4m_14196b820 {
namespace hkGeometryProcessing
{
template <class Value, class Allocator>
struct HashTable;

template <class Value, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Block;
    Block* m_blocks;
};
}

// src: PC_PDB_2019
class hkgpTriangulatorBase
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <class Allocator>
    struct DefaultEdgeData;

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox;
        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;

        template <class Edge>
        Edge flipEdge(const Edge& edge) const;
    };
};

// src: reasoned names based on the directed triangle topology
namespace hkgpTopology
{
__forceinline int previousIndex(int index)
{
    return (0x12 >> (2 * index)) & 3;
}

__forceinline int nextIndex(int index)
{
    return (0x09 >> (2 * index)) & 3;
}

template <class Derived, class TriangulationVertex, class TriangulationTriangle, class VertexRef>
struct Edge
{
    TriangulationTriangle* m_triangle;
    int m_index;

    __forceinline Edge(TriangulationTriangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    __forceinline explicit Edge(uintptr_t packed)
    {
        m_index = static_cast<int>(packed) & 3;
        m_triangle = reinterpret_cast<TriangulationTriangle*>(packed & ~uintptr_t(3));
    }

    __forceinline Derived previous() const
    {
        const int index = previousIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived next() const
    {
        const int index = nextIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived link() const
    {
        return m_triangle->m_neighbors[m_index].getEdge();
    }

    // src: PC_PDB_2019 0x141973630
    __forceinline Derived master() const
    {
        const int index = m_index;
        const VertexRef destination = end();
        const VertexRef origin = start();
        TriangulationTriangle* const triangle = m_triangle;
        if (origin->compare(*destination) > 0)
        {
            const auto opposite = triangle->m_neighbors[index];
            if (opposite.isValid())
            {
                return opposite.getEdge();
            }
        }
        return Derived(triangle, index);
    }

    __forceinline VertexRef& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    __forceinline VertexRef& end() const
    {
        return m_triangle->m_vertices[nextIndex(m_index)];
    }

    __forceinline void bind(const Edge& opposite) const
    {
        m_triangle->m_neighbors[m_index].setEdge(static_cast<const Derived&>(opposite));
        if (opposite.m_triangle)
        {
            opposite.m_triangle->m_neighbors[opposite.m_index].setEdge(
                static_cast<const Derived&>(*this));
        }
    }

    // src: PC_PDB_2019 0x14196b370
    __forceinline Derived flip() const
    {
        const Derived opposite = link();
        const Derived previousEdge = previous();
        const Derived oppositePrevious = opposite.previous();
        start() = oppositePrevious.start();
        opposite.start() = previousEdge.start();

        opposite.bind(previousEdge.link());
        bind(oppositePrevious.link());
        previousEdge.bind(oppositePrevious);

        return previous();
    }
};
}

// src: PC_PDB_2019
template <class Allocator, class VertexData, class TriangleData, class EdgeData,
          class EdgePolicy, int VertexLimit, int VertexAlignment, int Options, int Mode>
class hkgpTriangulatorType
{
public:
    struct TriangulationVertex;
    struct TriangulationTriangle;

    struct Edge : hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*>
    {
        typedef hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*> Base;

        __forceinline Edge(TriangulationTriangle* triangle, int index) : Base(triangle, index)
        {
        }

        __forceinline explicit Edge(uintptr_t packed) : Base(packed)
        {
        }

        __forceinline int getAndClearConstraint() const
        {
            const Edge edge = this->master();
            const int bit = 1 << edge.m_index;
            const unsigned int mask = static_cast<unsigned int>(bit) & edge.m_triangle->m_constraints;
            edge.m_triangle->m_constraints &= ~mask;
            return static_cast<int>(mask);
        }

        __forceinline void setConstrained() const
        {
            const Edge edge = this->master();
            edge.m_triangle->m_constraints |= 1 << edge.m_index;
        }

        // src: PC_PDB_2019 0x14196b4a0
        __forceinline Edge flip() const
        {
            const int constrained = this->previous().getAndClearConstraint();
            const int oppositeConstrained = this->link().previous().getAndClearConstraint();
            const Edge edge = Base::flip();
            if (constrained)
            {
                edge.link().next().setConstrained();
            }
            if (oppositeConstrained)
            {
                edge.next().setConstrained();
            }
            return edge;
        }
    };

    struct EdgeLink
    {
        uintptr_t m_packedEdge;

        __forceinline bool isValid() const
        {
            return (m_packedEdge >> 2) != 0;
        }

        __forceinline Edge getEdge() const
        {
            return Edge(m_packedEdge);
        }

        __forceinline void setEdge(const Edge& edge)
        {
            m_packedEdge = reinterpret_cast<uintptr_t>(edge.m_triangle) +
                           static_cast<unsigned int>(edge.m_index);
        }
    };

    // src: reasoned names based on the planar coordinates and list links
    struct TriangulationVertex : VertexData
    {
        TriangulationVertex* m_next;
        TriangulationVertex* m_prev;
        int m_x;
        int m_y;

        __forceinline int compare(const TriangulationVertex& other) const
        {
            if (m_x < other.m_x)
            {
                return -1;
            }
            if (m_x > other.m_x)
            {
                return 1;
            }
            if (m_y < other.m_y)
            {
                return -1;
            }
            if (m_y > other.m_y)
            {
                return 1;
            }
            return 0;
        }

    };

    // src: reasoned names based on triangle connectivity and constraint flags
    struct TriangulationTriangle : TriangleData
    {
        TriangulationTriangle* m_next;
        TriangulationTriangle* m_prev;
        TriangulationVertex* m_vertices[3];
        EdgeLink m_neighbors[3];
        unsigned short m_tag;
        unsigned short m_constraints : 3;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> MeshEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<MeshEdgeData, hkContainerHeapAllocator> MeshEdgePolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                            hkgpTriangulatorBase::TriangleBase, MeshEdgeData, MeshEdgePolicy,
                            -1, 4, 15, 0>::Edge MeshEdge;

struct MeshEdgePolicyShim
{
    MeshEdge hkgpTriangulatorType_flipEdge(const MeshEdge& edge) const;
};

// src: PC_PDB_2019 0x14196b820
MeshEdge MeshEdgePolicyShim::hkgpTriangulatorType_flipEdge(const MeshEdge& edge) const
{
    return edge.flip();
}
}   // namespace f4m_14196b820

// @f4 0x14196c360
// hkgpMesh::ExternShape::getBoundingBox   hkgpmesh.inl:257
namespace f4m_14196c370 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

void hkAabbUtil_calcAabb(void*, int, void*);

void* hkgpMesh_ExternShape_getBoundingBox(Object* apArg1, void* apArg2)
{
    hkAabbUtil_calcAabb(apArg1->m8, apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_14196c370

// @f4 0x14196c390
// hkgpMesh::TriangleShape::getBoundingBox   hkgpmesh.inl:248
namespace f4m_14196c3a0 {
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };

namespace hkAabbUtil { void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut); }

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };

namespace hkgpMesh {
struct IConvexOverlap {
    struct IConvexShape {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual hkAabb getBoundingBox() const = 0;
    };
};

struct TriangleShape : public IConvexOverlap::IConvexShape {
    virtual hkAabb getBoundingBox() const;
    Triangle* m_triangle;
};

// src: PC_PDB_2019 0x14196c3a0
hkAabb TriangleShape::getBoundingBox() const
{
    hkVector4f x[3];
    x[0] = m_triangle->v0->pos;
    x[1] = m_triangle->v1->pos;
    x[2] = m_triangle->v2->pos;
    hkAabb aabb;
    hkAabbUtil::calcAabb(x, 3, aabb);
    return aabb;
}
}
}   // namespace f4m_14196c3a0

// @f4 0x14196c530
// hkgpMesh::getCentroid   hkgpmesh.h:547
namespace f4m_14196c540 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    Object4* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkGeometryProcessing_computeMedian(void*, void*, void*, void*);

void* hkgpMesh_getCentroid(void* apArg1, Object* apArg2)
{
    hkGeometryProcessing_computeMedian(apArg1, &apArg2->m10->m20, &apArg2->m18->m20, &apArg2->m20->m20);
    return apArg1;
}
}   // namespace f4m_14196c540

// @f4 0x14196c560
// hkcdGskImpl<IConvexOverlapImpl::ShapeInterface>::getClosestPointImpl   hkcdgskimpl.inl:881
namespace f4m_14196c570 {
// The game's Havok build has no math constructors and no implicit SIMD to float conversions, and its hkSimdFloat32
// compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and hkMonitorStream.inl
class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }

		hkUint32 m_time0;
		hkUint32 m_time1;
	};

	static hkMonitorStream* getInstancePtr()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return hkMonitorStream__m_instance.getData();
	}

	static hkMonitorStream& getInstance() { return *getInstancePtr(); }

	char* getEnd() { return m_end.val(); }
	char* getCapacityMinus16() { return m_capacityMinus16.val(); }
	hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	void setEnd( char* ptr ) { m_end = ptr; }

protected:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd(reinterpret_cast<char*>(h + 1)); } }

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdVertex.h
class hkcdVertex : public hkVector4
{
public:
	const hkcdVertex& operator=( const hkcdVertex& p ) { assign( p ); return *this; }
	void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }
};

namespace hkcdGsk
{
	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	struct Cache
	{
	protected:
		hkUint8 m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	struct GetClosestPointInput
	{
		hkTransform m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdReal m_coreCollisionTolerance;
		hkPadSpu<hkReal> m_terminationGrowthRate;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	struct GetClosestPointOutput
	{
		hkSimdReal m_distance;
		hkVector4 m_normalInA;
		hkVector4 m_pointAinA;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING,
		STATUS_PD_OUT_OF_MEMORY,
		STATUS_OK_FLAG,
		STATUS_PD_DISTANCE_TOO_BIG,
		STATUS_PENETRATING,
		STATUS_PD_UNSOLVABLE
	};
}

namespace hkcdTriangleUtil
{
	// src: Havok 2014.1.0 SDK, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
	inline void __cdecl calcNonUnitNormal( hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal )
	{
		hkVector4 vAB; vAB.setSub( vB, vA );
		hkVector4 vAC; vAC.setSub( vC, vA );
		normal.setCross( vAB, vAC );
	}
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 8556 B with plain inline with 7331 bytes differing.
__forceinline hkBool32 __cdecl hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB,
		hkVector4Parameter vC, hkVector4Parameter vN, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vDots;
	{
		hkVector4 vPA; vPA.setSub( vA, vP );
		hkVector4 vPB; vPB.setSub( vB, vP );
		hkVector4 vPC; vPC.setSub( vC, vP );

		hkVector4 nPAB, nPBC, nPCA;
		hkVector4Util::cross_3vs1( vPB, vPC, vPA, vN, nPAB, nPBC, nPCA );
		hkVector4Util::dot3_3vs3( vPB, nPBC, vPC, nPCA, vPA, nPAB, vDots );
	}

	if ( baryOut )
	{
		hkSimdReal baryInvSum;
		baryInvSum.setReciprocal( vDots.horizontalAdd<3>() );
		baryOut->setMul( vDots, baryInvSum );
	}

	hkVector4 tolerance4; tolerance4.setAll( tolerance );
	return vDots.greater( tolerance4 ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 8476 B with plain inline with 7278 bytes differing.
__forceinline hkBool32 __cdecl hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB,
		hkVector4Parameter vC, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vN;
	hkcdTriangleUtil::calcNonUnitNormal( vA, vB, vC, vN );

	return hkcdIntersectPointTriangle( vP, vA, vB, vC, vN, tolerance, baryOut );
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 7104 B with plain inline with 6296 bytes differing.
__forceinline void hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B,
		hkVector4Parameter dB, hkSimdReal& tOut, hkSimdReal& uOut )
{
	hkVector4 d12; d12.setSub( B, A );

	hkSimdReal R = dA.dot<3>( dB );
	hkSimdReal S1 = dA.dot<3>( d12 );
	hkSimdReal S2 = dB.dot<3>( d12 );
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();

	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax( denom, eps );

	hkSimdReal invDenom; invDenom.setReciprocal( denom );
	hkSimdReal invD2; invD2.setReciprocal( D2 );
	hkSimdReal invD1; invD1.setReciprocal( D1 );

	hkSimdReal t;
	{
		t = ( S1 * D2 - S2 * R );
		t.setClamped( t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom );
		t.mul( invDenom );
	}

	t.setSelect( denom.lessEqual( eps ), hkSimdReal::getConstant<HK_QUADREAL_1>(), t );

	hkSimdReal u;
	{
		u = t * ( invD2 * R ) - ( invD2 * S2 );
		u.setClampedZeroOne( u );
	}

	{
		t = u * ( invD1 * R ) + ( invD1 * S1 );
		t.setClampedZeroOne( t );
	}
	uOut = u;
	tOut = t;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 7116 B with plain inline with 6329 bytes differing.
__forceinline hkVector4Comparison hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B,
		hkVector4Parameter dB, hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut )
{
	hkSimdReal t, u;
	hkcdClosestPointSegmentSegment( A, dA, B, dB, t, u );

	hkVector4 closestPointA; closestPointA.setAddMul( A, dA, t );
	hkVector4 closestPointB; closestPointB.setAddMul( B, dB, u );

	hkVector4 AminusB; AminusB.setSub( closestPointA, closestPointB );

	hkVector4 ttuu; ttuu.set( t, t, u, u );
	const hkVector4 c1010 = hkVector4::getConstant<HK_QUADREAL_1010>();

	closestPointAout = closestPointA;
	closestAminusClosestBout = AminusB;
	distanceSquaredOut = AminusB.lengthSquared<3>();

	return ttuu.equal( c1010 );
}

extern const hkVector4ComparisonMask::Mask DAT_142dcaa40[4];   // hkcdGskBase::dimToMaskY
extern const hkVector4ComparisonMask::Mask DAT_142dcaa50[4];   // hkcdGskBase::dimToMaskZ
extern const hkInt8 hkcdGskBase_maskToIndex[];   // hkcdGskBase::maskToIndex
extern const hkInt8 hkcdGskBase_vertexToEdgeLut[];   // hkcdGskBase::vertexToEdgeLut

// Q14: every __restrict below is on a pointer parameter that the shared map's decorated name of that function carries (this function, the
// helpers, handlePenetration and getSupportingVertices). No byte of this function needs them (8632 B either way); without them the helpers no
// longer bind to their game copies and handlePenetration's call has 4 bytes differing.
// src: PC_PDB_2019 0x14196c570 (class and members)
class hkcdGskBase
{
public:
	class ShapeInterface
	{
	public:
		virtual ~ShapeInterface();
		virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB,
				const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut,
				hkVector4* vertexBinAOut ) const = 0;
	};

	enum ReduceDimensionResult
	{
		REDUCE_DIMENSION_OK,
		REDUCE_DIMENSION_PENETRATION
	};

	enum NextCase
	{
		NEXT_IS_POINT_TRIANGLE,
		NEXT_IS_PENETRATION,
		NEXT_IS_EDGE_EDGE
	};

protected:
	template <int CHECK_ORIENTATION>
	int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut );

	template <int SIGN>
	static int __cdecl process_point_edge( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, int dimB,
			hkVector4* __restrict support );

	NextCase _processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, hkBool32 comingFromEdgeEdge,
			hkVector4* __restrict supportOut );

	ReduceDimensionResult reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& support, bool assumeStaticOjbects );

	static int __cdecl findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots,
			const hkSimdReal& sign );

	static int __cdecl findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign,
			bool assumeStaticOjbects );

	hkcdGsk::GetClosestPointStatus handlePenetration( const ShapeInterface* shapeInterface, const void* shapeA, const void* shapeB,
			const hkTransform& aTb, hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkcdGsk::GetClosestPointOutput& output,
			hkVector4* __restrict supportOut );

	hkVector4 m_checkTriangleDots;
	hkPadSpu<int> m_lastDimB;
	hkcdVertex m_verticesA[4];
	hkcdVertex m_verticesBinA[4];
	hkVector4 m_support;
	hkVector4 m_closestPointOnEdgeA;
};

// src: PC_PDB_2019 0x1415178b0 (function and parameter names)
// The search behind findClosestTriangle: of the faces the point is not behind, keeps dropping the farther one of each
// neighbouring pair and returns the first one left, or -1.
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 8404 B with plain inline with 7335 bytes differing.
__forceinline int __cdecl hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots,
		const hkSimdReal& sign )
{
	int second = 1;
	int last = 2;

	int mask = oldDots.greaterEqualZero().getMask();

	for ( int first = 0; first < 3; second = last, last = first, first++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( first ) & mask ) && ( hkVector4Comparison::getMaskForComponent( second ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[first], tetra[last] );
			hkVector4 edge1; edge1.setSub( tetra[second], tetra[last] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[last] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[last] );

			hkSimdReal dotA0 = diffA0.dot<3>( edge0 );
			hkSimdReal dotA1 = diffA0.dot<3>( edge1 );

			hkSimdReal dotApex0 = diffT3.dot<3>( edge0 );
			hkSimdReal dotApex1 = diffT3.dot<3>( edge1 );

			if ( dotA0 * dotApex1 < dotA1 * dotApex0 )
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( second );
			}
			else
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( first );
			}
		}
	}

	if ( mask & hkVector4ComparisonMask::MASK_XYZ ) return hkVector4Comparison_maskToFirstIndex[mask];

	return -1;
}

// src: PC_PDB_2019 0x141517420 (function, parameter and local names)
// Finds which of the three faces around the apex tetra[3] the point a0 is closest to: -1 when a0 is too close to all of
// them, and 3 (keep the base) when the objects may move and a0 does not project into the base.
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 7888 B with plain inline with 6744 bytes differing.
__forceinline int __cdecl hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra,
		const hkSimdReal& sign, bool assumeStaticOjbects )
{
	hkVector4 edge0; edge0.setSub( tetra[2], tetra[1] );
	hkVector4 edge1; edge1.setSub( tetra[0], tetra[2] );
	hkVector4 edge2; edge2.setSub( tetra[1], tetra[0] );

	if ( !assumeStaticOjbects )
	{
		hkVector4 support; support.setCross( edge0, edge1 );
		hkVector4 dots;
		{
			hkVector4 pt0; pt0.setSub( a0, tetra[1] );
			hkVector4 pt1; pt1.setSub( a0, tetra[2] );
			hkVector4 pt2; pt2.setSub( a0, tetra[0] );
			hkVector4 n0; n0.setCross( pt0, edge0 );
			hkVector4 n1; n1.setCross( pt1, edge1 );
			hkVector4 n2; n2.setCross( pt2, edge2 );

			hkVector4Util::dot3_3vs3( n0, support, n1, support, n2, support, dots );
		}
		if ( !dots.allLessZero<3>() )
		{
			return 3;
		}
	}

	hkVector4 ne0; ne0.setSub( tetra[3], tetra[0] );
	hkVector4 ne1; ne1.setSub( tetra[3], tetra[1] );
	hkVector4 ne2; ne2.setSub( tetra[3], tetra[2] );

	hkVector4 normal0; normal0.setCross( edge0, ne1 );
	hkVector4 normal1; normal1.setCross( edge1, ne2 );
	hkVector4 normal2; normal2.setCross( edge2, ne0 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );
	hkVector4 dots; hkVector4Util::dot3_3vs3( normal0, relA, normal1, relA, normal2, relA, dots );
	hkVector4 normalLengths2; hkVector4Util::dot3_3vs3( normal0, normal0, normal1, normal1, normal2, normal2, normalLengths2 );

	hkVector4Comparison isZero = normalLengths2.equalZero();

	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );

	hkVector4 absDots; absDots.setAbs( dots );
	hkVector4 dotsSquared; dotsSquared.setMul( dots, absDots );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	hkSimdReal maxDistanceSquared; maxDistanceSquared.setFromFloat( 0.001f * 0.001f );

	if ( bestDot.isLess( maxDistanceSquared ) )
	{
		return -1;
	}

	hkSimdReal scale; scale.setFromFloat( 1.1f );
	dotsSquared.setComponent( bestIndex, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>() );
	if ( bestDot.isGreater( dotsSquared.horizontalMax<3>() * scale ) )
	{
		return bestIndex;
	}

	int bestTri = findClosestTriangleBackup( a0, tetra, dots, sign );
	return bestTri;
}

// src: PC_PDB_2019 0x14150e7d0 (function, parameter and local names)
// Tests the point a against the three edges of the triangle b and returns the mask of the edges it lies inside of. With the
// orientation check on it also gives the normal, turned towards A, in supportOut.
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 7556 B with plain inline with 6560 bytes differing.
template <int CHECK_ORIENTATION>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut )
{
	hkVector4 edge0; edge0.setSub( b[2], b[1] );
	hkVector4 edge1; edge1.setSub( b[0], b[2] );
	hkVector4 edge2; edge2.setSub( b[1], b[0] );

	hkVector4 support; support.setCross( edge0, edge1 );

	hkVector4 dots;
	{
		hkVector4 pt0; pt0.setSub( a, b[1] );
		hkVector4 pt1; pt1.setSub( a, b[2] );
		hkVector4 pt2; pt2.setSub( a, b[0] );
		hkVector4 a0; a0.setCross( pt0, edge0 );
		hkVector4 a1; a1.setCross( pt1, edge1 );
		hkVector4 a2; a2.setCross( pt2, edge2 );

		hkVector4Util::dot3_3vs3( a0, support, a1, support, a2, support, dots );
	}

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();

	if ( CHECK_ORIENTATION )
	{
		hkVector4 pt0; pt0.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( support.dot<3>( pt0 ).isLessZero() )
			{
				support.setNeg<4>( support );
				hkMath::swapAligned( b[0], b[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*supportOut = support;
	}

	m_checkTriangleDots = dots;
	return mask;
}

// src: PC_PDB_2019 0x141515e70 (function, parameter and local names)
// Point against edge: returns how many vertices of the edge are still needed and gives the support direction.
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 8148 B with plain inline with 6818 bytes differing.
template <int SIGN>
__forceinline int __cdecl hkcdGskBase::process_point_edge( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, int dimB,
		hkVector4* __restrict support )
{
	hkVector4 edge; edge.setSub( vertexB[1], vertexB[0] );
	hkVector4 a; a.setSub( vertexB[1], vertexA[0] );
	hkVector4 b; b.setSub( vertexB[0], vertexA[0] );
	hkSimdReal adot = a.dot<3>( edge );
	hkSimdReal bdot = b.dot<3>( edge );

	if ( ( adot * bdot ).isLessZero() )
	{
		hkVector4 s; s.setMul( b, adot );
		hkSimdReal edgeLen2 = edge.lengthSquared<3>();
		s.subMul( a, bdot );
		hkVector4 c; c.setCross( edge, s );
		hkSimdReal invEdgeLen2; invEdgeLen2.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>( edgeLen2 );
		if ( SIGN > 0 )
		{
			support->setCross( edge, c );
		}
		else
		{
			support->setCross( c, edge );
		}
		support->mul( invEdgeLen2 );
		return 2;
	}
	else
	{
		hkVector4 newVertexB; newVertexB.setSelect( adot.lessEqualZero(), vertexB[1], vertexB[0] );
		dimB = 1;   // Q14: never read again, kept for the bytes; the library object stores it too. 8632 B with it (exact), 8632 B without it with 43 bytes differing.
		if ( SIGN > 0 )
		{
			support->setSub( vertexA[0], newVertexB );
		}
		else
		{
			support->setSub( newVertexB, vertexA[0] );
		}
		vertexB[0] = newVertexB;
		return 1;
	}
}

// src: PC_PDB_2019 0x1415165b0 (function, parameter and local names)
// Edge against triangle: either the edge goes through the triangle, or one point of it is closest to the inside of the
// triangle, or one edge of the triangle is dropped and an edge / edge case is left.
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 5848 B with plain inline with 5193 bytes differing.
__forceinline hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB,
		hkBool32 comingFromEdgeEdge, hkVector4* __restrict supportOut )
{
	if ( comingFromEdgeEdge )
	{
		hkVector4 edge0; edge0.setSub( vertexB[1], vertexB[2] );
		hkVector4 edge1; edge1.setSub( vertexB[0], vertexB[2] );

		hkVector4 normal; normal.setCross( edge0, edge1 );

		hkVector4 diff0; diff0.setSub( vertexA[0], vertexB[0] );
		hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );

		hkSimdReal dot0 = normal.dot<3>( diff0 );
		hkSimdReal dot1 = normal.dot<3>( diff1 );
		hkSimdReal dot0Sqrd = dot0 * dot0;
		hkSimdReal dot1Sqrd = dot1 * dot1;
		if ( ( dot0 * dot1 ).isLessZero() )
		{
			{
				hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( vertexA[0], vertexA[1], a );
				hkSimdReal noTolerance; noTolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], noTolerance, 0 ) )
				{
					return NEXT_IS_PENETRATION;
				}
			}

			// Q14: the point against triangle test below jumps back here, as in the library object. As an if / else the
			// function is 8636 B with 5991 bytes differing (8632 B, exact, with the jump).
closest_edge:
			{
				hkVector4 edgeA; edgeA.setSub( vertexA[1], vertexA[0] );
				hkVector4 unusedPoint;
				hkSimdReal distSqr0;
				hkSimdReal distSqrEdge1;
				hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge0, unusedPoint, unusedPoint, distSqr0 );
				hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge1, unusedPoint, unusedPoint, distSqrEdge1 );

				hkVector4Comparison edge1Closer = distSqr0.greater( distSqrEdge1 );
				hkVector4 newVertexB0; newVertexB0.setSelect( edge1Closer, vertexB[0], vertexB[1] );
				hkVector4 newVertexB1; newVertexB1 = vertexB[2];
				vertexB[0] = newVertexB0;
				vertexB[1] = newVertexB1;
				return NEXT_IS_EDGE_EDGE;
			}
		}

		hkVector4 closerVertexA; closerVertexA.setSelect( dot0Sqrd.less( dot1Sqrd ), vertexA[0], vertexA[1] );

		int edgeMask = _checkTriangleBoundaries<1>( closerVertexA, &vertexB[0], supportOut );   // Q14: spelled as the library object computes it; 8632 B with it (exact), 8604 B with plain vertexB with 7164 bytes differing
		if ( edgeMask == hkVector4ComparisonMask::MASK_XYZ )
		{
			vertexA[0] = closerVertexA;
			return NEXT_IS_POINT_TRIANGLE;
		}
		goto closest_edge;
	}
	else
	{
		hkVector4 oldDots = m_checkTriangleDots;
		{
			hkVector4 va0; va0.setSub( vertexA[0], vertexB[0] );
			hkVector4 va1; va1.setSub( vertexA[1], vertexB[0] );

			hkSimdReal dot0 = supportOut->dot<3>( va0 );
			hkSimdReal dot1 = supportOut->dot<3>( va1 );

			if ( ( dot0 * dot1 ).isLessZero() )
			{
				hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( vertexA[0], vertexA[1], a );
				hkSimdReal noTolerance; noTolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], noTolerance, 0 ) )
				{
					return NEXT_IS_PENETRATION;
				}
			}
		}

		int edgeMask = _checkTriangleBoundaries<0>( vertexA[1], &vertexB[0], supportOut );   // Q14: spelled as the library object computes it; 8632 B with it (exact), 8632 B with plain vertexB with 2 bytes differing
		if ( edgeMask == hkVector4ComparisonMask::MASK_XYZ )
		{
			vertexA[0] = vertexA[1];
			return NEXT_IS_POINT_TRIANGLE;
		}

		if ( edgeMask == hkVector4ComparisonMask::MASK_YZ ) goto remove_b0;
		if ( edgeMask == hkVector4ComparisonMask::MASK_XZ ) goto remove_b1;
		if ( edgeMask == hkVector4ComparisonMask::MASK_XY ) goto keep_first_two;

		if ( edgeMask == hkVector4ComparisonMask::MASK_X )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<1>();
			hkSimdReal oldDot1 = oldDots.getComponent<2>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<1>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<2>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto keep_first_two; else goto remove_b1;
		}
		if ( edgeMask == hkVector4ComparisonMask::MASK_Y )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<2>();
			hkSimdReal oldDot1 = oldDots.getComponent<0>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<2>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<0>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto remove_b0; else goto keep_first_two;
		}
		if ( edgeMask == hkVector4ComparisonMask::MASK_Z )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<0>();
			hkSimdReal oldDot1 = oldDots.getComponent<1>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<0>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<1>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto remove_b1;
		}

remove_b0:
		vertexB[0] = vertexB[2];
		return NEXT_IS_EDGE_EDGE;

remove_b1:
		vertexB[1] = vertexB[2];

keep_first_two:
		return NEXT_IS_EDGE_EDGE;
	}
}

// src: PC_PDB_2019 0x14151c8e0 (function name)
// Drops the vertices of both simplices that do not support the closest points and gives the direction between these.
// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 1788 B with plain inline with 1596 bytes differing.
__forceinline hkcdGskBase::ReduceDimensionResult hkcdGskBase::reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB,
		hkVector4& support, bool assumeStaticOjbects )
{
	hkVector4* vertsA;
	hkVector4* vertsB;
	hkVector4 vertA;
	hkSimdReal factor;

	while ( 1 )
	{
		switch ( ( dimA << 3 ) | dimB )
		{
			case ( 1 << 3 ) | 1:
point_point:
			{
				support.setSub( m_verticesA[0], m_verticesBinA[0] );
				break;
			}

			case ( 1 << 3 ) | 2:
point_edge:
			{
				dimB = process_point_edge<1>( m_verticesA, m_verticesBinA, dimB, &support );
				break;
			}

			case ( 2 << 3 ) | 1:
edge_point:
			{
				dimA = process_point_edge<-1>( m_verticesBinA, m_verticesA, dimA, &support );
				break;
			}

			case ( 1 << 3 ) | 3:
point_triangle:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesA[0], &m_verticesBinA[0], &support );
				if ( mask == hkVector4ComparisonMask::MASK_XYZ )
				{
					break;
				}

				int CI = hkcdGskBase_maskToIndex[mask];
				dimB = 2;

				if ( CI < 0 )
				{
					CI += 8;
					if ( CI >= 3 )
					{
						dimA = 1;
						dimB = 1;
						goto point_point;
					}
					m_verticesBinA[CI] = m_verticesBinA[2];
					goto point_edge;
				}

				int LI = hkcdGskBase_vertexToEdgeLut[CI];
				int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];

				hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[CI] );
				hkVector4 ledge; ledge.setSub( m_verticesBinA[LI], m_verticesBinA[CI] );
				hkVector4 uedge; uedge.setSub( m_verticesBinA[UI], m_verticesBinA[CI] );

				if ( diff.dot<3>( ledge ).isLessZero() )
				{
					m_verticesBinA[LI] = m_verticesBinA[2];
					if ( diff.dot<3>( uedge ).isLessZero() )
					{
						if ( UI == dimB )
						{
							UI = LI;
						}
						dimB = 1;
						m_verticesBinA[UI] = m_verticesBinA[1];
						goto point_point;
					}
				}
				else
				{
					m_verticesBinA[UI] = m_verticesBinA[2];
				}
				goto point_edge;
			}

			case ( 3 << 3 ) | 1:
triangle_point:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesBinA[0], &m_verticesA[0], &support );
				if ( mask == hkVector4ComparisonMask::MASK_XYZ )
				{
					break;
				}

				int CI = hkcdGskBase_maskToIndex[mask];
				dimA = 2;

				if ( CI < 0 )
				{
					CI += 8;
					if ( CI >= 3 )
					{
						dimA = 1;
						dimB = 1;
						goto point_point;
					}
					m_verticesA[CI] = m_verticesA[2];
					goto edge_point;
				}

				int LI = hkcdGskBase_vertexToEdgeLut[CI];
				int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];

				hkVector4 diff; diff.setSub( m_verticesBinA[0], m_verticesA[CI] );
				hkVector4 ledge; ledge.setSub( m_verticesA[LI], m_verticesA[CI] );
				hkVector4 uedge; uedge.setSub( m_verticesA[UI], m_verticesA[CI] );

				if ( diff.dot<3>( ledge ).isLessZero() )
				{
					m_verticesA[LI] = m_verticesA[2];
					if ( diff.dot<3>( uedge ).isLessZero() )
					{
						if ( UI == dimA )
						{
							UI = LI;
						}
						dimA = 1;
						m_verticesA[UI] = m_verticesA[1];
						goto point_point;
					}
				}
				else
				{
					m_verticesA[UI] = m_verticesA[2];
				}
				goto edge_point;
			}

			case ( 3 << 3 ) | 2:
			{
				vertsA = m_verticesBinA;
				vertsB = m_verticesA;
				goto process_edge_triangle;
			}

			case ( 2 << 3 ) | 3:
			{
				vertsA = m_verticesA;
				vertsB = m_verticesBinA;

process_edge_triangle:
				NextCase nextcase = _processEdgeTriangle( vertsA, vertsB, m_lastDimB == 2, &support );
				switch ( nextcase )
				{
					case NEXT_IS_EDGE_EDGE:
						dimA = 2;
						dimB = 2;
						goto edge_edge;
					case NEXT_IS_PENETRATION:
						goto penetration;
					case NEXT_IS_POINT_TRIANGLE:
						if ( dimA == 2 )
						{
							dimA = 1;
						}
						else
						{
							dimB = 1;
						}
				}
				break;
			}

			case ( 2 << 3 ) | 2:
edge_edge:
			{
				hkVector4 a0 = m_verticesA[0];
				hkVector4 a1 = m_verticesA[1];
				hkVector4 b0 = m_verticesBinA[0];
				hkVector4 b1 = m_verticesBinA[1];
				hkVector4 edgeA; edgeA.setSub( a1, a0 );
				hkVector4 edgeB; edgeB.setSub( b1, b0 );

				support.setCross( edgeA, edgeB );
				hkVector4 planeB; planeB.setCross( support, edgeA );
				hkVector4 planeA; planeA.setCross( support, edgeB );

				hkVector4 a0minusB0; a0minusB0.setSub( a0, b0 );
				hkVector4 b1minusA0; b1minusA0.setSub( b1, a0 );
				hkVector4 b0minusA1; b0minusA1.setSub( b0, a1 );

				hkVector4 dots; hkVector4Util::dot3_4vs4( a0minusB0, planeA, b0minusA1, planeA, a0minusB0, planeB, b1minusA0, planeB,
						dots );
				hkVector4Comparison comp = dots.greaterZero();

				if ( comp.allAreSet() )
				{
					hkSimdReal a = dots.getComponent<0>();
					hkSimdReal b = dots.getComponent<1>();
					hkSimdReal r = a / ( a + b );
					hkSimdReal side = support.dot<3>( a0minusB0 );
					support.setFlipSign( support, side );
					m_closestPointOnEdgeA.setInterpolate( a0, a1, r );
					break;
				}

				int mask = comp.getMask();
				switch ( mask )
				{
					case hkVector4ComparisonMask::MASK_XZW:
						m_verticesA[0] = m_verticesA[1];
					case hkVector4ComparisonMask::MASK_YZW:
						dimA = 1;
						goto point_edge;
					case hkVector4ComparisonMask::MASK_XYZ:
						m_verticesBinA[0] = m_verticesBinA[1];
					case hkVector4ComparisonMask::MASK_XYW:
						dimB = 1;
						goto edge_point;
				}

				hkVector4 unusedOffset;
				hkSimdReal unusedDistance;
				hkVector4Comparison clampedEnds = hkcdClosestPointSegmentSegment( a0, edgeA, b0, edgeB, m_closestPointOnEdgeA,
						unusedOffset, unusedDistance );
				int result = clampedEnds.getMask();
				if ( result == 0 )
				{
					hkSimdReal side = support.dot<3>( a0minusB0 );
					support.setFlipSign( support, side );
					break;
				}

				if ( result & hkVector4ComparisonMask::MASK_X )
				{
					hkcdVertex v1 = m_verticesA[1];
					m_verticesA[0] = v1;
					dimA = 1;
				}
				else if ( result & hkVector4ComparisonMask::MASK_Y )
				{
					dimA = 1;
				}

				if ( result & hkVector4ComparisonMask::MASK_Z )
				{
					m_verticesBinA[0] = m_verticesBinA[1];
					dimB = 1;
				}
				else if ( result & hkVector4ComparisonMask::MASK_W )
				{
					dimB = 1;
				}
				continue;
			}

			case ( 1 << 3 ) | 4:
			{
				factor = hkSimdReal::getConstant( HK_QUADREAL_1 );
				vertA = m_verticesA[0];
				vertsB = &m_verticesBinA[0];
				goto process_tetra;
			}

			case ( 4 << 3 ) | 1:
			{
				factor = hkSimdReal::getConstant( HK_QUADREAL_MINUS1 );
				vertA = m_verticesBinA[0];
				vertsB = &m_verticesA[0];

process_tetra:
				int maxIndex = findClosestTriangle( vertA, vertsB, factor, assumeStaticOjbects );
				if ( maxIndex >= 0 )
				{
					vertsB[maxIndex] = vertsB[3];
					if ( dimA == 4 )
					{
						dimA = 3;
						goto triangle_point;
					}
					dimB = 3;
					goto point_triangle;
				}
				goto penetration;
			}

			default:
penetration:
				return REDUCE_DIMENSION_PENETRATION;
		}
		break;
	}

	m_lastDimB = dimB;
	return REDUCE_DIMENSION_OK;
}

// src: PDB 1.10.155 (class and members)
class hkgpMesh
{
public:
	class IConvexOverlap
	{
	public:
		class IConvexShape
		{
		public:
			virtual ~IConvexShape();
			virtual int getMaxIndex() const;
			virtual void getSupportingVertex( const hkVector4& direction, hkVector4& out ) const = 0;
			virtual hkAabb getBoundingBox() const = 0;
		};

		virtual ~IConvexOverlap();
		virtual hkReal distance( const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration ) const = 0;
		virtual bool checkOverlap( const IConvexShape* shapeA, const IConvexShape* shapeB, hkReal minDist ) const = 0;
	};
};

// src: PDB 1.10.155 (class and members)
struct IConvexOverlapImpl : public hkgpMesh::IConvexOverlap
{
	struct ShapeInterface : public hkcdGskBase::ShapeInterface, public hkcdGsk::Cache
	{
		// src: PC_PDB_2019 0x14196ed50
		// Q14: forced inline, kept for the bytes; 8632 B with it (exact), 8556 B with plain inline with 7163 bytes differing.
		virtual __forceinline void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA,
				const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut,
				hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const
		{
			hkVector4 negDir; negDir.setNeg<4>( directionA );
			hkVector4 directionB; directionB._setRotatedInverseDir( aTb.getRotation(), negDir );

			const hkgpMesh::IConvexOverlap::IConvexShape* convexA = static_cast<const hkgpMesh::IConvexOverlap::IConvexShape*>( shapeA );
			const hkgpMesh::IConvexOverlap::IConvexShape* convexB = static_cast<const hkgpMesh::IConvexOverlap::IConvexShape*>( shapeB );
			convexA->getSupportingVertex( directionA, *vertexAinAOut );
			convexB->getSupportingVertex( directionB, *vertexBinBOut );
			vertexBinAOut->_setTransformedPos( aTb, *vertexBinBOut );
		}
	};
};

// src: PC_PDB_2019 0x14196c570 (class and member); the template parameter's name is ours
template <typename SHAPE_INTERFACE>
class hkcdGskImpl : public hkcdGskBase
{
protected:
	hkcdGsk::GetClosestPointStatus getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB,
			const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict vertsBinB, hkPadSpu<int>& dimAInout,
			hkPadSpu<int>& dimBInout, hkcdGsk::GetClosestPointOutput& output );
};

// src: PC_PDB_2019 0x14196c570
// The closest points of two convex shapes (GJK): starting from the cached simplices, reduces them to the closest features,
// asks both shapes for the vertices farthest along the direction between these and adds them, until no vertex brings the
// shapes closer. Overlapping shapes go to handlePenetration.
template <>
hkcdGsk::GetClosestPointStatus hkcdGskImpl<IConvexOverlapImpl::ShapeInterface>::getClosestPointImpl( const IConvexOverlapImpl::ShapeInterface* shapeInterface,
		const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict vertsBinB,
		hkPadSpu<int>& dimAInout, hkPadSpu<int>& dimBInout, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA = dimAInout;
	hkPadSpu<int> dimB = dimBInout;
	hkVector4 closestPointSupport; closestPointSupport.setZero();

	hkVector4Util::transformPoints( input.m_aTb, &vertsBinB[0], dimB, &m_verticesBinA[0] );
	m_verticesBinA[0].setW( vertsBinB[0] );
	m_verticesBinA[1].setW( vertsBinB[1] );
	m_verticesBinA[2].setW( vertsBinB[2] );

	hkSimdReal terminationEps; terminationEps.setFromFloat( 1e-5f );
	hkcdGsk::GetClosestPointStatus result = hkcdGsk::STATUS_OK_NOT_PENTRATING;

	while ( 1 )
	{
		hkcdVertex newVertexA;
		hkcdVertex newVertexBinB;
		hkcdVertex newVertexBinA;
		hkVector4 supportA;

		hkSimdReal terminationGrowthRate; terminationGrowthRate.setFromFloat( input.m_terminationGrowthRate );
		terminationEps = terminationEps * terminationGrowthRate;

		ReduceDimensionResult reduceDimensionResult = reduceDimension( dimA, dimB, closestPointSupport, true );

		{
			hkSimdReal supportLengthSquared = closestPointSupport.dot<3>( closestPointSupport );
			hkSimdReal invSupportLength = supportLengthSquared.sqrtInverse();
			hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[0] );
			hkSimdReal unscaledDist = diff.dot<3>( closestPointSupport );

			closestPointSupport.mul( invSupportLength );
			hkSimdReal dist = unscaledDist * invSupportLength;
			hkSimdReal terminationEpsQuad = terminationEps * terminationEps; terminationEpsQuad = terminationEpsQuad * terminationEpsQuad;

			if ( reduceDimensionResult != REDUCE_DIMENSION_OK || dist < terminationEps || supportLengthSquared < terminationEpsQuad )
			{
				if ( input.m_handlePenetration.val() )
				{
					hkVector4 handlePenetrationSupportOut;
					hkMonitorStream& stream = hkMonitorStream::getInstance();
					HK_TIMER_INTERN( stream, "Penetration", "T" );
					result = handlePenetration( shapeInterface, shapeA, shapeB, input.m_aTb, dimA, dimB, output,
							&handlePenetrationSupportOut );
					closestPointSupport = handlePenetrationSupportOut;
					HK_TIMER_INTERN( stream, "", "E" );
				}
				else
				{
					if ( dimA + dimB > 4 )
					{
						if ( dimA > dimB ) { dimA = 3; dimB = 1; }
						else { dimA = 1; dimB = 3; }
					}
					result = hkcdGsk::STATUS_PENETRATING;
				}
				goto end;
			}
		}

		supportA.setNeg<4>( closestPointSupport );

		shapeInterface->IConvexOverlapImpl::ShapeInterface::getSupportingVertices( shapeA, supportA, shapeB, input.m_aTb, &newVertexA,
				&newVertexBinB, &newVertexBinA );
		newVertexBinA.setW( newVertexBinB );

		{
			hkVector4 ref; ref.set( input.m_coreCollisionTolerance, terminationEps, terminationEps, terminationEps );
			hkVector4 epsVector; epsVector.setAll( terminationEps );
			hkVector4 diff; diff.setSub( newVertexA, newVertexBinA );
			hkVector4 diffA0; diffA0.setSub( newVertexA, m_verticesA[0] );
			hkVector4 diffA1; diffA1.setSub( newVertexA, m_verticesA[1] );
			hkVector4 diffA2; diffA2.setSub( newVertexA, m_verticesA[2] );
			hkVector4 diffB0; diffB0.setSub( newVertexBinA, m_verticesBinA[0] );
			hkVector4 diffB1; diffB1.setSub( newVertexBinA, m_verticesBinA[1] );
			hkVector4 diffB2; diffB2.setSub( newVertexBinA, m_verticesBinA[2] );

			hkVector4 supportCopy = closestPointSupport;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 8632 B with it (exact), 8636 B without it with 5399 bytes differing.
			hkVector4 dots; hkVector4Util::dot3_3vs3( supportCopy, diff, supportA, diffA0, supportCopy, diffB0, dots );
			hkVector4 dots2; hkVector4Util::dot3_4vs4( supportA, diffA1, supportA, diffA2, supportCopy, diffB1, supportCopy, diffB2,
					dots2 );

			hkVector4Comparison c = dots.greater( ref );
			hkVector4Comparison shouldIgnore = dots2.less( epsVector );
			int mask = c.getMask<hkVector4ComparisonMask::MASK_XYZ>();

			switch ( mask )
			{
				case 0:
					break;

				case hkVector4ComparisonMask::MASK_X:
				case hkVector4ComparisonMask::MASK_XY:
				case hkVector4ComparisonMask::MASK_XZ:
				case hkVector4ComparisonMask::MASK_XYZ:
				{
					output.m_distance = dots.getComponent<0>();
					output.m_normalInA = closestPointSupport;
					result = hkcdGsk::STATUS_PD_DISTANCE_TOO_BIG;
					goto end;
				}

				case hkVector4ComparisonMask::MASK_YZ:
					if ( dots.getComponent<2>() > dots.getComponent<1>() )
					{
						goto add_vertex_B;
					}

				case hkVector4ComparisonMask::MASK_Y:
					if ( !shouldIgnore.anyIsSet( DAT_142dcaa40[dimA] ) )
					{
						m_verticesA[dimA] = newVertexA;
						dimA = dimA + 1;
						continue;
					}
					break;

				case hkVector4ComparisonMask::MASK_Z:
add_vertex_B:
					if ( !shouldIgnore.anyIsSet( DAT_142dcaa50[dimB] ) )
					{
						m_verticesBinA[dimB] = newVertexBinA;
						dimB = dimB + 1;
						continue;
					}
					break;
			}
		}
		break;
	}

	{
		hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[0] );
		hkVector4 normalCopy = closestPointSupport;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 8632 B with it (exact), 8680 B without it with 5684 bytes differing.
		hkSimdReal dist = diff.dot<3>( closestPointSupport );
		output.m_normalInA = closestPointSupport;
		output.m_distance = dist;

		hkVector4 pointAinA;
		if ( dimA == 1 )
		{
			pointAinA = m_verticesA[0];
		}
		else if ( dimB == 1 )
		{
			pointAinA.setAddMul( m_verticesBinA[0], normalCopy, dist );
		}
		else
		{
			pointAinA = m_closestPointOnEdgeA;
		}
		output.m_pointAinA = pointAinA;
	}

end:
	dimAInout = dimA;
	dimBInout = dimB;
	return result;
}
}   // namespace f4m_14196c570

// @f4 0x14196e730
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:343
namespace f4m_14196e740 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_getEdgeData(void*);

void hkgpTriangulatorType_getEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_getEdgeData(&apArg1->m460);
}
}   // namespace f4m_14196e740

// @f4 0x14196e740
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:309
namespace f4m_14196e750 {
typedef unsigned short hkUint16;
typedef unsigned int hkBool32;

// One feature of a mesh, linked into the mesh's list of features.
template <typename ITEM, typename BASE>
struct hkgpMeshListItem : public BASE
{
    __forceinline ITEM* next() const { return m_next; }

    ITEM* m_next;
    ITEM* m_prev;
};

// A triangle as the abstract mesh stores it: its vertices and, for each of its
// three sides, the link (neighbour triangle + side index) of that side.
template <typename TRIANGLE, typename BASE, typename VERTEX>
struct hkgpMeshTriangle : public hkgpMeshListItem<TRIANGLE, BASE>
{
    __forceinline hkUlong link(int i) const { return m_links[i]; }

    VERTEX m_vertices[3];
    hkUlong m_links[3];
};

// The triangulator's mesh keeps its features in linked lists fed by a small pool allocator.
template <typename ITEM, typename BASE>
struct hkgpMeshFeatureList
{
    __forceinline ITEM* getFirst() const { return m_used; }

    hkUlong m_pool[2];
    ITEM* m_used;
    int m_numUsed;
    hkUint32 m_uid;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase {};
    struct TriangleBase {};

    template <typename ALLOCATOR>
    struct DefaultEdgeData;

    template <typename EDGEDATA>
    struct EdgeDataPolicy {};

    // Edge data is stored in a hash table keyed by edge, not in the triangles.
    template <typename EDGEDATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EDGEDATA>
    {
        struct TriangleExtras {};
    };
};

template <typename ALLOCATOR = hkContainerHeapAllocator, typename VERTEXBASE = hkgpTriangulatorBase::VertexBase,
          typename TRIANGLEBASE = hkgpTriangulatorBase::TriangleBase,
          typename EDGEDATA = hkgpTriangulatorBase::DefaultEdgeData<ALLOCATOR>,
          typename EDGEDATAPOLICY = hkgpTriangulatorBase::SparseEdgeDataPolicy<EDGEDATA, ALLOCATOR>,
          int ORIENTATION = -1, int BITS = 4, int ROOTS = 15, int ROOTSHIFT = 0>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef ALLOCATOR Allocator;
    typedef EDGEDATA EdgeData;
    typedef EDGEDATAPOLICY EdgeDataPolicy;

    struct Triangle;
    struct Vertex;

    struct Triangle : public hkgpMeshTriangle<Triangle, TRIANGLEBASE, Vertex*>,
                      public EDGEDATAPOLICY::TriangleExtras
    {
        hkUint16 m_constraints : 3;
        hkUint16 m_root : 1;
        hkUint16 m_marker : 1;
        hkUint16 m_region : 11;
        hkUint16 m_sets;
    };

    // An edge is a triangle and the index of one of its three sides.
    struct Edge
    {
        Edge() {}
        Edge(Triangle* t, unsigned int i) : m_triangle(t), m_index(i) {}
        Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id &= ~(hkUlong)3; m_triangle = (Triangle*)id; }

        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        __forceinline bool isNaked() const { return !link().isValid(); }
        __forceinline bool isBound() const { return !isNaked(); }

        Triangle* m_triangle;
        hkUint32 m_index;
    };

    const EdgeData* getEdgeData(const Edge& edge) const;
    hkBool32 getEdgeDataOrientation() const;

    hkgpMeshFeatureList<Vertex, VERTEXBASE> m_vertices;
    hkgpMeshFeatureList<Triangle, TRIANGLEBASE> m_triangles;
};

// src: PC_PDB_2019 0x14196e750
template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY,
          int ORIENTATION, int BITS, int ROOTS, int ROOTSHIFT>
hkBool32 hkgpTriangulatorType<ALLOCATOR, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY, ORIENTATION, BITS, ROOTS,
                              ROOTSHIFT>::getEdgeDataOrientation() const
{
    int counts[] = {0, 0};
    for (Triangle* t = m_triangles.getFirst(); t; t = t->next())
    {
        if (t->m_region & 1)
        {
            for (int i = 0; i < 3; ++i)
            {
                Edge e(t, i);
                if (e.isBound())
                {
                    const Edge lk = e.link();
                    const EdgeData* dIn = getEdgeData(e);
                    if (dIn)
                        ++counts[0];
                    else if (getEdgeData(lk))
                        ++counts[1];
                }
                else
                {
                    if (getEdgeData(e))
                        ++counts[0];
                    else
                        ++counts[1];
                }
            }
        }
    }
    return counts[0] > counts[1];
}

template hkBool32 hkgpTriangulatorType<>::getEdgeDataOrientation() const;
}   // namespace f4m_14196e750

// @f4 0x14196e820
// hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerHeapAllocator>::getEdgeIterator   hkgpabstractmesh.h:263
namespace f4m_14196e830 {
namespace hkgpMeshBase {
struct Edge;
struct Vertex;
struct Triangle;
}

static inline bool floatLess(float a, float b)
{
    return _mm_comilt_ss(_mm_set_ss(a), _mm_set_ss(b)) != 0;
}

static inline bool floatGreater(float a, float b)
{
    return _mm_comigt_ss(_mm_set_ss(a), _mm_set_ss(b)) != 0;
}

namespace meshData {

struct MeshVertex
{
    void* m_next;
    void* m_prev;
    char m_source[16];
    float m_position[4];

    float positionAt(int component) const { return m_position[component]; }

    int compare(const MeshVertex& other) const
    {
        for (int component = 0; component < 3; ++component)
        {
            if (m_position[component] < other.m_position[component])
                return -1;
            if (m_position[component] > other.m_position[component])
                return 1;
        }
        return 0;
    }
};

struct MeshTriangle
{
    void* m_next;
    void* m_prev;
    MeshVertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

struct MeshEdge
{
    MeshTriangle* m_triangle;
    int m_index;

    MeshEdge(MeshTriangle* t, int i) : m_triangle(t), m_index(i) {}

    bool isValid() const { return m_triangle != 0; }
};

}

template <class T>
struct MeshList
{
    void* m_allocator;
    T* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    struct EdgeIterator
    {
        meshData::MeshEdge m_edge;

        EdgeIterator(meshData::MeshEdge first) : m_edge(first)
        {
            if (!m_edge.isValid())
                return;
            meshData::MeshTriangle* triangle = m_edge.m_triangle;
            meshData::MeshVertex* endVertex = triangle->m_vertices[(0x09 >> (m_edge.m_index << 1)) & 3];
            meshData::MeshVertex* startVertex = triangle->m_vertices[m_edge.m_index];
            const char* endPosition = reinterpret_cast<const char*>(endVertex->m_position);
            __int64 vertexDelta = reinterpret_cast<const char*>(startVertex) - reinterpret_cast<const char*>(endVertex);
            int component = 0;
            while (component < 3)
            {
                float startValue = *reinterpret_cast<const float*>(endPosition + vertexDelta);
                float endValue = *reinterpret_cast<const float*>(endPosition);
                if (floatLess(startValue, endValue))
                    return;
                if (floatGreater(startValue, endValue))
                {
                    if ((triangle->m_links[m_edge.m_index] & ~(unsigned __int64)3) != 0)
                        next();
                    return;
                }
                endPosition += 4;
                ++component;
            }
        }

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

private:
    MeshList<meshData::MeshVertex> m_vertices;
    MeshList<meshData::MeshTriangle> m_triangles;
};

// src: PC_PDB_2019 0x14196e830
hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::EdgeIterator
    hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::getEdgeIterator() const
{
    return EdgeIterator(meshData::MeshEdge(m_triangles.m_used, 0));
}
}   // namespace f4m_14196e830

// @f4 0x14196e900
// hkgpMeshInternals::VertexPointer::getHash   hkgpmesh.cpp:130
namespace f4m_14196e910 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    float xyz[3];
    uint8_t unknown00c[4];
};

namespace hkgpMeshInternals
{
    struct VertexPointer
    {
        const hkVector4f* vertex;
        void* data;

        unsigned int getHash() const;
    };
}

namespace hkgpMeshInternals
{
    unsigned int VertexPointer::getHash() const
    {
        float xyz[3];
        xyz[0] = vertex->xyz[0];
        xyz[1] = vertex->xyz[1];
        xyz[2] = vertex->xyz[2];
        unsigned int hash0 = *(const unsigned int*)&xyz[0] * 0x402e2f4b;
        unsigned int hash1 = *(const unsigned int*)&xyz[1] * 0x4037bad5;
        unsigned int hash2 = *(const unsigned int*)&xyz[2] * 0x728eebf3;
        return hash0 ^ hash1 ^ hash2;
    }
}

unsigned int hkgpMeshInternals_VertexPointer_getHash(const hkgpMeshInternals::VertexPointer* object)
{
    return object->getHash();
}
}   // namespace f4m_14196e910

// @f4 0x14196e950
// hkgpMesh::IConvexOverlap::IConvexShape::getMaxIndex   hkgpmesh.h:268
namespace f4m_14196e960 {
extern const char DAT_142dbc088[];
extern const char DAT_142de0f50[];

void hkErrStream_ctor(void* buffer, void* source, uint32_t size);
void hkOstream_op_shift_left(void* message, const char* text);
int hkError_messageError(uint32_t id, void* buffer, const char* file, int line);
void hkErrStream_dtor(void* message);

int IConvexOverlap_IConvexShape_getMaxIndex()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    hkErrStream_ctor(message, buffer, 0x200);
    hkOstream_op_shift_left(message, DAT_142dbc088);

    if (hkError_messageError(0xcfa7dfcc, buffer, DAT_142de0f50, 0x10c))
        __debugbreak();

    hkErrStream_dtor(message);
    return 0;
}
}   // namespace f4m_14196e960

// @f4 0x14196ebf0
// hkgpMesh::ExternShape::getSupportingVertex   hkgpmesh.inl:265
namespace f4m_14196ec00 {
class hkgpMesh
{
public:
    class IConvexOverlap
    {
    public:
        class IConvexShape
        {
        public:
            virtual ~IConvexShape();
            virtual int getMaxIndex() const;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const = 0;
        };
    };

    struct ExternShape : IConvexOverlap::IConvexShape
    {
        virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const;
        const hkVector4f* m_vertices;
        int m_numVertices;
    };
};

// src: PC_PDB_2019 0x14196ec00
void hkgpMesh::ExternShape::getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const
{
    int bestIndex = 0;
    hkSimdReal best = m_vertices[0].dot<3>(direction);
    for (int i = 1; i < m_numVertices; ++i)
    {
        hkSimdReal projection = m_vertices[i].dot<3>(direction);
        if (projection > best)
        {
            best = projection;
            bestIndex = i;
        }
    }
    out = m_vertices[bestIndex];
    out.setInt24W(bestIndex);
}
}   // namespace f4m_14196ec00

// @f4 0x14196ed40
// IConvexOverlapImpl::ShapeInterface::getSupportingVertices   hkgpmesh.cpp:399
namespace f4m_14196ed50 {
class hkcdVertex : public hkVector4f {
};

struct IConvexOverlapShape {
    virtual void VFunc0() const;
    virtual void VFunc1() const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexOut) const;
};

struct IConvexOverlapImpl {
    struct ShapeInterface {
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(
            void const* __restrict shapeA,
            hkVector4f const& directionA,
            void const* __restrict shapeB,
            hkTransformf const& aTb,
            hkcdVertex* __restrict vertexAinAOut,
            hkcdVertex* __restrict vertexBinBOut,
            hkVector4f* vertexBinAOut) const;
    };
};

static __forceinline void TransformVertexPos(hkVector4f* out, const hkTransformf& t, hkVector4fParameter b) {
    hkVector4f tb;
    tb.setMul(t.getColumn<1>(), b.getComponent<1>());
    tb.addMul(t.getColumn<0>(), b.getComponent<0>());
    tb.addMul(t.getColumn<2>(), b.getComponent<2>());
    out->setAdd(tb, t.getTranslation());
}

// src: PC_PDB_2019 0x14196ed50
void IConvexOverlapImpl::ShapeInterface::getSupportingVertices(
    void const* __restrict shapeA,
    hkVector4f const& directionA,
    void const* __restrict shapeB,
    hkTransformf const& aTb,
    hkcdVertex* __restrict vertexAinAOut,
    hkcdVertex* __restrict vertexBinBOut,
    hkVector4f* vertexBinAOut) const {
    hkVector4f directionB;
    directionB.setNeg<4>(directionA);
    directionB._setRotatedInverseDir(aTb.getRotation(), directionB);
    static_cast<const IConvexOverlapShape*>(shapeA)->getSupportingVertex(directionA, vertexAinAOut);
    static_cast<const IConvexOverlapShape*>(shapeB)->getSupportingVertex(directionB, vertexBinBOut);
    TransformVertexPos(vertexBinAOut, aTb, *vertexBinBOut);
}
}   // namespace f4m_14196ed50

// @f4 0x14196efe0
// hkPointerMap<hkgpMeshBase::Triangle *,hkgpMeshBase::Triangle *,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_14196eff0 {
int hkMapBase_findKey(void* object, long long key);

struct Object_14196eff0 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hasKey(Object_14196eff0* object, bool* result, long long key)
{
    *result = hkMapBase_findKey(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_14196eff0

// @f4 0x14196f010
// hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_14196f020 {
int hkMapBase_findKey(void* object, long long key);

struct Object_14196f020 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey's value stays within the limit to *result and returns result (a second copy). Name unknown.
bool* hkPointerMap_hasKey_2(Object_14196f020* object, bool* result, long long key)
{
    *result = hkMapBase_findKey(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_14196f020

// @f4 0x14196f0e0
// hkgpMesh::FanEdgeCollector::incVerticesTag   hkgpmesh.inl:105
namespace f4m_14196f0f0 {
struct Entry_14196f0f0 {
    void* object;      
    uint32_t flags;    
    uint32_t unk0c;    
};

struct Container_14196f0f0 {
    Entry_14196f0f0* entries;  
    int count;                 
};

struct Target_14196f0f0 {
    char unk00[0x54];
    int value;                 
};

void hkgpMesh_FanEdgeCollector_incVerticesTag(Container_14196f0f0* container, int amount)
{
    int index = 0;
    if (container->count > 0) {
        uint64_t offset = 0;
        do {
            Entry_14196f0f0* base = container->entries;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target_14196f0f0* target = *(Target_14196f0f0**)((char*)object + slot * 8 + 0x10);
            target->value += amount;
            ++index;
            offset += 0x10;
        } while (index < container->count);
    }
}
}   // namespace f4m_14196f0f0

// @f4 0x14196f1f0
// hkArrayBase<hkgpMesh::SingleEdge>::indexOf   hkarray.inl:236
namespace f4m_14196f200 {
// Source-level names for the lookup structures.

struct LookupKey
{
    uint64_t first;
    uint64_t second;
};

struct LookupEntry
{
    uint64_t first;
    uint64_t second;
    uint64_t unused0;
    uint64_t unused1;
    uint64_t unused2;
};

struct LookupList
{
    LookupEntry* data;
    int32_t count;
};

// hkArrayBase_indexOf: linear search for a key that matches an entry's two
// quadwords in either order, starting at the given index.
int hkArrayBase_indexOf(LookupList* list, const LookupKey* key, int start, int end)
{
    if (end < 0)
        end = list->count;

    for (int i = start; i < end; ++i)
    {
        const LookupEntry& entry = list->data[i];
        if (key->first == entry.first && key->second == entry.second)
            return i;
        if (key->first == entry.second && key->second == entry.first)
            return i;
    }
    return -1;
}
}   // namespace f4m_14196f200

// @f4 0x14196f300
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.h:146
namespace f4m_14196f310 {
extern uint8_t hkContainerHeapAllocator_s_alloc[]; // the heap allocator

// src: reasoned (a 32-byte entry keyed at 0x10)
struct Entry_14196f310
{
    Entry_14196f310()
    {
        unk18 = NULL;
        unk08 = NULL;
        unk00 = NULL;
    }

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    key;   // 0x10
    void*    unk18; // 0x18
};

// src: modding community (hkArray)
struct hkArray_14196f310
{
    Entry_14196f310* data;             // 0x00
    int32_t          size;             // 0x08
    int32_t          capacityAndFlags; // 0x0C
};

void hkArrayUtil_reserveMore(void* allocator, hkArray_14196f310* array, int32_t itemSize); // grows the array

// src: reasoned (buckets of entries)
struct BucketMap_14196f310
{
    Entry_14196f310* hkGeometryProcessing_HashTable_insert(const Entry_14196f310& entry);

    hkArray_14196f310* buckets;    // 0x00
    uint32_t           numBuckets; // 0x08
    uint32_t           unk0C;
    int32_t            count;      // 0x10
};

// Adds the entry to its key's bucket; returns the stored copy.
Entry_14196f310* BucketMap_14196f310::hkGeometryProcessing_HashTable_insert(const Entry_14196f310& entry)
{
    void* key = entry.key;
    ++count;
    int32_t index = (uint32_t)(uintptr_t)key % numBuckets;
    hkArray_14196f310& bucket = buckets[index];
    if (bucket.size == (bucket.capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, &bucket, sizeof(Entry_14196f310));
    new (&bucket.data[bucket.size]) Entry_14196f310();
    Entry_14196f310& dest = bucket.data[bucket.size++];
    dest = entry;
    return &bucket.data[bucket.size - 1];
}
}   // namespace f4m_14196f310

// @f4 0x14196f3b0
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.inl:57
namespace f4m_14196f3c0 {
struct Elem_14196f3c0
{
    uint64_t a;     // 0x00
    uint64_t b;     // 0x08
    uint64_t c;     // 0x10
    uint64_t d;     // 0x18

    Elem_14196f3c0() throw() { d = 0; b = 0; a = 0; }
};

struct Bucket_14196f3c0
{
    Elem_14196f3c0* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, Bucket_14196f3c0* bucket, int elemSize);

struct Table_14196f3c0
{
    Bucket_14196f3c0* buckets;  // 0x00
    uint32_t bucketCount;       // 0x08
    uint32_t count;             // 0x0c
    uint32_t pad10;

    Elem_14196f3c0* hkGeometryProcessing_HashTable_insert_2(uint32_t hash, const Elem_14196f3c0* item);
};

Elem_14196f3c0* Table_14196f3c0::hkGeometryProcessing_HashTable_insert_2(uint32_t hash, const Elem_14196f3c0* item)
{
    ++pad10;
    Bucket_14196f3c0* bucket = &buckets[(int)(hash % bucketCount)];
    if (bucket->size == (int)(bucket->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 0x20);
    Elem_14196f3c0* slot = &bucket->data[bucket->size];
    if (slot)
        new (slot) Elem_14196f3c0();
    Elem_14196f3c0* dst = &bucket->data[bucket->size];
    ++bucket->size;
    *dst = *item;
    return &bucket->data[bucket->size - 1];
}
}   // namespace f4m_14196f3c0

// @f4 0x14196f460
// hkGeometryProcessing::HashTable<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::insert   hkgeometryprocessing.inl:57
namespace f4m_14196f470 {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

struct Object {
    void* buckets;
    int32_t bucketCount;
    int32_t padC;
    int32_t numItems;
};

struct Entry {
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
};

struct Bucket {
    Entry* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

Entry* hkGeometryProcessing_HashTable_insert_3(Object* table, uint32_t hash, const Entry* value)
{
    table->numItems++;
    Bucket* bucket = (Bucket*)((uint8_t*)table->buckets + (uint64_t)(int64_t)(int32_t)(hash % (uint32_t)table->bucketCount) * 16);
    if (bucket->size == (int32_t)(bucket->capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 40);
    }
    Entry* newEntry = (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    if (newEntry != nullptr) {
        newEntry->m0 = 0;
        newEntry->m8 = 0;
        newEntry->m10 = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x18) = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x20) = 0;
    }
    Entry* dst = (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    bucket->size = bucket->size + 1;
    dst->m0 = value->m0;
    dst->m8 = value->m8;
    dst->m10 = value->m10;
    dst->m18 = value->m18;
    dst->m20 = value->m20;
    return (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)(bucket->size - 1) * 40);
}
}   // namespace f4m_14196f470

// @f4 0x14196f530
// hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::insert   hkgeometryprocessing.h:146
namespace f4m_14196f540 {
// Spatial hash insert: hashes the item's position (bit patterns of x, y, z) to a bucket, appends the 16-byte item to
// that bucket's array (growing it through the container heap allocator when full) and returns the stored copy.

struct HashItem
{
	const float* position;  // 00
	uint64_t data;          // 08
};

struct Bucket
{
	HashItem& ExpandOne() { return data[size++]; }

	HashItem* data;              // 00
	int32_t size;                // 08
	int32_t capacityAndFlags;    // 0C
};

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, Bucket* a_array, int32_t a_elementSize);

union PositionKey
{
	float f[3];
	uint32_t bits[3];
};

struct SpatialHash
{
	HashItem* hkGeometryProcessing_HashTable_insert_4(const HashItem& a_item);

	Bucket* buckets;      // 00
	uint32_t numBuckets;  // 08
	uint32_t unk0C;       // 0C
	int32_t count;        // 10
};

HashItem* SpatialHash::hkGeometryProcessing_HashTable_insert_4(const HashItem& a_item)
{
	PositionKey key;
	key.f[0] = a_item.position[0];
	key.f[1] = a_item.position[1];
	key.f[2] = a_item.position[2];
	++count;
	uint32_t hash = (key.bits[0] * 0x402E2F4B) ^ (key.bits[1] * 0x4037BAD5) ^ (key.bits[2] * 0x728EEBF3);
	Bucket* bucket = &buckets[static_cast<int32_t>(hash % numBuckets)];
	if (bucket->size == (bucket->capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, sizeof(HashItem));
	bucket->ExpandOne() = a_item;
	return &bucket->data[bucket->size - 1];
}
}   // namespace f4m_14196f540

// @f4 0x14196f600
// hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::insert   hkgeometryprocessing.inl:57
namespace f4m_14196f610 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls_14196f610 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Entry_14196f610 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Bucket_14196f610 {
    Entry_14196f610* data;
    uint32_t count;
    uint32_t flags;
};

extern "C" Entry_14196f610* hkGeometryProcessing_HashTable_insert_5(Cls_14196f610* self, uint32_t key, Entry_14196f610* value)
{
    ++self->unk10;
    uint32_t idx = key % self->unk08;
    int64_t off = static_cast<int64_t>(static_cast<int32_t>(idx)) * 16;
    Bucket_14196f610* bucket = reinterpret_cast<Bucket_14196f610*>(
        static_cast<uint8_t*>(self->unk00) + off);
    uint32_t masked = bucket->flags & 0x3FFFFFFF;
    if (bucket->count == masked) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 0x10);
    }
    int32_t n = static_cast<int32_t>(bucket->count);
    Entry_14196f610* slot = reinterpret_cast<Entry_14196f610*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(n) * 16);
    bucket->count = static_cast<uint32_t>(n + 1);
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    int32_t last = static_cast<int32_t>(bucket->count) - 1;
    return reinterpret_cast<Entry_14196f610*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(last) * 16);
}
}   // namespace f4m_14196f610

// @f4 0x14196f6e0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:1517
namespace f4m_14196f6f0 {
struct Arg3;
struct Arg2;

struct Arg3
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void hkgpTriangulatorType_insertEdge(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char, unsigned __int64);

unsigned __int64 hkgpTriangulatorType_insertEdge_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3, unsigned char auiArg4, unsigned __int64 auiArg5)
{
	hkgpTriangulatorType_insertEdge(auiArg0, auiArg1, apArg2->u10, apArg2->u14, apArg3->u10, apArg3->u14, (unsigned char)((unsigned char)auiArg4), auiArg5);
	return auiArg1;
}
}   // namespace f4m_14196f6f0

// @f4 0x14196f730
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:1505
namespace f4m_14196f740 {
struct QueryResult;
struct QueryOptions;

struct GridPosition
{
    struct Coordinates
    {
        int32_t x;
        int32_t y;
    };

    static const size_t CoordinatesOffset = 0x10;

    const Coordinates& GetCoordinates() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const Coordinates*>(storage + CoordinatesOffset);
    }
};

struct GridQuery
{
    QueryResult* hkgpTriangulatorType_insertEdge_3(QueryResult* result, const GridPosition* start,
                              const GridPosition* destination, bool allowPartial,
                              const QueryOptions* options);
};

void hkgpTriangulatorType_insertEdge(GridQuery* query, QueryResult* result, int32_t startX, int32_t startY,
                   int32_t destinationX, int32_t destinationY, bool allowPartial,
                   const QueryOptions* options);

QueryResult* GridQuery::hkgpTriangulatorType_insertEdge_3(QueryResult* result, const GridPosition* start,
                                     const GridPosition* destination, bool allowPartial,
                                     const QueryOptions* options)
{
    hkgpTriangulatorType_insertEdge(this, result, start->GetCoordinates().x, start->GetCoordinates().y,
                  destination->GetCoordinates().x, destination->GetCoordinates().y,
                  allowPartial, options);
    return result;
}
}   // namespace f4m_14196f740

// @f4 0x141970d10
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:1308
namespace f4m_141970d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
};

void hkgpTriangulatorType_insertVertex(void*, void*, int, int, unsigned char, void*, unsigned char);
void hkgpTriangulatorType_locateVertex(void*, void*, int, int);

void* hkgpTriangulatorType_insertVertex_2(void* apArg1, void* apArg2, Object* apArg3, unsigned char apArg4)
{
    unsigned char tmp[32];
    int value2 = apArg3->m10;
    int value = apArg3->m14;
    hkgpTriangulatorType_locateVertex(apArg1, tmp, apArg3->m10, apArg3->m14);
    hkgpTriangulatorType_insertVertex(apArg1, apArg2, value2, value, apArg4, tmp, 0);
    return apArg2;
}
}   // namespace f4m_141970d20

// @f4 0x141970d90
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:1300
namespace f4m_141970da0 {
// The scratch block the first helper fills.  src: reasoned name
struct TempBlock
{
    uint8_t m_auField[0x20];
};

extern "C" void hkgpTriangulatorType_locateVertex(void* self, TempBlock* pTemp);
extern "C" void hkgpTriangulatorType_insertVertex(void* self, void* pArg2, uint32_t uiArg3, uint32_t uiArg4,
                              uint8_t ucArg5, TempBlock* pTemp, uint8_t ucArg7);

// Prepares the scratch block and forwards the request.  src: reasoned name
void* hkgpTriangulatorType_insertVertex_3(void* self, void* pArg2, uint32_t uiArg3, uint32_t uiArg4, uint8_t ucArg5)
{
    TempBlock temp;
    hkgpTriangulatorType_locateVertex(self, &temp);
    hkgpTriangulatorType_insertVertex(self, pArg2, uiArg3, uiArg4, ucArg5, &temp, 0);

    return pArg2;
}
}   // namespace f4m_141970da0

// @f4 0x141972290
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:336
namespace f4m_1419722a0 {
// hkgpTriangulatorType<...>::isConform(const Edge&)
// src: PC_PDB_2019 0x1419722a0 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorConformPredicate<1>; hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle and Edge and their compare / isConstrained members; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (isConform, notInCircle)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, Topology/hkgpTopology.h,
//      Topology/hkgpTopology.inl, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE master() const
        {
            if (isMaster())
                return (EDGE(m_triangle, m_index));
            else
                return (link());
        }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline bool isNaked() const { return (!link().isValid()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

// The triangulator's in-circle (Delaunay) conformity test of a triangle a, b, c against a point p.
template <int Mode>
struct hkgpTriangulatorConformPredicate
{
    template <typename Triangulator, typename MeshVertex>
    static __forceinline hkBool32 isConform(Triangulator*, const MeshVertex* a, const MeshVertex* b, const MeshVertex* c,
                                            const MeshVertex* p)
    {
        return Triangulator::notInCircle(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y, p->m_x, p->m_y);
    }
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef hkInt64 tBigInt;
    // The conformity predicate this instance uses (the game's code inlines the <1> instance's test here).
    typedef hkgpTriangulatorConformPredicate<1> ConformPredicate;

    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        __forceinline Edge(hkgpTopology::Uid uid) : tBase(uid) {}

        // The constraint bit of the edge's master: the master's triangle keeps one constraint bit per edge index.
        hkBool32 isConstrained() const
        {
            const Edge e(tBase::master());
            return (e.triangle()->m_constraints & (1 << e.index()));
        }

    };

    static __forceinline hkBool32 notInCircle(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy,
                                              hkInt32 dx, hkInt32 dy)
    {
        ax -= dx;
        ay -= dy;
        bx -= dx;
        by -= dy;
        cx -= dx;
        cy -= dy;
        const tBigInt d0 = (tBigInt)(ax * by - bx * ay);
        const tBigInt d1 = (tBigInt)(bx * cy - cx * by);
        const tBigInt d2 = (tBigInt)(cx * ay - ax * cy);
        const tBigInt l0 = (tBigInt)(ax * ax + ay * ay);
        const tBigInt l1 = (tBigInt)(bx * bx + by * by);
        const tBigInt l2 = (tBigInt)(cx * cx + cy * cy);
        return (hkBool32)(((l0 * d1 + l1 * d2 + l2 * d0) * (tBigInt)ORIENTATION) >= 0);
    }

    static __forceinline hkBool32 isConform(const Vertex* a, const Vertex* b, const Vertex* c, const Vertex* p)
    {
        return ConformPredicate::isConform((hkgpTriangulatorType*)0, a, b, c, p);
    }

    static hkBool32 isConform(const Edge& edge);
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // Orders vertices by x, then by y.
    int compare(const Vertex& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// An edge conforms when it has no linked triangle, is constrained, or its two triangles pass the conformity predicate (the apex of the
// edge's triangle, its start and end, against the apex of the linked triangle).
template <>
hkBool32 TriangulatorType::isConform(const Edge& edge)
{
    return (edge.isNaked() || edge.isConstrained() || isConform(edge.apex(), edge.start(), edge.end(), edge.link().apex()));
}
}   // namespace f4m_1419722a0

// @f4 0x141972400
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:231
namespace f4m_141972410 {
// hkgpTriangulatorType<...>::isConform(const Vertex*, const Vertex*, const Vertex*, const Vertex*)
// src: PC_PDB_2019 0x141972410 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorConformPredicate<1>; hkgpTriangulatorBase and its VertexBase, TriangleBase,
//      DefaultEdgeData, SparseEdgeDataPolicy; hkgpTriangulatorType with its nested Vertex; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (isConform, notInCircle)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl,
//      AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
    };
};

// The triangulator's in-circle (Delaunay) conformity test of a triangle a, b, c against a point p.
template <int Mode>
struct hkgpTriangulatorConformPredicate
{
    template <typename Triangulator, typename MeshVertex>
    static __forceinline hkBool32 isConform(Triangulator*, const MeshVertex* a, const MeshVertex* b, const MeshVertex* c,
                              const MeshVertex* p)
    {
        return Triangulator::notInCircle(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y, p->m_x, p->m_y);
    }
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef hkInt64 tBigInt;
    // The conformity predicate this instance uses (the game's code inlines the <1> instance's test here).
    typedef hkgpTriangulatorConformPredicate<1> ConformPredicate;

    struct Vertex;

    static __forceinline hkBool32 notInCircle(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy,
                                              hkInt32 dx, hkInt32 dy)
    {
        ax -= dx;
        ay -= dy;
        bx -= dx;
        by -= dy;
        cx -= dx;
        cy -= dy;
        const tBigInt d0 = (tBigInt)(ax * by - bx * ay);
        const tBigInt d1 = (tBigInt)(bx * cy - cx * by);
        const tBigInt d2 = (tBigInt)(cx * ay - ax * cy);
        const tBigInt l0 = (tBigInt)(ax * ax + ay * ay);
        const tBigInt l1 = (tBigInt)(bx * bx + by * by);
        const tBigInt l2 = (tBigInt)(cx * cx + cy * cy);
        return (hkBool32)(((l0 * d1 + l1 * d2 + l2 * d0) * (tBigInt)ORIENTATION) >= 0);
    }

    static hkBool32 isConform(const Vertex* a, const Vertex* b, const Vertex* c, const Vertex* p);
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// a, b, c conform against p when the triangulator's conformity predicate says so (here the in-circle test).
template <>
hkBool32 TriangulatorType::isConform(const Vertex* a, const Vertex* b, const Vertex* c, const Vertex* p)
{
    return ConformPredicate::isConform((hkgpTriangulatorType*)0, a, b, c, p);
}
}   // namespace f4m_141972410

// @f4 0x1419727b0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:975
namespace f4m_1419727c0 {
// src: PC_PDB_2019 0x1419727c0

struct hkgpTriangulatorBase
{
    struct VertexBase { };
    struct TriangleBase { };

    template <typename ALLOCATOR>
    struct DefaultEdgeData { };

    template <typename EDGE_DATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy { };
};

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
class hkgpTriangulatorType
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    Edge locateExistingVertex( Edge const& root, Vertex const* v0 ) const;
    Edge locateExistingEdge( Edge const& root, Vertex const* v0, Vertex const* v1 ) const;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator,
                             hkgpTriangulatorBase::VertexBase,
                             hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<
                                 hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                 hkContainerHeapAllocator>,
                             -1, 4, 15, 0> Triangulator;

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
struct hkgpTriangulatorType<ALLOCATOR, VERTEX, TRIANGLE, EDGE_DATA, EDGE_DATA_POLICY, N, A, B, C>::Vertex
{
    char m_pad[0x10];
    int m_x;
    int m_y;
    unsigned __int64 m_data;
};

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
struct hkgpTriangulatorType<ALLOCATOR, VERTEX, TRIANGLE, EDGE_DATA, EDGE_DATA_POLICY, N, A, B, C>::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
struct hkgpTriangulatorType<ALLOCATOR, VERTEX, TRIANGLE, EDGE_DATA, EDGE_DATA_POLICY, N, A, B, C>::Edge
{
    Triangle* m_triangle;
    int m_index;

    Edge() { }
    Edge( Triangle* t, int i ) : m_triangle( t ), m_index( i ) { }

    Triangle* triangle() const { return m_triangle; }
    int index() const { return m_index; }
    int ip1mod3() const { return ( 9 >> ( m_index + m_index ) ) & 3; }
};

Triangulator::Edge Triangulator::locateExistingEdge( Edge const& root, Vertex const* v0, Vertex const* v1 ) const
{
    Edge edge = root;
    edge = locateExistingVertex( edge, v0 );

    if ( edge.triangle()->m_vertices[edge.ip1mod3()] == v1 )
        return edge;

    Vertex* vertex = edge.triangle()->m_vertices[edge.index()];
    if ( vertex->m_x == 0 || vertex->m_x == 0x7fff || vertex->m_y == 0 || vertex->m_y == 0x7fff )
    {
        while ( edge.triangle()->m_links[edge.index()] & ~3ull )
        {
            unsigned __int64 link = edge.triangle()->m_links[edge.index()];
            int slot = (int)( link & 3 );
            edge.m_triangle = (Triangle*)( link & ~3ull );
            edge.m_index = slot;
            edge.m_index = ( 9 >> ( edge.m_index + edge.m_index ) ) & 3;
        }
    }

    for ( ;; )
    {
        int cur = edge.m_index;
        Triangle* tri = edge.m_triangle;
        if ( tri->m_vertices[( 9 >> ( cur + cur ) ) & 3] == v1 ) break;
        int next = ( 0x12 >> ( cur + cur ) ) & 3;
        edge.m_index = next;
        unsigned __int64 link = edge.triangle()->m_links[edge.index()];
        int slot = (int)( link & 3 );
        edge.m_triangle = (Triangle*)( link & ~3ull );
        edge.m_index = slot;
        edge.m_index = ( 9 >> ( slot + slot ) ) & 3;
        edge.m_index = slot;
    }
    return edge;
}
}   // namespace f4m_1419727c0

// @f4 0x141973620
// hkgpTopology::Edge<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkg   hkgptopology.h:147
namespace f4m_141973630 {
// src: PC_PDB_2019 0x141973630

struct Vertex_141973630
{
    char pad00[0x10];
    int m_x;   // 0x10
    int m_y;   // 0x14

    int compare(const Vertex_141973630& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }
};

struct Triangle_141973630
{
    char pad00[0x10];
    Vertex_141973630* m_vertices[3];   // 0x10
    uintptr_t m_links[3];              // 0x28

    Vertex_141973630* vertex(int i) const { return m_vertices[i]; }
    unsigned ip1mod3(unsigned i) const { return (0x09 >> (i << 1)) & 3; }
    uintptr_t link(int i) const { return m_links[i]; }
};

struct Edge_141973630
{
    Triangle_141973630* m_triangle;   // 0x00
    int m_index;                      // 0x08

    Edge_141973630(Triangle_141973630* t, int i) : m_triangle(t), m_index(i) {}
    Edge_141973630(uintptr_t uid) : m_triangle(nullptr), m_index(0)
    {
        m_index = (int)(uid & 3);
        uintptr_t cleared = uid & ~(uintptr_t)3;
        m_triangle = *(Triangle_141973630**)&cleared;
    }

    Triangle_141973630* triangle() const { return m_triangle; }
    bool isValid() const { return triangle() != nullptr; }
    Edge_141973630 link() const { return Edge_141973630(m_triangle->link(m_index)); }
    Vertex_141973630& start() const { return *m_triangle->vertex(m_index); }
    Vertex_141973630& end() const { return *m_triangle->vertex((int)m_triangle->ip1mod3((unsigned)m_index)); }
    bool isNaked() const { return !link().isValid(); }
    bool isOrdered() const
    {
        int c = start().compare(end());
        if (c < 0) return true;
        if (c > 0) return false;
        return true;
    }
    bool isMaster() const { return isOrdered() || isNaked(); }

    Edge_141973630 master() const;
};

Edge_141973630 Edge_141973630::master() const
{
    if (isMaster()) return Edge_141973630(m_triangle, m_index);
    return link();
}
}   // namespace f4m_141973630

// @f4 0x141973730
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:469
namespace f4m_141973740 {
// hkgpTriangulatorType<...>::newTriangle(Vertex*, Vertex*, Vertex*)
// src: PC_PDB_2019 0x141973740 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex and Triangle, its m_mesh and m_roots; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (newTriangle,
//      newTriangleNoRoot, setRoot, rootIndex)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions,
//      hkgpAbstractMesh)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (PoolAllocator)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl,
//      AbstractMesh/hkgpAbstractMesh.h, hkGeometryProcessing.h (every line used here reads the same in both SDKs)

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        T* allocate();

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;
        typedef const VERTEX& vParm;

        __forceinline void setVertices(vParm a, vParm b, vParm c) { m_vertices[0] = a; m_vertices[1] = b; m_vertices[2] = c; }
        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef MeshAlloc Allocator;
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    // The root grid's bit counts for this instance (16 x 16 roots over 15-bit coordinates), as the game's code uses them;
    // the class header that defines them is not shipped.
    enum
    {
        cfgRoots = 4,
        cfgRootShift = 11
    };

    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    static __forceinline int rootIndex(int x, int y)
    {
        x >>= cfgRootShift;
        y >>= cfgRootShift;
        return ((y << cfgRoots) + x);
    }

    __forceinline void setRoot(Triangle* t)
    {
        const Vertex* const* v = &t->vertex(0);
        const hkInt32 cx = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
        const hkInt32 cy = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
        m_roots[rootIndex(cx, cy)] = t;
        t->m_root = 1;
    }

    __forceinline Triangle* newTriangleNoRoot(Vertex* a, Vertex* b, Vertex* c)
    {
        Triangle* t = m_mesh.m_triangles.allocate();
        if (t)
        {
            t->setVertices(a, b, c);
            t->m_constraints = 0;
            t->m_root = 0;
            t->m_marker = 0;
            t->m_region = 0;
            t->m_sets = 0;
        }
        return (t);
    }

    Triangle* newTriangle(Vertex* a, Vertex* b, Vertex* c);

    hkgpAbstractMesh<Edge, Vertex, Triangle, ContainerAlloc> m_mesh;
    unsigned char unknown050[0x420];
    Triangle* m_roots[256];
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// A new triangle a, b, c from the mesh's triangle list, cleared, and made the root of its grid cell.
template <>
TriangulatorType::Triangle* TriangulatorType::newTriangle(Vertex* a, Vertex* b, Vertex* c)
{
    Triangle* t = newTriangleNoRoot(a, b, c);
    if (t) setRoot(t);
    return (t);
}
}   // namespace f4m_141973740

// @f4 0x1419737e0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:453
namespace f4m_1419737f0 {
// Layouts this function needs; include/ does not declare these types yet. Field names are
// offsets, not meanings: this function only writes the fields named here.

struct Owner {
    char unknown_00[0x38];
    char field_38;   // the sub-object the called function takes; only its address is used here
};

// The record the called function returns. The entry is dropped when it returns null.
#pragma pack(push, 1)
struct EntryNode {
    char unknown_00[0x10];
    void* field_10;
    void* field_18;
    void* field_20;
    char unknown_28[0x1a];
    unsigned short field_42;
    unsigned short field_44;
};
#pragma pack(pop)

extern EntryNode* hkgpAbstractMeshDefinitions_List_allocate_6(void* container, void* value10, void* value18, void* value20);

void hkgpTriangulatorType_newTriangleNoRoot(Owner* self, void* value10, void* value18, void* value20)
{
    EntryNode* node = hkgpAbstractMeshDefinitions_List_allocate_6(&self->field_38, value10, value18, value20);

    if (node != 0) {
        node->field_10 = value10;
        node->field_18 = value18;
        node->field_42 = 0;
        node->field_44 = 0;
        node->field_20 = value20;
    }
}
}   // namespace f4m_1419737f0

// @f4 0x141973830
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:431
namespace f4m_141973840 {
struct hkContainerHeapAllocator;
struct hkgpTriangulatorBase;
struct hkgpTriangulatorBase__TriangleBase;
struct hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_;
struct hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_;

template <typename A, typename V, typename T, typename E, typename P, int I, int J, int K, int L>
struct hkgpTriangulatorType;

struct hkgpTriangulatorBase__VertexBase
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0> Triangulator141973840;

struct TriangulatorVertex141973840
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

struct VertexList141973840
{
    unsigned char pad00[0x20];
};

extern "C" TriangulatorVertex141973840* hkgpAbstractMeshDefinitions_List_allocate_4(VertexList141973840* list);

template <>
struct hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0>
{
    typedef TriangulatorVertex141973840 Vertex;

    Vertex* newVertex(int x, int y, unsigned int constraint);
};

// src: PC_PDB_2019 0x141973840
Triangulator141973840::Vertex* Triangulator141973840::newVertex(int x, int y, unsigned int constraint)
{
    Vertex* vertex = hkgpAbstractMeshDefinitions_List_allocate_4((VertexList141973840*)((unsigned char*)this + 0x20));
    if (vertex)
    {
        unsigned int value = constraint;
        vertex->x = x;
        vertex->y = y;
        unsigned int low = value & 1;
        unsigned __int64 wide = low;
        unsigned __int64 shifted = wide;
        unsigned __int64 masked = wide;
        shifted >>= 2;
        masked &= 3;
        shifted = ~shifted;
        shifted <<= 2;
        vertex->flags = masked | shifted;
    }
    return vertex;
}
}   // namespace f4m_141973840

// @f4 0x141973b80
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:170
namespace f4m_141973b90 {
// src: Havok 2014 SDK Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:169-182 (notInCircle); minimal class shell, names per PDB
struct hkContainerHeapAllocator;
template<class T0, class T1, class T2, class T3, class T4, int V5, int V6, int V7, int V8> class hkgpTriangulatorType;
class hkgpTriangulatorBase
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData { };
    template<class T0, class T1> struct SparseEdgeDataPolicy { };
};
template<> class hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0>
{
public:
    static unsigned int notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy);
};
typedef hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> hkgpTri;

unsigned int hkgpTri::notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy)
{
    ax -= dx; ay -= dy;
    bx -= dx; by -= dy;
    cx -= dx; cy -= dy;
    const __int64 d0 = (__int64)(ax * by - bx * ay);
    const __int64 d1 = (__int64)(bx * cy - cx * by);
    const __int64 d2 = (__int64)(cx * ay - ax * cy);
    const __int64 l0 = (__int64)(ax * ax + ay * ay);
    const __int64 l1 = (__int64)(bx * bx + by * by);
    const __int64 l2 = (__int64)(cx * cx + cy * cy);
    return (unsigned int)(((l0 * d1 + l1 * d2 + l2 * d0) * (__int64)(-1)) >= 0);
}
}   // namespace f4m_141973b90

// @f4 0x141973cd0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:137
namespace f4m_141973ce0 {
// hkgpTriangulatorType<...>::orientation(const Edge&, int, int)
// src: PC_PDB_2019 0x141973ce0 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle and Edge; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (the orientation bodies)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology::Edge)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, Topology/hkgpTopology.h,
//      Topology/hkgpTopology.inl, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    typedef hkUlong Uid;

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef hkInt32 tExtInt;

    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
    };

    static __forceinline tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return (tExtInt(ORIENTATION) * (bby * ccx - bbx * ccy));
    }

    static __forceinline tExtInt orientation(const Vertex* a, const Vertex* b, hkInt32 x, hkInt32 y)
    {
        return (orientation(a->m_x, a->m_y, b->m_x, b->m_y, x, y));
    }

    static tExtInt orientation(const Edge& e, hkInt32 x, hkInt32 y);
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// The orientation of the point (x, y) against the edge e: the orientation of the edge's start, its end and the point.
template <>
TriangulatorType::tExtInt TriangulatorType::orientation(const Edge& e, hkInt32 x, hkInt32 y)
{
    return (orientation(e.start(), e.end(), x, y));
}
}   // namespace f4m_141973ce0

// @f4 0x141974570
// NearestFeaturePolicy::processLeaf   hkgpmesh.cpp:102
namespace f4m_141974580 {
// NearestFeaturePolicy::processLeaf (hkgpMesh.cpp): nearest-triangle query policy for the mesh's dynamic tree.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b,
                                                            const hkVector4f& c, hkVector4f& projection,
                                                            hkVector4f* barycentric);
};

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct NearestFeaturePolicy
{
    hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                         const hkVector4f& point, hkSimdFloat32& distanceSquared);

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

// src: PC_PDB_2019 0x141974580
hkUint32 NearestFeaturePolicy::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                           const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
    return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
}
}   // namespace f4m_141974580

// @f4 0x1419746f0
// hkgpMeshInternals::SimpleCollector::processLeaf   hkgpmesh.cpp:195
namespace f4m_141974700 {
// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkcdDynamicTree {

struct DynamicStoragePtr {};

// CodecRawUlong node: a leaf keeps its user data where an internal node keeps its second child.
struct Node {
    hkVector4f m_aabbMin;
    hkVector4f m_aabbMax;
    hkUlong m_parent;
    hkUlong m_firstChild;
    void* m_leafData;
};

template <typename Storage>
struct Tree {
    struct NodeContext {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const Node* m_node;
        uint32_t m_index;
    };
};

}  // namespace hkcdDynamicTree

namespace hkgpMeshInternals {

struct SimpleCollector {
    hkArrayBase<void*> m_triangles;

    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974700
unsigned int SimpleCollector::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_triangles._pushBack(hkContainerHeapAllocator_s_alloc, leaf.m_node->m_leafData);
    return 1;
}

}  // namespace hkgpMeshInternals
}   // namespace f4m_141974700

// @f4 0x141974750
// hkgpMeshInternals::TriangleOverlap::processLeaf   hkgpmesh.cpp:207
namespace f4m_141974760 {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

namespace hkgpMeshInternals {
struct TriangleOverlap
{
    unsigned int m_found;
    unsigned int pad[3];
    hkVector4f m_vertices[3];
    unsigned int processLeaf(const NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974760
unsigned int TriangleOverlap::processLeaf(const NodeContext& leaf)
{
    const Triangle* t = leaf.m_node->tri;
    hkVector4f v[3];
    v[0] = t->v0->pos;
    v[1] = t->v1->pos;
    v[2] = t->v2->pos;
    m_found |= hkcdIntersectTriangleTriangle(m_vertices, v);
    return m_found == 0;
}
}
}   // namespace f4m_141974760

// @f4 0x1419747b0
// TrianglePairCollector::processLeaves   hkgpmesh.cpp:31
namespace f4m_1419747c0 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

uint32_t TrianglePairCollector_processLeaves(int64_t *argument1,int64_t argument2,int64_t argument3)



{

  uint64_t *destination1;

  

  argument1 = (int64_t *)*argument1;

  if (*(uint32_t *)(argument1 + 1) == (*(uint32_t *)((int64_t)argument1 + 0xc) & 0x3fffffff)) {

    hkArrayUtil_reserveMore((uint64_t)(reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc)),(uint64_t)(argument1),(uint64_t)(0x10));

  }

  destination1 = (uint64_t *)((int64_t)(int)argument1[1] * 0x10 + *argument1);

  *(int *)(argument1 + 1) = (int)argument1[1] + 1;

  *destination1 = *(uint64_t *)(*(int64_t *)(argument2 + 0x20) + 0x30);

  destination1[1] = *(uint64_t *)(*(int64_t *)(argument3 + 0x20) + 0x30);

  return static_cast<uint32_t>(1);

}
}   // namespace f4m_1419747c0

// @f4 0x141974830
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::Dynami   hkcdtreequeriesstacks.inl:64
namespace f4m_141974840 {
struct Heap;
struct EntryArray;
extern Heap hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(Heap* heap, EntryArray* array, int32_t elementSize);

struct Entry
{
    std::aligned_storage<16, 8>::type data;
};

struct EntryArray
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    Entry* hkcdTreeQueriesStacks_Dynamic_push();
};

Entry* EntryArray::hkcdTreeQueriesStacks_Dynamic_push()
{
    if (count == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Entry));

    Entry* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace f4m_141974840

// @f4 0x141974880
// hkArray<hkgpMeshInternals::ConcaveEdgeJob *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141974890 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141974890

// @f4 0x1419748e0
// hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1419748f0 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1419748f0

// @f4 0x141974940
// hkArray<hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141974950 {
// hkArray_pushBack_3: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_3(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_3(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_3(const uint64_t& t);
}   // namespace f4m_141974950

// @f4 0x1419749a0
// hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1419749b0 {
// hkArray_pushBack_4: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_4(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_4(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_4(const uint64_t& t);
}   // namespace f4m_1419749b0

// @f4 0x141974a00
// hkArray<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulat   hkarray.h:345
namespace f4m_141974a10 {
struct Elem_141974a10
{
    uint64_t q[2];
};

inline void* operator new(size_t, void* p) throw() { return p; }

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

struct hkArray_141974a10
{
    Elem_141974a10* data;           // 0x00
    int size;                       // 0x08
    int capacityAndFlags;           // 0x0C

    void hkArray_pushBack_5(const Elem_141974a10* value);
};

void hkArray_141974a10::hkArray_pushBack_5(const Elem_141974a10* value)
{
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x10);
    new (&data[size]) Elem_141974a10(*value);
    ++size;
}
}   // namespace f4m_141974a10

// @f4 0x141974a60
// hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141974a70 {
struct PairEntry
{
    void* object;
    void* associatedObject;
};

struct EntryArray
{
    PairEntry* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct HeapAllocator;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(HeapAllocator* allocator, EntryArray* array, uint32_t elementSize);

void hkArray_pushBack_6(EntryArray* array, const PairEntry& entry)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(PairEntry));
    new (array->entries + array->size) PairEntry(entry);
    ++array->size;
}
}   // namespace f4m_141974a70

// @f4 0x141974ac0
// hkArray<hkgpMeshInternals::Segment,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141974ad0 {
namespace hkgpMeshInternals {

__declspec(align(16)) struct Segment
{
    unsigned char m_vertices[32];
    unsigned char m_normals[32];
    unsigned char m_offsets[32];
    unsigned char m_offsetsValues[32];
    bool m_valid[2];
    bool m_planar;
    int m_depth;
};

}

class hkMemoryAllocator { };

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

extern "C" { extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; }

struct hkArrayBaseSeg
{
    hkgpMeshInternals::Segment* m_data;
    int m_size;
    int m_capacity;
};

// src: PC_PDB_2019 0x141974ad0
void hkArrayPushBack(hkArrayBaseSeg* arr, hkgpMeshInternals::Segment const& e)
{
    int capacity = arr->m_capacity & 0x3fffffff;
    if (arr->m_size == capacity)
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, arr, 144);
    }

    hkgpMeshInternals::Segment* dest = arr->m_data + arr->m_size;
    if (dest)
    {
        *dest = e;
    }
    arr->m_size++;
}
}   // namespace f4m_141974ad0

// @f4 0x141974c80
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkC   hkgpabstractmesh.inl:66
namespace f4m_141974c90 {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x1020-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct FUN_141974c90_Block
{
    char cStorage[0x1008];                // 000
    FUN_141974c90_Block* pPrev;          // 1008
    FUN_141974c90_Block* pNext;          // 1010
    int iUseCount;                       // 1018
    int iPad101C;                        // 101C
};

struct FUN_141974c90_Element
{
    FUN_141974c90_Element* pNext;        // 00
    FUN_141974c90_Element* pPrev;        // 08
    char cData[0x60];                    // 10
    FUN_141974c90_Block* pBlock;         // 70
};

struct FUN_141974c90_Owner
{
    FUN_141974c90_Block* pBlocks;        // 00
    FUN_141974c90_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release(FUN_141974c90_Element* apElement);
};

void FUN_141974c90_Owner::hkgpAbstractMeshDefinitions_List_release(FUN_141974c90_Element* apElement)
{
    FUN_141974c90_Element* pNext = apElement->pNext;
    FUN_141974c90_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    FUN_141974c90_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(FUN_141974c90_Block));
    }
}
}   // namespace f4m_141974c90

// @f4 0x141974d00
// hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHea   hkgpabstractmesh.inl:66
namespace f4m_141974d10 {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x620-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct FUN_141974d10_Block
{
    char cStorage[0x608];                // 000
    FUN_141974d10_Block* pPrev;          // 608
    FUN_141974d10_Block* pNext;          // 610
    int iUseCount;                       // 618
    int iPad61C;                         // 61C
};

struct FUN_141974d10_Element
{
    FUN_141974d10_Element* pNext;        // 00
    FUN_141974d10_Element* pPrev;        // 08
    char cData[0x10];                    // 10
    FUN_141974d10_Block* pBlock;         // 20
};

struct FUN_141974d10_Owner
{
    FUN_141974d10_Block* pBlocks;        // 00
    FUN_141974d10_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release_2(FUN_141974d10_Element* apElement);
};

void FUN_141974d10_Owner::hkgpAbstractMeshDefinitions_List_release_2(FUN_141974d10_Element* apElement)
{
    FUN_141974d10_Element* pNext = apElement->pNext;
    FUN_141974d10_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    FUN_141974d10_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(FUN_141974d10_Block));
    }
}
}   // namespace f4m_141974d10

// @f4 0x141974d80
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkCon   hkgpabstractmesh.inl:66
namespace f4m_141974d90 {
struct Group {
    uint8_t body[0xe08];
    Group* prev;
    Group* next;
    int32_t count;
};

struct Node {
    Node* prev;
    Node* next;
    uint8_t body[0x50];
    Group* group;
};

struct Allocator {
    void** vtable;
};

struct List {
    Group* head;
    Node* tail;
    int32_t count;
    void Remove(Node* n);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

typedef void (*FreeFn)(Allocator*, Group*, uint32_t);

void List::Remove(Node* n)
{
    Node* p = n->prev;
    Node* nx = n->next;
    if (p) {
        p->next = nx;
    }
    if (nx) {
        nx->prev = p;
    } else {
        tail = p;
    }
    --count;
    Group* g = n->group;
    if (--g->count == 0) {
        Group* gp = g->prev;
        Group* gn = g->next;
        if (gp) {
            gp->next = gn;
        } else {
            head = gn;
        }
        if (g->next) {
            g->next->prev = g->prev;
        }
        ((FreeFn)hkContainerHeapAllocator_s_alloc.vtable[2])(&hkContainerHeapAllocator_s_alloc, g, 0xe20);
    }
}
}   // namespace f4m_141974d90

// @f4 0x141974e00
// hkGeometryProcessing::PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,32,hkContainerHeapAllocator>::release   hkgeometryprocessing.inl:169
namespace f4m_141974e10 {
// The registry node owning a pool entry: doubly linked and reference counted.  src: reasoned name
struct PoolOwner {
    uint8_t pad000[0x608];
    PoolOwner* prev;    // 0x608
    PoolOwner* next;    // 0x610
    uint32_t refCount;  // 0x618
};

// A pool entry: the data block, the size/flags word, and the owning registry node.
// The size/flags word and the registry pointer are shared with the pool's readers.
// src: reasoned name
struct PoolEntry {
    void* data;                     // 0x00
    uint32_t field08;               // 0x08
    volatile int32_t sizeFlags;     // 0x0c
    uint8_t pad010[0x10];
    PoolOwner* volatile owner;      // 0x20
};

// The block allocator's virtual table.  src: reasoned name
struct AllocatorVTable {
    void* pad000[0x10 / 8];
    void (*releaseNode)(void* allocator, void* node, uint32_t size);  // 0x10
    void* pad018;
    void (*releaseBlock)(void* allocator, void* block, uint32_t size);  // 0x20
};

struct Allocator {
    AllocatorVTable* vtable;  // 0x00
};
extern "C" Allocator hkContainerHeapAllocator_s_alloc;

// Releases the entry's data block and unlinks and frees the owning registry node when
// this was its last entry.  src: reasoned name
void hkGeometryProcessing_PoolAllocator_release(PoolOwner** head, PoolEntry* entry)
{
    if (entry == NULL)
        return;

    int32_t sizeFlags = entry->sizeFlags;
    entry->field08 = 0;
    if (sizeFlags >= 0)
        hkContainerHeapAllocator_s_alloc.vtable->releaseBlock(&hkContainerHeapAllocator_s_alloc, entry->data,
                                           (uint32_t)(sizeFlags & 0x3fffffff) * 8);

    entry->data = NULL;
    entry->sizeFlags = 0x80000000;

    PoolOwner* owner = entry->owner;
    if (--owner->refCount == 0) {
        if (owner->prev != NULL)
            owner->prev->next = owner->next;
        else
            *head = owner->next;
        if (owner->next != NULL)
            owner->next->prev = owner->prev;
        hkContainerHeapAllocator_s_alloc.vtable->releaseNode(&hkContainerHeapAllocator_s_alloc, owner, 0x620);
    }
}
}   // namespace f4m_141974e10

// @f4 0x141975260
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.h:149
namespace f4m_141975270 {
// src: PC_PDB_2019 0x141975270
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp

struct EdgeDataBox {
    void* m_vertices[2];
    unsigned long long m_hash;
    void* m_data;
    bool operator==(EdgeDataBox const& o) const {
        return m_vertices[0] == o.m_vertices[0] && m_vertices[1] == o.m_vertices[1];
    }
};

struct Table {
    hkArray< hkArray<EdgeDataBox, hkContainerHeapAllocator>, hkContainerHeapAllocator > m_buckets;
    int m_numItems;
};

void hkGeometryProcessing_HashTable_remove(Table* t, EdgeDataBox const& value) {
    unsigned long long hash = value.m_hash;
    --t->m_numItems;
    int idx = (unsigned int)hash % t->m_buckets.getSize();
    hkArray<EdgeDataBox, hkContainerHeapAllocator>& bucket = t->m_buckets[idx];
    if (bucket.indexOf(value) >= 0)
        bucket.removeAt(bucket.indexOf(value));
}
}   // namespace f4m_141975270

// @f4 0x141975360
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.inl:66
namespace f4m_141975370 {
// src: PC_PDB_2019 0x141975370
struct hkgpTriangulatorBase
{
    template <typename Allocator> struct DefaultEdgeData;

    template <typename Data, typename Allocator>
    struct SparseEdgeDataPolicy
    {
        struct EdgeDataBox
        {
            void* m_vertices[2];
            hkUint64 m_hash;
            Data* m_data;

            bool operator==(const EdgeDataBox& other) const
            {
                return m_vertices[0] == other.m_vertices[0] &&
                       m_vertices[1] == other.m_vertices[1];
            }
        };
    };
};

// src: Havok 2014.1.0 SDK
struct hkGeometryProcessing
{
    template <typename Value, typename Allocator>
    class HashTable
    {
    public:
        void remove(int hash, const Value& value);

    private:
        hkArray<Value, Allocator>& lookupBucket(int hash)
        {
            return m_buckets[static_cast<unsigned>(hash) % m_buckets.getSize()];
        }

        hkArray<hkArray<Value, Allocator>, Allocator> m_buckets;
        int m_numItems;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData, hkContainerHeapAllocator>::EdgeDataBox EdgeDataBox;

// src: Havok 2014.1.0 SDK
// src: PC_PDB_2019 0x141975370
template <>
void hkGeometryProcessing::HashTable<EdgeDataBox, hkContainerHeapAllocator>::remove(int hash, const EdgeDataBox& value)
{
    --m_numItems;
    hkArray<EdgeDataBox, hkContainerHeapAllocator>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index >= 0)
        values.removeAt(values.indexOf(value));
}
}   // namespace f4m_141975370

// @f4 0x141975590
// hkArray<unsigned __int64 [2],hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1419755a0 {
// The global allocator used by the array.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

// Resizes the array from the source array.  src: traced callee
extern "C" void hkArrayUtil_reserve(void* out, void* allocator, void* array,
                              int32_t count, int32_t elementSize);

// The source array: the capacity word with its high flag bits at 0x0c.
// src: reasoned name
struct CountArray {
    uint8_t pad00[0x0c];
    uint32_t capacity;  // 0x0c
};

// Grows the destination to the requested size, doubling the source capacity
// when that is larger.  src: reasoned name
void* hkArray_reserve(CountArray* source, void* out, int32_t requested)
{
    int32_t capacity = (int32_t)(source->capacity & 0x3fffffff);
    if (capacity < requested) {
        int32_t doubled = capacity + capacity;
        if (requested < doubled)
            requested = doubled;

        hkArrayUtil_reserve(out, hkContainerHeapAllocator_s_alloc, source, requested, 0x10);
    } else {
        *(int32_t*)out = 0;
    }

    return out;
}
}   // namespace f4m_1419755a0

// @f4 0x1419755f0
// hkArray<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulat   hkarray.h:346
namespace f4m_141975600 {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkArray_reserve_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg3)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg3), 16);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_141975600

// @f4 0x141975650
// hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141975660 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hkgpMeshBase {
public:
    // class key unknown (no RTTI)
    struct Edge {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>::reserve(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkgpMeshBase::Edge));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141975660

// @f4 0x1419756c0
// hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1419756d0 {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkArray_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), arg1, static_cast<uint32_t>(arg3), 8);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_1419756d0

// @f4 0x141975710
// hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHea   hkgpabstractmesh.inl:18
namespace f4m_141975720 {
struct MeshPool
{
    char m_items[0xc08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc;

struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void hkgpAbstractMeshDefinitions_List_reset_3();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::hkgpAbstractMeshDefinitions_List_reset_3()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            hkContainerHeapAllocator_s_alloc.m_vtable->m_blockFree(&hkContainerHeapAllocator_s_alloc, pool, 0xc20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace f4m_141975720

// @f4 0x1419757a0
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkC   hkgpabstractmesh.inl:18
namespace f4m_1419757b0 {
struct Node_1419757b0 {
    char pad[0x1008];
    Node_1419757b0* prev;           // 0x1008
    Node_1419757b0* next;           // 0x1010
};

struct Allocator_1419757b0 {
    virtual void d0();
    virtual void d1();
    virtual void Free(void* block, size_t size);
};

extern Allocator_1419757b0 hkContainerHeapAllocator_s_alloc;

struct List_1419757b0 {
    Node_1419757b0* head;           // 0x00
    void* tail;                     // 0x08
    uint32_t count;                 // 0x10

    void hkgpAbstractMeshDefinitions_List_reset();
};

void List_1419757b0::hkgpAbstractMeshDefinitions_List_reset()
{
    while (head) {
        Node_1419757b0* node = head;
        if (node->prev)
            node->prev->next = node->next;
        else
            head = node->next;
        if (node->next)
            node->next->prev = node->prev;
        Allocator_1419757b0& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(node, 0x1020);
    }
    tail = 0;
    count = 0;
}
}   // namespace f4m_1419757b0

// @f4 0x141975830
// hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHea   hkgpabstractmesh.inl:18
namespace f4m_141975840 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* block, int32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

__forceinline hkMemoryAllocator* GetAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

struct PoolBlock {
    uint8_t unk00[0x608];
    PoolBlock* prev;
    PoolBlock* next;
    uint8_t unk618[8];
};

struct BlockPool {
    void hkgpAbstractMeshDefinitions_List_reset_4();

    PoolBlock* head;
    uint64_t used;
    uint32_t count;
};

// Unlinks and frees every block.
void BlockPool::hkgpAbstractMeshDefinitions_List_reset_4() {
    while (head) {
        PoolBlock* block = head;
        if (block->prev) {
            block->prev->next = block->next;
        } else {
            head = block->next;
        }
        if (block->next) {
            block->next->prev = block->prev;
        }
        GetAllocator()->blockFree(block, sizeof(PoolBlock));
    }
    used = 0;
    count = 0;
}
}   // namespace f4m_141975840

// @f4 0x1419758c0
// hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex,hkgpMeshBase::BaseVertex,hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex,32,hkCon   hkgpabstractmesh.inl:18
namespace f4m_1419758d0 {
// hkGeometryProcessing::PoolAllocator<T,N,A>::Pool: a 0xe20-byte chunk whose
// link pair sits at the tail of the chunk (previous, next). // src: PDB 1.10.155
struct MeshPool
{
    char m_items[0xe08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// hkgpAbstractMeshDefinitions::List<...>: allocator state, current item and
// count of items in use. // src: PDB 1.10.155
struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void hkgpAbstractMeshDefinitions_List_reset_2();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::hkgpAbstractMeshDefinitions_List_reset_2()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            hkContainerHeapAllocator_s_alloc.m_vtable->m_blockFree(&hkContainerHeapAllocator_s_alloc, pool, 0xe20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace f4m_1419758d0

// @f4 0x141975950
// hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::reset   hkgptriangulator.h:162
namespace f4m_141975960 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkGeometryProcessing
{
    template <class T, class Allocator>
    struct HashTable
    {
        void clear()
        {
            for (int i = 0; i < m_buckets.getSize(); ++i)
            {
                m_buckets[i].clear();
            }
            m_numItems = 0;
        }

        hkArrayBase<hkArrayBase<T> > m_buckets;
        int m_numItems;
    };

    template <class T, int N, class Allocator>
    struct PoolAllocator
    {
        struct Page
        {
            uint8_t m_data[0x608];
            Page* m_prev;
            Page* m_next;
            uint64_t m_free;
        };

        Page* m_first;
    };
}

struct hkgpTriangulatorBase
{
    template <class Allocator>
    struct DefaultEdgeData
    {
    };

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox
        {
        };

        void reset();

        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;
    };
};

// src: PC_PDB_2019 0x141975960
template <>
void hkgpTriangulatorBase::SparseEdgeDataPolicy<
    hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
    hkContainerHeapAllocator>::reset()
{
    typedef hkGeometryProcessing::PoolAllocator<
        hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
        32,
        hkContainerHeapAllocator>::Page Page;

    while (m_edgeDataAllocator.m_first)
    {
        Page* p = m_edgeDataAllocator.m_first;
        if (p->m_prev)
        {
            p->m_prev->m_next = p->m_next;
        }
        else
        {
            m_edgeDataAllocator.m_first = p->m_next;
        }
        if (p->m_next)
        {
            p->m_next->m_prev = p->m_prev;
        }
        hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
        alloc.blockFree(p, static_cast<int>(sizeof(Page)));
    }
    if (m_edgeData)
    {
        m_edgeData->clear();
    }
}
}   // namespace f4m_141975960

// @f4 0x141975a00
// hkgpAbstractMesh<hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpT   hkgpabstractmesh.inl:127
namespace f4m_141975a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_3(void*);
void hkgpAbstractMeshDefinitions_List_reset_4(void*);

void hkgpAbstractMesh_reset(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_4(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_3(&apArg1->m28);
}
}   // namespace f4m_141975a10

// @f4 0x141975a20
// hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerHeapAllocator>::reset   hkgpabstractmesh.inl:127
namespace f4m_141975a30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset(void*);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);

void hkgpAbstractMesh_reset_2(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_2(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset(&apArg1->m28);
}
}   // namespace f4m_141975a30

// @f4 0x141975a40
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:490
namespace f4m_141975a50 {
extern void hkgpTriangulatorBase_SparseEdgeDataPolicy_reset(void *);
extern void *hkGeometryProcessing_PoolAllocator_allocateNewPool_3(void *);
extern void *hkgpAbstractMeshDefinitions_List_allocate_6(void *);
struct hkgpTriangulatorBase : hkReferencedObject {
  struct VertexBase;
  struct TriangleBase;
  template <typename Allocator> struct DefaultEdgeData;
  template <typename EdgeData, typename Allocator> struct SparseEdgeDataPolicy;
};

template <class Allocator, class VertexBase, class TriangleBase, class EdgeData,
          class Policy, int A, int B, int C, int D>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
  struct DomainVertex;
  struct VertexPool;
  struct DomainVertex {
    DomainVertex *m_next, *m_prev;
    int m_x, m_y;
    hkUlong m_constraint : 1, m_marker : 1, m_data : 62;
  };
  struct __declspec(align(16)) Item : DomainVertex {
    VertexPool *m_pool;
  };
  struct VertexPool {
    Item m_items[32];
    Item *m_free;
    VertexPool *m_links[2];
    int m_used;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    DomainVertex *m_vertices[3];
    hkUlong m_links[3];
    unsigned short m_edgeData;
    unsigned short m_constraints : 3, m_root : 1, m_marker : 1, m_region : 11;
    unsigned short m_sets;
  };
  struct VertexList {
    VertexPool *m_pool;
    DomainVertex *m_first;
    int m_count;
    __forceinline DomainVertex *newVertex(int x, int y, unsigned constraint) {
      VertexPool *pool = m_pool;
      if (!pool || !pool->m_free)
        pool = static_cast<VertexPool *>(hkGeometryProcessing_PoolAllocator_allocateNewPool_3(this));
      if (pool) {
        Item *v = pool->m_free;
        pool->m_free = static_cast<Item *>(v->m_next);
        v->m_pool = pool;
        ++pool->m_used;
        v->m_prev = 0;
        v->m_next = m_first;
        if (m_first)
          m_first->m_prev = v;
        m_first = v;
        ++m_count;
        v->m_x = x;
        v->m_y = y;
        v->m_constraint = constraint;
        v->m_marker = 0;
        v->m_data = 0;
        v->m_data = ~v->m_data;
        return v;
      }
      return 0;
    }
  };
  struct Mesh : hkReferencedObject {
    VertexList m_vertices;
    struct {
      void *m_allocator;
      Triangle *m_first;
      int m_count;
    } m_triangles;
    virtual void reset();
  } m_mesh;
  struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *triangle, unsigned index)
        : m_triangle(triangle), m_index(index) {}
    hkUlong uid() const {
      return reinterpret_cast<hkUlong>(m_triangle) + m_index;
    }
    void bind(const Edge &other) const {
      m_triangle->m_links[m_index] = other.uid();
      if (other.m_triangle)
        other.m_triangle->m_links[other.m_index] = uid();
    }
  };
  hkInplaceArray<Edge, 64> m_stack;
  struct {
    void *m_buckets;
    hkUlong m_size;
  } m_edgeDataPolicy;
  Triangle *m_roots[16 * 16];
  int m_margin;
  unsigned char m_status;
  hkMatrix4f m_localToWorld, m_worldToLocal;
  __forceinline Triangle *newTriangle(DomainVertex *a, DomainVertex *b,
                                      DomainVertex *c) {
    Triangle *t = static_cast<Triangle *>(hkgpAbstractMeshDefinitions_List_allocate_6(&m_mesh.m_triangles));
    if (t) {
      t->m_constraints = t->m_root = t->m_marker = t->m_region = t->m_sets = 0;
      t->m_vertices[0] = a;
      t->m_vertices[1] = b;
      t->m_vertices[2] = c;
      const DomainVertex *const *v = t->m_vertices;
      int x = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
      int y = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
      m_roots[((y >> 11) << 4) + (x >> 11)] = t;
      t->m_root = 1;
    }
    return t;
  }

public:
  void reset(bool createDomainTriangulation);
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<
    Alloc, Base::VertexBase, Base::TriangleBase, EdgeData,
    Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0>
    Triangulator;

// src: PC_PDB_2019 0x141975a50
template <> void Triangulator::reset(bool createDomainTriangulation) {
  m_mesh.reset();
  for (int i = 0; i < 16 * 16; ++i)
    m_roots[i] = 0;
  hkgpTriangulatorBase_SparseEdgeDataPolicy_reset(&m_edgeDataPolicy);
  if (createDomainTriangulation) {
    DomainVertex *a = m_mesh.m_vertices.newVertex(0, 0, 0);
    DomainVertex *b = m_mesh.m_vertices.newVertex(0, 32767, 0);
    DomainVertex *c = m_mesh.m_vertices.newVertex(32767, 0, 0);
    DomainVertex *d = m_mesh.m_vertices.newVertex(32767, 32767, 0);
    if (!a || !b || !c || !d) {
      m_status = 1;
      return;
    }
    Triangle *t0 = newTriangle(a, c, d);
    Triangle *t1 = newTriangle(a, d, b);
    if (!t0 || !t1) {
      m_status = 1;
      return;
    }
    t0->m_links[0] = t0->m_links[1] = t0->m_links[2] = 0;
    t1->m_links[0] = t1->m_links[1] = t1->m_links[2] = 0;
    Edge(t0, 2).bind(Edge(t1, 0));
  }
}
}   // namespace f4m_141975a50

// @f4 0x141975e30
// hkgpJobQueue::Box<hkgpMeshInternals::ConcaveEdgeJob::Handle>::run   hkgpjobqueue.h:57
namespace f4m_141975e40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void hkgpMeshInternals_ConcaveEdgeJob_run(void*);

void hkgpJobQueue_Box_run(Object* apArg1)
{
    hkgpMeshInternals_ConcaveEdgeJob_run(apArg1->m40);
}
}   // namespace f4m_141975e40

// @f4 0x141976570
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.inl:24
namespace f4m_141976580 {
class hkgpTriangulatorBase {
public:
    template<class Allocator> struct DefaultEdgeData;
    template<class Data, class Allocator> struct SparseEdgeDataPolicy {
        struct EdgeDataBox {
            void* m_vertices[2];
            hkUint64 m_hash;
            Data* m_data;
        };
    };
};
class hkGeometryProcessing {
public:
    template<class T, class Allocator> class HashTable {
    public:
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numItems;
        void setBucketsCount(int size);
    };
};
// src: PC_PDB_2019 0x141976580
template<> void hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, hkContainerHeapAllocator>::setBucketsCount(int size) {
    m_buckets.clear();
    m_numItems = 0;
    m_buckets.setSize(size);
    for (int i = 0; i < size; ++i) m_buckets[i].clear();
}
}   // namespace f4m_141976580

// @f4 0x141976710
// hkGeometryProcessing::HashTable<hkgpMesh::SingleEdge,hkContainerHeapAllocator>::setBucketsCount   hkgeometryprocessing.inl:24
namespace f4m_141976720 {
struct Elem40 {
    char pad[40];
};

struct BucketTable {
    hkArray<hkArray<Elem40>> m_buckets;
    int m_count;

    void hkGeometryProcessing_HashTable_setBucketsCount(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_141976720

// @f4 0x1419768a0
// hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>::setBucketsCount   hkgeometryprocessing.inl:24
namespace f4m_1419768b0 {
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_count;

    void reset(int numBuckets);
};

void BucketTable::reset(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_1419768b0

// @f4 0x141976ad0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:634
namespace f4m_141976ae0 {
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo


namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4f&, hkMatrix4f&, const hkSimdFloat32&); }
struct hkgpTriangulatorBase {
    struct VertexBase;
    struct TriangleBase;
    template<typename Allocator> struct DefaultEdgeData;
    template<typename EdgeData, typename Allocator> struct SparseEdgeDataPolicy;
};

template<class Allocator, class Vertex, class Triangle, class Edge, class Policy, int A, int B, int C, int D>
class hkgpTriangulatorType {
    char m_topology[0xc70];
    int m_margin;
    hkMatrix4f m_localToWorld, m_worldToLocal;
public:
    void reset(bool);
    void setDomain(const hkVector4f&, const hkVector4f&, float, bool);
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<Alloc, Base::VertexBase, Base::TriangleBase, EdgeData, Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141976ae0
template<> void Triangulator::setDomain(const hkVector4f& dmin, const hkVector4f& dmax, float angle, bool margin) {
    m_margin = margin ? 1 : 0;
    hkSimdFloat32 invExt;
    invExt.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(32767 - m_margin * 2));
    hkVector4f size;
    hkSimdFloat32 sine, cosine;
    hkVector4UtilImpl<float>::sinCos(hkSimdFloat32::fromFloat(angle), sine, cosine);
    size.setSub(dmax, dmin);
    size.mul(invExt);
    hkSimdFloat32 zero; zero.setZero();
    m_localToWorld.setIdentity();
    m_localToWorld.getColumn(0).set(cosine * size.getComponent<0>(), -sine * size.getComponent<0>(), zero, zero);
    m_localToWorld.getColumn(1).set(sine * size.getComponent<1>(), cosine * size.getComponent<1>(), zero, zero);
    m_localToWorld.getColumn(3).setSelect<hkVector4ComparisonMask::MASK_XY>(dmin, hkVector4f::getConstant<HK_QUADREAL_0001>());
    __hkMatrix4UtilAlgo::setInverse(m_localToWorld, m_worldToLocal, zero);
    reset(true);
}
}   // namespace f4m_141976ae0

// @f4 0x141976d90
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:730
namespace f4m_141976da0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_f
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
extern "C" {
extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}
struct hkStridedVertices;
namespace hkgpTriangulatorBase {
struct VertexBase;
struct TriangleBase;
template <class Alloc> struct DefaultEdgeData;
template <class Data, class Alloc> struct SparseEdgeDataPolicy;
} // namespace hkgpTriangulatorBase
template <class Alloc, class Vertex, class Triangle, class Data, class Policy,
          int Plane, int Margin, int Accuracy, int Options>
class hkgpTriangulatorType {
public:
  void setDomainFromPoints(const hkStridedVertices &, const hkMatrix4f &, bool,
                           bool);
  void setDomainFromPlanarPoints(const hkStridedVertices &, const hkVector4f &,
                                 bool, bool, bool);
};
typedef hkContainerHeapAllocator Allocator;
typedef hkgpTriangulatorBase::DefaultEdgeData<Allocator> EdgeData;
typedef hkgpTriangulatorType<
    Allocator, hkgpTriangulatorBase::VertexBase,
    hkgpTriangulatorBase::TriangleBase, EdgeData,
    hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData, Allocator>, -1, 4, 15,
    0>
    Triangulator;
// src: PC_PDB_2019 0x141976da0
template <>
void Triangulator::setDomainFromPlanarPoints(const hkStridedVertices &points,
                                             const hkVector4f &planeNormal,
                                             bool margin, bool keepRatio,
                                             bool useMainAxis) {
  hkMatrix4f mat;
  mat.setIdentity();
  if (useMainAxis) {
    int major = planeNormal.getIndexOfMaxAbsComponent<3>();
    hkVector4f prev = mat.getColumn<2>();
    mat.setColumn<2>(mat.getColumn(major));
    mat.setColumn(major, prev);
    if (major < 2 && planeNormal.getComponent(major).isGreaterZero()) {
      hkVector4f c0;
      c0.setNeg<4>(mat.getColumn<0>());
      hkVector4f c1;
      c1.setNeg<4>(mat.getColumn<1>());
      mat.setColumn<0>(c0);
      mat.setColumn<1>(c1);
    } else if (major == 2 && planeNormal.getComponent(major).isLessZero()) {
      hkVector4f c0;
      c0.setNeg<4>(mat.getColumn<0>());
      mat.setColumn<0>(c0);
    }
  } else {
    hkQuaternionf rot;
    hkQuaternionUtilImpl<float>::_computeShortestRotation(
        planeNormal, hkVector4f::getConstant<HK_QUADREAL_0010>(), rot);
    hkTransformf trs;
    trs.setRotation(rot);
    trs.setTranslation(hkVector4f::getZero());
    mat.set(trs);
  }
  setDomainFromPoints(points, mat, margin, keepRatio);
}
}   // namespace f4m_141976da0

// @f4 0x141977170
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:658
namespace f4m_141977180 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkStridedVertices { const float* m_vertices; int m_numVertices, m_striding; };
namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4f&, hkMatrix4f&, const hkSimdFloat32&); }
struct hkgpTriangulatorBase {
    struct VertexBase;
    struct TriangleBase;
    template<typename Allocator> struct DefaultEdgeData;
    template<typename EdgeData, typename Allocator> struct SparseEdgeDataPolicy;
};

template<class Allocator, class Vertex, class Triangle, class Edge, class Policy, int A, int B, int C, int D>
class hkgpTriangulatorType {
    char m_topology[0xc70];
    int m_margin;
    hkMatrix4f m_localToWorld, m_worldToLocal;
public:
    void reset(bool);
    void setDomainFromPoints(const hkStridedVertices&, const hkMatrix4f&, bool, bool);
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<Alloc, Base::VertexBase, Base::TriangleBase, EdgeData, Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141977180
template<> void Triangulator::setDomainFromPoints(const hkStridedVertices& points, const hkMatrix4f& worldToXYPlane, bool margin, bool keepRatio) {
    hkVector4f lo = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f hi = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 0; i < points.m_numVertices; ++i) {
        hkVector4f v, projected;
        v.load<3,HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(points.m_vertices, i * points.m_striding));
        v.zeroComponent<3>();
        worldToXYPlane.transformPosition(v, projected);
        lo.setMin(lo, projected);
        hi.setMax(hi, projected);
    }
    hkSimdFloat32 tol = hkSimdFloat32::fromFloat(100.0f) * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    hkVector4f eps; eps.setAll(tol);
    hkVector4f size; size.setSub(hi, lo);
    hkVector4fComparison mask = size.less(eps);
    hkVector4f expandedMin;
    expandedMin.setSub(lo, tol);
    hkVector4f expandedMax;
    expandedMax.setAdd(hi, tol);
    lo.setSelect(mask, expandedMin, lo);
    hi.setSelect(mask, expandedMax, hi);
    size.setSub(hi, lo);
    if (keepRatio) {
        hkSimdFloat32 x = size.getComponent<0>(), y = size.getComponent<1>();
        if (x > y) {
            lo.setComponent<1>(lo.getComponent<1>() - (x-y)*hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            size.setAll(x);
        } else {
            lo.setComponent<0>(lo.getComponent<0>() - (y-x)*hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            size.setAll(y);
        }
    }
    m_margin = margin ? 1 : 0;
    hkVector4f scale;
    hkSimdFloat32 range; range.setFromInt32(32767-2*m_margin);
    hkVector4f width; width.setAll(range);
    scale.setDiv<HK_ACC_23_BIT,HK_DIV_SET_ZERO>(width,size);
    scale.setComponent<2>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    scale.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    hkMatrix4f mapping;
    mapping.setDiagonal(scale);
    hkSimdFloat32 border; border.setFromInt32(m_margin);
    hkVector4f offset; offset.setAll(border);
    offset.subMul(scale, lo);
    mapping.getColumn(3).setSelect<hkVector4ComparisonMask::MASK_XY>(offset, mapping.getColumn<3>());
    m_worldToLocal.setMul(mapping, worldToXYPlane);
    __hkMatrix4UtilAlgo::setInverse(m_worldToLocal, m_localToWorld, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    reset(true);
}
}   // namespace f4m_141977180

// @f4 0x141977530
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:361
namespace f4m_141977540 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_setEdgeData(void*);

void hkgpTriangulatorType_setEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_setEdgeData(&apArg1->m460);
}
}   // namespace f4m_141977540

// @f4 0x141977540
// hkgpMesh::Location::setInside   hkgpmesh.h:436
namespace f4m_141977550 {
extern __m128 DAT_143828460;

struct Object_141977550
{
    uint8_t unk00[0x50];   
    __m128 field50;        
};

void hkgpMesh_Location_setInside(Object_141977550* obj)
{
    obj->field50 = DAT_143828460;
}
}   // namespace f4m_141977550

// @f4 0x141977550
// hkMatrix4UtilImpl<float>::setInverse   hkmatrix4util.inl:119
namespace f4m_141977560 {
void hkMatrix4UtilAlgo_setInverse(void*);

void* hkMatrix4UtilImpl_setInverse(void* apArg1)
{
    hkMatrix4UtilAlgo_setInverse(apArg1);
    return apArg1;
}
}   // namespace f4m_141977560

// @f4 0x141977620
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:420
namespace f4m_141977630 {
// hkgpTriangulatorType<...>::setRoot(Triangle*)
// src: PC_PDB_2019 0x141977630 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex and Triangle and its m_roots; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (setRoot, rootIndex)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl,
//      AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    // The root grid's bit counts for this instance (16 x 16 roots over 15-bit coordinates), as the game's code uses them;
    // the class header that defines them is not shipped.
    enum
    {
        cfgRoots = 4,
        cfgRootShift = 11
    };

    struct Vertex;
    struct Triangle;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    static __forceinline int rootIndex(int x, int y)
    {
        x >>= cfgRootShift;
        y >>= cfgRootShift;
        return ((y << cfgRoots) + x);
    }

    void setRoot(Triangle* t);

    unsigned char unknown010[0x460];
    Triangle* m_roots[256];
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// Makes t the root of the grid cell under its weighted centre (its first vertex counted twice) and marks it a root.
template <>
void TriangulatorType::setRoot(Triangle* t)
{
    const Vertex* const* v = &t->vertex(0);
    const hkInt32 cx = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
    const hkInt32 cy = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
    m_roots[rootIndex(cx, cy)] = t;
    t->m_root = 1;
}
}   // namespace f4m_141977630

// @f4 0x141977690
// hkArray<hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1419776a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkArray_setSize(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace f4m_1419776a0

// @f4 0x1419776f0
// hkArray<hkgpMeshBase::Vertex *,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141977700 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {};

struct hkResult { hkResult() : m_enum(0) {} int m_enum; };
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int minCapacity, int sizeElem);
};

struct hkgpMeshBase { struct Vertex; };

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141977700
template <>
void hkArray<hkgpMeshBase::Vertex*, hkContainerHeapAllocator>::setSize(int size, hkgpMeshBase::Vertex* const& fill)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < size)
    {
        int newCapacity = size < capacity * 2 ? capacity * 2 : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkgpMeshBase::Vertex*));
    }
    int count = size - m_size;
    __int64 n = count;
    hkgpMeshBase::Vertex** p = m_data + m_size;
    __int64 i = 0;
    if (count > 0)
    {
        do
        {
            p[i] = fill;
            ++i;
        } while (i < n);
    }
    m_size = size;
}
}   // namespace f4m_141977700

// @f4 0x141977790
// hkArray<hkPointerMap<hkgpMeshBase::Vertex *,hkgpMeshBase::Vertex *,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1419777a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkArray_setSize_2(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace f4m_1419777a0

// @f4 0x1419779f0
// hkArray<hkArray<hkgpMesh::SingleEdge,hkContainerHeapAllocator>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141977a00 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141977a00
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_141977a00

// @f4 0x141977af0
// hkArray<hkArray<hkgpMeshInternals::VertexPointer,hkContainerHeapAllocator>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141977b00 {
struct hkResult
{
	hkResult() {}
	int m_enum;
};

// src: Havok 2014 SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

	template <typename T> static __forceinline void destruct(T* array, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
			array[i].~T();
	}

	template <typename T> static __forceinline void construct(T* array, int numElements)
	{
		for (int i = 0; i < numElements; ++i)
			::new (array + i) T();
	}
};

template <typename T> class hkArrayBase
{
public:
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
	int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename T, typename Allocator> class hkArray : public hkArrayBase<T>
{
public:
	hkArray() {}
	~hkArray() { releaseMemory(); }

	void releaseMemory()
	{
		this->m_size = 0;
		if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get(this).bufFree(this->m_data, this->getCapacity() * sizeof(T));
		this->m_data = 0;
		this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}

	void setSize(int n);
};

// src: Havok 2014 SDK (hkArray.inl)
template <typename T, typename Allocator> void hkArray<T, Allocator>::setSize(int n)
{
	const int cap = this->getCapacity();
	if (cap < n)
	{
		const int cap2 = 2 * cap;
		const int newSize = (n < cap2) ? cap2 : n;
		hkArrayUtil::_reserve(Allocator::get(this), this, newSize, sizeof(T));
	}
	hkArrayUtil::destruct(this->m_data + n, this->m_size - n);
	hkArrayUtil::construct(this->m_data + this->m_size, n - this->m_size);
	this->m_size = n;
}

namespace hkgpMeshInternals
{
	struct VertexPointer
	{
		void* m_vertex;
		int m_index;
	};
}

// src: PC_PDB_2019 0x141977b00 (Havok hkgpMesh.cpp)
template void hkArray<hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_141977b00

// @f4 0x141977c30
// hkgpMesh::FanEdgeCollector::setVerticesTag   hkgpmesh.inl:96
namespace f4m_141977c40 {
struct Object_141977c40 {
    void* object;      
    uint32_t flags;    
    uint32_t unk0c;    
};

struct Container_141977c40 {
    Object_141977c40* entries;  
    int count;                 
};

struct Target_141977c40 {
    char unk00[0x54];
    int value;                 
};

void hkgpMesh_FanEdgeCollector_setVerticesTag(Container_141977c40* container, int amount)
{
    int index = 0;
    if (container->count > 0) {
        uint64_t offset = 0;
        do {
            Object_141977c40* base = container->entries;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target_141977c40* target = *(Target_141977c40**)((char*)object + slot * 8 + 0x10);
            target->value = amount;
            ++index;
            offset += 0x10;
        } while (index < container->count);
    }
}
}   // namespace f4m_141977c40

// @f4 0x141977e10
// hkgpTopology::Edge<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkgpMeshBase::Vertex *>::tryBind   hkgptopology.h:186
namespace f4m_141977e20 {
namespace hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        char reserved[0x10];
        Vertex* m_vertices[3];
        unsigned __int64 m_links[3];
    };

    static __forceinline unsigned int ip1mod3(int i)
    {
        return (unsigned int)(((__int64)9 >> (i << 1)) & 3);
    }

    struct Edge
    {
        Triangle* m_triangle;
        unsigned int m_index;

        __forceinline bool isValid() const { return m_triangle != nullptr; }

        __forceinline Vertex*& start() const { return m_triangle->m_vertices[(int)m_index]; }

        __forceinline Vertex*& end() const { return m_triangle->m_vertices[ip1mod3((int)m_index)]; }

        __forceinline unsigned __int64 uid() const { return (unsigned __int64)m_triangle + m_index; }

        __forceinline bool canBind(const Edge& edge) const
        {
            return (!edge.isValid()) || ((start() == edge.end()) && (end() == edge.start()));
        }

        __forceinline void bind(const Edge& edge) const
        {
            m_triangle->m_links[(int)m_index] = edge.uid();
            if (edge.isValid())
                edge.m_triangle->m_links[(int)edge.m_index] = uid();
        }
    };
}

namespace hkgpTopology
{
    template <typename E, typename V, typename T, typename P>
    struct Edge : E
    {
        bool tryBind(Edge const& edge) const;
    };
}

// src: PC_PDB_2019 0x141977e20
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::tryBind(
    hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*> const& edge) const
{
    const bool cb(canBind(edge));
    if (cb)
        bind(edge);
    return cb;
}
}   // namespace f4m_141977e20

// @f4 0x142ae3470
// `dynamic initializer for 'gIConvexOverlapImpl''   hkgpmesh.cpp:446
namespace f4m_142ae3480 {
void destroy_gIConvexOverlapImpl();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object gIConvexOverlapImpl_f is statically initialised with the IConvexOverlapImpl vtable)
// Registers the exit-time destructor of that IConvexOverlapImpl object.
int RegisterExitDestructor_IConvexOverlapImpl()
{
    return atexit_f(destroy_gIConvexOverlapImpl);
}
}   // namespace f4m_142ae3480

// @f4 0x142bfcb10
// `dynamic atexit destructor for 'gIConvexOverlapImpl''
namespace f4m_142bfcb20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142de0eb0;
extern void* gIConvexOverlapImpl_f;

void destroy_gIConvexOverlapImpl_2()
{
    gIConvexOverlapImpl_f = &DAT_142de0eb0;
}
}   // namespace f4m_142bfcb20
