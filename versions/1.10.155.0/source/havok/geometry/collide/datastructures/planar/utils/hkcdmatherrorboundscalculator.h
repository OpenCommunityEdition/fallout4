#pragma once
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4dComparison;

struct hkcdMathErrorBoundsCalculator {
    struct Scalar {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Scalar);
        void setAdd(const Scalar &, const Scalar &);
        void setMul(const Scalar &, const Scalar &);
        void setReciprocal(const Scalar &);
        void setDiv(const Scalar &, const Scalar &);
        hkSimdDouble64 m_val;
        hkSimdDouble64 m_err;
    };
    struct Vector {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vector);
        template <int N>
        static void dot(const hkcdMathErrorBoundsCalculator::Vector &, const hkcdMathErrorBoundsCalculator::Vector &, hkcdMathErrorBoundsCalculator::Scalar &);
        template <int N>
        void getComponent(hkcdMathErrorBoundsCalculator::Scalar &) const;
        template <int N>
        void setPermutation(const hkcdMathErrorBoundsCalculator::Vector &);
        void set(const Scalar &, const Scalar &, const Scalar &, const Scalar &);
        void set(const hkVector4d &);
        void setAdd(const Vector &, const Vector &);
        void setMul(const Vector &, const Vector &);
        void setNeg(const Vector &);
        void setSub(const Vector &, const Vector &);
        void setCross(const Vector &, const Vector &);
        void setFlipSign(const Vector &, const hkVector4dComparison &);
        hkVector4d m_val;
        hkVector4d m_err;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdMathErrorBoundsCalculator);
    static void ulp(const hkSimdDouble64 &, hkSimdDouble64 &);
    static void ulp(const hkVector4d &, hkVector4d &);
};
