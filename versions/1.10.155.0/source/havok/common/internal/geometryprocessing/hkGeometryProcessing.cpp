#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "havok_base.h"
#include <new>
#include "BSTArray.h"

// @f4 0x141803170
// hkMath::quadAtan   hkssemathfuncs.inl:490
namespace f4m_141803180 {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatTwo;
extern const __m128 a1_f;
extern const __m128 a0_f;
extern const __m128 b1_f;
extern const __m128 b0_f;
extern const __m128 d1_f;
extern const __m128 d0_f;
extern const __m128 e1_f;
extern const __m128 e0_f;

namespace hkMath
{
	// src: PC_PDB_2019 0x141803180
	__m128 __cdecl quadAtan(const __m128& inX)
	{
		__m128 x = inX;

		__m128 sign = _mm_and_ps(hkMath_hkSse_signMask, x);
		__m128 xabs = _mm_andnot_ps(hkMath_hkSse_signMask, x);

		const __m128 rb = _mm_rcp_ps(x);
		const __m128 rbr = _mm_mul_ps(x, rb);
		const __m128 d = _mm_sub_ps(hkMath_hkSse_floatTwo, rbr);
		__m128 inv_x = _mm_mul_ps(rb, d);
		inv_x = _mm_xor_ps(inv_x, hkMath_hkSse_signMask);

		__m128 select = _mm_cmpgt_ps(xabs, hkMath_hkSse_floatOne);

		sign = _mm_or_ps(sign, hkMath_hkSse_piOver2);
		__m128 bias = _mm_and_ps(sign, select);

		x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

		__m128 z = _mm_mul_ps(x, x);
		__m128 zm = _mm_mul_ps(z, x);
		bias = _mm_add_ps(bias, x);

		__m128 y = _mm_add_ps(_mm_mul_ps(z, a1_f), a0_f);
		__m128 z0 = _mm_add_ps(z, b1_f);
		__m128 z1 = _mm_add_ps(z, d1_f);
		__m128 z2 = _mm_add_ps(z, e1_f);
		__m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0_f);
		__m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0_f);
		__m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0_f);
		y = _mm_mul_ps(zm, y);
		y0 = _mm_mul_ps(y1, y0);
		y2 = _mm_mul_ps(y, y2);
		y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

		return y0;
	}
}
}   // namespace f4m_141803180

// @f4 0x1418033e0
// hkMath::quadSinCos   hkssemathfuncs.inl:1721
namespace f4m_1418033f0 {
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

// src: PC_PDB_2019 0x1418033f0
void quadSinCos_1418033f0(__m128 inX, __m128& s, __m128& c) {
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
}   // namespace f4m_1418033f0

// @f4 0x141803560
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_141803570 {
// src: PC_PDB_2019 0x141803570 (hkMath::quadAsin, a copy inlined into hkGeometryProcessing.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_f;   // linearLimit
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0

namespace hkMath
{
    __m128 quadAsin_141803570(__m128 xx);
}

__m128 hkMath::quadAsin_141803570(__m128 xx)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_f);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_f, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_f), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace f4m_141803570

// @f4 0x141803660
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_141803670 {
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

// src: PC_PDB_2019 0x141803670
__m128 quadAcos_141803670(__m128 xx) {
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
}   // namespace f4m_141803670

// @f4 0x141803980
// hkGeometryProcessing::SurfaceSampler::addGeometry   hkgeometryprocessing.cpp:195
namespace f4m_141803990 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern "C" hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

struct hkVector4f
{
    float m_quad[4];
};

struct hkGeometry
{
    char pad00[0x10];
    hkVector4f* m_vertices;
    int m_vertexCount;
    int m_vertexCapacity;
    int* m_triangles;
    int m_triangleCount;
    int m_triangleCapacity;
};

namespace hkGeometryProcessing
{
    struct SurfaceSampler
    {
        struct Element
        {
            hkVector4f m_position;
            int m_index;
        };

        Element* m_elements;
        int m_elementCount;
        int m_elementCapacity;
        float m_domain;

        void addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);
        void addGeometry(const hkGeometry& geometry, int baseIndex);
    };
}

extern "C" void hkGeometryProcessing_SurfaceSampler_addElement(hkGeometryProcessing::SurfaceSampler* sampler, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);

// src: PC_PDB_2019 0x141803990
void hkGeometryProcessing::SurfaceSampler::addGeometry(const hkGeometry& geometry, int baseIndex)
{
    int required = m_elementCount + geometry.m_triangleCount;
    int capacity = m_elementCapacity & 0x3fffffff;
    if (capacity < required)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, required < doubled ? doubled : required, 8);
    }

    for (int i = 0; i < geometry.m_triangleCount; ++i)
    {
        int* triangle = geometry.m_triangles + i * 4;
        hkGeometryProcessing_SurfaceSampler_addElement(
            this,
            geometry.m_vertices[triangle[0]],
            geometry.m_vertices[triangle[1]],
            geometry.m_vertices[triangle[2]],
            i + baseIndex);
    }
}
}   // namespace f4m_141803990

// @f4 0x141803db0
// hkGeometryProcessing::intersectPlanes   hkgeometryprocessing.cpp:259
namespace f4m_141803dc0 {
struct hkGeometryProcessing
{
    static bool intersectPlanes(const hkVector4f& p0, const hkVector4f& p1,
        const hkVector4f& p2, hkVector4f& intersection);
};

// src: PC_PDB_2019 0x141803dc0
bool hkGeometryProcessing::intersectPlanes(const hkVector4f& p0, const hkVector4f& p1,
    const hkVector4f& p2, hkVector4f& intersection)
{
    hkMatrix3f normals;
    normals.setRows(p0, p1, p2);
    if (normals.invert(FLT_EPSILON) == HK_SUCCESS)
    {
        // Each plane has equation dot(normal, point) + offset = 0.
        hkVector4f distances;
        distances.set(p0.getComponent<3>(), p1.getComponent<3>(), p2.getComponent<3>(),
            hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        distances.setNeg<3>(distances);
        intersection._setRotatedDir(normals, distances);
        return true;
    }
    return false;
}
}   // namespace f4m_141803dc0

// @f4 0x141803f30
// hkGeometryProcessing::squaredDistanceFromPointToLine   hkgeometryprocessing.cpp:332
namespace f4m_141803f40 {
struct hkGeometryProcessing
{
	static hkSimdFloat32 squaredDistanceFromPointToLine(hkVector4f const& p, hkVector4f const& p0, hkVector4f const& p1, hkSimdFloat32& toi);
};

// src: PC_PDB_2019 0x141803f40
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(hkVector4f const& p, hkVector4f const& p0, hkVector4f const& p1, hkSimdFloat32& toi)
{
	hkVector4f diff;
	diff.setSub(p0, p);
	hkVector4f dir;
	dir.setSub(p1, p0);
	hkSimdFloat32 ratio = diff.dot<3>(dir) / dir.lengthSquared<3>();
	hkSimdFloat32 zero;
	zero.setZero();
	toi = zero - ratio;
	toi.setClamped(toi, zero, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkVector4f closest;
	closest.setAddMul(diff, dir, toi);
	return closest.lengthSquared<3>();
}
}   // namespace f4m_141803f40

// @f4 0x141803ff0
// hkGeometryProcessing::squaredDistanceFromPointToLine   hkgeometryprocessing.cpp:345
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141804000 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkGeometryProcessing
{
public:
    static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f& point,
                                                       const hkVector4f& start, const hkVector4f& end,
                                                       hkVector4f& displacementOut, float* fractionOut);
};

// src: PC_PDB_2019 0x141804000
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(const hkVector4f& point,
                                                                  const hkVector4f& start,
                                                                  const hkVector4f& end,
                                                                  hkVector4f& displacementOut,
                                                                  float* fractionOut)
{
    hkVector4f startOffset;
    startOffset.setSub(start, point);
    hkVector4f direction;
    direction.setSub(end, start);
    const hkSimdFloat32 unclampedFraction = -startOffset.dot<3>(direction) / direction.lengthSquared<3>();
    hkSimdFloat32 fraction;
    fraction.setClampedZeroOne(unclampedFraction);

    hkVector4f closestOffset;
    closestOffset.setAddMul(startOffset, direction, fraction);
    displacementOut.setNeg<4>(closestOffset);
    if (fractionOut)
        fraction.store<1>(fractionOut);
    return closestOffset.lengthSquared<3>();
}
}   // namespace f4m_141804000
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141804830
// hkGeometryProcessing::checkPointInsideTriangle   hkgeometryprocessing.cpp:411
namespace f4m_141804840 {
// src: PC_PDB_2019 0x141804840
class hkGeometryProcessing
{
public:
	static bool checkPointInsideTriangle(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& epsilon);
};

// True when p lies on the inner side of all three edges of triangle abc (within epsilon).
bool hkGeometryProcessing::checkPointInsideTriangle(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& epsilon)
{
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f normal; normal.setCross(ab, ac);

	{
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f n; n.setCross(pa, pb);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f n; n.setCross(pb, pc);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f n; n.setCross(pc, pa);
		return n.dot<3>(normal) >= epsilon;
	}
}
}   // namespace f4m_141804840

// @f4 0x141804950
// hkGeometryProcessing::buildTransposedArray   hkgeometryprocessing.cpp:422
namespace f4m_141804960 {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

struct hkGeometryProcessing
{
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
                                     hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output);
};



// src: PC_PDB_2019 0x141804960
void hkGeometryProcessing::buildTransposedArray(
    const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output)
{
    hkVector4f packet[4];
    for (int i = 0; i < 4; ++i)
        memcpy(&packet[i], &hkVector4f::getZero(), sizeof(packet[i]));  // Q14: copy the zero vector with aligned integer stores
    const int packetCount = (vertices.getSize() + 3) >> 2;
    int slot = 0;
    hkFourTransposedPointsf* out = output.expandBy(packetCount);

    const int vertexCount = vertices.getSize();
    for (int i = 0; i < vertexCount; ++i)
    {
        packet[slot++] = vertices[i];
        if (slot == 4)
        {
            slot = 0;  // Q14: reset the slot before advancing the output pointer
            hkFourTransposedPointsf* next = out + 1;  // Q14: keep the advanced output pointer in the packet loop
            const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
            out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
            const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
            out = next;  // Q14: preserve the advanced pointer across groups
        }
    }

    if (slot != 0)
    {
        for (ptrdiff_t i = slot; i < 4;)  // Q14: keep the tail index at pointer width
            _mm_store_ps(packet[i++].m_quad.m128_f32, _mm_load_ps(packet[0].m_quad.m128_f32));  // Q14: use aligned float-vector loads and stores

        const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
        out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
    }
}
}   // namespace f4m_141804960

// @f4 0x141804b30
// hkGeometryProcessing::getSupportingVertex   hkgeometryprocessing.cpp:446
namespace f4m_141804b40 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: Havok integer vector constants for this unit.
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants

// src: Havok naming for the three coordinate vectors in a transposed block.
class hkFourTransposedPointsf
{
public:
    hkVector4f m_verticesX;
    hkVector4f m_verticesY;
    hkVector4f m_verticesZ;

    __forceinline void dot(hkVector4fParameter x, hkVector4fParameter y,
                          hkVector4fParameter z, hkVector4f& dotsOut) const
    {
        hkVector4f dotsX, dotsY, dotsZ;
        dotsY.setMul(m_verticesY, y);
        dotsX.setMul(m_verticesX, x);
        dotsZ.setMul(m_verticesZ, z);
        dotsOut.setAdd(dotsY, dotsX);
        dotsOut.add(dotsZ);
    }
};

struct hkGeometryProcessing
{
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& transposedVertices,
                                    const hkVector4f& direction, hkVector4f& vertexOut);
};

// src: PC_PDB_2019 0x141804b40
void hkGeometryProcessing::getSupportingVertex(
    const hkArrayBase<hkFourTransposedPointsf>& transposedVertices,
    const hkVector4f& direction, hkVector4f& vertexOut)
{
    const hkFourTransposedPointsf * blocks = transposedVertices.begin();
    const hkLong blockCount = transposedVertices.getSize();
    hkIntVector indices = hkIntVector::getConstant < HK_QUADINT_0123 >();
    hkIntVector bestIndices = indices;
    hkVector4f x, y, z;
    x.setBroadcast < 0 >(direction);
    y.setBroadcast < 1 >(direction);
    z.setBroadcast < 2 >(direction);
    hkVector4f bestDots;
    blocks[0].dot(x, y, z, bestDots);
    for (hkLong block = 1; (false !=(block >= blockCount)) == 0; block = block + 1)
    {
        hkVector4f dots;
        indices.setAddU32(indices, hkIntVector::getConstant < HK_QUADINT_4 >());
        blocks[block].dot(x, y, z, dots);
        hkVector4fComparison better;
        better =((bestDots.less(dots)));
        bestDots.setSelect(better, dots, bestDots);
        bestIndices.setSelect(better, indices, bestIndices);
    }
    const hkUint32 vertexIndex = bestIndices.getFirstComponentAtVectorMax(bestDots);
    const hkFourTransposedPointsf & block = *((vertexIndex >> 2) +blocks);
    const int lane = 3 & vertexIndex;
    hkVector4f v;
    const auto t361 = block.m_verticesX(lane);
    v(0) = t361;
    v(1) = block.m_verticesY(lane);
    auto t887 = block.m_verticesZ(lane);
    auto t147 = t887;
    v(2) = t147;
    v.setInt24W(vertexIndex);
    vertexOut = v;
}
}   // namespace f4m_141804b40

// @f4 0x141804ce0
// hkGeometryProcessing::generateRandomDistribution   hkgeometryprocessing.cpp:479
namespace f4m_141804cf0 {
struct hkGeometry;
class hkVector4f;
struct hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

class hkGeometryProcessing
{
public:
    template <class T, class F>
    struct IFunction;

    static bool generateUniformDistribution(const hkGeometry& geometry, int detail,
                                            hkArray<hkVector4f, hkContainerHeapAllocator>& points,
                                            int seed, int flags,
                                            const IFunction<hkVector4f, float>* function);
};

bool hkGeometryProcessing_generateRandomDistribution(const hkGeometry& geometry, int detail,
                   hkArray<hkVector4f, hkContainerHeapAllocator>& points, int seed)
{
    return hkGeometryProcessing::generateUniformDistribution(geometry, detail, points, seed, 0, nullptr);
}
}   // namespace f4m_141804cf0

// @f4 0x141805a70
// hkGeometryProcessing::normalizeAspectRatio   hkgeometryprocessing.cpp:557
namespace f4m_141805a80 {
class hkGeometryProcessing
{
public:
    static void normalizeAspectRatio(hkAabb& aabb);
};

extern const __m128 DAT_143828570;

// src: PC_PDB_2019 0x141805a80
void hkGeometryProcessing::normalizeAspectRatio(hkAabb& aabb)
{
    const hkSimdFloat32 half = hkSimdFloat32::convert(DAT_143828570);
    hkVector4f center;
    center.setAdd(aabb.m_min, aabb.m_max);
    center.mul(half);

    hkVector4f halfExtents;
    halfExtents.setSub(aabb.m_max, aabb.m_min);
    halfExtents.mul(half);
    halfExtents.setAbs(halfExtents);

    hkVector4f cubeExtent;
    cubeExtent.setAll(halfExtents.horizontalMax<3>());
    cubeExtent.zeroComponent<3>();
    aabb.m_min.setSub(center, cubeExtent);
    aabb.m_max.setAdd(center, cubeExtent);
}
}   // namespace f4m_141805a80

// @f4 0x141805ad0
// hkGeometryProcessing::sampleAabb   hkgeometryprocessing.cpp:570
namespace f4m_141805ae0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkVector4f
{
    __m128 value;
};

struct hkAabb
{
    hkVector4f min;
    hkVector4f max;
};

hkVector4f hkGeometryProcessing_sampleAabb(const hkAabb& aabb, const hkVector4f& weights)
{
    hkVector4f result;
    result.value = _mm_add_ps(
        _mm_mul_ps(
            _mm_sub_ps(aabb.max.value, aabb.min.value),
            weights.value),
        aabb.min.value);
    return result;
}
}   // namespace f4m_141805ae0

