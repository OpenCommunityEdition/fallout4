#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416a2c40
// hkcdTriangleUtil::calcBarycentricCoordinates   hkcdtriangleutil.cpp:86
namespace f4m_1416a2c50 {
extern const hkQuadFloat32 hkMath_hkSse_floatTwo;
extern const hkUint8 hkVector4Comparison_maskToFirstIndex_f[16];
extern const hkVector4f DAT_143828480;
extern const hkVector4f DAT_143828680;

namespace {

inline hkQuadFloat32 refinedReciprocal(hkQuadFloat32 value)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(value);
    const hkQuadFloat32 product = _mm_mul_ps(value, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    return _mm_mul_ps(estimate, correction);
}

}

namespace hkcdTriangleUtil {

// src: PC_PDB_2019 0x1416a2c50
void calcBarycentricCoordinates(const hkVector4f& point, const hkVector4f& a,
                                const hkVector4f& b, const hkVector4f& c,
                                hkVector4f& coordinates)
{
    hkVector4f ab, ac, normal, pa, pb, pc;
    ab.setSub(b, a);
    ac.setSub(c, a);
    normal.setCross(ab, ac);

    pa.setSub(a, point);
    pb.setSub(b, point);
    pc.setSub(c, point);

    hkVector4f pcCross, paCross, pbCross, areas;
    hkVector4fUtil::cross_3vs1(pc, pa, pb, normal, pcCross, paCross, pbCross);
    hkVector4fUtil::dot3_3vs3(pcCross, pb, paCross, pc, pbCross, pa, areas);
    const hkSimdFloat32 total = areas.horizontalAdd<3>();
    if (total.isNotEqualZero()) {
        const hkSimdFloat32 inverse = hkSimdFloat32::convert(refinedReciprocal(total.m_real));
        coordinates.setMul(inverse, areas);
    } else {
        // Project onto the longest edge of a degenerate triangle.
        hkVector4f bc, ca, ap, bp, cp;
        bc.setSub(c, b);
        ca.setSub(a, c);
        ap.setSub(point, a);
        bp.setSub(point, b);
        cp.setSub(point, c);

        hkVector4f projections, lengthsSquared;
        hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
        hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengthsSquared);

        const hkSimdFloat32 longest = lengthsSquared.horizontalMax<3>();
        hkVector4f longestVector;
        longestVector.setAll(longest);
        const int longestMask = lengthsSquared.equal(longestVector).getMask();
        const int edge = (longestMask & hkVector4ComparisonMask::MASK_XYZ) ? hkVector4Comparison_maskToFirstIndex_f[longestMask] : -1;

        hkVector4f denominators, fractions, complements, zero;
        denominators.setMax(lengthsSquared, DAT_143828680);
        const hkQuadFloat32 estimate = _mm_rcp_ps(denominators.m_quad);
        const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, _mm_mul_ps(denominators.m_quad, estimate));
        fractions.m_quad = _mm_mul_ps(_mm_mul_ps(correction, estimate), projections.m_quad);
        complements.setSub(DAT_143828480, fractions);
        zero.setZero();

        hkVector4f lastEdge = zero;
        hkVector4fUtil::transpose(complements, fractions, lastEdge);
        hkVector4f yz, zx;
        yz.setPermutation<hkVectorPermutation::ZXYZ>(fractions);
        zx.setPermutation<hkVectorPermutation::YZXZ>(lastEdge);
        hkIntVector edgeCoordinates[3];
        edgeCoordinates[2].loadAsFloat32BitRepresentation(zx);
        edgeCoordinates[1].loadAsFloat32BitRepresentation(yz);
        edgeCoordinates[0].loadAsFloat32BitRepresentation(complements);
        hkVector4f edgeWeights;
        edgeCoordinates[edge].storeAsFloat32BitRepresentation(edgeWeights);
        coordinates.setSelect(longest.greaterZero(), edgeWeights, zero);
    }
}

}
}   // namespace f4m_1416a2c50

// @f4 0x1416a31e0
// hkcdTriangleUtil::clipWithPlane   hkcdtriangleutil.cpp:314
namespace f4m_1416a31f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

// The plane-intersect edge table (hkcdTriangleUtil.cpp in the Havok 2013.2.0 SDK)
extern const hkUint8 DAT_142dc03c0[27];

namespace hkcdTriangleUtil
{
	int clipWithPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter plane, hkSimdFloat32Parameter tolerance, hkVector4f* const edgesOut);
}

// src: PC_PDB_2019 0x1416a31f0
int hkcdTriangleUtil::clipWithPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter plane, hkSimdFloat32Parameter tolerance, hkVector4f* const edgesOut)
{
	hkVector4f d012;
	{
		hkSimdFloat32 d0 = plane.dot4xyz1(a);
		hkSimdFloat32 d1 = plane.dot4xyz1(b);
		hkSimdFloat32 d2 = plane.dot4xyz1(c);

		d012.set(d0, d1, d2, d2);
	}

	{
		hkVector4f absd012; absd012.setAbs(d012);
		hkVector4f tol; tol.setAll(tolerance);

		const hkVector4fComparison cmp = absd012.less(tol);
		d012.zeroIfTrue(cmp);
	}

	int rule;
	{
		const hkVector4fComparison lt0 = d012.lessZero();
		const hkVector4fComparison gt0 = d012.greaterZero();

		const int maskLt0 = lt0.getMask();
		const int maskGt0 = gt0.getMask();

		const int c0 = ((maskLt0 & hkVector4ComparisonMask::MASK_X) | ((maskGt0 & hkVector4ComparisonMask::MASK_X) << 1)) >> hkVector4ComparisonMask::INDEX_X;
		const int c1 = ((maskLt0 & hkVector4ComparisonMask::MASK_Y) | ((maskGt0 & hkVector4ComparisonMask::MASK_Y) << 1)) >> hkVector4ComparisonMask::INDEX_Y;
		const int c2 = ((maskLt0 & hkVector4ComparisonMask::MASK_Z) | ((maskGt0 & hkVector4ComparisonMask::MASK_Z) << 1)) >> hkVector4ComparisonMask::INDEX_Z;

		rule = c0 * 9 + c1 * 3 + c2;
	}

	if ( !rule )
	{
		edgesOut[0] = a; edgesOut[1] = b;
		edgesOut[2] = b; edgesOut[3] = c;
		edgesOut[4] = c; edgesOut[5] = a;
		return 3;
	}

	if( (rule == 13) || (rule == 26) )
		return 0;

	hkVector4f factors;
	{
		hkVector4f d001, d212;
		d001.setPermutation<hkVectorPermutation::XXYY>(d012);
		d212.setPermutation<hkVectorPermutation::ZYZZ>(d012);

		hkVector4f diff;
		diff.setSub(d001, d212);

		factors.setDiv<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(d001, diff);
	}

	hkVector4f vecs[6];
	vecs[0] = a; vecs[1] = b; vecs[2] = c;
	vecs[3].setInterpolate(a, b, factors.getComponent<1>());
	vecs[4].setInterpolate(a, c, factors.getComponent<0>());
	vecs[5].setInterpolate(b, c, factors.getComponent<2>());

	{
		const hkUint8 edgeCode = DAT_142dc03c0[rule];
		const int idx0 = (edgeCode >> 4) & 0xF;
		const int idx1 = edgeCode & 0xF;
		edgesOut[0] = vecs[idx0];
		edgesOut[1] = vecs[idx1];
	}

	return 1;
}
}   // namespace f4m_1416a31f0
