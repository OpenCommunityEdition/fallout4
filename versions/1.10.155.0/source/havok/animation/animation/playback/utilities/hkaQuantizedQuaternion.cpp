#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201e640
// hkaQuantizedQuaternion::packQuaternions48   hkaquantizedquaternion.cpp:46
namespace f4m_14201e650 {
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants

extern const hkVector4f SMALLEST_MIN_REAL;
extern const hkVector4f SMALLEST_RNG_REAL;

// src: PC_PDB_2019 hkaQuantizedQuaternion
class hkaQuantizedQuaternion
{
  public:
    static void packQuaternions48(unsigned short *const dst, const hkQuaternionf &src0, const hkQuaternionf &src1,
                                  const hkQuaternionf &src2, const hkQuaternionf &src3);
};

// src: PC_PDB_2019 0x14201e650
void hkaQuantizedQuaternion::packQuaternions48(unsigned short *const dst, const hkQuaternionf &src0,
                                               const hkQuaternionf &src1, const hkQuaternionf &src2,
                                               const hkQuaternionf &src3)
{
    hkMatrix4f columns;
    columns.setCols(src0.m_vec, src1.m_vec, src2.m_vec, src3.m_vec);
    hkVector4f x, y, z, w;
    columns.getRows(x, y, z, w);
    hkVector4f normalized0, normalized1, normalized2, normalized3;
    normalized0.setSub(src0.m_vec, SMALLEST_MIN_REAL);
    normalized0.mul(SMALLEST_RNG_REAL);
    normalized1.setSub(src1.m_vec, SMALLEST_MIN_REAL);
    normalized1.mul(SMALLEST_RNG_REAL);
    normalized2.setSub(src2.m_vec, SMALLEST_MIN_REAL);
    normalized2.mul(SMALLEST_RNG_REAL);
    normalized3.setSub(src3.m_vec, SMALLEST_MIN_REAL);
    normalized3.mul(SMALLEST_RNG_REAL);
    hkIntVector q0i, q1i, q2i, q3i;
    q0i.setConvertF32toU32(normalized0);
    q1i.setConvertF32toU32(normalized1);
    q2i.setConvertF32toU32(normalized2);
    q3i.setConvertF32toU32(normalized3);

    x.setAbs(x);
    y.setAbs(y);
    z.setAbs(z);
    w.setAbs(w);
    hkVector4fComparison chooseX = y.less(x);
    x.setSelect(chooseX, x, y);
    hkIntVector indices;
    indices.setSelect(chooseX, hkIntVector::getConstant<HK_QUADINT_0>(), hkIntVector::getConstant<HK_QUADINT_1>());
    hkVector4fComparison choices[2];
    choices[0] = z.less(x);
    x.setSelect(choices[0], x, z);
    indices.setSelect(choices[0], indices, hkIntVector::getConstant<HK_QUADINT_2>());
    choices[1] = w.less(x);
    indices.setSelect(choices[1], indices, hkIntVector::getConstant<HK_QUADINT_3>());
    hkIntVector packedIndices;
    packedIndices.setConvertSaturateS32ToS16(indices, indices);
    __declspec(align(16)) hkUint16 maxj[4];
    packedIndices.store<2>(reinterpret_cast<hkUint32 *>(maxj));

    switch (maxj[0])
    {
    case 0:
        q0i.setPermutation<hkVectorPermutation::YZWX>(q0i);
        break;
    case 1:
        q0i.setPermutation<hkVectorPermutation::XZWY>(q0i);
        break;
    case 2:
        q0i.setPermutation<hkVectorPermutation::XYWZ>(q0i);
        break;
    }
    switch (maxj[1])
    {
    case 0:
        q1i.setPermutation<hkVectorPermutation::YZWX>(q1i);
        break;
    case 1:
        q1i.setPermutation<hkVectorPermutation::XZWY>(q1i);
        break;
    case 2:
        q1i.setPermutation<hkVectorPermutation::XYWZ>(q1i);
        break;
    }
    switch (maxj[2])
    {
    case 0:
        q2i.setPermutation<hkVectorPermutation::YZWX>(q2i);
        break;
    case 1:
        q2i.setPermutation<hkVectorPermutation::XZWY>(q2i);
        break;
    case 2:
        q2i.setPermutation<hkVectorPermutation::XYWZ>(q2i);
        break;
    }
    switch (maxj[3])
    {
    case 0:
        q3i.setPermutation<hkVectorPermutation::YZWX>(q3i);
        break;
    case 1:
        q3i.setPermutation<hkVectorPermutation::XZWY>(q3i);
        break;
    case 2:
        q3i.setPermutation<hkVectorPermutation::XYWZ>(q3i);
        break;
    }
    dst[0] = static_cast<hkUint16>((q0i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[0] << 15));
    dst[1] = static_cast<hkUint16>((q0i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[0] << 14) & 0x8000));
    dst[2] = static_cast<hkUint16>((q0i.m_quad.m128i_u16[4] & 0x7fff) | ((src0.m_vec(maxj[0]) < 0.0f) << 15));
    dst[3] = static_cast<hkUint16>((q1i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[1] << 15));
    dst[4] = static_cast<hkUint16>((q1i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[1] << 14) & 0x8000));
    dst[5] = static_cast<hkUint16>((q1i.m_quad.m128i_u16[4] & 0x7fff) | ((src1.m_vec(maxj[1]) < 0.0f) << 15));
    dst[6] = static_cast<hkUint16>((q2i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[2] << 15));
    dst[7] = static_cast<hkUint16>((q2i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[2] << 14) & 0x8000));
    dst[8] = static_cast<hkUint16>((q2i.m_quad.m128i_u16[4] & 0x7fff) | ((src2.m_vec(maxj[2]) < 0.0f) << 15));
    dst[9] = static_cast<hkUint16>((q3i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[3] << 15));
    dst[10] = static_cast<hkUint16>((q3i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[3] << 14) & 0x8000));
    dst[11] = static_cast<hkUint16>((q3i.m_quad.m128i_u16[4] & 0x7fff) | ((src3.m_vec(maxj[3]) < 0.0f) << 15));
}
}   // namespace f4m_14201e650