// @f4 0x141805af0
// hkGeometryProcessing::octahedronToNormal   hkgeometryprocessing.cpp:578
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace f4m_141805b00 {
// Bind the shared inline math to this unit's constant tables.
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne

class hkGeometryProcessing {
public:
    static void octahedronToNormal(const hkVector4f& octahedron, hkVector4f& normal);
};

// src: PC_PDB_2019 0x141805b00
void hkGeometryProcessing::octahedronToNormal(const hkVector4f& octahedron, hkVector4f& normal)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 minusOne = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 piOverTwo = hkSimdFloat32::getConstant<HK_QUADREAL_PI_HALF>();
    const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();

    const hkSimdFloat32 x = octahedron.getComponent<0>() * two - one;
    const hkSimdFloat32 y = octahedron.getComponent<1>() * two - one;
    const hkSimdFloat32 sum = y + x;
    const hkSimdFloat32 difference = y - x;
    hkSimdFloat32 radius, elevationSign, sector;

    // The inner diamond and the folded corners represent opposite hemispheres.
    if (y.isGreaterEqualZero()) {
        if (x.isGreaterEqualZero()) {
            const hkVector4fComparison upper = sum.lessEqual(one);
            radius.setSelect(upper, sum, two - sum);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, one - x);
            sector.div(radius);
        } else {
            const hkVector4fComparison upper = difference.lessEqual(one);
            radius.setSelect(upper, difference, two - difference);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, one - y);
            sector.div(radius);
            sector.setSelect(upper, one - sector, sector + one);
        }
    } else {
        if (x.isLessZero()) {
            const hkVector4fComparison upper = sum.greaterEqual(minusOne);
            radius.setSelect(upper, -sum, sum + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, x + one);
            sector.div(radius);
            sector.setSelect(upper, two - sector, sector + two);
        } else {
            const hkVector4fComparison upper = difference.greaterEqual(minusOne);
            radius.setSelect(upper, -difference, difference + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, y + one);
            sector.div(radius);
            sector.add(three);
        }
    }

    // At a pole the azimuth is undefined; use zero before evaluating sine and cosine.
    sector.mul(piOverTwo);
    sector.zeroIfTrue(radius.equalZero());
    const hkSimdFloat32 radiusSquared = radius * radius;
    const hkSimdFloat32 horizontal = radius * (two - radiusSquared).sqrt();
    hkSimdFloat32 sine, cosine;
    hkVector4Util::sinCos(sector, sine, cosine);
    normal.set(cosine * horizontal, sine * horizontal, (one - radiusSquared) * elevationSign, zero);
}
}   // namespace f4m_141805b00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

// @f4 0x141805f40
// hkGeometryProcessing::normalToOctahedron   hkgeometryprocessing.cpp:636
namespace f4m_141805f50 {
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (normalToOctahedron declaration)
struct hkGeometryProcessing
{
    static void normalToOctahedron(const hkVector4f& normal, hkVector4f& uv);
};

// src: PC_PDB_2019 0x141805f50
void hkGeometryProcessing::normalToOctahedron(const hkVector4f& normal, hkVector4f& uv)
{
    const hkSimdReal two = hkSimdReal::getConstant<HK_QUADREAL_2>();
    const hkSimdReal minusOne = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdReal angle = hkVector4Util::atan2(normal.getComponent<1>(), normal.getComponent<0>()) * two / hkSimdReal::getConstant<HK_QUADREAL_PI>();
    const hkSimdReal one = hkSimdReal::getConstant<HK_QUADREAL_1>();
    hkSimdReal zero;
    zero.setZero();

    hkSimdReal u;
    hkSimdReal v;
    if (normal.getComponent<2>().isLessZero())
    {
        const hkSimdReal sq = (one + normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            u.setSelect(angle.lessEqual(one), one - angle * sq, (two - angle) * sq - one);
            v.setSelect(angle.lessEqual(one), two - sq - u, two - sq + u);
        }
        else
        {
            u.setSelect(minusOne.lessEqual(angle), one + angle * sq, (angle + two) * sq - one);
            v.setSelect(minusOne.lessEqual(angle), sq - two + u, sq - two - u);
        }
    }
    else
    {
        const hkSimdReal sq = (one - normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            v.setSelect(angle.less(one), angle * sq, (two - angle) * sq);
            u.setSelect(angle.less(one), sq - v, v - sq);
        }
        else
        {
            v.setSelect(minusOne.less(angle), angle * sq, (angle + two) * -sq);
            u.setSelect(minusOne.less(angle), v + sq, -(v + sq));
        }
    }

    uv.set(u + one, v + one, zero, zero);
    uv.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
}
}   // namespace f4m_141805f50

// @f4 0x141806480
// hkGeometryProcessing::computeMedian   hkgeometryprocessing.cpp:704
namespace f4m_141806490 {
extern const __m128 DAT_143828580;

__m128* hkGeometryProcessing_computeMedian(__m128* result, const __m128* a, const __m128* b, const __m128* c)
{
    *result = _mm_mul_ps(_mm_add_ps(_mm_add_ps(*a, *b), *c), DAT_143828580);
    return result;
}
}   // namespace f4m_141806490

// @f4 0x1418064a0
// hkGeometryProcessing::computeMedian   hkgeometryprocessing.cpp:714
namespace f4m_1418064b0 {
extern const __m128 DAT_143828590;

__m128* hkGeometryProcessing_computeMedian_2(__m128* result, const __m128* a, const __m128* b, const __m128* c, const __m128* d)
{
    __m128 sum = _mm_add_ps(*c, *d);
    __m128 total = _mm_add_ps(sum, _mm_add_ps(*a, *b));
    *result = _mm_mul_ps(total, DAT_143828590);
    return result;
}
}   // namespace f4m_1418064b0

// @f4 0x1418064d0
// hkGeometryProcessing::weldVertices   hkgeometryprocessing.cpp:724
namespace f4m_1418064e0 {
struct VisitorContext_1418064e0
{
    uint8_t data[0xa0];
};

extern uint8_t DAT_143828620;

void hkgpMesh_ctor(VisitorContext_1418064e0* context);
void hkgpMesh_appendFromGeometry(VisitorContext_1418064e0* context, void* target, uint8_t* filter,
                   int flags, uint8_t a, uint8_t b);
void hkGeometry_clear(void* target);
void hkgpMesh_appendToGeometry(VisitorContext_1418064e0* context, void* target, int mode);
void hkgpMesh_dtor(VisitorContext_1418064e0* context);

void hkGeometryProcessing_weldVertices(void* target)
{
    VisitorContext_1418064e0 context;
    hkgpMesh_ctor(&context);
    hkgpMesh_appendFromGeometry(&context, target, &DAT_143828620, -1, 0, 0);
    hkGeometry_clear(target);
    hkgpMesh_appendToGeometry(&context, target, 0);
    hkgpMesh_dtor(&context);
}
}   // namespace f4m_1418064e0

// @f4 0x141806540
// hkGeometryProcessing::isGeometryClosed   hkgeometryprocessing.cpp:733
namespace f4m_141806550 {
struct Parser_141806550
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
    uint32_t unk78;
    uint32_t unk7c;
    uint64_t unk80;
    uint64_t unk88;
};

void hkgpIndexedMesh_ctor(Parser_141806550* parser, void* arg);
void hkgpIndexedMesh_appendFromGeometry(Parser_141806550* parser, void* arg);
void hkgpIndexedMesh_dtor(Parser_141806550* parser);

bool* hkGeometryProcessing_isGeometryClosed(bool* output, void* arg)
{
    Parser_141806550 parser;
    hkgpIndexedMesh_ctor(&parser, arg);
    hkgpIndexedMesh_appendFromGeometry(&parser, arg);
    *output = (parser.unk78 == 0);
    hkgpIndexedMesh_dtor(&parser);
    return output;
}
}   // namespace f4m_141806550

// @f4 0x1418065a0
// hkGeometryProcessing::computeSurfaceArea   hkgeometryprocessing.cpp:741
namespace f4m_1418065b0 {
extern __declspec(align(16)) const int hkMath_hkSse_floatHalf[4];
extern __declspec(align(16)) const int hkMath_hkSse_floatThree[4];
extern const float DAT_142c4b1a0;

struct Vertex_1418065b0 {
    __m128 position;
};

struct TriangleIndices_1418065b0 {
    int first;
    int second;
    int third;
    int unk0c;
};

struct Mesh_1418065b0 {
    uint64_t unk00;
    uint64_t unk08;
    Vertex_1418065b0* vertices;
    uint64_t unk18;
    TriangleIndices_1418065b0* indices;
    int32_t count;
};

struct hkGeometryProcessing {
    static float computeSurfaceArea(const Mesh_1418065b0& geometry);
};

// src: PC_PDB_2019 0x1418065b0
float hkGeometryProcessing::computeSurfaceArea(const Mesh_1418065b0& geometry)
{
    int64_t count = geometry.count;
    const Vertex_1418065b0* vertices = geometry.vertices;
    __m128 zero = _mm_setzero_ps();
    __m128 sum = zero;

    if (count > 0) {
        const TriangleIndices_1418065b0* triangle = geometry.indices;
        __m128 factor = *(__m128*)hkMath_hkSse_floatHalf;
        __m128 bias = *(__m128*)hkMath_hkSse_floatThree;

        do {
            __m128 v0 = vertices[triangle->first].position;
            __m128 edge0 = _mm_sub_ps(vertices[triangle->second].position, v0);
            __m128 edge1 = _mm_sub_ps(vertices[triangle->third].position, v0);
            ++triangle;

            __m128 term0 = _mm_mul_ps(_mm_shuffle_ps(edge1, edge1, 0xc9), edge0);
            __m128 term1 = _mm_mul_ps(_mm_shuffle_ps(edge0, edge0, 0xc9), edge1);
            __m128 cross = _mm_sub_ps(term0, term1);

            cross = _mm_shuffle_ps(cross, cross, 0xc9);
            cross = _mm_mul_ps(cross, cross);
            __m128 x = _mm_shuffle_ps(cross, cross, 0);
            __m128 y = _mm_shuffle_ps(cross, cross, 0x55);
            __m128 z = _mm_shuffle_ps(cross, cross, 0xaa);
            __m128 magnitudeSquared = _mm_add_ps(_mm_add_ps(y, x), z);

            __m128 inverse = _mm_rsqrt_ps(magnitudeSquared);
            __m128 mask = _mm_cmple_ps(magnitudeSquared, zero);
            __m128 approx = _mm_mul_ps(_mm_mul_ps(inverse, magnitudeSquared), inverse);
            __m128 scaled = _mm_mul_ps(inverse, factor);
            __m128 correction = _mm_sub_ps(bias, approx);
            __m128 length = _mm_mul_ps(_mm_mul_ps(correction, scaled), magnitudeSquared);
            sum = _mm_add_ps(sum, _mm_andnot_ps(mask, length));
        } while (--count != 0);
    }

    sum = _mm_mul_ss(sum, _mm_load_ss(&DAT_142c4b1a0));
    return _mm_cvtss_f32(sum);
}
}   // namespace f4m_1418065b0

// @f4 0x141806b40
// hkGeometryProcessing::generateClusters   hkgeometryprocessing.cpp:854
namespace f4m_141806b50 {
struct FloatArray {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getSize() const { return m_size; }
    __forceinline const float& operator[](int i) const { return m_data[i]; }
};

struct __declspec(align(16)) Vector4 {
    __m128 m_quad;

    __forceinline void setComponent0(const float& x) {
        m_quad = _mm_move_ss(m_quad, _mm_load_ss(&x));
    }
    __forceinline Vector4& operator=(const Vector4& v) {
        m_quad = v.m_quad;
        return *this;
    }
};

struct VectorArray {
    Vector4* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getCapacityAndFlags() const { return m_capacityAndFlags; }
    __forceinline Vector4& operator[](int i) { return m_data[i]; }
    __forceinline Vector4* begin() { return m_data; }
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern const __m128 DAT_143828470;

extern "C" void hkArrayUtil_reserve(void* result, unsigned char* alloc, void** data, int n, int elemSize);
extern "C" void hkGeometryProcessing_generateClusters(void* data, const void* weights, int numClusters, void* clusterIds, int maxIterations);

// src: PC_PDB_2019 0x141806b50
struct hkGeometryProcessing {
    static void generateClusters(const hkArray<float>& data,
                                 const hkArray<hkSimdFloat32>* weights,
                                 int numClusters,
                                 hkArray<int>& clusterIds,
                                 int maxIterations);
};

void hkGeometryProcessing::generateClusters(const hkArray<float>& data,
                                            const hkArray<hkSimdFloat32>* weights,
                                            int numClusters,
                                            hkArray<int>& clusterIds,
                                            int maxIterations)
{
    const FloatArray* src = reinterpret_cast<const FloatArray*>(&data);

    VectorArray vdata;
    vdata.m_data = 0;
    vdata.m_size = 0;
    vdata.m_capacityAndFlags = 0x80000000;

    int size = src->m_size;
    hkResult reserveResult;
    if (vdata.getCapacity() < size) {
        int cap2 = 2 * vdata.getCapacity();
        int newSize = (size < cap2) ? cap2 : size;
        hkArrayUtil_reserve(&reserveResult, hkContainerHeapAllocator_s_alloc, (void**)&vdata, newSize, 16);
    }

    Vector4 zero;
    zero.m_quad = DAT_143828470;
    Vector4* out = vdata.begin();
    int remaining = src->m_size - 1;
    vdata.m_size = size;
    if (remaining >= 0) {
        do {
            *out++ = zero;
        } while (--remaining >= 0);
    }

    for (int i = 0; i < src->m_size; ++i)
        vdata[i].setComponent0(src->m_data[i]);

    hkGeometryProcessing_generateClusters(&vdata, weights, numClusters, &clusterIds, maxIterations);

    int capacityAndFlags = vdata.getCapacityAndFlags();
    vdata.m_size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(vdata.begin(), vdata.getCapacity() * 16);
    }
}
}   // namespace f4m_141806b50

// @f4 0x141809370
// hkcdPointSegmentDistanceSquared   hkcddistancepointline.inl:37
namespace f4m_141809380 {
// src: PC_PDB_2019 0x141809380
hkSimdFloat32 hkcdPointSegmentDistanceSquared_f(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_141809380

// @f4 0x1418094b0
// hkGeometryProcessingInternals::generateRandomDistribution   hkgeometryprocessing.cpp:454
namespace f4m_1418094c0 {
struct Context_1418094c0;

struct Range_1418094c0
{
    __m128 start;
    __m128 end;
};

struct PointArray_1418094c0
{
    __m128* data;
    int32_t count;
    int32_t capacityFlags;
};

extern "C"
{
    extern __m128 DAT_143828480;
    extern uint8_t hkContainerHeapAllocator_s_alloc;
}

void hkgpMesh_getBoundingBox(Context_1418094c0* context, Range_1418094c0* range);
void hkPseudoRandomGenerator_getRandomVector01(void* generator, __m128* out);
void hkgpMesh_squaredDistanceToPoint(Context_1418094c0* context, __m128* out1, const __m128* point, __m128* out2, __m128* mask);
void hkArrayUtil_reserveMore(void* allocator, PointArray_1418094c0* array, uint32_t itemSize);

// src: PC_PDB_2019 0x1418094c0
bool generateRandomDistribution(Context_1418094c0* context, int32_t count, PointArray_1418094c0* array, void* generator)
{
    Range_1418094c0 range;
    __m128 out1;
    __m128 out2;
    __m128 mask;
    __m128 sample;

    hkgpMesh_getBoundingBox(context, &range);

    __m128 start = _mm_load_ps(reinterpret_cast<const float*>(&range.start));
    __m128 delta = _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(&range.end)), start);

    int32_t failures = 0;
    const int32_t maxFailures = count * 8;

    while (count != 0)
    {
        sample = _mm_setzero_ps();
        hkPseudoRandomGenerator_getRandomVector01(generator, &sample);

        sample = _mm_add_ps(_mm_mul_ps(sample, delta), start);

        hkgpMesh_squaredDistanceToPoint(context, &out1, &sample, &out2, &mask);

        if (_mm_movemask_ps(mask) != 0)
        {
            int32_t capacity = array->capacityFlags & 0x3fffffff;
            __m128 current = sample;
            __m128 unpacked = _mm_unpackhi_ps(current, DAT_143828480);
            current = _mm_shuffle_ps(current, unpacked, 0xc4);
            sample = current;

            if (array->count == capacity)
                hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 16);

            _mm_store_ps((float*)((char*)array->data + (uint64_t)array->count * 16), sample);
            ++array->count;
            failures = 0;
            --count;
        }
        else
        {
            if (++failures > maxFailures)
                break;
        }
    }

    return count == 0;
}
}   // namespace f4m_1418094c0

// @f4 0x141809680
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsWithEarlyExit<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>,hkGeometryProcessingInternals::TJunctionsQuery>   hkcdtreequeries.inl:230
namespace f4m_141809690 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141809690 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141809690 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141809690*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141809690;

struct DynamicStack_141809690 {
    Slot_141809690* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141809690* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141809690(int32_t cap);
    __forceinline ~DynamicStack_141809690();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141809690 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141809690* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141809690* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141809690(hkLifoAllocator_141809690* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141809690(hkLifoAllocator_141809690* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141809690::DynamicStack_141809690(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141809690* alloc = (hkLifoAllocator_141809690*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141809690) + 0x7f) & ~0x7f;
    Slot_141809690* p = (Slot_141809690*)FastBlockAlloc_141809690(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141809690::~DynamicStack_141809690() {
    Slot_141809690* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141809690) + 0x7f) & ~0x7f;
    hkLifoAllocator_141809690* alloc = (hkLifoAllocator_141809690*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141809690(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141809690));
    }
}

struct hkAabb_141809690 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141809690 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141809690 aabb;
};

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_141809690& stack, AabbEarlyExitWrap_141809690& wrap);

// src: PC_PDB_2019 0x141809690
void aabbOverlapsWithEarlyExit_141809690(const void* tree, const hkAabb_141809690& aabb, void* query) {
    AabbEarlyExitWrap_141809690 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141809690 stack(64);
    hkcdTreeQueries_unary(tree, stack, wrap);
}
}   // namespace f4m_141809690

