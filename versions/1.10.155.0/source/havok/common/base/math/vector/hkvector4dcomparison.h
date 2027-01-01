#pragma once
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
    static const hkVector4dComparison convert(const hkQuadDouble64 &);
    static hkVector4ComparisonMask::Mask getMaskForComponent(int);
    int getIndexOfLastComponentSet() const;
    int getIndexOfFirstComponentSet() const;
    void setAnd(const hkVector4dComparison &, const hkVector4dComparison &);
    void setAndNot(const hkVector4dComparison &, const hkVector4dComparison &);
    void setXor(const hkVector4dComparison &, const hkVector4dComparison &);
    void setOr(const hkVector4dComparison &, const hkVector4dComparison &);
    void setNot(const hkVector4dComparison &);
    void setSelect(const hkVector4dComparison &, const hkVector4dComparison &, const hkVector4dComparison &);
    void set(hkVector4ComparisonMask::Mask);
    unsigned int allAreSet() const;
    unsigned int allAreSet(hkVector4ComparisonMask::Mask) const;
    unsigned int anyIsSet() const;
    unsigned int anyIsSet(hkVector4ComparisonMask::Mask) const;
    hkVector4ComparisonMask::Mask getMask(hkVector4ComparisonMask::Mask) const;
    hkVector4ComparisonMask::Mask getMask() const;
    static unsigned int getCombinedMask(const hkVector4dComparison &, const hkVector4dComparison &, const hkVector4dComparison &);
    hkQuadDouble64 m_mask;
};
