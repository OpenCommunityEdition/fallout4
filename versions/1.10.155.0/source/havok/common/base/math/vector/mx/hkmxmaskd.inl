#pragma once
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hkMxMaskd_Implementation {

HK_MX_UNROLL(setAndH, (hkVector4dComparison *m, const hkVector4dComparison *m0, const hkVector4dComparison *m1), (m, m0, m1), m[i].setAnd(m0[i], m1[i]))
HK_MX_UNROLL(setOrH, (hkVector4dComparison *m, const hkVector4dComparison *m0, const hkVector4dComparison *m1), (m, m0, m1), m[i].setOr(m0[i], m1[i]))

}  // namespace hkMxMaskd_Implementation

template <int N>
__forceinline void hkMxMaskd<N>::setAnd(const hkMxMaskd<N> &m0, const hkMxMaskd<N> &m1) {
    hkMxMaskd_Implementation::setAndH<N>(m_comp.c, m0.m_comp.c, m1.m_comp.c);
}

template <int N>
__forceinline void hkMxMaskd<N>::setOr(const hkMxMaskd<N> &m0, const hkMxMaskd<N> &m1) {
    hkMxMaskd_Implementation::setOrH<N>(m_comp.c, m0.m_comp.c, m1.m_comp.c);
}