// @f4 0x141809c80
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkGeometryProcessingInternals::NearestFeaturePolicy>   hkcdtreequeries.inl:420
namespace f4m_141809c90 {
struct hkMemoryAllocator_141809c90 {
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
void __fastcall hkcdTreeQueries_unary_2(const void* tree, void* stack, void* wrapper);
}

struct Elem_141809c90 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141809c90 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141809c90 {
    Elem_141809c90* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141809c90* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141809c90(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141809c90* lifo = static_cast<hkLifoAllocator_141809c90*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141809c90))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141809c90* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141809c90*>(cur);
        } else {
            mem = static_cast<Elem_141809c90*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141809c90() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141809c90* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141809c90))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141809c90* lifo = static_cast<hkLifoAllocator_141809c90*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_141809c90*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141809c90)));
        }
    }
};

struct Simd_141809c90 {
    __m128 v;
};

struct Wrapper_141809c90 {
    void* collector;
    uint64_t pad08;
    __m128 point;
    Simd_141809c90 maxDist;
    uint32_t pad30;
};

// Allocates a LIFO-backed traversal stack and runs a closest-point tree query.
// src: PC_PDB_2019 0x141809c90
Simd_141809c90 hkcdTreeQueries_closest_141809c90(const void* tree, const __m128& point, void* collector, const __m128& maxDist) {
    Wrapper_141809c90 w;
    w.collector = collector;
    w.point = point;
    w.maxDist.v = maxDist;
    w.pad30 = 0;
    {
        hkLocalArray_141809c90 stack(0x40);
        hkcdTreeQueries_unary_2(tree, &stack, &w);
    }
    return w.maxDist;
}
}   // namespace f4m_141809c90

// @f4 0x141809df0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::collectLeavesData<int>   hkcddynamictree.inl:1477
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141809e00 {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkcdDynamicTree {
template<class T> struct CodecRaw {hkAabb m_aabb;T m_parent,m_children[2];};
struct CodecRawUint:CodecRaw<hkUint32>{};
struct DynamicStorage32 {hkArray<CodecRawUint> m_nodes;};
template<class Storage> struct Tree:Storage {
 __forceinline hkUint32 getNext(hkUint32 node,hkUint32 root)const {
  if(!node)return 0;
  hkUint32 child=this->m_nodes.begin()[node].m_children[0];
  if(child)return child;
  hkUint32 parent=this->m_nodes.begin()[node].m_parent;
  hkUint32 previous=node;
  while(parent!=root && this->m_nodes.begin()[parent].m_children[1]==previous){
   previous=parent;parent=this->m_nodes.begin()[parent].m_parent;
  }
  hkUint32 sibling=parent?this->m_nodes.begin()[parent].m_children[1]:previous;
  if(parent==root && sibling==previous)return 0;
  return sibling;
 }
 __forceinline void collectLeaves(hkUint32 node,hkArray<hkUint32>& data)const {
  if(node){
   hkUint32 child=this->m_nodes.begin()[node].m_children[0];
   if(child){
    do {
     if(!this->m_nodes.begin()[child].m_children[0])data.pushBack(child);
     child=getNext(child,node);
    }while(child);
   }else data.pushBack(node);
  }
 }
 template<class T> void collectLeavesData(hkUint32 node,hkArray<T>& data)const;
};
// src: PC_PDB_2019 0x141809e00
template<> template<>
void Tree<DynamicStorage32>::collectLeavesData<int>(hkUint32 node,hkArray<int>& data)const {
 int first=data.getSize();
 collectLeaves(node,reinterpret_cast<hkArray<hkUint32>&>(data));
 for(int i=first;i<data.getSize();++i)data[i]=this->m_nodes.begin()[hkUint32(data[i])].m_children[1];
}// src: PC_PDB_2019 0x141809e00

}





}   // namespace f4m_141809e00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180a090
// hkArrayUtil::destruct<hkgpIndexedMesh::SetInfos>   hkarrayutil.inl:66
namespace f4m_14180a0a0 {
// src: PC_PDB_2019 0x14180a0a0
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

struct CellLike_14180a0a0
{
	hkArray<int, hkContainerHeapAllocator> m_items;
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

// src: PC_PDB_2019 0x14180a0a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike_14180a0a0>(CellLike_14180a0a0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14180a0a0

// @f4 0x14180a110
// hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_14180a120 {
class Object_14180a120 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14180a120 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Object_14180a120* GlobalAllocator_14180a120()
{
    return reinterpret_cast<Object_14180a120*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayUtil_destruct(ItemList_14180a120* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_14180a120& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_14180a120()->unk20(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_14180a120

// @f4 0x14180a190
// hkArrayUtil::destruct<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_14180a1a0 {
// src: PC_PDB_2019 0x14180a1a0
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

struct BuildEdge_14180a1a0
{
	char m_pad[12];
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

// src: PC_PDB_2019 0x14180a1a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<BuildEdge_14180a1a0, hkContainerHeapAllocator> >(
	hkArray<BuildEdge_14180a1a0, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14180a1a0

// @f4 0x14180a260
// hkAllocateStack<unsigned __int64>   hkmemoryrouter.h:370
namespace f4m_14180a270 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14180a270)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14180a270 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_14180a270* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_14180a270* s = reinterpret_cast<StackAlloc_14180a270*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_14180a270

// @f4 0x14180a2c0
// hkDeallocateStack<unsigned __int64>   hkmemoryrouter.h:383
namespace f4m_14180a2d0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14180a2d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14180a2d0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_14180a2d0* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_14180a2d0* s = reinterpret_cast<StackAlloc_14180a2d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_14180a2d0

// @f4 0x14180a330
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::insert<unsigned int>   hkcddynamictree.inl:19
namespace f4m_14180a340 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUint : CodecRaw<unsigned> {};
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
    unsigned m_firstFree;
    hkResult reserveNodes(int);
    unsigned allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        unsigned index = m_firstFree;
        m_firstFree = reinterpret_cast<const unsigned *>(&m_nodes[index])[0];
        return index;
    }
    Node *node(unsigned index) { return m_nodes.begin() + index; }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path, m_root;

  protected:
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            unsigned branchIndex = allocateNode();
            CodecRawUint *newParent = node(branchIndex);
            CodecRawUint *sibling = node(insertionPoint);
            unsigned left;
            while ((left = sibling->m_children[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUint *children[2] = {node(left), node(sibling->m_children[1])};
                sibling->m_aabb.includeAabb(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            unsigned parent = static_cast<unsigned>(newParent - m_nodes.begin());
            if (sibling->m_parent) {
                unsigned side = node(sibling->m_parent)->m_children[1] ==
                                static_cast<unsigned>(sibling - m_nodes.begin());
                node(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = static_cast<unsigned>(sibling - m_nodes.begin());
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            node(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            node(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint) {
        const hkAabb leafAabb = node(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> unsigned insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14180a340
unsigned Tree<DynamicStorage32>::insert<unsigned>(const hkAabb &aabb, unsigned data) {
    unsigned leaf = allocateNode();
    CodecRawUint *added = node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = data;
    added->m_aabb = aabb;
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14180a340

// @f4 0x14180a640
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::insert<hkAabb>   hkcddynamictree.inl:49
namespace f4m_14180a650 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
    explicit MetricData(const hkAabb &box) {
      m_center.setAdd(box.m_max, box.m_min);
      m_extent.setSub(box.m_max, box.m_min);
    }
  };
  template <class Codec>
  int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                   const Codec *__restrict b) const {
    hkVector4f cx, cy, ex, ey;
    const hkAabb ax = a->m_aabb, ay = b->m_aabb;
    ax.getCenter2(cx);
    ax.getExtents(ex);
    ay.getCenter2(cy);
    ay.getExtents(ey);
    cx.sub(leaf.m_center);
    ex.add(leaf.m_extent);
    cy.sub(leaf.m_center);
    ey.add(leaf.m_extent);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) >
           (ey.horizontalAdd<3>() * cy.lengthSquared<3>());
  }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent;
  Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
  hkArray<Codec> m_nodes;
  NodeId m_firstFree;
  hkResult reserveNodes(int count);
  NodeId allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    NodeId result = m_firstFree;
    m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
    return result;
  }
  Codec &node(NodeId id) { return m_nodes.begin()[id]; }
  NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  NodeId m_root;
  template <class Volume>
  void insert(const Volume *volumes, int count, int firstKey);
};
// src: PC_PDB_2019 0x14180a650
template <>
template <>
void Tree<DynamicStorage32>::insert<hkAabb>(const hkAabb *items, int numItems,
                                            int firstIndex) {
  for (int i = 0; i < numItems; ++i) {
    NodeId leaf = allocateNode();
    Node &entry = node(leaf);
    entry.m_children[0] = 0;
    entry.m_children[1] = firstIndex + i;
    entry.m_aabb = items[i];
    hkAabb bounds = node(leaf).m_aabb;
    NodeId root = m_root;
    if (root) {
      NodeId branch = allocateNode();
      Node *sibling = &node(root);
      Node *parent = &node(branch);
      NodeId left;
      while ((left = sibling->m_children[0]) != 0) {
        Node *children[2] = {&node(left), &node(sibling->m_children[1])};
        sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
        AnisotropicMetric::MetricData metric(bounds);
        sibling = children[metricSelect(metric, children[0], children[1]) != 0];
      }
      NodeId parentId = id(parent);
      if (sibling->m_parent) {
        NodeId old = sibling->m_parent;
        node(old).m_children[node(old).m_children[1] == id(sibling)] = parentId;
      } else {
        m_root = parentId;
      }
      parent->m_parent = sibling->m_parent;
      parent->m_children[0] = id(sibling);
      parent->m_children[1] = leaf;
      sibling->m_parent = parentId;
      node(leaf).m_parent = parentId;
      const hkAabb siblingBounds = sibling->m_aabb;
      parent->m_aabb.setUnion(siblingBounds, bounds);
    } else {
      m_root = leaf;
      node(leaf).m_parent = 0;
    }
    ++m_numLeaves;
  }
}
} // namespace hkcdDynamicTree
}   // namespace f4m_14180a650

// @f4 0x14180aa50
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQu   hkcddynamictree.inl:1682
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14180aa60 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f& point, const hkVector4f& lineStart, const hkVector4f& lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta, origin;
    delta.setSub(lineStart, lineEnd);
    origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f& projection = origin;
    projection.subMul(delta, fraction);
    hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f onLine;
        onLine.setAdd(point, projection);
        projectionOut->setXYZ_W(onLine, fraction);
    }
    return distanceSq;
}

class hkGeometry : public hkReferencedObject {
public:
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Triangle { char m_topology[64]; hkUlong m_index; };
    struct Edge { const Triangle* m_triangle; int m_index; };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
    struct CodecRawUint { hkAabb m_aabb; unsigned m_parent; unsigned m_children[2]; };
    template<class Storage> struct Tree {
        struct NodeContext { hkAabb m_aabb; const CodecRawUint* m_node; unsigned m_index; };
        template<class Query> void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}
namespace hkGeometryProcessingInternals {
    struct TJunctionsQuery {
        bool m_found;
        hkSimdFloat32 m_distanceSq;
        hkGeometry& m_geometry;
        hkgpIndexedMeshDefinitions::Edge m_edge;
        int m_verticesIndex[3];
        hkVector4f m_verticesPosition[3];
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf);
    };
}
__forceinline bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
{
    if (m_found) return false;
    const int vertex = leaf.m_node->m_children[1];
    if (vertex == m_verticesIndex[0] || vertex == m_verticesIndex[1] ||
        vertex == m_verticesIndex[2]) {
        return true;
    }
    const hkVector4f p = m_geometry.m_vertices[vertex];
    hkVector4f closest;
    const hkSimdFloat32 distanceSq = hkcdPointSegmentDistanceSquared(p, m_verticesPosition[0], m_verticesPosition[1], &closest);
    if (distanceSq.isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[0]).isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[1]).isGreater(m_distanceSq)) {
        return true;
    }
    hkGeometry::Triangle& added = m_geometry.m_triangles.expandOne();
    hkGeometry::Triangle& original = m_geometry.m_triangles[int(m_edge.m_triangle->m_index)];
    added = original;
    added.m_a = m_verticesIndex[1];
    added.m_b = m_verticesIndex[2];
    added.m_c = vertex;
    original.m_a = m_verticesIndex[2];
    original.m_b = m_verticesIndex[0];
    original.m_c = vertex;
    m_found = true;
    return false;
}
namespace hkcdTreeQueriesStacks {
    template<int Capacity, class Slot> struct Dynamic;
}
template<template<int,class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class Q> struct AabbOverlapsWithEarlyExitWrapper {
        Q& m_query;
        unsigned m_continue;
        hkAabb m_aabb;
        template<class Context> void processLeaf(const Context& leaf);
    };
    template<class Queries, int Mode> struct UnaryTrampoline {
        template<class Tree, class Stack, class Query> static void processLeaf(
            const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context);
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> TreeQueries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
typedef hkGeometryProcessingInternals::TJunctionsQuery JunctionQuery;
typedef TreeQueries::AabbOverlapsWithEarlyExitWrapper<JunctionQuery> QueryWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64,unsigned> TreeStack;

// src: PC_PDB_2019 0x14180aa60
template<> template<>
void DynamicTree::processLeaf<QueryWrapper>(QueryWrapper& q, const NodeContext& leaf) const
{
    q.m_continue = q.m_continue && q.m_query.processLeaf(leaf);
}
}   // namespace f4m_14180aa60
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14180ace0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>,hkcd   hkcdtreequeriesinternals.inl:319
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14180acf0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f& point, const hkVector4f& lineStart, const hkVector4f& lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta, origin;
    delta.setSub(lineStart, lineEnd);
    origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f& projection = origin;
    projection.subMul(delta, fraction);
    hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f onLine;
        onLine.setAdd(point, projection);
        projectionOut->setXYZ_W(onLine, fraction);
    }
    return distanceSq;
}

class hkGeometry : public hkReferencedObject {
public:
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Triangle { char m_topology[64]; hkUlong m_index; };
    struct Edge { const Triangle* m_triangle; int m_index; };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
    struct CodecRawUint { hkAabb m_aabb; unsigned m_parent; unsigned m_children[2]; };
    template<class Storage> struct Tree {
        struct NodeContext { hkAabb m_aabb; const CodecRawUint* m_node; unsigned m_index; };
        template<class Query> void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}
namespace hkGeometryProcessingInternals {
    struct TJunctionsQuery {
        bool m_found;
        hkSimdFloat32 m_distanceSq;
        hkGeometry& m_geometry;
        hkgpIndexedMeshDefinitions::Edge m_edge;
        int m_verticesIndex[3];
        hkVector4f m_verticesPosition[3];
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf);
    };
}
__forceinline bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
{
    if (m_found) return false;
    const int vertex = leaf.m_node->m_children[1];
    if (vertex == m_verticesIndex[0] || vertex == m_verticesIndex[1] ||
        vertex == m_verticesIndex[2]) {
        return true;
    }
    const hkVector4f p = m_geometry.m_vertices[vertex];
    hkVector4f closest;
    const hkSimdFloat32 distanceSq = hkcdPointSegmentDistanceSquared(p, m_verticesPosition[0], m_verticesPosition[1], &closest);
    if (distanceSq.isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[0]).isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[1]).isGreater(m_distanceSq)) {
        return true;
    }
    hkGeometry::Triangle& added = m_geometry.m_triangles.expandOne();
    hkGeometry::Triangle& original = m_geometry.m_triangles[int(m_edge.m_triangle->m_index)];
    added = original;
    added.m_a = m_verticesIndex[1];
    added.m_b = m_verticesIndex[2];
    added.m_c = vertex;
    original.m_a = m_verticesIndex[2];
    original.m_b = m_verticesIndex[0];
    original.m_c = vertex;
    m_found = true;
    return false;
}
namespace hkcdTreeQueriesStacks {
    template<int Capacity, class Slot> struct Dynamic;
}
template<template<int,class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class Q> struct AabbOverlapsWithEarlyExitWrapper {
        Q& m_query;
        unsigned m_continue;
        hkAabb m_aabb;
        template<class Context> __forceinline void processLeaf(const Context& leaf) {
            m_continue = m_continue && m_query.processLeaf(leaf);
        }
    };
    template<class Queries, int Mode> struct UnaryTrampoline {
        template<class Tree, class Stack, class Query> static void processLeaf(
            const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context) {
            query.processLeaf(context);
        }
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> TreeQueries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
typedef hkGeometryProcessingInternals::TJunctionsQuery JunctionQuery;
typedef TreeQueries::AabbOverlapsWithEarlyExitWrapper<JunctionQuery> QueryWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64,unsigned> TreeStack;

// src: PC_PDB_2019 0x14180acf0
template void TreeQueries::UnaryTrampoline<TreeQueries,0>::processLeaf<DynamicTree,TreeStack,QueryWrapper>(const DynamicTree&, TreeStack&, QueryWrapper&, const DynamicTree::NodeContext&);
}   // namespace f4m_14180acf0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14180af70
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorag   hkcdtreequeriesinternals.inl:539
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14180af80 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants
#undef hkSse_floatTwo

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    char m_connectivity[0x40];
    int m_index;
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;
};
}

