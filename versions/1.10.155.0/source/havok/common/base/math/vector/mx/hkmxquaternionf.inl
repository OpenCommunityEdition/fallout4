#pragma once
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hkMxQuaternionf_Implementation {

HK_MX_UNROLL_CLASS(gatherQH, int, (hkVector4f *v, const hkQuaternionf *base), (v, base), v[i] = hkAddByteOffsetConst(base, M * i)->m_vec)
HK_MX_UNROLL_CLASS(scatterQHR, int, (const hkVector4f *v, hkRotationf *base), (v, base), hkVector4fUtil::convertQuaternionToRotation(reinterpret_cast<const hkQuaternionf &>(v[i]), *hkAddByteOffset(base, M * i)))

HK_MX_UNROLL(setMulQH, (hkQuaternionf *v, const hkQuaternionf *p, const hkQuaternionf *q), (v, p, q), v[i].setMul(p[i], q[i]))
HK_MX_UNROLL(setMulInverseQH, (hkQuaternionf *v, const hkQuaternionf *p, const hkQuaternionf *q), (v, p, q), v[i].setMulInverse(p[i], q[i]))
HK_MX_UNROLL(setInverseMulQH, (hkQuaternionf *v, const hkQuaternionf *p, const hkQuaternionf *q), (v, p, q), v[i].setInverseMul(p[i], q[i]))

}  // namespace hkMxQuaternionf_Implementation

template <int N>
__forceinline void hkMxQuaternionf<N>::setInverse(const hkMxQuaternionf<N> &q) {
    this->template setNeg<3>(q);
}

template <int N>
__forceinline void hkMxQuaternionf<N>::setMulQ(const hkMxQuaternionf<N> &p, const hkMxQuaternionf<N> &q) {
    hkMxQuaternionf_Implementation::setMulQH<N>(reinterpret_cast<hkQuaternionf *>(this->m_vec.v), reinterpret_cast<const hkQuaternionf *>(p.m_vec.v), reinterpret_cast<const hkQuaternionf *>(q.m_vec.v));
}

template <int N>
__forceinline void hkMxQuaternionf<N>::setMulInverseQ(const hkMxQuaternionf<N> &p, const hkMxQuaternionf<N> &q) {
    hkMxQuaternionf_Implementation::setMulInverseQH<N>(reinterpret_cast<hkQuaternionf *>(this->m_vec.v), reinterpret_cast<const hkQuaternionf *>(p.m_vec.v), reinterpret_cast<const hkQuaternionf *>(q.m_vec.v));
}

template <int N>
__forceinline void hkMxQuaternionf<N>::setInverseMulQ(const hkMxQuaternionf<N> &p, const hkMxQuaternionf<N> &q) {
    hkMxQuaternionf_Implementation::setInverseMulQH<N>(reinterpret_cast<hkQuaternionf *>(this->m_vec.v), reinterpret_cast<const hkQuaternionf *>(p.m_vec.v), reinterpret_cast<const hkQuaternionf *>(q.m_vec.v));
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxQuaternionf<N>::gather(const hkQuaternionf *base) {
    hkMxQuaternionf_Implementation::gatherQH<N, BYTE_ADDRESS_INCREMENT>::apply(this->m_vec.v, base);
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxQuaternionf<N>::convertAndScatter(hkRotationf *__restrict base) const {
    hkMxQuaternionf_Implementation::scatterQHR<N, BYTE_ADDRESS_INCREMENT>::apply(this->m_vec.v, base);
}
