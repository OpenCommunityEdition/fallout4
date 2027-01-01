#pragma once

template <int N>
__forceinline void hkIntVector::store(int *p) const {
    store<N>(reinterpret_cast<unsigned int *>(p));
}

__forceinline void hkIntVector::setSignExtendS16ToS32(const hkIntVector &a) {
    m_quad = _mm_srai_epi32(_mm_slli_epi32(m_quad, 16), 16);
}

__forceinline void hkIntVector::setConvertHeadU16ToU32(const hkIntVector &a) {
    hkIntVector zero;
    zero.setZero();
    setMergeHead16(a, zero);
}

__forceinline void hkIntVector::setConvertHeadS16ToS32(const hkIntVector &a) {
    setConvertHeadU16ToU32(a);
    setSignExtendS16ToS32(*this);
}

__forceinline void hkIntVector::setConvertTailU16ToU32(const hkIntVector &a) {
    hkIntVector zero;
    zero.setZero();
    setMergeTail16(a, zero);
}

__forceinline void hkIntVector::setConvertTailS16ToS32(const hkIntVector &a) {
    setConvertTailU16ToU32(a);
    setSignExtendS16ToS32(*this);
}

__forceinline void hkIntVector::storeInto24LowerBitsOfReal(hkVector4f &vOut) {
    storeAsFloat32BitRepresentation(vOut);
}