namespace hkcdDynamicTree
{
struct DynamicStorage32
{
    struct Node
    {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        hkUint32 m_parent;
        hkUint32 m_links;
        int m_data;
    };
};

template <typename Storage>
struct Tree
{
    struct NodeContext
    {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const typename Storage::Node* m_node;
    };
};
}

namespace hkGeometryProcessingInternals
{
static __forceinline hkSimdFloat32 clampEdgeFraction(hkSimdFloat32Parameter fraction)
{
    const __m128 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>().m_real;
    const __m128 raw = fraction.m_real;
    const __m128 mask = _mm_cmplt_ps(raw, one);
    const __m128 cap = _mm_andnot_ps(mask, one);
    const __m128 interior = _mm_and_ps(mask, raw);
    const __m128 clamped = _mm_or_ps(interior, cap);
    const __m128 zero = _mm_setzero_ps();
    return hkSimdFloat32::convert(_mm_max_ps(zero, clamped));
}

static __forceinline hkSimdFloat32 sumSquaredComponents(hkVector4fParameter value)
{
    const __m128 squares = _mm_mul_ps(value.m_quad, value.m_quad);
    const __m128 xSquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 ySquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 zSquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(2, 2, 2, 2));
    return hkSimdFloat32::convert(_mm_add_ps(_mm_add_ps(ySquared, xSquared), zSquared));
}

struct EdgeProjection
{
    hkSimdFloat32 m_distanceSquared;
    hkVector4f m_closest;
};

static __forceinline EdgeProjection projectOntoEdge(hkVector4fParameter start, hkVector4fParameter end, hkVector4fParameter vertex)
{
    EdgeProjection result;
    hkVector4f segment;
    segment.setSub(start, end);
    hkVector4f offset;
    offset.setSub(start, vertex);

    hkSimdFloat32 projection;
    projection.setDiv(offset.dot<3>(segment), sumSquaredComponents(segment));
    const hkSimdFloat32 fraction = clampEdgeFraction(projection);
    offset.subMul(fraction, segment);
    hkVector4f squaredOffset;
    squaredOffset.setMul(offset, offset);
    result.m_closest.setAdd(offset, vertex);
    result.m_distanceSquared = squaredOffset.horizontalAdd<3>();
    result.m_closest.setXYZ_W(result.m_closest, fraction);
    return result;
}

struct TJunctionsQuery
{
    bool m_found;
    hkSimdFloat32 m_toleranceSquared;
    hkGeometry& m_geometry;
    hkgpIndexedMeshDefinitions::Edge m_edge;
    int m_vertexIndices[3];
    hkVector4f m_vertices[3];

    __forceinline bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
    {
        if (m_found) {
            return false;
        }

        const int vertexIndex = context.m_node->m_data;
        if (vertexIndex == m_vertexIndices[0] || vertexIndex == m_vertexIndices[1] ||
            vertexIndex == m_vertexIndices[2]) {
            return true;
        }

        const hkVector4f start = m_vertices[0];
        const hkVector4f& end = m_vertices[1];
        const hkVector4f vertex = m_geometry.m_vertices[vertexIndex];
        const EdgeProjection projection = projectOntoEdge(start, end, vertex);
        const hkVector4f& closest = projection.m_closest;
        const hkSimdFloat32& distanceSquared = projection.m_distanceSquared;

        const hkSimdFloat32 toleranceSquared = m_toleranceSquared;
        if (distanceSquared.isGreater(toleranceSquared) ||
            closest.distanceToSquared(start).isLessEqual(toleranceSquared) ||
            closest.distanceToSquared(end).isLessEqual(toleranceSquared)) {
            return true;
        }

        hkGeometry::Triangle& second = m_geometry.m_triangles.expandOne();
        hkGeometry::Triangle& first = m_geometry.m_triangles[m_edge.m_triangle->m_index];
        second = first;
        second.m_a = m_vertexIndices[1];
        second.m_b = m_vertexIndices[2];
        second.m_c = vertexIndex;
        first.m_a = m_vertexIndices[2];
        first.m_b = m_vertexIndices[0];
        first.m_c = vertexIndex;
        m_found = true;
        return false;
    }
};
}

namespace hkcdTreeQueriesStacks
{
template <int Capacity, typename Key>
struct Dynamic;
}

template <template <int, typename> class Stack, int Capacity, int Options>
struct hkcdTreeQueries
{
    template <typename Query>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        Query& m_query;
        hkBool32 m_continue;

        template <typename Context>
        void processLeaf(const Context& context);
    };
};

typedef hkGeometryProcessingInternals::TJunctionsQuery TJunctionsQuery;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext NodeContext;

// src: PC_PDB_2019 0x14180af80
template <>
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<TJunctionsQuery>::
    processLeaf<NodeContext>(const NodeContext& context)
{
    m_continue = m_continue && m_query.processLeaf(context);
}
}   // namespace f4m_14180af80
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14180b2e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrap   hkcdtreequeries.inl:84
namespace f4m_14180b2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14180b2f0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14180b2f0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14180b2f0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_14180b2f0;

struct DynamicStack_14180b2f0 {
    Slot_14180b2f0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14180b2f0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14180b2f0(int32_t cap);
    __forceinline ~DynamicStack_14180b2f0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_14180b2f0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14180b2f0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14180b2f0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14180b2f0(hkLifoAllocator_14180b2f0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_14180b2f0(hkLifoAllocator_14180b2f0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_14180b2f0::DynamicStack_14180b2f0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14180b2f0* alloc = (hkLifoAllocator_14180b2f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14180b2f0) + 0x7f) & ~0x7f;
    Slot_14180b2f0* p = (Slot_14180b2f0*)FastBlockAlloc_14180b2f0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14180b2f0::~DynamicStack_14180b2f0() {
    Slot_14180b2f0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14180b2f0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14180b2f0* alloc = (hkLifoAllocator_14180b2f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_14180b2f0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_14180b2f0));
    }
}

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_14180b2f0& stack, void* query);

// src: PC_PDB_2019 0x14180b2f0
void unary_14180b2f0(const void* tree, void* query) {
    DynamicStack_14180b2f0 stack(64);
    hkcdTreeQueries_unary(tree, stack, query);
}
}   // namespace f4m_14180b2f0

// @f4 0x14180b7e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGe   hkcdtreequeries.inl:84
namespace f4m_14180b7f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14180b7f0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14180b7f0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14180b7f0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14180b7f0 { uint8_t data[8]; };

struct DynamicStack_14180b7f0 {
    Slot_14180b7f0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14180b7f0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14180b7f0(int32_t cap);
    __forceinline ~DynamicStack_14180b7f0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_14180b7f0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14180b7f0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14180b7f0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14180b7f0(hkLifoAllocator_14180b7f0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_14180b7f0(hkLifoAllocator_14180b7f0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_14180b7f0::DynamicStack_14180b7f0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14180b7f0* alloc = (hkLifoAllocator_14180b7f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14180b7f0) + 0x7f) & ~0x7f;
    Slot_14180b7f0* p = (Slot_14180b7f0*)FastBlockAlloc_14180b7f0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14180b7f0::~DynamicStack_14180b7f0() {
    Slot_14180b7f0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14180b7f0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14180b7f0* alloc = (hkLifoAllocator_14180b7f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_14180b7f0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_14180b7f0));
    }
}

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_14180b7f0& stack, void* query);

// src: PC_PDB_2019 0x14180b7f0
void unary_14180b7f0(const void* tree, void* query) {
    DynamicStack_14180b7f0 stack(64);
    hkcdTreeQueries_unary_2(tree, stack, query);
}
}   // namespace f4m_14180b7f0

// @f4 0x14180bc20
// hkcdTreeQueriesStacks::Dynamic<64,unsigned int>::Dynamic<64,unsigned int>   hkcdtreequeriesstacks.inl:61
namespace f4m_14180bc30 {
// src: PC_PDB_2019 0x14180bc30

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct LifoAlloc_14180bc30 {
    uint8_t pad00[0x10];
    int32_t m_elemCap;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(LifoAlloc_14180bc30* alloc, int32_t size);

struct hkLocalArray_14180bc30 {
    int32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray_14180bc30* hkcdTreeQueriesStacks_Dynamic_ctor(hkLocalArray_14180bc30* self, int32_t capacity) {
    int32_t cap = (capacity > 0x40) ? capacity : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    int32_t* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<LifoAlloc_14180bc30*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (cap * 4 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_elemCap && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<int32_t*>(cur);
        } else {
            mem = static_cast<int32_t*>(hkLifoAllocator_allocateFromNewSlab(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace f4m_14180bc30

// @f4 0x14180bcb0
// hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>::Dynamic<64,unsigned __int64>   hkcdtreequeriesstacks.inl:61
namespace f4m_14180bcc0 {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int bytes);

public:
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[4];
    void* m18;
    void* m20;
};

class hkLifoAllocatorAccess : public hkLifoAllocator
{
public:
    void* callAllocate(int bytes)
    {
        return allocateFromNewSlab(bytes);
    }
};

namespace hkcdTreeQueriesStacks
{
template <int N, typename T>
class Dynamic
{
public:
    Dynamic(int reserve);

private:
    uint8_t m_stack[0x20];
};
}

// src: PC_PDB_2019 0x14180bcc0
hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::Dynamic(int reserve)
{
    int capacity = 0x40;
    if (reserve > capacity)
        capacity = reserve;

    *(int*)(m_stack + 0xc) = 0x80000000;
    *(void**)m_stack = nullptr;
    *(int*)(m_stack + 8) = 0;
    *(int*)(m_stack + 0x18) = capacity;

    void* storage = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * 8 + 0x7f) & 0xffffff80;
        void* oldTop = allocator->m18;
        void* newTop = (void*)((uint8_t*)oldTop + (intptr_t)bytes);
        if (bytes <= allocator->m10 && newTop <= allocator->m20)
        {
            allocator->m18 = newTop;
            storage = oldTop;
        }
        else
        {
            storage = ((hkLifoAllocatorAccess*)allocator)->callAllocate(bytes);
        }
    }

    *(void**)m_stack = storage;
    *(void**)(m_stack + 0x10) = storage;
    *(int*)(m_stack + 0xc) = capacity | 0x80000000;
}
}   // namespace f4m_14180bcc0

// @f4 0x14180bfe0
// hkLocalArray<unsigned __int64>::hkLocalArray<unsigned __int64>   hklocalarray.h:35
namespace f4m_14180bff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        const int alignedSize = (numBytes + 127) & ~127;
        void* result = m_cur;
        void* next = static_cast<char*>(m_cur) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            result = allocateFromNewSlab(alignedSize);
        }
        return result;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// The router's lifo stack allocator is its first member.
inline hkLifoAllocator& GetThreadStack()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14180bff0
template <>
hkLocalArray<unsigned __int64>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    unsigned __int64* memory = 0;
    if (capacity)
    {
        memory = static_cast<unsigned __int64*>(GetThreadStack().fastBlockAlloc(capacity * static_cast<int>(sizeof(unsigned __int64))));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_14180bff0

// @f4 0x14180c070
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,1   hksortedtree.h:60
namespace f4m_14180c080 {
// src: PC_PDB_2019 0x14180c080

// The sorted tree and its node type are not in the shared headers; only the header fields this
// constructor initialises are declared here.
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode;
}

struct hkSortedTreeBase
{
    struct CompareValues;

    struct Prng
    {
        unsigned int state[5];  // 0x00
    };
};

template <typename T, typename C, typename I, int N>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node;

    T* m_nodes;            // 0x00
    int m_numNodes;        // 0x08
    int m_size;            // 0x0c
    int m_root;            // 0x10
    int m_free;            // 0x14
    int m_unk18;           // 0x18
    hkSortedTreeBase::Prng m_prng;  // 0x1c

    hkSortedTree(int numNodes);
};

void hkSortedTree_clear(void* tree, int numNodes);

hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::
    hkSortedTree(int numNodes)
{
    m_size = 0x80000000;
    m_nodes = 0;
    m_numNodes = 0;
    m_prng.state[0] = 0x75bcd15;
    m_prng.state[1] = 0xdfb38d3;
    m_prng.state[2] = 0x149aa440;
    *reinterpret_cast<unsigned __int64*>(&m_prng.state[3]) = 0x1b3a0c83;
    hkSortedTree_clear(this, numNodes);
}
}   // namespace f4m_14180c080

// @f4 0x14180c0c0
// hkGeometryProcessingInternals::ClusterQueueNode::ClusterQueueNode   hkgeometryprocessing.cpp:71
namespace f4m_14180c0d0 {
namespace hkcdDynamicTree
{
    // One node of a dynamic AABB tree: its box, parent and two children (a leaf has no first child).
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint, 0x30 bytes); the box is not read here
    struct CodecRawUint
    {
        unsigned char m_aabb[0x20];      // 0x00 hkAabb
        unsigned int m_parent;           // 0x20
        unsigned int m_children[2];      // 0x24
        unsigned int m_pad2c;            // 0x2c
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::DynamicStorage32, 0x18 bytes): the node array and its free list
    struct DynamicStorage32
    {
        typedef unsigned int Index;

        CodecRawUint* m_nodes;           // 0x00 hkArray data
        int m_size;                      // 0x08
        int m_capacityAndFlags;          // 0x0c
        unsigned int m_firstFree;        // 0x10
        unsigned int m_pad14;            // 0x14
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::Tree<STORAGE>)
    template <class STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Index Index;

        // The node after the leaf aLeaf in a depth-first walk of the branch below aRoot, or 0 at the walk's end.
        // src: reasoned name
        Index getNextAfterLeaf(Index aLeaf, Index aRoot) const
        {
            Index parent = this->m_nodes[aLeaf].m_parent;
            Index last = aLeaf;
            while (parent != aRoot && this->m_nodes[parent].m_children[1] == last)
            {
                last = parent;
                parent = this->m_nodes[parent].m_parent;
            }
            const Index next = parent ? this->m_nodes[parent].m_children[1] : last;
            if (parent == aRoot && next == last)
                return 0;
            return next;
        }

        unsigned int m_numLeaves;        // 0x18
        unsigned int m_path;             // 0x1c
        Index m_root;                    // 0x20
        unsigned int m_pad24;            // 0x24
    };
}

namespace hkGeometryProcessingInternals
{
    // A branch of the tree waiting to be clustered, with its leaf count.  src: PC_PDB_2019 (ClusterQueueNode, 8 bytes)
    struct ClusterQueueNode
    {
        ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree, unsigned int index);

        unsigned int m_index;   // 0x0
        int m_value;            // 0x4
    };

    // src: PC_PDB_2019 0x14180c0d0
    // Queues a branch with the number of leaves below it (the walk of Tree::countLeaves, kept copy 0x14180e9e0).
    ClusterQueueNode::ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree,
                                       unsigned int index)
    {
        m_index = index;
        int numLeaves = 0;
        if (index)
        {
            unsigned int node = tree.m_nodes[index].m_children[0];
            if (node)
            {
                do
                {
                    const unsigned int child = tree.m_nodes[node].m_children[0];
                    numLeaves += (child == 0);
                    node = child ? child : tree.getNextAfterLeaf(node, index);
                } while (node);
                m_value = numLeaves;
                return;
            }
            m_value = 1;
            return;
        }
        m_value = numLeaves;
    }
}
}   // namespace f4m_14180c0d0

// @f4 0x14180c1f0
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::EdgeIterator::EdgeIterator   hkgpabstractmesh.h:192
namespace f4m_14180c200 {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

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
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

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
    typedef hkgpTopology::Uid Uid;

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

        __forceinline T* getFirst() const { return (m_used); }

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

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first);
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
IndexedMeshBase::EdgeIterator::EdgeIterator(Edge first) : m_edge(first)
{
    if (m_edge.isValid() && !m_edge.isMaster()) next();
}
}   // namespace f4m_14180c200

// @f4 0x14180c300
// hkGeometryProcessingInternals::TJunctionsQuery::TJunctionsQuery   hkgeometryprocessing.cpp:89
namespace f4m_14180c310 {
class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

template <class T>
class hkArray
{
public:
    T& operator[](int index) const { return m_data[index]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };

    hkArray<hkVector4f> m_vertices;   // +0x10
    hkArray<Triangle> m_triangles;    // +0x20
};

struct hkgpIndexedMeshDefinitions
{
    struct Vertex
    {
        Vertex* m_prev;
        Vertex* m_next;
        int m_index;  // +0x10
    };

    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];  // +0x10
    };

    struct Edge
    {
        // Successor and predecessor of a corner index (0..2), packed two bits per entry.
        static int NextIndex(int index) { return static_cast<int>((static_cast<int64_t>(9) >> (index * 2)) & 3); }
        static int PrevIndex(int index) { return static_cast<int>((static_cast<int64_t>(0x12) >> (index * 2)) & 3); }

        Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        Vertex* end() const { return m_triangle->m_vertices[NextIndex(m_index)]; }
        Vertex* apex() const { return m_triangle->m_vertices[PrevIndex(m_index)]; }

        Triangle* m_triangle;
        int m_index;
    };
};

