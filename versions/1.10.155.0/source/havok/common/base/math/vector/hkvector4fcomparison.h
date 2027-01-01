#pragma once
#include <xmmintrin.h>
#include "havok/common/base/math/header/hkmathheaderenums.h"

class hkVector4fComparison;

namespace hkCompileError {

template <int T>
struct HK_VECTORfCOMPARISON_ILLEGAL_MASK_VALUE {
};

template <int T>
struct HK_VECTORfCOMPARISON_SUBINDEX_OUT_OF_RANGE {
};

}  // namespace hkCompileError

class hkVector4fComparison {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkVector4fComparison convert(const __m128 & x);
    static hkVector4ComparisonMask::Mask getMaskForComponent(int i);
    int getIndexOfLastComponentSet() const;
    int getIndexOfFirstComponentSet() const;
    void setAnd(const hkVector4fComparison & a, const hkVector4fComparison & b);
    void setAndNot(const hkVector4fComparison &, const hkVector4fComparison &);
    void setXor(const hkVector4fComparison &, const hkVector4fComparison &);
    void setOr(const hkVector4fComparison & a, const hkVector4fComparison & b);
    void setNot(const hkVector4fComparison & a);
    void setSelect(const hkVector4fComparison &, const hkVector4fComparison &, const hkVector4fComparison &);
    void set(hkVector4ComparisonMask::Mask m);
    unsigned int allAreSet() const;
    unsigned int allAreSet(hkVector4ComparisonMask::Mask m) const;
    unsigned int anyIsSet() const;
    unsigned int anyIsSet(hkVector4ComparisonMask::Mask m) const;
    hkVector4ComparisonMask::Mask getMask(hkVector4ComparisonMask::Mask) const;
    hkVector4ComparisonMask::Mask getMask() const;
    static unsigned int getCombinedMask(const hkVector4fComparison &, const hkVector4fComparison &, const hkVector4fComparison &);
    __m128 m_mask;  // 0x0
};
