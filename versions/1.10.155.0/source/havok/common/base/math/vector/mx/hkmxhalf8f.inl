#pragma once
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hkMxHalf8f_Implementation {

template <int N>
__forceinline void packH8H(hkVector4f *h, const hkVector4f *__restrict vp0, const hkVector4f *__restrict vp1) {
    packH8H<N - 1>(h, vp0, vp1);
    hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(vp0[N - 1], vp1[N - 1], reinterpret_cast<hkHalf *>(h + N - 1));
}

template <>
__forceinline void packH8H<0>(hkVector4f *h, const hkVector4f *__restrict vp0, const hkVector4f *__restrict vp1) {
}

template <int N>
__forceinline void unpackH8H(const hkVector4f *h, hkVector4f *__restrict vp0, hkVector4f *__restrict vp1) {
    unpackH8H<N - 1>(h, vp0, vp1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(reinterpret_cast<const hkHalf *>(h + N - 1), vp0 + N - 1, vp1 + N - 1);
}

template <>
__forceinline void unpackH8H<0>(const hkVector4f *h, hkVector4f *__restrict vp0, hkVector4f *__restrict vp1) {
}

template <int N>
__forceinline void unpackFirstH8H(const hkVector4f *h, hkVector4f *vp) {
    unpackFirstH8H<N - 1>(h, vp);
    hkHalf8Util::unpackFirst(reinterpret_cast<const hkHalf *>(h + N - 1), vp[N - 1]);
}

template <>
__forceinline void unpackFirstH8H<0>(const hkVector4f *h, hkVector4f *vp) {
}

template <int N>
__forceinline void unpackSecondH8H(const hkVector4f *h, hkVector4f *vp) {
    unpackSecondH8H<N - 1>(h, vp);
    hkHalf8Util::unpackSecond(reinterpret_cast<const hkHalf *>(h + N - 1), vp[N - 1]);
}

template <>
__forceinline void unpackSecondH8H<0>(const hkVector4f *h, hkVector4f *vp) {
}

HK_MX_UNROLL(reducePrecisionH8H, (hkVector4f *v), (v), v[i].reduceToHalfPrecision())
HK_MX_UNROLL_CLASS_0(scatterH8H, (const hkVector4f *v, hkHalf *base), (v, base), *reinterpret_cast<hkVector4f *>(hkAddByteOffset(base, M * i)) = v[i], (const hkVector4f *, hkHalf *))

}  // namespace hkMxHalf8f_Implementation

template <int N>
__forceinline void hkMxHalf8<N>::pack(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxHalf8f_Implementation::packH8H<N>(reinterpret_cast<hkVector4f *>(&m_half), v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxHalf8<N>::unpack(hkMxVectorf<N> &v0, hkMxVectorf<N> &v1) const {
    hkMxHalf8f_Implementation::unpackH8H<N>(reinterpret_cast<const hkVector4f *>(&m_half), v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxHalf8<N>::unpackFirst(hkMxVectorf<N> &v) const {
    hkMxHalf8f_Implementation::unpackFirstH8H<N>(reinterpret_cast<const hkVector4f *>(&m_half), v.m_vec.v);
}

template <int N>
__forceinline void hkMxHalf8<N>::unpackSecond(hkMxVectorf<N> &v) const {
    hkMxHalf8f_Implementation::unpackSecondH8H<N>(reinterpret_cast<const hkVector4f *>(&m_half), v.m_vec.v);
}

template <int N>
__forceinline void hkMxHalf8<N>::reducePrecision(hkMxVectorf<N> &v) {
    hkMxHalf8f_Implementation::reducePrecisionH8H<N>(v.m_vec.v);
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxHalf8<N>::scatter(hkHalf *base) const {
    hkMxHalf8f_Implementation::scatterH8H<N, BYTE_ADDRESS_INCREMENT>::apply(reinterpret_cast<const hkVector4f *>(&m_half), base);
}