namespace hkGeometryProcessingInternals
{
    struct TJunctionsQuery
    {
        TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge);

        bool m_found;                                // +0x00
        hkSimdFloat32 m_distanceSq;                  // +0x10
        hkGeometry& m_geometry;                      // +0x20
        hkgpIndexedMeshDefinitions::Edge m_edge;     // +0x28
        int m_verticesIndex[3];                      // +0x38
        hkVector4f m_verticesPosition[3];            // +0x50
    };

    // src: PC_PDB_2019 0x14180c310
    TJunctionsQuery::TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge)
        : m_found(false), m_distanceSq(distanceSq), m_geometry(geometry), m_edge(edge)
    {
        const int startIndex = edge.start()->m_index;
        m_verticesIndex[0] = startIndex;
        const int endIndex = edge.end()->m_index;
        m_verticesIndex[1] = endIndex;
        const int apexIndex = edge.apex()->m_index;
        m_verticesIndex[2] = apexIndex;
        m_verticesPosition[0] = m_geometry.m_vertices[startIndex];
        m_verticesPosition[1] = m_geometry.m_vertices[endIndex];
        m_verticesPosition[2] = m_geometry.m_vertices[apexIndex];
    }
}
}   // namespace f4m_14180c310

// @f4 0x14180c560
// hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::~HashTable<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>   hkgeometryprocessing.h:101
namespace f4m_14180c570 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180c570 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180c570 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180c570 {
    ItemList_14180c570* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14180c570* Allocator_14180c570()
{
    return reinterpret_cast<MemoryAllocator_14180c570*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor(ListArray_14180c570* array)
{
    ItemList_14180c570* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180c570& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180c570()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180c570()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180c570

// @f4 0x14180c620
// hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::~HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>   hkgeometryprocessing.h:101
namespace f4m_14180c630 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180c630)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180c630 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180c630 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_14180c630() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c630*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180c630 {
    InnerArr_14180c630* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c630();
};

hkArray_14180c630::~hkArray_14180c630() {
    InnerArr_14180c630* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180c630();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180c630*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180c630)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180c630

// @f4 0x14180c6f0
// hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle,hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::VertexBase,hkGeometryProcessing:   hkgpabstractmesh.inl:11
namespace f4m_14180c700 {
void hkGeometryProcessing_PoolAllocator_dtor(void*);
void hkgpAbstractMeshDefinitions_List_reset(void*);

void hkgpAbstractMeshDefinitions_List_dtor(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor(apArg1);
}
}   // namespace f4m_14180c700

// @f4 0x14180c710
// hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex,hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::VertexBase,hkGeometryProcessing::P   hkgpabstractmesh.inl:11
namespace f4m_14180c720 {
void hkGeometryProcessing_PoolAllocator_dtor_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);

void hkgpAbstractMeshDefinitions_List_dtor_2(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_2(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_2(apArg1);
}
}   // namespace f4m_14180c720

// @f4 0x14180c730
// hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle,32,hkContainerHeapAllocator>::~PoolAllocator<hkgpIndexedMeshDefinitions::Triangle,32,hkContainerHeapAllocator>   hkgeometryprocessing.inl:101
namespace f4m_14180c740 {
// src: PC_PDB_2019 0x14180c740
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

class PoolD_14180c740
{
public:
	PoolBlock* m_pFreeList;

	~PoolD_14180c740();
};

// src: PC_PDB_2019 0x14180c740
PoolD_14180c740::~PoolD_14180c740()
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
}   // namespace f4m_14180c740

// @f4 0x14180c7a0
// hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex,32,hkContainerHeapAllocator>::~PoolAllocator<hkgpIndexedMeshDefinitions::Vertex,32,hkContainerHeapAllocator>   hkgeometryprocessing.inl:101
namespace f4m_14180c7b0 {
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
namespace hkgpIndexedMeshDefinitions { struct Vertex; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x608];
        Block* m_prev;        // 608
        Block* m_next;        // 610
        uint64_t m_numUsed;   // 618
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
typedef hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x14180c7b0
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace f4m_14180c7b0

// @f4 0x14180c810
// hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::~hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14180c820 {
// src: PC_PDB_2019 0x140060630 (twin 0x14180c820)

struct hkMemoryAllocator_14180c820 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180c820 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14180c820 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c820*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180c820<Elem_14180c820>;
}   // namespace f4m_14180c820

// @f4 0x14180c870
// hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::~hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14180c880 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c880)

struct hkMemoryAllocator_14180c880 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180c880 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14180c880 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c880() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c880*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180c880<Elem_14180c880>;
}   // namespace f4m_14180c880

// @f4 0x14180c8d0
// hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node,hkContainerHeapAllocator>::~hkArray<hkSortedTree<hkGeometryProcessingInternals::Clust   hkarray.inl:533
namespace f4m_14180c8e0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c8e0)

struct hkMemoryAllocator_14180c8e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180c8e0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14180c8e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c8e0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c8e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180c8e0<Elem_14180c8e0>;
}   // namespace f4m_14180c8e0

// @f4 0x14180c930
// hkArray<hkgpIndexedMesh::SetInfos,hkContainerHeapAllocator>::~hkArray<hkgpIndexedMesh::SetInfos,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14180c940 {
// src: PC_PDB_2019 0x141572400 (twin 0x14180c940)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180c940 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180c940 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_14180c940() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c940*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180c940 {
    InnerArr_14180c940* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c940();
};

hkArray_14180c940::~hkArray_14180c940() {
    InnerArr_14180c940* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180c940();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180c940*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180c940)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180c940