// @f4 0x14201eb60
// hkaQuantizedQuaternion::unpackQuaternions48   hkaquantizedquaternion.cpp:414
namespace f4m_14201eb70 {

extern const __m128 SMALLEST_MIN_f;   // src: PC_PDB_2019 SMALLEST_MIN, -sqrt(1/2)
extern const __m128 SMALLEST_RNG_INV_f;   // src: PC_PDB_2019 SMALLEST_RNG_INV, sqrt(2)/32766
extern const hkIntVector DAT_142dccd00;  // src: reasoned name, lanes equal to zero
extern const hkIntVector DAT_142dccd10;  // src: reasoned name, lanes equal to one
extern const hkIntVector DAT_142dccd20;  // src: reasoned name, lanes equal to two
extern const hkIntVector DAT_142dccd60;  // src: reasoned name, lanes equal to three

// src: PC_PDB_2019 0x14201eb70
class hkaQuantizedQuaternion
{
public:
    // Q14. Keep the masked values as raw lanes until both halves are combined.
    static __forceinline hkQuadFloat32 insertBits(hkVector4fComparisonParameter omitted,
        const hkQuadFloat32& component, const hkQuadFloat32& packed)
    {
        hkVector4fComparison keep;
        keep.setAndNot(hkVector4fComparison::convert(packed), omitted);
        hkVector4fComparison value;
        value.setAnd(omitted, hkVector4fComparison::convert(component));
        keep.setOr(value, keep);
        return keep.m_mask;
    }

