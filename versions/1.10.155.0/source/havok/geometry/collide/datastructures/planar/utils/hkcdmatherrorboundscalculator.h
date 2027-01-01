#pragma once
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkVector4dComparison;

struct hkcdMathErrorBoundsCalculator {
    struct Scalar {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setAdd(const hkcdMathErrorBoundsCalculator::Scalar &, const hkcdMathErrorBoundsCalculator::Scalar &);
        void setMul(const hkcdMathErrorBoundsCalculator::Scalar &, const hkcdMathErrorBoundsCalculator::Scalar &);
        void setReciprocal(const hkcdMathErrorBoundsCalculator::Scalar &);
        void setDiv(const hkcdMathErrorBoundsCalculator::Scalar &, const hkcdMathErrorBoundsCalculator::Scalar &);
        hkSimdDouble64 m_val;  // 0x0
        hkSimdDouble64 m_err;  // 0x10
    };
    struct Vector {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void set(const hkcdMathErrorBoundsCalculator::Scalar &, const hkcdMathErrorBoundsCalculator::Scalar &, const hkcdMathErrorBoundsCalculator::Scalar &, const hkcdMathErrorBoundsCalculator::Scalar &);
        void set(const hkVector4d &);
        void setAdd(const hkcdMathErrorBoundsCalculator::Vector &, const hkcdMathErrorBoundsCalculator::Vector &);
        void setMul(const hkcdMathErrorBoundsCalculator::Vector &, const hkcdMathErrorBoundsCalculator::Vector &);
        void setNeg(const hkcdMathErrorBoundsCalculator::Vector &);
        void setSub(const hkcdMathErrorBoundsCalculator::Vector &, const hkcdMathErrorBoundsCalculator::Vector &);
        void setCross(const hkcdMathErrorBoundsCalculator::Vector &, const hkcdMathErrorBoundsCalculator::Vector &);
        void setFlipSign(const hkcdMathErrorBoundsCalculator::Vector &, const hkVector4dComparison &);
        hkVector4d m_val;  // 0x0
        hkVector4d m_err;  // 0x20
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void ulp(const hkSimdDouble64 &, hkSimdDouble64 &);
    static void ulp(const hkVector4d &, hkVector4d &);
};