// @f4 0x14180c9f0
// hkArray<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14180ca00 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180ca00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180ca00 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180ca00 {
    ItemList_14180ca00* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14180ca00* Allocator_14180ca00()
{
    return reinterpret_cast<MemoryAllocator_14180ca00*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor(ListArray_14180ca00* array)
{
    ItemList_14180ca00* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180ca00& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180ca00()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180ca00()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180ca00

// @f4 0x14180cab0
// hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAlloc   hkarray.inl:533
namespace f4m_14180cac0 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180cac0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180cac0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180cac0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_14180cac0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180cac0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180cac0 {
    InnerArr_14180cac0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180cac0();
};

hkArray_14180cac0::~hkArray_14180cac0() {
    InnerArr_14180cac0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180cac0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180cac0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180cac0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180cac0

// @f4 0x14180cc90
// hkPointerMap<unsigned __int64,hkgpIndexedMeshDefinitions::Vertex *,hkContainerHeapAllocator>::~hkPointerMap<unsigned __int64,hkgpIndexedMeshDefinitions::Vertex *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_14180cca0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_14180cca0

// @f4 0x14180ccc0
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::~hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,
namespace f4m_14180ccd0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180ccd0)

struct hkMemoryAllocator_14180ccd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180ccd0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14180ccd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180ccd0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180ccd0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180ccd0<Elem_14180ccd0>;
}   // namespace f4m_14180ccd0

// @f4 0x14180cd20
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::~hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,   hkgpabstractmesh.inl:118
namespace f4m_14180cd30 {
extern void* DAT_142dcafd8;
extern void* DAT_142c4a7c0;

struct MeshPartA_14180cd30
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct MeshPartB_14180cd30
{
    uint64_t unk00;      
};

struct MeshObject_14180cd30
{
    void** vtable;                   
    uint64_t unk08;                  
    MeshPartA_14180cd30 partA;       
    MeshPartB_14180cd30 partB;       
};

void hkgpAbstractMeshDefinitions_List_reset(MeshPartB_14180cd30* part);
void hkGeometryProcessing_PoolAllocator_dtor(MeshPartB_14180cd30* part);
void hkgpAbstractMeshDefinitions_List_reset_2(MeshPartA_14180cd30* part);
void hkGeometryProcessing_PoolAllocator_dtor_2(MeshPartA_14180cd30* part);

void hkgpAbstractMesh_dtor(MeshObject_14180cd30* self)
{
    self->vtable = &DAT_142dcafd8;
    hkgpAbstractMeshDefinitions_List_reset(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_2(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_2(&self->partA);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_14180cd30

// @f4 0x14180cd80
// hkgpIndexedMesh::SetInfos::~SetInfos
namespace f4m_14180cd90 {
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
void hkgpIndexedMesh_SetInfos_dtor(ValueBuffer* buffer)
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
}   // namespace f4m_14180cd90

// @f4 0x14180cde0
// hkgpIndexedMesh::~hkgpIndexedMesh
namespace f4m_14180cdf0 {
class Allocator_14180cdf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_14180cdf0 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct Arr_14180cdf0 {
    Item_14180cdf0* data;
    uint32_t size;
    uint32_t capacity;
};

struct Vec_14180cdf0 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint8_t DAT_142dcafd8[];
extern uint8_t DAT_142c4a7c0[];

static inline Allocator_14180cdf0* alloc_14180cdf0()
{
    return (Allocator_14180cdf0*)hkContainerHeapAllocator_s_alloc;
}

struct Mesh_14180cdf0 {
    void** vptr;            // 0x00
    uint8_t pad08[8];       // 0x08
    uint8_t m10[0x18];      // 0x10
    uint8_t m28[0x18];      // 0x28
    Arr_14180cdf0 m40;      // 0x40
    Arr_14180cdf0 m50;      // 0x50
    uint8_t pad60[8];       // 0x60
    Vec_14180cdf0 m68;      // 0x68
    uint8_t pad78[8];       // 0x78
    Arr_14180cdf0 m80;      // 0x80
};

void hkMapBase_clearAndDeallocate(void* map, void* allocator);
void hkMapBase_dtor(void* map);
void hkgpAbstractMeshDefinitions_List_reset(void* list);
void hkGeometryProcessing_PoolAllocator_dtor(void* pool);
void hkgpAbstractMeshDefinitions_List_reset_2(void* list);
void hkGeometryProcessing_PoolAllocator_dtor_2(void* pool);

// src: PC_PDB_2019 0x14180cdf0
void hkgpIndexedMesh_dtor(Mesh_14180cdf0* mesh)
{
    Arr_14180cdf0* a80 = &mesh->m80;
    Arr_14180cdf0* a50 = &mesh->m50;
    Item_14180cdf0* items = a80->data;
    for (int i = (int)a80->size - 1; i >= 0; --i) {
        Item_14180cdf0& it = items[i];
        uint32_t cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc_14180cdf0()->Free(it.data, (cap & 0x3fffffff) * 4);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    uint32_t cap = a80->capacity;
    a80->size = 0;
    if ((int)cap >= 0)
        alloc_14180cdf0()->Free(a80->data, (cap & 0x3fffffff) * 16);
    a80->data = 0;
    a80->capacity = 0x80000000;

    cap = mesh->m68.capacity;
    mesh->m68.size = 0;
    if ((int)cap >= 0)
        alloc_14180cdf0()->Free(mesh->m68.data, (cap & 0x3fffffff) * 8);
    mesh->m68.data = 0;
    mesh->m68.capacity = 0x80000000;

    items = a50->data;
    for (int i = (int)a50->size - 1; i >= 0; --i) {
        Item_14180cdf0& it = items[i];
        cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc_14180cdf0()->Free(it.data, (cap & 0x3fffffff) * 16);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    cap = a50->capacity;
    a50->size = 0;
    if ((int)cap >= 0)
        alloc_14180cdf0()->Free(a50->data, (cap & 0x3fffffff) * 16);
    a50->data = 0;
    a50->capacity = 0x80000000;

    hkMapBase_clearAndDeallocate(&mesh->m40, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&mesh->m40);
    mesh->vptr = (void**)DAT_142dcafd8;
    hkgpAbstractMeshDefinitions_List_reset(&mesh->m28);
    hkGeometryProcessing_PoolAllocator_dtor(&mesh->m28);
    hkgpAbstractMeshDefinitions_List_reset_2(&mesh->m10);
    hkGeometryProcessing_PoolAllocator_dtor_2(&mesh->m10);
    mesh->vptr = (void**)DAT_142c4a7c0;
}
}   // namespace f4m_14180cdf0

// @f4 0x14180cfe0
// hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator delete   hkarray.h:74
namespace f4m_14180cff0 {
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
}   // namespace f4m_14180cff0

// @f4 0x14180d020
// hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::operator delete   hkarray.h:74
namespace f4m_14180d030 {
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
}   // namespace f4m_14180d030

// @f4 0x14180d060
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::operator delete   hkgpabstractmesh.h:147
namespace f4m_14180d070 {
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
}   // namespace f4m_14180d070

// @f4 0x14180d0b0
// hkgpIndexedMesh::SetInfos::operator delete   hkgpindexedmesh.h:115
namespace f4m_14180d0c0 {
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

void hkgpIndexedMesh_SetInfos_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14180d0c0

// @f4 0x14180d1b0
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::EdgeIterator::operator++   hkgpabstractmesh.h:197
namespace f4m_14180d1c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkgpAbstractMesh_EdgeIterator_next(Object*, Object2*);

void* hkgpAbstractMesh_EdgeIterator_op_increment(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m8 = apArg1->m8;
    hkgpAbstractMesh_EdgeIterator_next(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14180d1c0

// @f4 0x14180d1e0
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::EdgeIterator::operator++   hkgpabstractmesh.h:196
namespace f4m_14180d1f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkgpAbstractMesh_EdgeIterator_next(Object*);

Object* hkgpAbstractMesh_EdgeIterator_op_increment_2(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkgpAbstractMesh_EdgeIterator_next(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14180d1f0

// @f4 0x14180d230
// hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f,float> >::`scalar deleting destructor'
namespace f4m_14180d240 {
void op_delete(void *object);

extern void *DAT_142dcb008;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkGeometryProcessing_ConstFunction_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142dcb008;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_14180d240

// @f4 0x14180d260
// hkGeometryProcessing::IFunction<hkVector4f,float>::`scalar deleting destructor'
namespace f4m_14180d270 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcb008[];
void op_delete(Object*, unsigned char);

void* hkGeometryProcessing_IFunction_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dcb008;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14180d270

// @f4 0x14180d290
// hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_14180d2a0 {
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

hkArr* target_14180d2a0(hkArr* self, uint32_t flags) {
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
}   // namespace f4m_14180d2a0

// @f4 0x14180d310
// hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_14180d320 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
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
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkArray_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace f4m_14180d320

// @f4 0x14180d390
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_14180d3a0 {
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
extern unsigned char DAT_142dcafd8[];
void hkGeometryProcessing_PoolAllocator_dtor(void*);
void hkGeometryProcessing_PoolAllocator_dtor_2(void*);
void hkgpAbstractMeshDefinitions_List_reset(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dcafd8;
    hkgpAbstractMeshDefinitions_List_reset(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_2(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_2(&apArg1->m10);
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
}   // namespace f4m_14180d3a0

// @f4 0x14180d430
// hkgpIndexedMesh::SetInfos::`scalar deleting destructor'
namespace f4m_14180d440 {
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

hkArr* target_14180d440(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_14180d440

// @f4 0x14180d4b0
// hkArrayBase<hkgpIndexedMesh::EdgeMatch>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d4c0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14180d4c0)

struct hkMemoryAllocator_14180d4c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14180d4c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14180d4c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14180d4c0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14180d4c0<Elem_14180d4c0>;
}   // namespace f4m_14180d4c0

// @f4 0x14180d510
// hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d520 {
// src: PC_PDB_2019 0x14180d520

struct hkMemoryAllocator_14180d520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14180d520 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14180d520(hkArrayBase_14180d520* self, hkMemoryAllocator_14180d520* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14180d520

// @f4 0x14180d560
// hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d570 {
// src: PC_PDB_2019 0x14180d570

struct hkMemoryAllocator_14180d570 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14180d570 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14180d570(hkArrayBase_14180d570* self, hkMemoryAllocator_14180d570* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14180d570

// @f4 0x14180d5b0
// hkArrayBase<hkgpIndexedMesh::SetInfos>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d5c0 {
// src: PC_PDB_2019 0x141571400 (twin 0x14180d5c0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180d5c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14180d5c0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_14180d5c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180d5c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_14180d5c0 {
    Elem_14180d5c0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(hkMemoryAllocator_14180d5c0& alloc) {
        Elem_14180d5c0* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_14180d5c0();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_14180d5c0)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_14180d5c0(hkArrayBase_14180d5c0* a, hkMemoryAllocator_14180d5c0& alloc) {
    a->hkArrayBase_clearAndDeallocate(alloc);
}
}   // namespace f4m_14180d5c0

// @f4 0x14180d680
// hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d690 {
class Allocator_14180d690 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_14180d690 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_14180d690 {
    Item_14180d690* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180d690 {
    ItemList_14180d690* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_14180d690* GlobalAllocator_14180d690()
{
    return reinterpret_cast<Allocator_14180d690*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_2(ListArray_14180d690* array, Allocator_14180d690* allocator)
{
    ItemList_14180d690* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180d690& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_14180d690()->Free(list.data, (capacity & 0x3fffffff) * 16);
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
}   // namespace f4m_14180d690

// @f4 0x14180d750
// hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d760 {
// src: PC_PDB_2019 0x14180d760
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct HashedEdgeValue
{
	char m_pad[12];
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

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14180d760
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkArray<HashedEdgeValue, hkContainerHeapAllocator> >;
}   // namespace f4m_14180d760

// @f4 0x14180d820
// hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node>::_expandBy   hkarray.inl:351
namespace f4m_14180d830 {
// Base of the Havok memory allocator hierarchy.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();

    // Allocates (or grows, when oldMem is not null) a block of memory.
    virtual void* blockAlloc(void* oldMem, int oldNumBytes, int* newNumBytes);
};

// Result of a Havok operation: HK_SUCCESS or HK_FAILURE.
struct hkResult
{
    hkResult() : m_result(0) {}
    hkResult(int result) : m_result(result) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}

    int m_result;
};

namespace hkSortedTreeBase
{
    // Orders tree keys by value.
    struct CompareValues
    {
        bool operator()(const int& a, const int& b) const { return a < b; }
    };
}

namespace hkGeometryProcessingInternals
{
    // Queue entry for one cluster: the cluster's index and the number of clusters merged into it.
    struct ClusterQueueNode
    {
        int m_index;   // +0
        int m_count;   // +4
    };
}

// Binary tree over a fixed node capacity, stored in an array of nodes.
template <typename KEY, typename COMPARE, typename VALUE_TYPE, int SIZE>
class hkSortedTree
{
public:
    struct Node
    {
        KEY m_value;            // +0
        int m_children[2];      // +8
        int m_parent;           // +16
    };
};

// Memory services shared by the array types.
struct hkArrayUtil
{
    // Grows the storage of an array to at least newCapacity elements of sizeElem bytes.
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int newCapacity, int sizeElem);
};

// Growable array: storage pointer, element count and capacity (low 30 bits) plus flags.
template <typename T>
class hkArrayBase
{
public:
    // Adds room for n elements at the end and returns them, zeroed.
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T*  m_data;             // +0
    int m_size;             // +8
    int m_capacityAndFlags; // +12
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
                     hkSortedTreeBase::CompareValues, int, 16>::Node QueueNode;

// src: PC_PDB_2019 0x14180d830
template <typename T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    const int oldSize = m_size;
    int newSize = oldSize + n;

    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        capacity *= 2;
        if (newSize < capacity)
            newSize = capacity;
        hkArrayUtil::_reserve(alloc, this, newSize, (int)sizeof(T));
    }

    T* p = m_data + m_size;
    for (long long i = 0; i < n; ++i)
    {
        if (p)
        {
            p->m_value.m_index = 0;
            p->m_value.m_count = 0;
        }
        ++p;
    }

    m_size += n;
    return m_data + oldSize;
}

template class hkArrayBase<QueueNode>;
}   // namespace f4m_14180d830

// @f4 0x14180d8b0
// hkArrayBase<hkGeometry::Triangle>::_expandBy   hkarray.inl:351
namespace f4m_14180d8c0 {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14180d8c0
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometry { 
struct Triangle
{
    uint64_t unk00;
    uint64_t unk08;
};
} 

template hkGeometry::Triangle* hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14180d8c0

// @f4 0x14180d920
// hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne   hkarray.inl:361
namespace f4m_14180d930 {
class hkMemoryAllocator;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int reqElemSizeInBytes);
};

namespace hkGeometryProcessing {
struct SurfaceSampler {
    struct Element {
        uint64_t m_data;
    };
};
} // namespace hkGeometryProcessing

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14180d930
template <>
hkGeometryProcessing::SurfaceSampler::Element&
hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, static_cast<int>(sizeof(hkGeometryProcessing::SurfaceSampler::Element)));
    }
    return m_data[m_size++];
}
}   // namespace f4m_14180d930

// @f4 0x14180d970
// hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::_expandOne   hkarray.inl:361
namespace f4m_14180d980 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x14180d980
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // An edge hash entry; all fields start invalid (-1).
    struct HashedEdgeValue
    {
        HashedEdgeValue() : m_a(-1), m_b(-1), m_value(-1) {}

        int m_a;
        int m_b;
        int m_value;
    };
}

template hkGeometryProcessingInternals::HashedEdgeValue& hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_14180d980

// @f4 0x14180d9e0
// hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node>::_expandOne   hkarray.inl:361
namespace f4m_14180d9f0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x14180d9f0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // A cluster-merge candidate (8 bytes, zeroed on construction).
    struct ClusterQueueNode
    {
        ClusterQueueNode() : m_cost(0), m_index(0) {}

        int m_cost;
        int m_index;
    };
}

struct hkSortedTreeBase
{
    struct CompareValues;
};

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node ClusterTreeNode;
template ClusterTreeNode& hkArrayBase<ClusterTreeNode>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_14180d9f0

// @f4 0x14180da40
// hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_reserve   hkarray.inl:76
namespace f4m_14180da50 {
struct HashSlot_14180da50
{
    uint32_t value;
};

struct HashTable_14180da50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14180da50* slot, void* key, HashTable_14180da50* table, int capacity, int mode);

HashSlot_14180da50* hkArrayBase_reserve(HashTable_14180da50* table, HashSlot_14180da50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14180da50

// @f4 0x14180da90
// hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node>::_reserve   hkarray.inl:76
namespace f4m_14180daa0 {
struct HashSlot_14180da50;
struct HashTable_14180da50;

struct HashSlot_14180daa0
{
    uint32_t value;
};

struct HashTable_14180daa0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14180da50*, void*, HashTable_14180da50*, int, int);

HashSlot_14180daa0* hkArrayBase_reserve_2(HashTable_14180daa0* table, HashSlot_14180daa0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_14180da50*>(slot), key, reinterpret_cast<HashTable_14180da50*>(table), capacity, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14180daa0

// @f4 0x14180dae0
// hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator> >::_reserve   hkarray.inl:76
namespace f4m_14180daf0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14180daf0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14180daf0
template <>
hkResult hkArrayBase<Elem_14180daf0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14180daf0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14180daf0

// @f4 0x14180db30
// hkArrayBase<hkVector4f>::_reserveExactly   hkarray.inl:65
namespace f4m_14180db40 {
struct HashSlot_14180da50;
struct HashTable_14180da50;

struct HashSlot_14180db40
{
    uint32_t value;
};

struct HashTable_14180db40
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14180da50*,void*,HashTable_14180da50*,int,int);

HashSlot_14180db40* hkArrayBase_reserveExactly(HashTable_14180db40* table, HashSlot_14180db40* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        hkArrayUtil_reserve((HashSlot_14180da50*)slot, key, (HashTable_14180da50*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_14180db40

// @f4 0x14180db80
// hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_14180db90 {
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
    // src: PC_PDB_2019 0x14180db90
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

namespace hkGeometryProcessingInternals
{
    struct HashedEdgeValue
    {
        int m_a;
        int m_b;
        int m_value;
    };
}

template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14180db90

// @f4 0x14180dc80
// hkArrayBase<hkVector4f>::_setSize   hkarray.inl:319
namespace f4m_14180dc90 {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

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

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x14180dc90
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

template void hkArrayBase<hkVector4f>::_setSize(hkMemoryAllocator& alloc, int n, hkVector4f const& fill);
}   // namespace f4m_14180dc90

// @f4 0x14180e080
// hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::clear   hkgeometryprocessing.h:107
namespace f4m_14180e090 {
class MemoryAllocator_14180e090 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14180e090 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct ListArray_14180e090 {
    ItemList_14180e090* data;   
    uint32_t size;              
    uint32_t unk0c;             
    uint32_t unk10;             
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14180e090* Allocator_14180e090()
{
    return reinterpret_cast<MemoryAllocator_14180e090*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_clear(ListArray_14180e090* array)
{
    ItemList_14180e090* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180e090& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180e090()->unk20(entry.data, (capacity & 0x3fffffff) * 12);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t* sizeSlot = &array->size;
    *sizeSlot = 0;
    array->unk10 = 0;
}
}   // namespace f4m_14180e090

// @f4 0x14180e120
// hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle,32,hkContainerHeapAllocator>::clear   hkgeometryprocessing.inl:185
namespace f4m_14180e130 {
// src: PC_PDB_2019 0x14180e130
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

class PoolD_14180e130
{
public:
	PoolBlock* m_pFreeList;

	~PoolD_14180e130();
};

// src: PC_PDB_2019 0x14180e130
PoolD_14180e130::~PoolD_14180e130()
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
}   // namespace f4m_14180e130

// @f4 0x14180e190
// hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex,32,hkContainerHeapAllocator>::clear   hkgeometryprocessing.inl:185
namespace f4m_14180e1a0 {
// src: PC_PDB_2019 0x14180e1a0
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

class Pool_14180e1a0
{
public:
	PoolBlock* m_pFreeList;

	void clear();
};

// src: PC_PDB_2019 0x14180e1a0
void Pool_14180e1a0::clear()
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
}   // namespace f4m_14180e1a0

// @f4 0x14180e240
// hkArrayBase<hkgpIndexedMesh::SetInfos>::clear   hkarray.inl:90
namespace f4m_14180e250 {
// src: PC_PDB_2019 0x14180e250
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

struct CellLike_14180e250
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e250
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_14180e250>;
}   // namespace f4m_14180e250

// @f4 0x14180e2e0
// hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_14180e2f0 {
// src: PC_PDB_2019 0x14180e2f0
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

struct Edge_14180e2f0
{
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e2f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge_14180e2f0, hkContainerHeapAllocator> >;
}   // namespace f4m_14180e2f0

// @f4 0x14180e380
// hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_14180e390 {
// src: PC_PDB_2019 0x14180e390
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct HashedEdgeValue
{
	char m_pad[12];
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

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e390
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<HashedEdgeValue, hkContainerHeapAllocator> >;
}   // namespace f4m_14180e390

// @f4 0x14180e420
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::clear   hksortedtree.inl:27
namespace f4m_14180e430 {
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode
{
    ClusterQueueNode() : clusterIndex(0), cost(0.0f) {}
    int clusterIndex;
    float cost;
};
}

struct hkSortedTreeBase
{
    struct CompareValues {};
    struct Prng
    {
        void reset()
        {
            x = 123456789;
            y = 234567891;
            z = 345678912;
            w = 456789123;
            carry = 0;
        }
        unsigned int x, y, z, w, carry;
    };
};

template <class Value, class Compare, class Index, int BlockSize>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node
    {
        Value value;
        Index parent;
        Index children[2];
    };
    void clear(int numNodes);
    void preAllocateNodes(int numNodes);
    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    Index m_root;
    Index m_free;
    Prng m_prng;
};

// src: PC_PDB_2019 0x14180e430
template <>
void hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
    hkSortedTreeBase::CompareValues, int, 16>::clear(int numNodes)
{
    m_root = 0;
    m_free = 0;
    m_size = 0;
    m_prng.reset();
    m_nodes.clearAndDeallocate();
    m_nodes.expandOne();
    preAllocateNodes(numNodes);
}
}   // namespace f4m_14180e430

// @f4 0x14180e4e0
// hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e4f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14180e4f0)

struct hkMemoryAllocator_14180e4f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180e4f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14180e4f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e4f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180e4f0<Elem_14180e4f0>;
}   // namespace f4m_14180e4f0

// @f4 0x14180e540
// hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e550 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e550)

struct hkMemoryAllocator_14180e550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180e550 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14180e550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e550() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e550*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180e550<Elem_14180e550>;
}   // namespace f4m_14180e550

// @f4 0x14180e5a0
// hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e5b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e5b0)

struct hkMemoryAllocator_14180e5b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180e5b0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14180e5b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e5b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e5b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180e5b0<Elem_14180e5b0>;
}   // namespace f4m_14180e5b0

// @f4 0x14180e600
// hkArray<hkgpIndexedMesh::SetInfos,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e610 {
// src: PC_PDB_2019 0x141572400 (twin 0x14180e610)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180e610 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180e610 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_14180e610() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e610*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180e610 {
    InnerArr_14180e610* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e610();
};

hkArray_14180e610::~hkArray_14180e610() {
    InnerArr_14180e610* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180e610();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180e610*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180e610)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180e610

// @f4 0x14180e6c0
// hkArray<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e6d0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180e6d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180e6d0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180e6d0 {
    ItemList_14180e6d0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14180e6d0* Allocator_14180e6d0()
{
    return reinterpret_cast<MemoryAllocator_14180e6d0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate(ListArray_14180e6d0* array)
{
    ItemList_14180e6d0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180e6d0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180e6d0()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180e6d0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180e6d0

// @f4 0x14180e780
// hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e790 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180e790)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180e790 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180e790 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_14180e790() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e790*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180e790 {
    InnerArr_14180e790* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e790();
};

hkArray_14180e790::~hkArray_14180e790() {
    InnerArr_14180e790* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180e790();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180e790*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180e790)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180e790

// @f4 0x14180e840
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::collectLeaves   hkcddynamictree.inl:1455
namespace f4m_14180e850 {
struct TreeNode_80e850 {
    char pad[0x20];
    hkUint32 m_parent;
    hkUint32 m_left;
    hkUint32 m_right;
    hkUint32 m_pad2c;
};

struct Tree_14180e850 {
    TreeNode_80e850* m_nodes;

    hkUint32 nextNode(hkUint32 root, hkUint32 cur) const {
        if (!cur) return 0;
        if (m_nodes[cur].m_left != 0) {
            return m_nodes[cur].m_left;
        }
        hkUint32 p = m_nodes[cur].m_parent;
        hkUint32 c = cur;
        while (p != root && m_nodes[p].m_right == c) {
            c = p;
            p = m_nodes[p].m_parent;
        }
        hkUint32 next = p ? m_nodes[p].m_right : c;
        if (p == root && next == c) {
            return 0;
        }
        return next;
    }

    void hkcdDynamicTree_Tree_collectLeaves(hkUint32 root, hkArray<hkUint32>& out) const;
};

void Tree_14180e850::hkcdDynamicTree_Tree_collectLeaves(hkUint32 root, hkArray<hkUint32>& out) const {
    if (!root) {
        return;
    }
    if (m_nodes[root].m_left != 0) {
        hkUint32 cur = m_nodes[root].m_left;
        while (cur) {
            if (m_nodes[cur].m_left == 0) {
                out.pushBack(cur);
            }
            cur = nextNode(root, cur);
        }
    } else {
        out.pushBack(root);
    }
}
}   // namespace f4m_14180e850

// @f4 0x14180e9d0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::countLeaves   hkcddynamictree.inl:1414
namespace f4m_14180e9e0 {
namespace hkcdDynamicTree {
struct Node {
    float m_aabb[8];            // bounds
    unsigned int m_parent;
    unsigned int m_children0;
    unsigned int m_children1;
    unsigned int m_data;
};
struct DynamicStorage32 {
    Node* m_nodes;
    unsigned int m_pad[4];
};
template <typename S> struct Tree : S {
    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned int m_root;
    int countLeaves(unsigned int node) const;
};


// Next node in a depth-first walk below root; 0 when the walk is finished.
static inline unsigned int nextLeafStep(const Node* nodes, unsigned int root, unsigned int cur)
{
    unsigned int p = nodes[cur].m_parent;
    unsigned int prev = cur;
    while (p != root && nodes[p].m_children1 == prev) {
        prev = p;
        p = nodes[p].m_parent;
    }
    unsigned int sib = p ? nodes[p].m_children1 : prev;
    if (p == root && sib == prev) return 0;
    return sib;
}

// src: PC_PDB_2019 0x14180e9e0
template <>
int Tree<DynamicStorage32>::countLeaves(unsigned int node) const
{
    int count = 0;
    if (node != 0) {
        const Node* nodes = m_nodes;
        unsigned int cur = nodes[node].m_children0;
        if (cur != 0) {
            do {
                unsigned int child = nodes[cur].m_children0;
                count += (child == 0);
                cur = child ? child : nextLeafStep(nodes, node, cur);
            } while (cur != 0);
        } else {
            return 1;
        }
    }
    return count;
}
}
}   // namespace f4m_14180e9e0

// @f4 0x14180eae0
// hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f,float> >::evaluate   hkgeometryprocessing.h:231
namespace f4m_14180eaf0 {
struct Record_14180eaf0
{
    unsigned __int64 unk00;
    float value;
};
float hkGeometryProcessing_ConstFunction_evaluate(const Record_14180eaf0* record)
{
    return record->value;
}
}   // namespace f4m_14180eaf0

// @f4 0x14180eaf0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unaryStackless<0,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEa   hkcdtreequeriesinternals.inl:58
namespace f4m_14180eb00 {
// Real name (PC_PDB_2019): hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unaryStackless<0,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >::evaluate
// Original source file: Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp
// src: PC_PDB_2019 0x14180eb00

namespace hkcdTreeQueriesStacks
{
    struct Dynamic {};
}

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr {};

    template <class TStorage>
    struct Tree
    {
    public:
        struct NodeContext {};
    };
}

namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy {};
}

template <class TStacks, int a, int b>
class hkcdTreeQueries
{
public:
    template <class TPolicy> struct BaseWrapper {};
    template <class TPolicy> struct ClosestFromPointWrapper : public BaseWrapper<TPolicy> {};

    template <int N, class TTree, class TWrapper>
    class unaryStackless
    {
    public:
        static void evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&);
    };
};

template <class TStacks, int a, int b>
template <int N, class TTree, class TWrapper>
void hkcdTreeQueries<TStacks, a, b>::unaryStackless<N, TTree, TWrapper>::evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&)
{
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unaryStackless<0,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>
>::evaluate(
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const&,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace f4m_14180eb00

// @f4 0x14180eb00
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unaryStackless<0,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointW   hkcdtreequeriesinternals.inl:58
namespace f4m_14180eb10 {
void hkcdTreeQueries_unaryStackless_evaluate()
{
}
}   // namespace f4m_14180eb10

// @f4 0x14180eb10
// hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14180eb20 {
// src: PC_PDB_2019 0x14180eb20
// Grows the node array of a sorted tree by n nodes: it makes room for them,
// gives every new node an empty sort key and returns the first new node.
//
// Havok stand-in declarations (Havok/Common/Base/Container/Array/hkArray.h and
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp).


struct hkResult
{
	int m_enum;
	hkResult( int e ) : m_enum( e ) {}
};

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc( int numBytes );
	virtual void  blockFree( void* p, int numBytes );
	virtual void* bufAlloc( int numBytes );
	virtual void  bufFree( void* p, int numBytes );
	virtual void* blockRealloc( void* p, int oldNumBytes, int& newNumBytes );
	virtual int   getAllocatedSize( const void* p );
};

// The array utilities work on the raw storage of any hkArray.
struct hkArrayUtil
{
	static hkResult _reserve( hkMemoryAllocator& alloc, void* array, int numElements, int sizeElem );
};

// The allocator the container heap allocator hands out.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& getInstance() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkGeometryProcessingInternals
{
#pragma pack(push, 4)
	// Sort key of a queued cluster: the sort value and the cluster index.
	struct ClusterQueueNode
	{
		union
		{
			struct Key
			{
				float m_value;      // 0x00
				int   m_index;      // 0x04
			} m_key;
			unsigned long long m_bits;   // the key as one value
		};
	};
#pragma pack(pop)
}

struct hkSortedTreeBase
{
	// Orders two queue nodes: the larger value comes first.
	struct CompareValues
	{
	};
};

template <typename VALUE, typename COMPARE, typename KEY, int N>
struct hkSortedTree
{
	struct Node
	{
		VALUE m_value;         // 0x00
		int   m_children[2];   // 0x08
		int   m_parent;        // 0x10

		Node() : m_value() {}
	};
};

template <typename T>
struct hkArrayBase
{
	T*  m_data;              // 0x00
	int m_size;              // 0x08
	int m_capacityAndFlags;  // 0x0c

	static const int CAPACITY_MASK = 0x3fffffff;
};

template <typename T, typename ALLOCATOR>
struct hkArray : public hkArrayBase<T>
{
	T* expandBy( int n );
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
                     hkSortedTreeBase::CompareValues, int, 16>::Node ClusterQueueTreeNode;

template <typename T, typename ALLOCATOR>
T* hkArray<T, ALLOCATOR>::expandBy( int n )
{
	const int size = this->m_size;
	if ( ( this->m_capacityAndFlags & CAPACITY_MASK ) < size + n )
	{
		// At least double, so that repeated growth stays linear.
		const int newCapacity = ( this->m_capacityAndFlags & CAPACITY_MASK ) * 2;
		const int newSize = size + n < newCapacity ? newCapacity : size + n;
		hkArrayUtil::_reserve( ALLOCATOR::getInstance(), this, newSize, (int)sizeof(T) );
	}

	T* p = &this->m_data[this->m_size];
	for ( long long i = 0; i < n; ++i )
	{
		if ( p )
		{
			p->m_value.m_bits = 0;
		}
		++p;
	}
	this->m_size += n;
	return &this->m_data[size];
}

template struct hkArray<ClusterQueueTreeNode, hkContainerHeapAllocator>;
}   // namespace f4m_14180eb20

// @f4 0x14180ebb0
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14180ebc0 {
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
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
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
    void clearAndDeallocate();
    T* expandBy(int n);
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
class hkGeometry { public: struct Triangle { int m_a, m_b, m_c, m_material; }; };

// src: PC_PDB_2019 0x14180ebc0
template <>
hkGeometry::Triangle* hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int n) {
    int oldsize = this->m_size;
    reserve(oldsize + n);
    this->m_size += n;
    return this->m_data + oldsize;
}
}   // namespace f4m_14180ebc0

// @f4 0x14180ec20
// hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14180ec30 {
struct QwordArray_14180ec30 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_14180ec30* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_14180ec30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint32_t*>(hkContainerHeapAllocator_s_alloc), array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_14180ec30

// @f4 0x14180ec70
// hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14180ec80 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // An edge hash entry; all fields start invalid (-1).
    struct HashedEdgeValue
    {
        HashedEdgeValue() : m_a(-1), m_b(-1), m_value(-1) {}

        int m_a;
        int m_b;
        int m_value;
    };
}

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
    // src: PC_PDB_2019 0x14180ec80
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkGeometryProcessingInternals::HashedEdgeValue& hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_14180ec80

// @f4 0x14180ece0
// hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::Node,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14180ecf0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // A cluster-merge candidate (8 bytes, zeroed on construction).
    struct ClusterQueueNode
    {
        ClusterQueueNode() : m_cost(0), m_index(0) {}

        int m_cost;
        int m_index;
    };
}

struct hkSortedTreeBase
{
    struct CompareValues;
};

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node ClusterTreeNode;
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
    // src: PC_PDB_2019 0x14180ecf0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template ClusterTreeNode& hkArray<ClusterTreeNode, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_14180ecf0

// @f4 0x14180ee10
// hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::find   hkgeometryprocessing.inl:46
namespace f4m_14180ee20 {
struct hkContainerHeapAllocator {};

template <class T, class A>
class hkArray
{
public:
    int indexOf(const T& t) const
    {
        for (int i = 0; i < m_size; ++i)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals {
struct HashedEdgeValue
{
    bool operator==(const HashedEdgeValue& o) const { return m_a == o.m_a && m_b == o.m_b; }
    int m_a;
    int m_b;
    int m_c;
};
}

namespace hkGeometryProcessing {
template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    hkArray<hkArray<T, A>, A> m_buckets;
    int m_numItems;
};

// src: PC_PDB_2019 0x14180ee20
template <class T, class A>
T* HashTable<T, A>::find(int hash, const T& value)
{
    hkArray<T, A>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.m_size];
    int index = bucket.indexOf(value);
    if (index == -1)
        return 0;
    return &bucket[index];
}

template class HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>;
}
}   // namespace f4m_14180ee20

// @f4 0x14180ef00
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::getEdgeIterator   hkgpabstractmesh.h:263
namespace f4m_14180ef10 {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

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
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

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
    typedef hkgpTopology::Uid Uid;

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

        __forceinline T* getFirst() const { return (m_used); }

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

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
IndexedMeshBase::EdgeIterator IndexedMeshBase::getEdgeIterator() const
{
    return (EdgeIterator(Edge(m_triangles.getFirst(), 0)));
}
}   // namespace f4m_14180ef10

// @f4 0x14180f110
// hkcdPointTriangleDistanceSquared   hkcddistancepointtriangle.inl:18
namespace f4m_14180f120 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14180f120
hkSimdFloat32 hkcdPointTriangleDistanceSquared(const hkVector4f &point, const hkVector4f &vA,
                                               const hkVector4f &vB, const hkVector4f &vC,
                                               hkVector4f *__restrict normalOut, hkVector4f *__restrict baryOut) {
    hkVector4f p;
    p.setXYZ_W(point, hkVector4f::getConstant<HK_QUADREAL_1>());
    hkVector4f ab, ac, plane;
    ab.setSub(vB, vA);
    ac.setSub(vC, vA);
    hkVector4f normal;
    normal.setCross(ab, ac);
    normal.normalize<3>();
    plane = normal;
    plane.setPlaneConstant(vA);
    const hkSimdFloat32 distance = plane.dot<4>(p);
    hkVector4f projected;
    projected.setSubMul(p, plane, distance);
    hkVector4f planeDirection;
    planeDirection.setFlipSign(plane, distance);
    const hkVector4f epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    hkVector4f pa, pb, pc, an, bn, cn, areas;
    pa.setSub(vA, projected);
    pb.setSub(vB, projected);
    pc.setSub(vC, projected);
    hkVector4fUtil::cross_3vs1(pa, pb, pc, plane, an, bn, cn);
    hkVector4fUtil::dot3_3vs3(cn, pb, an, pc, bn, pa, areas);
    if (baryOut) {
        hkSimdFloat32 scale;
        scale.setReciprocal(areas.horizontalAdd<3>());
        baryOut->setMul(areas, scale);
    }
    if (areas.greater(epsilon).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        *normalOut = planeDirection;
        return distance * distance;
    }

    hkVector4f bc, ca, ap, bp, cp;
    bc.setSub(vC, vB);
    ca.setSub(vA, vC);
    ap.setSub(p, vA);
    bp.setSub(p, vB);
    cp.setSub(p, vC);
    hkVector4f projections, lengths, fractions;
    hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
    hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengths);
    lengths.setMax(lengths, epsilon);
    fractions.setDiv(projections, lengths);
    fractions.setClampedZeroOne(fractions);
    hkVector4f normals[3];
    normals[0].setSubMul(ap, ab, fractions.getComponent<0>());
    normals[1].setSubMul(bp, bc, fractions.getComponent<1>());
    normals[2].setSubMul(cp, ca, fractions.getComponent<2>());
    hkVector4f squared;
    hkVector4fUtil::dot3_3vs3(normals[0], normals[0], normals[1], normals[1], normals[2], normals[2], squared);
    const hkSimdFloat32 minimum = squared.horizontalMin<3>();
    hkVector4f minVector;
    minVector.setAll(minimum);
    const hkVector4fComparison closest = squared.equal(minVector);
    const int edge =
        closest.anyIsSet<hkVector4ComparisonMask::MASK_XYZ>() ? closest.getIndexOfFirstComponentSet() : -1;
    const hkVector4f separation = normals[edge];
    if (baryOut) {
        hkVector4f complement, zero;
        complement.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fractions);
        zero.setZero();
        hkMatrix3f coordinates;
        coordinates.setRows(complement, fractions, zero);
        coordinates.getColumn<1>().setPermutation<hkVectorPermutation::ZXYZ>(coordinates.getColumn<1>());
        coordinates.getColumn<2>().setPermutation<hkVectorPermutation::YZXZ>(coordinates.getColumn<2>());
        const hkVector4f bary[3] = {coordinates.getColumn<0>(), coordinates.getColumn<1>(),
                                    coordinates.getColumn<2>()};
        *baryOut = bary[edge];
    }
    *normalOut = separation;
    return minimum;
}
}   // namespace f4m_14180f120

// @f4 0x14180f590
// hkcdSupportingVertexPointsTranposed   hkcdsupportingvertex.inl:49
namespace f4m_14180f5a0 {
#define g_intVectorConstants g_intVectorConstants_f

// src: PC_PDB_2019 0x14180f5a0

class hkFourTransposedPointsf
{
	public:
		hkVector4f m_vertices[3];
};

class hkcdVertex : public hkVector4f
{
};

void hkcdSupportingVertexPointsTranposed( const hkFourTransposedPointsf* transposedVertices, int numVertexBatches, hkVector4Parameter direction, hkcdVertex* vertexOut )
{
	const hkSimdReal d0 = direction.getComponent<0>();
	const hkSimdReal d1 = direction.getComponent<1>();
	const hkSimdReal d2 = direction.getComponent<2>();

	hkVector4 bestDot;
	{
		hkVector4 x; x.setMul( d0, transposedVertices[0].m_vertices[0] );
		hkVector4 y; y.setMul( d1, transposedVertices[0].m_vertices[1] );
		bestDot.setAdd( x,y );
		hkVector4 z; z.setMul( d2, transposedVertices[0].m_vertices[2] );
		bestDot.add( z );
	}
	hkIntVector curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
	hkIntVector bestIndices = curIndices;

	// get max dots four at a time
	for ( int i = 1; i < numVertexBatches; i++ )
	{
		curIndices.setAddS32( curIndices, hkIntVector::getConstant<HK_QUADINT_4>() );

		hkVector4 curDot;

		// calculate the dot product for four vertices
		{
			hkVector4 x; x.setMul( d0, transposedVertices[i].m_vertices[0] );
			hkVector4 y; y.setMul( d1, transposedVertices[i].m_vertices[1] );
			curDot.setAdd( x,y );
			hkVector4 z; z.setMul( d2, transposedVertices[i].m_vertices[2] );
			curDot.add( z );
		}

		const hkVector4Comparison comp = curDot.greater( bestDot );
		bestDot.setSelect(comp, curDot, bestDot);
		bestIndices.setSelect(comp, curIndices, bestIndices);
	}

	// find the best of the 4 we have, break ties to lower indices
	int vertexId = bestIndices.getFirstComponentAtVectorMax(bestDot);

	{
		const hkFourTransposedPointsf* fv = transposedVertices + (unsigned(vertexId)>>2);
		int a = vertexId & 3;
		(*vertexOut)(0) = fv->m_vertices[0](a);
		(*vertexOut)(1) = fv->m_vertices[1](a);
		(*vertexOut)(2) = fv->m_vertices[2](a);
		(*vertexOut).setInt24W( vertexId );
	}
}
}   // namespace f4m_14180f5a0

// @f4 0x14180f7a0
// hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::insert   hkgeometryprocessing.h:146
namespace f4m_14180f7b0 {
// src: PC_PDB_2019 0x14180f7b0
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp

class hkMemoryAllocator {};
extern "C" { extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; }

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int size);
};

struct hkContainerHeapAllocator {};

namespace hkGeometryProcessingInternals {
struct HashedEdgeValue { int m_a; int m_b; int m_c; };
}

namespace hkGeometryProcessing {

template <typename T, typename A>
struct hkArray { void* m_data; int m_size; int m_capacityAndFlags; };

template <typename T, typename A>
class HashTable {
public:
    hkArray<T, A> m_buckets;
    int m_numItems;
    T* insert(T const& value);
};

template <typename T, typename A>
T* HashTable<T, A>::insert(T const& value)
{
    unsigned int hash = ((unsigned int)value.m_b * 0x1b96a1u) ^ ((unsigned int)value.m_a * 0x6753du);
    ++this->m_numItems;
    hash &= 0x7fffffffu;
    int idx = (int)(hash % (unsigned int)this->m_buckets.m_size);
    hkArray<T, A>* bucket = &((hkArray<T, A>*)this->m_buckets.m_data)[idx];

    if (bucket->m_size == (bucket->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, bucket, sizeof(T));

    T* data = (T*)bucket->m_data;
    T* p = &data[bucket->m_size];
    if (p) { p->m_a = -1; p->m_b = -1; p->m_c = -1; }
    T* result = &((T*)bucket->m_data)[bucket->m_size];
    ++bucket->m_size;
    result->m_a = value.m_a;
    result->m_b = value.m_b;
    result->m_c = value.m_c;
    return &((T*)bucket->m_data)[bucket->m_size - 1];
}

template hkGeometryProcessingInternals::HashedEdgeValue*
HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::insert(
    hkGeometryProcessingInternals::HashedEdgeValue const&);

}
}   // namespace f4m_14180f7b0

// @f4 0x14180f870
// hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::insert   hkgeometryprocessing.inl:57
namespace f4m_14180f880 {
struct QwordArray_14180ec30;

struct Object_14180f880 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Bucket_14180f880 {
    Object_14180f880* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

struct Map_14180f880 {
    Bucket_14180f880* buckets;   
    uint32_t bucketCount;        
    uint32_t unk08;              
    uint32_t count;              
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, QwordArray_14180ec30*, uint32_t);

Object_14180f880* hkGeometryProcessing_HashTable_insert(Map_14180f880* map, uint32_t key, const Object_14180f880* entry)
{
    ++map->count;
    uint32_t index = key % map->bucketCount;
    Bucket_14180f880* bucket = &map->buckets[(int32_t)index];

    if (bucket->size == (int32_t)(bucket->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint8_t*>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<QwordArray_14180ec30*>(bucket), 0xc);

    Object_14180f880* slot = &bucket->items[bucket->size];
    if (slot != 0)
    {
        slot->unk00 = 0xffffffff;
        slot->unk04 = 0xffffffff;
        slot->unk08 = 0xffffffff;
    }

    int32_t newIndex = bucket->size;
    Object_14180f880* dest = &bucket->items[newIndex];
    bucket->size = newIndex + 1;

    dest->unk00 = entry->unk00;
    dest->unk04 = entry->unk04;
    dest->unk08 = entry->unk08;

    return &bucket->items[bucket->size - 1];
}
}   // namespace f4m_14180f880

// @f4 0x14180f920
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::insert   hksortedtree.inl:60
namespace f4m_14180f930 {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cluster it stands for and the cost it was queued with.
    struct ClusterQueueNode
    {
        unsigned int m_index;   // +0, the cluster
        int          m_value;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    int insert(const VALUE& value);
    void preAllocateNodes(int numNodes);
};

// src: PC_PDB_2019 0x14180f930
template <>
int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::insert(
    const hkGeometryProcessingInternals::ClusterQueueNode& value)
{
    typedef hkGeometryProcessingInternals::ClusterQueueNode VALUE;
    typedef hkSortedTreeBase::CompareValues COMPARE;
    typedef int INDEX;
    enum { NODE_SIZE = 16 };

    // The free list is a stack of unused node indices, linked through m_parent.
    if (m_free == 0)
    {
        preAllocateNodes(NODE_SIZE);
    }

    // Pop the first free node and give it the new key.
    const INDEX nodeIndex = m_free;
    m_free = m_nodes[m_free].m_parent;
    m_nodes[nodeIndex].m_value = value;

    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    if (current != 0)
    {
        // Walk down from the root to the leaf slot the key belongs in.
        for (;;)
        {
            int compareResult = COMPARE::compare(node.m_value.m_value, m_nodes[current].m_value.m_value);
            INDEX child = (compareResult >= 0);
            Node& currentNode = m_nodes[current];
            INDEX next = currentNode.m_children[child];
            if (next == 0)
            {
                // Empty slot: hang the node there.
                currentNode.m_children[child] = nodeIndex;
                node.m_parent = current;
                break;
            }
            current = next;
        }
    }
    else
    {
        // Empty tree: the node becomes the root.
        m_root = nodeIndex;
        node.m_parent = 0;
    }

    node.m_children[0] = 0;
    node.m_children[1] = 0;
    ++m_size;
    return nodeIndex;
}
}   // namespace f4m_14180f930

// @f4 0x14180fa10
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::insertNode   hksortedtree.inl:253
namespace f4m_14180fa20 {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cost it was queued with and the cluster it stands for.
    struct ClusterQueueNode
    {
        float m_cost;    // +0
        int   m_index;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    void insertNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x14180fa20
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::insertNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    // Walk down from the root to the leaf slot the key belongs in.
    while (current != 0)
    {
        int compareResult = COMPARE::compare(node.m_value.m_index, m_nodes[current].m_value.m_index);
        INDEX child = (compareResult >= 0);
        Node& currentNode = m_nodes[current];
        INDEX next = currentNode.m_children[child];
        if (next == 0)
        {
            // Empty slot: hang the node there and give it no children of its own.
            currentNode.m_children[child] = nodeIndex;
            node.m_parent = current;
            node.m_children[0] = 0;
            node.m_children[1] = 0;
            return;
        }
        current = next;
    }

    // Empty tree: the node becomes the root and starts unlinked.
    m_root = nodeIndex;
    Node& root = m_nodes[nodeIndex];
    root.m_parent = 0;
    root.m_children[0] = 0;
    root.m_children[1] = 0;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace f4m_14180fa20

// @f4 0x14180ff70
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::EdgeIterator::next   hkgpabstractmesh.inl:100
namespace f4m_14180ff80 {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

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
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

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
    typedef hkgpTopology::Uid Uid;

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

        __forceinline T* getFirst() const { return (m_used); }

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

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
void IndexedMeshBase::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = Edge(m_edge.triangle()->next(), 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}
}   // namespace f4m_14180ff80

// @f4 0x1418100e0
// hkGeometryProcessing::Prng::nextBaryCenter3D   hkgeometryprocessing.h:318
namespace f4m_1418100f0 {
// hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f&)
// src: PC_PDB_2019 0x1418100f0 (function name)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (Prng: nextUint32, nextReal, nextBaryCenter3D)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (every line used here reads the same)

struct hkGeometryProcessing
{
    /// KISS Based PRNG (http://www.cs.ucl.ac.uk/staff/d.jones/GoodPracticeRNG.pdf)
    struct Prng
    {
        /// Return the next unsigned int, range: [0,4294967295]
        __forceinline hkUint32 nextUint32()
        {
            m_y ^= (m_y << 5);
            m_y ^= (m_y >> 7);
            m_y ^= (m_y << 22);
            const hkInt32 t = (hkInt32)(m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32)(t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        /// Return the next hkReal, range: [0,1]
        __forceinline hkReal nextReal()
        {
            return nextUint32() / 4294967296.0f;
        }

        /// Return the next 3d bary-center.
        void nextBaryCenter3D(hkVector4f& bc);

        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };
};

void hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f& bc)
{
    const hkSimdReal x = hkSimdReal::fromFloat(nextReal()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    const hkSimdReal y = hkSimdReal::fromFloat(nextReal());
    bc.set(hkSimdReal::getConstant<HK_QUADREAL_1>() - x, x * (hkSimdReal::getConstant<HK_QUADREAL_1>() - y), x * y, hkSimdReal::getConstant<HK_QUADREAL_0>());
}
}   // namespace f4m_1418100f0

// @f4 0x141810410
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::preAllocateNodes   hksortedtree.inl:40
namespace f4m_141810420 {
extern "C" {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void* result, unsigned char* alloc, void** data, int n, int elemSize);
}

struct hkResult { int m_res; };

#pragma pack(push, 4)
struct Node {
    unsigned __int64 m_value;
    int m_children[2];
    int m_parent;
};
#pragma pack(pop)

struct hkArray {
    Node* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getSize() const { return m_size; }

    __forceinline void reserve(int n) {
        int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkResult result;
            hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, (void**)this, newSize, sizeof(Node));
        }
    }

    __forceinline void expandBy(int n) {
        int oldSize = m_size;
        reserve(m_size + n);
        Node* p = m_data + m_size;
        __int64 count64 = n;
        if (n > 0) {
            do {
                if (p)
                    p->m_value = 0;
                ++p;
            } while (--count64 != 0);
        }
        m_size += n;
    }

    __forceinline Node& operator[](int idx) { return m_data[idx]; }
};

struct SortedTree {
    hkArray m_nodes;
    int m_size;
    int m_root;
    int m_free;
};

// src: PC_PDB_2019 0x141810420
void hkSortedTree_preAllocateNodes(SortedTree* self, int count) {
    if (count) {
        int first = self->m_nodes.getSize();
        int last = first + count - 1;
        self->m_nodes.expandBy(count);
        for (int i = first; i < last; ++i) {
            self->m_nodes[i].m_parent = i + 1;
            self->m_nodes[i].m_children[0] = i;
        }
        self->m_nodes[last].m_parent = self->m_free;
        self->m_nodes[last].m_children[0] = last;
        self->m_free = first;
    }
}
}   // namespace f4m_141810420

// @f4 0x1418107b0
// hkcdTreeQueriesStacks::Dynamic<64,unsigned int>::push   hkcdtreequeriesstacks.inl:64
namespace f4m_1418107c0 {
struct IntArray_1418107c0
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_1418107c0* array, uint32_t allocatorTag);

int32_t* hkcdTreeQueriesStacks_Dynamic_push(IntArray_1418107c0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_1418107c0

// @f4 0x141810800
// hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>::push   hkcdtreequeriesstacks.inl:64
namespace f4m_141810810 {
struct IntArray_1418107c0;

struct QwordArray_141810810 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_1418107c0*,uint32_t);

uint64_t* hkcdTreeQueriesStacks_Dynamic_push_2(QwordArray_141810810* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_1418107c0*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141810810

// @f4 0x141810af0
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::remove   hksortedtree.inl:98
namespace f4m_141810b00 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    void hkSortedTree_remove(int32_t apArg2);
};

void hkSortedTree_removeNode(void*, int);

void Object::hkSortedTree_remove(int apArg2)
{
    hkSortedTree_removeNode(this, apArg2);
    int value2;
    (((int*)this->m0))[(__int64)apArg2 * 5 + 4] = this->m18;
    value2 = this->m18;
    this->m18 = apArg2;
    --this->m10;
}
}   // namespace f4m_141810b00

// @f4 0x141810b30
// hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,hkSortedTreeBase::CompareValues,int,16>::removeNode   hksortedtree.inl:287
namespace f4m_141810b40 {
typedef unsigned int hkUint32;
typedef int          hkInt32;

namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cost it was queued with and the cluster it stands for.
    struct ClusterQueueNode
    {
        float m_cost;    // +0
        int   m_index;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;                  // +0
    int m_size;                 // +8
    int m_capacityAndFlags;     // +12

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b) { return a < b ? -1 : (b < a ? 1 : 0); }
    };

    // Keep it simple random number source: the bit it hands out picks a side of the tree.
    struct Prng
    {
        Prng() { reset(); }
        void reset() { m_x = 123456789; m_y = 234567891; m_z = 345678912; m_w = 456789123; m_c = 0; }

        hkUint32 nextUint32()
        {
            m_y ^= (m_y<<5);
            m_y ^= (m_y>>7);
            m_y ^= (m_y<<22);
            const hkInt32 t = (hkInt32) (m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32) (t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        hkInt32 nextInt32() { return hkInt32(nextUint32() >> 1); }

        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    void removeNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x141810b40
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::removeNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX parentIndex = node.m_parent;
    // Slot that holds this node: one of its parent's children, or the root when it has no parent.
    INDEX& parentRef = parentIndex ? (m_nodes[parentIndex].m_children[0] == nodeIndex ? m_nodes[parentIndex].m_children[0] : m_nodes[parentIndex].m_children[1]) : m_root;

    if (node.m_children[0])
    {
        if (node.m_children[1])
        {
            // Two children: promote the subtree on a random side and hang the other one on its
            // deepest slot, so that repeated removals stay balanced.
            const int side = m_prng.nextInt32() & 1;
            const int opp = 1 - side;

            INDEX sideIndex = node.m_children[side];
            while (m_nodes[sideIndex].m_children[opp]) sideIndex = m_nodes[sideIndex].m_children[opp];

            m_nodes[sideIndex].m_children[opp]      =   node.m_children[opp];
            m_nodes[node.m_children[opp]].m_parent  =   sideIndex;

            parentRef                   =   node.m_children[side];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef                   =   node.m_children[0];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
    }
    else
    {
        if (node.m_children[1])
        {
            parentRef                   =   node.m_children[1];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef   =   0;
        }
    }

    node.m_parent       =   0;
    node.m_children[0]  =   nodeIndex;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace f4m_141810b40

// @f4 0x141810ce0
// hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141810cf0 {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141810cf0

// @f4 0x141810d40
// hkArray<hkVector4f,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141810d50 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
// src: PC_PDB_2019 0x141810d50
template <>
hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkVector4f));
    return HK_SUCCESS;
}
}   // namespace f4m_141810d50

// @f4 0x141810d90
// hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle,hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::VertexBase,hkGeometryProcessing:   hkgpabstractmesh.inl:18
namespace f4m_141810da0 {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block, int numBytes) throw();   // 0x10
};

class hkMemoryAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocatorImpl hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0xe08];
        Pool* m_prev;       // 0xe08
        Pool* m_next;       // 0xe10
        char pad[8];
    };

    Pool* m_firstPool;
};

}

namespace hkgpIndexedMeshDefinitions {
struct Triangle { char data[0x10]; };
struct Vertex { char data[0x10]; };
struct VertexBase { char data[0x10]; };
}

namespace hkgpAbstractMeshDefinitions {

template <typename T, typename Base, typename Allocator>
struct List
{
    struct Item : Base { };

    void reset();

    Allocator m_allocator;      // 0x00
    T* m_used;                  // 0x08
    int m_numUsed;              // 0x10
    unsigned int m_uid;         // 0x14
};

}

using namespace hkGeometryProcessing;
using namespace hkgpIndexedMeshDefinitions;
using namespace hkgpAbstractMeshDefinitions;

typedef PoolAllocator<Vertex, 32, hkContainerHeapAllocator> VertexPool;
typedef PoolAllocator<Triangle, 32, hkContainerHeapAllocator> TrianglePool;

// src: PC_PDB_2019 0x141810da0
template <>
void List<Triangle, List<Vertex, VertexBase, VertexPool>::Item, TrianglePool>::reset()
{
    while (m_allocator.m_firstPool)
    {
        TrianglePool::Pool* pool = m_allocator.m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_allocator.m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(pool, sizeof(TrianglePool::Pool));
    }
    m_used = 0;
    m_numUsed = 0;
}
}   // namespace f4m_141810da0

