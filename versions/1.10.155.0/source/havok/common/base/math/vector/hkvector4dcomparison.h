#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/types/sse/hkssemathtypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4dComparison;

namespace hkCompileError {

template <int N>
struct HK_VECTORdCOMPARISON_ILLEGAL_MASK_VALUE {
};

template <int N>
struct HK_VECTORdCOMPARISON_SUBINDEX_OUT_OF_RANGE {
};

}  // namespace hkCompileError

class hkVector4dComparison {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVector4dComparison);
    hkVector4dComparison() {}
    static const hkVector4dComparison convert(const hkQuadDouble64 &x);
    static hkVector4ComparisonMask::Mask getMaskForComponent(int i);
    int getIndexOfLastComponentSet() const;
    int getIndexOfFirstComponentSet() const;
    void setAnd(const hkVector4dComparison &a, const hkVector4dComparison &b);
    void setAndNot(const hkVector4dComparison &a, const hkVector4dComparison &b);
    void setXor(const hkVector4dComparison &a, const hkVector4dComparison &b);
    void setOr(const hkVector4dComparison &a, const hkVector4dComparison &b);
    void setNot(const hkVector4dComparison &a);
    void setSelect(const hkVector4dComparison &comp, const hkVector4dComparison &trueValue, const hkVector4dComparison &falseValue);
    void set(hkVector4ComparisonMask::Mask m);
    template <int M> void set();
    template <int M> void setSelect(const hkVector4dComparison &trueValue, const hkVector4dComparison &falseValue);
    template <int M> unsigned int allAreSet() const;
    template <int M> unsigned int anyIsSet() const;
    template <int M> hkVector4ComparisonMask::Mask getMask() const;
    template <int N> const hkVector4dComparison horizontalAnd() const;
    template <int N> const hkVector4dComparison horizontalOr() const;
    unsigned int allAreSet() const;
    unsigned int allAreSet(hkVector4ComparisonMask::Mask m) const;
    unsigned int anyIsSet() const;
    unsigned int anyIsSet(hkVector4ComparisonMask::Mask m) const;
    hkVector4ComparisonMask::Mask getMask(hkVector4ComparisonMask::Mask m) const;
    hkVector4ComparisonMask::Mask getMask() const;
    static unsigned int getCombinedMask(const hkVector4dComparison &, const hkVector4dComparison &, const hkVector4dComparison &);
    hkQuadDouble64 m_mask;
};

#include "havok/common/base/math/vector/sse/hkssevector4comparison_d.inl"
