#pragma once
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hkMxMaskf_Implementation {

HK_MX_UNROLL(setAndH, (hkVector4fComparison *m, const hkVector4fComparison *m0, const hkVector4fComparison *m1), (m, m0, m1), m[i].setAnd(m0[i], m1[i]))
HK_MX_UNROLL(setOrH, (hkVector4fComparison *m, const hkVector4fComparison *m0, const hkVector4fComparison *m1), (m, m0, m1), m[i].setOr(m0[i], m1[i]))

}  // namespace hkMxMaskf_Implementation

template <int N>
__forceinline void hkMxMaskf<N>::setAnd(const hkMxMaskf<N> &m0, const hkMxMaskf<N> &m1) {
    hkMxMaskf_Implementation::setAndH<N>(m_comp.c, m0.m_comp.c, m1.m_comp.c);
}

template <int N>
__forceinline void hkMxMaskf<N>::setOr(const hkMxMaskf<N> &m0, const hkMxMaskf<N> &m1) {
    hkMxMaskf_Implementation::setOrH<N>(m_comp.c, m0.m_comp.c, m1.m_comp.c);
}