// @f4 0x141810e20
// hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex,hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::VertexBase,hkGeometryProcessing::P   hkgpabstractmesh.inl:18
namespace f4m_141810e30 {
// Clears a doubly linked list of pool-allocated items and resets its counters.
// src: PC_PDB_2019 0x141810e30

struct hkgpVertexItem {
    char vertex[0x608];
    hkgpVertexItem* pPrev;   // +0x608
    hkgpVertexItem* pNext;   // +0x610
};

struct hkPoolAllocatorVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*deallocate)(void* self, void* p, unsigned int size);
};

struct hkPoolAllocator {
    hkPoolAllocatorVtbl* vtbl;
};

struct hkgpVertexList {
    hkgpVertexItem* pHead;   // +0x00
    uint64_t count;          // +0x08
    uint32_t extra;          // +0x10
};

extern "C" hkPoolAllocator hkContainerHeapAllocator_s_alloc;

void hkgpAbstractMeshDefinitions_List_reset_2(hkgpVertexList* list)
{
    while (list->pHead != 0)
    {
        hkgpVertexItem* p = list->pHead;
        if (p->pPrev != 0)
            p->pPrev->pNext = p->pNext;
        else
            list->pHead = p->pNext;
        if (p->pNext != 0)
            p->pNext->pPrev = p->pPrev;
        hkContainerHeapAllocator_s_alloc.vtbl->deallocate(&hkContainerHeapAllocator_s_alloc, p, 0x620);
    }
    list->count = 0;
    list->extra = 0;
}
}   // namespace f4m_141810e30