    static void unpackQuaternions48(hkVector4f& dst0, hkVector4f& dst1, hkVector4f& dst2,
        hkVector4f& dst3, unsigned short const* const qq);
};

void hkaQuantizedQuaternion::unpackQuaternions48(hkVector4f& dst0, hkVector4f& dst1,
    hkVector4f& dst2, hkVector4f& dst3, unsigned short const* const qq)
{
    // Each load spans two packed rotations. Interleave matching 16-bit components.
    hkIntVector zero;
    zero.setZero();
    hkIntVector stream0;
    stream0.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(qq));
    hkIntVector stream1;
    stream1.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(qq + 6));
    hkIntVector high1;
    high1.setMergeTail16(stream1, zero);
    hkIntVector high0;
    high0.setMergeTail16(stream0, zero);
    hkIntVector low0;
    low0.setMergeHead16(stream0, zero);
    hkIntVector group0;
    group0.setSelect<hkVector4ComparisonMask::MASK_XY>(high0, low0);
    hkIntVector rotated0;
    rotated0.setPermutation<hkVectorPermutation::WXYZ>(group0);
    hkVector4f one; one = g_vectorfConstants[HK_QUADREAL_1];
    hkIntVector low1;
    low1.setMergeHead16(stream1, zero);
    hkIntVector group1;
    group1.setSelect<hkVector4ComparisonMask::MASK_XY>(high1, low1);
    hkIntVector pairLow;
    pairLow.setMergeHead32(low0, low1);
    hkIntVector pairHigh;
    pairHigh.setMergeTail32(low0, low1);
    hkIntVector rotated1;
    rotated1.setPermutation<hkVectorPermutation::WXYZ>(group1);
    hkIntVector rotationLow;
    rotationLow.setMergeHead32(rotated0, rotated1);
    hkIntVector rotationHigh;
    rotationHigh.setMergeTail32(rotated0, rotated1);
    hkIntVector packedFirst;
    packedFirst.setMergeHead32(pairLow, rotationLow);
    hkIntVector packedThird;
    packedThird.setMergeHead32(pairHigh, rotationHigh);
    hkVector4f step; step = SMALLEST_RNG_INV_f;
    hkIntVector packedSecond;
    packedSecond.setMergeTail32(pairLow, rotationLow);

    // The lower 15 bits of each word encode a component in [-1/sqrt(2), 1/sqrt(2)].
    hkIntVector slotLowBit;
    slotLowBit.setShiftRight16<15>(packedFirst);
    hkIntVector firstBits;
    firstBits.setShiftLeft16<1>(packedFirst);
    firstBits.setShiftRight16<1>(firstBits);
    hkVector4f first;
    firstBits.convertS32ToF32(first);
    hkVector4f bias; bias = SMALLEST_MIN_f;
    first.mul(step); first.add(bias);
    hkIntVector secondBits;
    secondBits.setShiftLeft16<1>(packedSecond);
    secondBits.setShiftRight16<1>(secondBits);
    hkVector4f second;
    secondBits.convertS32ToF32(second);
    second.mul(step); second.add(bias);

    // The top bits store a two-bit index and the sign of the missing component.
    hkIntVector slot;
    slot.setShiftRight16<15>(packedSecond);
    slot.setShiftLeft16<1>(slot);
    slot.setOr(slot, slotLowBit);
    hkIntVector thirdBits;
    thirdBits.setShiftLeft16<1>(packedThird);
    thirdBits.setShiftRight16<1>(thirdBits);
    hkIntVector signBit;
    signBit.setShiftRight16<15>(packedThird);
    signBit.setShiftLeft16<15>(signBit);
    hkVector4fComparison signIsClear = signBit.compareEqualS32(DAT_142dccd00);
    hkVector4fComparison signIsSet;
    signIsSet.setNot(signIsClear);
    hkVector4f third;
    thirdBits.convertS32ToF32(third);
    third.mul(step); third.add(bias);

    // Reconstruct the missing component using the unit length constraint.
    hkVector4f secondSq;
    secondSq.setMul(second, second);
    hkVector4f firstSq;
    firstSq.setMul(first, first);
    hkVector4f thirdSq;
    thirdSq.setMul(third, third);
    hkVector4f squareSum;
    squareSum.setAdd(secondSq, firstSq);
    squareSum.setAdd(squareSum, thirdSq);
    hkVector4f remaining;
    remaining.setSub(one, squareSum);

    // Q14. Refine the reciprocal square root before applying the stored sign.
    hkVector4f& magnitude = remaining;
    const __m128 estimate = _mm_rsqrt_ps(magnitude.m_quad);
    const __m128 halfEstimate = _mm_mul_ps(*(const __m128*)hkMath::hkSse_floatHalf, estimate);
    const __m128 normalizedSquare = _mm_mul_ps(_mm_mul_ps(estimate, magnitude.m_quad), estimate);
    hkVector4f inverseLength;
    inverseLength.m_quad = _mm_mul_ps(halfEstimate,
        _mm_sub_ps(*(const __m128*)hkMath::hkSse_floatThree, normalizedSquare));
    magnitude.setMul(magnitude, inverseLength);
    remaining.setFlipSign(remaining, signIsSet);

    // Insert the signed component at its original index in each lane.
    // Q14. Keep the partially restored Z vector available by reference for the W test.
    const hkVector4fComparison omittedX = slot.equalS32(DAT_142dccd00);
    const hkVector4fComparison omittedZ = slot.equalS32(DAT_142dccd20);
    hkVector4f selectX;
    selectX.m_quad = insertBits(omittedX, remaining.m_quad, first.m_quad);
    const hkVector4fComparison omittedY = slot.equalS32(DAT_142dccd10);
    hkVector4f partialZ;
    partialZ.m_quad = _mm_or_ps(_mm_andnot_ps(omittedZ.m_mask, second.getQuad()),
        _mm_and_ps(omittedZ.m_mask, remaining.m_quad));
    const hkVector4fComparison omittedW = slot.equalS32(DAT_142dccd60);
    hkVector4f partialY;
    partialY.m_quad = insertBits(omittedY, remaining.m_quad, second.m_quad);
    hkVector4f selectY;
    selectY.setSelect(omittedX, first, partialY);
    hkVector4f selectZ;
    selectZ.m_quad = insertBits(omittedW, third.m_quad, partialZ.getQuad());

    // Q14. Pair X and Y before restoring W. Repeat the W comparison inline
    // when keeping the original third component in the other lanes.
    hkVector4f xy01;
    xy01.m_quad = _mm_shuffle_ps(selectX.m_quad, selectY.m_quad, 0x44);
    hkVector4f xy23;
    xy23.m_quad = _mm_shuffle_ps(selectX.m_quad, selectY.m_quad, 0xEE);

    hkVector4fComparison insertedW;
    insertedW.setAnd(omittedW, hkVector4fComparison::convert(remaining.m_quad));
    const hkQuadFloat32 storedW = _mm_andnot_ps(
        slot.equalS32(DAT_142dccd60).m_mask, third.getQuad());
    hkVector4f selectW;
    selectW.m_quad = _mm_or_ps(insertedW.m_mask, storedW);

    hkVector4f zw01;
    zw01.m_quad = _mm_shuffle_ps(selectZ.m_quad, selectW.m_quad, 0x44);
    hkVector4f zw23;
    zw23.m_quad = _mm_shuffle_ps(selectZ.m_quad, selectW.m_quad, 0xEE);

    dst0.m_quad = _mm_shuffle_ps(xy01.m_quad, zw01.m_quad, 0x88);
    dst1.m_quad = _mm_shuffle_ps(xy01.m_quad, zw01.m_quad, 0xDD);
    dst2.m_quad = _mm_shuffle_ps(xy23.m_quad, zw23.m_quad, 0x88);
    dst3.m_quad = _mm_shuffle_ps(xy23.m_quad, zw23.m_quad, 0xDD);
}
}   // namespace f4m_14201eb70

