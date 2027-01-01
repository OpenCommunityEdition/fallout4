#pragma once

extern const __declspec(align(16)) unsigned int hkPackedVector3_rounding[4];
extern const __declspec(align(16)) unsigned int hkPackedVector3_exponentMask[4];
extern const __declspec(align(16)) unsigned int hkPackedVector3_offsetCst[4];
extern const __declspec(align(16)) unsigned int hkPackedVector3_roundingCorrectionCst[4];
extern const __declspec(align(16)) unsigned int hkPackedVector8_3_rounding[4];
extern const __declspec(align(16)) unsigned int hkPackedVector3_8_offsetCst[4];
extern const __declspec(align(16)) unsigned int hkPackedVector8_3_roundingCorrectionCst[4];
extern const unsigned int hkPackedUnitVector_m_offset[4];

__forceinline void hkPackedVector3::_pack(const hkVector4f &vIn) {
    // the greatest exponent of the three
    hkVector4f rounding;
    rounding.load<4>(reinterpret_cast<const float *>(hkPackedVector3_rounding));
    hkVector4f v;
    v.setXYZ_W(vIn, hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());
    rounding.mul(v);
    hkIntVector exponent;
    exponent.load<4>(hkPackedVector3_exponentMask);
    exponent.setAnd(exponent, *reinterpret_cast<const hkIntVector *>(&rounding));
    hkIntVector other;
    other.setPermutation<hkVectorPermutation::ZWXY>(exponent);
    exponent.setMaxS32(other, exponent);
    other.setPermutation<hkVectorPermutation::YXWZ>(exponent);
    exponent.setMaxS32(exponent, other);

    hkIntVector scaled;
    scaled.load<4>(hkPackedVector3_offsetCst);
    scaled.setAddS32(scaled, *reinterpret_cast<const hkIntVector *>(&vIn));
    scaled.setSubS32(scaled, exponent);
    hkIntVector offset;
    offset.load<4>(hkPackedVector3_offsetCst);
    exponent.setSubS32(exponent, offset);
    hkIntVector correction;
    correction.load<4>(hkPackedVector3_roundingCorrectionCst);
    hkIntVector values;
    values.setConvertF32toS32(*reinterpret_cast<const hkVector4f *>(&scaled));
    correction.setAddS32(correction, values);
    const int exponentW = (exponent.getComponent<3>() + 0x3f800000) >> 16;
    m_values[0] = correction.getU16<1>();
    m_values[1] = correction.getU16<3>();
    m_values[2] = correction.getU16<5>();
    m_values[3] = static_cast<short>(exponentW);
}

__forceinline void hkPackedVector3::unpack(hkVector4f &vOut) const {
    hkIntVector packed;
    packed.loadNotAligned<2>(reinterpret_cast<const unsigned int *>(m_values));
    hkIntVector zero;
    zero.setZero();
    packed.setCombineHead16To32(packed, zero);
    hkVector4f v;
    packed.convertS32ToF32(v);
    hkIntVector exponent;
    exponent.setBroadcast<3>(packed);
    vOut.setMul(*reinterpret_cast<const hkVector4f *>(&exponent), v);
}

__forceinline void hkPackedVector8_3::_pack(const hkVector4f &vIn) {
    // the greatest exponent of the three
    hkVector4f rounding;
    rounding.load<4>(reinterpret_cast<const float *>(hkPackedVector8_3_rounding));
    hkVector4f v;
    v.setXYZ_W(vIn, hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());
    rounding.mul(v);
    hkIntVector exponent;
    exponent.load<4>(hkPackedVector3_exponentMask);
    exponent.setAnd(exponent, *reinterpret_cast<const hkIntVector *>(&rounding));
    hkIntVector other;
    other.setPermutation<hkVectorPermutation::ZWXY>(exponent);
    exponent.setMaxS32(other, exponent);
    other.setPermutation<hkVectorPermutation::YXWZ>(exponent);
    exponent.setMaxS32(exponent, other);

    hkIntVector scaled;
    scaled.load<4>(hkPackedVector3_8_offsetCst);
    scaled.setAddS32(scaled, *reinterpret_cast<const hkIntVector *>(&vIn));
    scaled.setSubS32(scaled, exponent);
    hkIntVector offset;
    offset.load<4>(hkPackedVector3_8_offsetCst);
    exponent.setSubS32(exponent, offset);
    hkIntVector correction;
    correction.load<4>(hkPackedVector8_3_roundingCorrectionCst);
    hkIntVector values;
    values.setConvertF32toS32(*reinterpret_cast<const hkVector4f *>(&scaled));
    correction.setAddS32(correction, values);
    m_values.m_u8[3] = static_cast<signed char>((exponent.getComponent<3>() * 2 + 0x7f000000) >> 24);
    m_values.m_u8[0] = static_cast<signed char>(correction.getU8<3>());
    m_values.m_u8[1] = static_cast<signed char>(correction.getU8<7>());
    m_values.m_u8[2] = static_cast<signed char>(correction.getU8<11>());
}

template <int N>
__forceinline void hkPackedUnitVector<N>::unpack(hkVector4f *__restrict vecOut) const {
    hkIntVector iv32;
    iv32.loadNotAligned<2>(reinterpret_cast<const unsigned int *>(m_vec));
    hkIntVector zero;
    zero.setZero();
    hkIntVector high32;
    high32.setCombineHead16To32(iv32, zero);
    hkIntVector packedOffset;
    packedOffset.load<4>(hkPackedUnitVector_m_offset);
    packedOffset.setAddU32(packedOffset, high32);
    hkVector4f v;
    packedOffset.convertS32ToF32(v);
    vecOut->setMul(v, hkSimdFloat32::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>());
}

template <int N>
__forceinline void hkPackedUnitVector<N>::unpackAligned16(hkVector4f *__restrict vecOut) const {
    unpack(vecOut);
}

template <int N>
__forceinline void hkPackedUnitVector<N>::pack(const hkVector4f &vIn) {
    hkVector4f v;
    v.setMul(vIn, hkSimdFloat32::getConstant<HK_QUADREAL_PACK16_UNIT_VEC>());
    hkIntVector iv32;
    iv32.setConvertF32toS32(v);
    hkIntVector packedOffset;
    packedOffset.load<4>(hkPackedUnitVector_m_offset);
    iv32.setAddU32(iv32, packedOffset);
    m_vec[0] = iv32.getU16<1>();
    m_vec[1] = iv32.getU16<3>();
    m_vec[2] = iv32.getU16<5>();
    if (N > 3) {
        m_vec[3] = iv32.getU16<7>();
    }
}
