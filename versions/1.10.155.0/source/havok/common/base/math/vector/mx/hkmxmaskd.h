#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <int N> class hkMxMaskd;

template <int N>
class hkMxMaskd {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxMaskd);
    void setAnd(const hkMxMaskd<N> &, const hkMxMaskd<N> &);
    void setOr(const hkMxMaskd<N> &, const hkMxMaskd<N> &);
    unsigned int anyIsSet() const;
    void horizontalAnd4(hkVector4dComparison &) const;
    hkMxMaskdStorage<N> m_comp;
};

#include "havok/common/base/math/vector/mx/hkmxmaskd.inl"