// @f4 0x14201efd0
// _shuffleW   hkaquantizedquaternion.cpp:347
namespace f4m_14201efe0 {
// src: PDB functions_linked _shuffleW in hkaQuantizedQuaternion.obj (params xInOut, yInOut, zInOut, wInOut, ix, iy)
// src: Havok 2013 hkSseIntVector.inl (hkIntVector shift16/or and equalS32) and hkVector4f::setSelect in hkPlanarPrelude.h
#define g_intVectorConstants g_intVectorConstants_f
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

void shuffleW(hkVector4f& xInOut, hkVector4f& yInOut, hkVector4f& zInOut, hkVector4f& wInOut, hkVector4fParameter ix, hkVector4fParameter iy)
{
	hkVector4f ixValue(ix);
	hkVector4f iyValue(iy);

	hkIntVector ixIndex;
	ixIndex.loadAsFloat32BitRepresentation(ixValue);
	ixIndex.setShiftRight16<15>(ixIndex);
	hkIntVector index;
	index.loadAsFloat32BitRepresentation(iyValue);
	index.setShiftRight16<15>(index);
	index.setShiftLeft16<1>(index);
	index.setOr(index, ixIndex);

	const hkVector4fComparison indexIs0 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_0>());
	const hkVector4fComparison indexIs1 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_1>());
	const hkVector4fComparison indexIs2 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_2>());
	const hkVector4fComparison indexIs3 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_3>());

	hkVector4f x = xInOut;
	hkVector4f y = yInOut;
	hkVector4f z = zInOut;
	hkVector4f w = wInOut;

	xInOut.setSelect(indexIs0, w, x);
	yInOut.setSelect(indexIs1, w, y);
	yInOut.setSelect(indexIs0, x, yInOut);
	zInOut.setSelect(indexIs2, w, y);
	zInOut.setSelect(indexIs3, z, zInOut);
	wInOut.setSelect(indexIs3, w, z);
}
}   // namespace f4m_14201efe0
