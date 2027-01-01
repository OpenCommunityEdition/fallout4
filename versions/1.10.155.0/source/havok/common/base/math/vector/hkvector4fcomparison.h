#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4fComparison;

namespace hkCompileError {

template <int N>
struct HK_VECTORfCOMPARISON_ILLEGAL_MASK_VALUE {
};

template <int N>
struct HK_VECTORfCOMPARISON_SUBINDEX_OUT_OF_RANGE {
};

}  // namespace hkCompileError

class hkVector4fComparison {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVector4fComparison);
    hkVector4fComparison() {}
    static const hkVector4fComparison convert(const __m128 &x);
    static hkVector4ComparisonMask::Mask getMaskForComponent(int i);
    int getIndexOfLastComponentSet() const;
    int getIndexOfFirstComponentSet() const;
    void setAnd(const hkVector4fComparison &a, const hkVector4fComparison &b);
    void setAndNot(const hkVector4fComparison &a, const hkVector4fComparison &b);
    void setXor(const hkVector4fComparison &a, const hkVector4fComparison &b);
    void setOr(const hkVector4fComparison &a, const hkVector4fComparison &b);
    void setNot(const hkVector4fComparison &a);
    void setSelect(const hkVector4fComparison &comp, const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue);
    void set(hkVector4ComparisonMask::Mask m);
    template <int M> void set();
    template <int M> void setSelect(const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue);
    template <int M> unsigned int allAreSet() const;
    template <int M> unsigned int anyIsSet() const;
    template <int M> hkVector4ComparisonMask::Mask getMask() const;
    template <int N> const hkVector4fComparison horizontalAnd() const;
    unsigned int allAreSet() const;
    unsigned int allAreSet(hkVector4ComparisonMask::Mask m) const;
    unsigned int anyIsSet() const;
    unsigned int anyIsSet(hkVector4ComparisonMask::Mask m) const;
    hkVector4ComparisonMask::Mask getMask(hkVector4ComparisonMask::Mask m) const;
    hkVector4ComparisonMask::Mask getMask() const;
    static unsigned int getCombinedMask(const hkVector4fComparison &, const hkVector4fComparison &, const hkVector4fComparison &);
    __m128 m_mask;
};

#include "havok/common/base/math/vector/sse/hkssevector4comparison.inl"
