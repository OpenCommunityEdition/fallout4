#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <int N> class hkMxMaskf;

template <int N>
class hkMxMaskf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxMaskf);
    void setAnd(const hkMxMaskf<N> &, const hkMxMaskf<N> &);
    void setOr(const hkMxMaskf<N> &, const hkMxMaskf<N> &);
    unsigned int anyIsSet() const;
    void horizontalAnd4(hkVector4fComparison &) const;
    hkMxMaskfStorage<N> m_comp;
};

#include "havok/common/base/math/vector/mx/hkmxmaskf.inl"
