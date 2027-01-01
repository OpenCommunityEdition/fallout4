#pragma once

template <int N>
__forceinline const hkVector4f &hkMxSinglef<N>::getVector() const {
    return m_single.s;
}

template <int N>
__forceinline void hkMxSinglef<N>::operator=(const hkMxSinglef<N> &v) {
    m_single.s = v.m_single.s;
}

template <int N>
__forceinline void hkMxSinglef<N>::setVector(const hkVector4f &r) {
    m_single.s = r;
}

template <int N>
__forceinline void hkMxSinglef<N>::setSimdReal(const hkSimdFloat32 &r) {
    m_single.s.setAll(r);
}

template <int N>
__forceinline void hkMxSinglef<N>::setZero() {
    m_single.s.setZero();
}

template <int N>
template <int C>
__forceinline void hkMxSinglef<N>::setConstant() {
    m_single.s = hkVector4f::getConstant<C>();
}