// @f4 0x141810eb0
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::reset   hkgpabstractmesh.inl:127
namespace f4m_141810ec0 {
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

void hkgpAbstractMesh_reset(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_2(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset(&apArg1->m28);
}
}   // namespace f4m_141810ec0

// @f4 0x141810f00
// hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::setBucketsCount   hkgeometryprocessing.inl:24
namespace f4m_141810f10 {
struct Elem12 {
    char pad[12];
};

struct BucketTable {
    hkArray<hkArray<Elem12>> m_buckets;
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
}   // namespace f4m_141810f10

// @f4 0x1418110c0
// hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1418110d0 {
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
    // src: PC_PDB_2019 0x1418110d0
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

namespace hkGeometryProcessingInternals
{
    struct HashedEdgeValue
    {
        int m_a;
        int m_b;
        int m_value;
    };
}

template void hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_1418110d0

// @f4 0x1418111c0
// hkArray<hkVector4f,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_1418111d0 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x1418111d0
template <>
void hkArray<hkVector4f, hkContainerHeapAllocator>::setSize(int size, const hkVector4f& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkVector4f));
    }
    int count = size - m_size;
    hkVector4f* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        dest[i].m_quad = fill.m_quad;
    }
    m_size = size;
}
}   // namespace f4m_1418111d0

// @f4 0x141811310
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::update   hkcddynamictree.inl:193
namespace f4m_141811320 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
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
    void releaseNode(hkUlong id) {
        *reinterpret_cast<hkUlong *>(&m_nodes[static_cast<int>(id)]) = m_firstFree;
        m_firstFree = id;
    }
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

    CodecRawUlong *getNode(hkUlong index) { return m_nodes.begin() + index; }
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
    void update(hkUlong leaf, const hkAabb &aabb);
};
template <>
// src: PC_PDB_2019 0x141811320
void Tree<DynamicStoragePtr>::update(hkUlong leaf, const hkAabb &aabb) {
    CodecRawUlong *oldLeaf = getNode(leaf);
    const hkAabb oldBounds = oldLeaf->m_aabb;
    if (leaf != m_root) {
        CodecRawUlong *parent = getNode(oldLeaf->m_parent);
        CodecRawUlong *sibling = getNode(parent->m_children[1 - (parent->m_children[1] == leaf)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            hkUlong side = getNode(parent->m_parent)->m_children[1] == oldLeaf->m_parent;
            getNode(parent->m_parent)->m_children[side] = getIndex(sibling);
            releaseNode(oldLeaf->m_parent);
            CodecRawUlong *ancestor = getNode(sibling->m_parent);
            do {
                hkUlong next = ancestor->m_parent;
                CodecRawUlong *n = getNode(getIndex(ancestor));
                hkAabb combined;
                getNode(n->getChild(0))->getAabb(combined);
                combined.includeAabb(getNode(n->getChild(1))->m_aabb);
                n->setAabb(combined);
                if (combined.contains(oldBounds) || !next)
                    break;
                ancestor = getNode(next);
            } while (ancestor);
        } else {
            releaseNode(m_root);
            m_root = getIndex(sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    getNode(leaf)->setAabb(aabb);
    internalInsert(leaf, m_root);
}
}
}   // namespace f4m_141811320

// @f4 0x142bfcab0
// `hkGeometryProcessing::generateUniformDistribution'::`2'::`dynamic atexit destructor for 'unityFunction''
namespace f4m_142bfcac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dcb008;
extern void* unityFunction_f;

void generateUniformDistribution_2_destroy_unityFunction()
{
    unityFunction_f = &DAT_142dcb008;
}
}   // namespace f4m_142bfcac0
