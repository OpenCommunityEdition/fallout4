#pragma once
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hkMxRealf_Implementation {

HK_MX_UNROLL(setMinHR, (hkSimdFloat32 *r, const hkSimdFloat32 *r0, const hkSimdFloat32 *r1), (r, r0, r1), r[i].setMin(r0[i], r1[i]))
HK_MX_UNROLL_CLASS(setDotVHR, int, (hkSimdFloat32 *r, const hkVector4f *v0, const hkVector4f *v1), (r, v0, v1), r[i] = v1[i].dot<M>(v0[i]))
HK_MX_UNROLL_CLASS(setDotSHR, int, (hkSimdFloat32 *r, const hkVector4f &s0, const hkVector4f *v1), (r, s0, v1), r[i] = v1[i].dot<M>(s0))
HK_MX_UNROLL(setBCHR, (hkSimdFloat32 *r, const hkVector4f &v), (r, v), r[i] = v.getComponent<i>())
HK_MX_UNROLL(setBCHRS, (hkSimdFloat32 *r, const hkSimdFloat32 &s), (r, s), r[i] = s)

template <int N, int M>
struct gatherWithOffsetHR {
    static __forceinline void apply(hkSimdFloat32 *r, const void **base) {
        const float *__restrict ptr0 = static_cast<const float *>(hkAddByteOffsetConst(base[N - 1], M));
        gatherWithOffsetHR<N - 1, M>::apply(r, base);
        r[N - 1].setFromFloat(*ptr0);
    }
};

template <int M>
struct gatherWithOffsetHR<1, M> {
    static __forceinline void apply(hkSimdFloat32 *r, const void **base) {
        r[0].setFromFloat(*static_cast<const float *>(hkAddByteOffsetConst(base[0], M)));
    }
};

HK_MX_UNROLL(setConstHR, (hkSimdFloat32 *r, const hkSimdFloat32 &rC), (r, rC), r[i] = rC)
HK_MX_UNROLL(addHR, (hkSimdFloat32 *r, const hkSimdFloat32 *r0), (r, r0), r[i].add(r0[i]))
HK_MX_UNROLL(mulHR, (hkSimdFloat32 *r, const hkSimdFloat32 *r0), (r, r0), r[i].mul(r0[i]))

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct setSqrtInverseHR {
    static __forceinline void apply(hkSimdFloat32 *r, const hkSimdFloat32 *r0) {
        setSqrtInverseHR<N - 1, A, S>::apply(r, r0);
        r[N - 1] = r0[N - 1].sqrtInverse<A, S>();
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct setSqrtInverseHR<1, A, S> {
    static __forceinline void apply(hkSimdFloat32 *r, const hkSimdFloat32 *r0) { r[0] = r0[0].sqrtInverse<A, S>(); }
};

HK_MX_UNROLL(selectRH, (hkSimdFloat32 *r, const hkVector4fComparison *mask, const hkSimdFloat32 *trueValue, const hkSimdFloat32 *falseValue), (r, mask, trueValue, falseValue), r[i].setSelect(mask[i], trueValue[i], falseValue[i]))

template <int N>
__forceinline void compareLessThanHR(const hkSimdFloat32 *r, const hkVector4f *v, hkVector4fComparison *mask) {
    hkVector4f rv;
    rv.setAll(r[N - 1]);
    compareLessThanHR<N - 1>(r, v, mask);
    mask[N - 1] = rv.less(v[N - 1]);
}

template <>
__forceinline void compareLessThanHR<1>(const hkSimdFloat32 *r, const hkVector4f *v, hkVector4fComparison *mask) {
    hkVector4f rv;
    rv.setAll(r[0]);
    mask[0] = rv.less(v[0]);
}

HK_MX_UNROLL(compareGreaterThanHR, (const hkSimdFloat32 *r, const hkSimdFloat32 *r0, hkVector4fComparison *mask), (r, r0, mask), mask[i] = r[i].greater(r0[i]))
HK_MX_UNROLL(setSubHR, (hkSimdFloat32 *r, const hkSimdFloat32 *r0, const hkSimdFloat32 *r1), (r, r0, r1), r[i].setSub(r0[i], r1[i]))
HK_MX_UNROLL(setMulHR, (hkSimdFloat32 *r, const hkSimdFloat32 *r0, const hkSimdFloat32 *r1), (r, r0, r1), r[i].setMul(r0[i], r1[i]))

}  // namespace hkMxRealf_Implementation

template <int N>
__forceinline void hkMxRealf<N>::setMin(const hkMxRealf<N> &r0, const hkMxRealf<N> &r1) {
    hkMxRealf_Implementation::setMinHR<N>(m_real.r, r0.m_real.r, r1.m_real.r);
}

template <int N>
template <int L>
__forceinline void hkMxRealf<N>::setDot(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxRealf_Implementation::setDotVHR<N, L>::apply(m_real.r, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
template <int L>
__forceinline void hkMxRealf<N>::setDot(const hkMxSinglef<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxRealf_Implementation::setDotSHR<N, L>::apply(m_real.r, v0.m_single.s, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxRealf<N>::operator=(const hkMxRealf<N> &r) {
    for (int i = 0; i < N; i++) {
        m_real.r[i] = r.m_real.r[i];
    }
}

template <int N>
__forceinline void hkMxRealf<N>::setBroadcast(const hkVector4f &v) {
    hkMxRealf_Implementation::setBCHR<N>(m_real.r, v);
}

template <int N>
__forceinline void hkMxRealf<N>::setBroadcast(const hkSimdFloat32 &s) {
    hkMxRealf_Implementation::setBCHRS<N>(m_real.r, s);
}

template <int N>
template <int BYTE_OFFSET>
__forceinline void hkMxRealf<N>::gatherWithOffset(const void **const base) {
    hkMxRealf_Implementation::gatherWithOffsetHR<N, BYTE_OFFSET>::apply(m_real.r, base);
}

template <int N>
template <int I>
__forceinline const hkSimdFloat32 hkMxRealf<N>::getReal() const {
    return m_real.r[I];
}

template <int N>
template <int C>
__forceinline void hkMxRealf<N>::setConstant() {
    hkMxRealf_Implementation::setConstHR<N>(m_real.r, hkSimdFloat32::getConstant<C>());
}

template <int N>
__forceinline void hkMxRealf<N>::add(const hkMxRealf<N> &r) {
    hkMxRealf_Implementation::addHR<N>(m_real.r, r.m_real.r);
}

template <int N>
__forceinline void hkMxRealf<N>::mul(const hkMxRealf<N> &r) {
    hkMxRealf_Implementation::mulHR<N>(m_real.r, r.m_real.r);
}

template <int N>
template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkMxRealf<N>::setSqrtInverse(const hkMxRealf<N> &r) {
    hkMxRealf_Implementation::setSqrtInverseHR<N, A, S>::apply(m_real.r, r.m_real.r);
}

template <int N>
__forceinline void hkMxRealf<N>::setSelect(const hkMxMaskf<N> &mask, const hkMxRealf<N> &trueValue, const hkMxRealf<N> &falseValue) {
    hkMxRealf_Implementation::selectRH<N>(m_real.r, mask.m_comp.c, trueValue.m_real.r, falseValue.m_real.r);
}

template <int N>
__forceinline void hkMxRealf<N>::less(const hkMxVectorf<N> &v, hkMxMaskf<N> &mask) const {
    hkMxRealf_Implementation::compareLessThanHR<N>(m_real.r, v.m_vec.v, mask.m_comp.c);
}

template <int N>
__forceinline void hkMxRealf<N>::greater(const hkMxRealf<N> &r, hkMxMaskf<N> &mask) const {
    hkMxRealf_Implementation::compareGreaterThanHR<N>(m_real.r, r.m_real.r, mask.m_comp.c);
}

template <>
__forceinline void hkMxRealf<1>::storePacked(hkVector4f &vOut) const {
    vOut.setComponent<0>(m_real.r[0]);
}

template <>
__forceinline void hkMxRealf<4>::storePacked(hkVector4f &vOut) const {
    vOut.set(m_real.r[0], m_real.r[1], m_real.r[2], m_real.r[3]);
}

template <int N>
__forceinline void hkMxRealf<N>::setSub(const hkMxRealf<N> &r0, const hkMxRealf<N> &r1) {
    hkMxRealf_Implementation::setSubHR<N>(m_real.r, r0.m_real.r, r1.m_real.r);
}

template <int N>
__forceinline void hkMxRealf<N>::setMul(const hkMxRealf<N> &r0, const hkMxRealf<N> &r1) {
    hkMxRealf_Implementation::setMulHR<N>(m_real.r, r0.m_real.r, r1.m_real.r);
}
