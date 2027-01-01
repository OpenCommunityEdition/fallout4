#pragma once
#include "havok/common/base/types/hktrait.h"
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkMatrix3f;
class hkQTransformf;
class hkQsTransformf;
class hkQuaternionf;
class hkTransformf;
struct hkResult;

namespace hkCompileError {

template <int N>
struct HK_VECTOR4f_TEMPLATE_CONFIGURATION_NOT_IMPLEMENTED {
};

template <int N>
struct HK_VECTOR4f_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int N>
struct HK_VECTOR4f_NOT_IMPLEMENTED_FOR_THIS_VECTOR_LENGTH {
};

template <int N>
struct HK_VECTOR4f_UNSUPPORTED_VECTOR_LENGTH {
};

template <int N>
struct HK_VECTOR4f_UNKNOWN_CONSTANT {
};

}  // namespace hkCompileError

class hkVector4f {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVector4f);
    HK_DECLARE_POD_TYPE();
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkVector4f() {}
    hkVector4f(float a, float b, float c, float d);
    hkVector4f(const __m128 &q);
    hkVector4f(const hkVector4f &v);
#endif
    void operator=(const __m128 &r);
    void operator=(const hkVector4f &r);
    void set(float a, float b, float c, float d);
    void set(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &c, const hkSimdFloat32 &d);
    void setAll(const float &a);
    void setAll(const hkSimdFloat32 &a);
    void setZero();
    void zeroComponent(const int);
    void add(const hkVector4f &a);
    void sub(const hkVector4f &a);
    void mul(const hkSimdFloat32 &a);
    void mul(const hkVector4f &a);
    void div(const hkVector4f &);
    void setAdd(const hkVector4f &v0, const hkSimdFloat32 &v1);
    void setAdd(const hkVector4f &v0, const hkVector4f &v1);
    void setSub(const hkVector4f &v0, const hkSimdFloat32 &v1);
    void setSub(const hkVector4f &v0, const hkVector4f &v1);
    void setMul(const hkSimdFloat32 &r, const hkVector4f &v1);
    void setMul(const hkVector4f &r, const hkSimdFloat32 &v1);
    void setMul(const hkVector4f &r, const hkVector4f &v1);
    void setDiv(const hkVector4f &, const hkVector4f &);
    void setReciprocal(const hkVector4f &a);
    void setSqrt(const hkVector4f &);
    void setSqrtInverse(const hkVector4f &a);
    void addMul(const hkSimdFloat32 &x, const hkVector4f &y);
    void addMul(const hkVector4f &x, const hkSimdFloat32 &y);
    void addMul(const hkVector4f &x, const hkVector4f &y);
    void setAddMul(const hkVector4f &a, const hkVector4f &x, const hkSimdFloat32 &y);
    void setAddMul(const hkVector4f &a, const hkVector4f &x, const hkVector4f &y);
    void subMul(const hkSimdFloat32 &x, const hkVector4f &y);
    void subMul(const hkVector4f &x, const hkSimdFloat32 &y);
    void subMul(const hkVector4f &x, const hkVector4f &y);
    void setSubMul(const hkVector4f &a, const hkVector4f &x, const hkSimdFloat32 &y);
    void setSubMul(const hkVector4f &a, const hkVector4f &x, const hkVector4f &y);
    void setCross(const hkVector4f &v0, const hkVector4f &v1);
    void setInterpolate(const hkVector4f &v0, const hkVector4f &v1, const hkSimdFloat32 &t);
    const hkVector4fComparison less(const hkVector4f &a) const;
    const hkVector4fComparison lessEqual(const hkVector4f &a) const;
    const hkVector4fComparison greater(const hkVector4f &a) const;
    const hkVector4fComparison greaterEqual(const hkVector4f &a) const;
    const hkVector4fComparison equal(const hkVector4f &a) const;
    const hkVector4fComparison notEqual(const hkVector4f &a) const;
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison lessEqualZero() const;
    const hkVector4fComparison greaterZero() const;
    const hkVector4fComparison greaterEqualZero() const;
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison notEqualZero() const;
    const hkVector4fComparison signBitSet() const;
    const hkVector4fComparison signBitClear() const;
    void setSelect(const hkVector4fComparison &comp, const hkVector4f &trueValue, const hkVector4f &falseValue);
    void zeroIfFalse(const hkVector4fComparison &comp);
    void zeroIfTrue(const hkVector4fComparison &comp);
    void setFlipSign(const hkVector4f &v, const hkSimdFloat32 &sSign);
    void setFlipSign(const hkVector4f &v, const hkVector4f &sSign);
    void setFlipSign(const hkVector4f &v, const hkVector4fComparison &sSign);
    void setAbs(const hkVector4f &v);
    void setMin(const hkVector4f &a, const hkVector4f &b);
    void setMax(const hkVector4f &a, const hkVector4f &b);
    void setClamped(const hkVector4f &, const hkSimdFloat32 &);
    void setClamped(const hkVector4f &a, const hkVector4f &minVal, const hkVector4f &maxVal);
    void setClampedZeroOne(const hkVector4f &a);
    template <int N, hkMathAccuracyMode A> void setClampedToMaxLength(const hkVector4f &vSrc, const hkSimdFloat32 &maxLen);
    void setClampedToMaxLength(const hkVector4f &vSrc, const hkSimdFloat32 &maxLen);
    void setRotatedDir(const hkQuaternionf &, const hkVector4f &);
    void setRotatedDir(const hkMatrix3f &, const hkVector4f &);
    void setRotatedInverseDir(const hkQuaternionf &, const hkVector4f &);
    void setRotatedInverseDir(const hkMatrix3f &, const hkVector4f &);
    void setTransformedPos(const hkQTransformf &, const hkVector4f &);
    void setTransformedPos(const hkQsTransformf &, const hkVector4f &);
    void setTransformedPos(const hkTransformf &, const hkVector4f &);
    void setTransformedInversePos(const hkQTransformf &, const hkVector4f &);
    void setTransformedInversePos(const hkQsTransformf &, const hkVector4f &);
    void setTransformedInversePos(const hkTransformf &, const hkVector4f &);
    void _setRotatedDir(const hkQuaternionf &r, const hkVector4f &b);
    void _setRotatedDir(const hkMatrix3f &r, const hkVector4f &b);
    void _setRotatedInverseDir(const hkQuaternionf &r, const hkVector4f &b);
    void _setRotatedInverseDir(const hkMatrix3f &r, const hkVector4f &b);
    void _setTransformedPos(const hkQTransformf &t, const hkVector4f &b);
    void _setTransformedPos(const hkQsTransformf &t, const hkVector4f &b);
    void _setTransformedPos(const hkTransformf &t, const hkVector4f &b);
    void _setTransformedInversePos(const hkQTransformf &, const hkVector4f &);
    void _setTransformedInversePos(const hkQsTransformf &, const hkVector4f &);
    void _setTransformedInversePos(const hkTransformf &, const hkVector4f &);
    void setPlaneConstant(const hkVector4f &p);
    const hkSimdFloat32 dot4xyz1(const hkVector4f &) const;
    const hkSimdFloat32 distanceTo(const hkVector4f &p) const;
    const hkSimdFloat32 distanceToSquared(const hkVector4f &p) const;
    void setXYZ_W(const hkVector4f &xyz, const hkSimdFloat32 &w);
    void setXYZ_W(const hkVector4f &xyz, const hkVector4f &w);
    void setW(const hkSimdFloat32 &w);
    void setW(const hkVector4f &w);
    void setXYZ(const hkSimdFloat32 &xyz);
    void setXYZ(float xyz);
    void setXYZ(const hkVector4f &xyz);
    void setXYZ_0(const hkVector4f &);
    void addXYZ(const hkVector4f &xyz);
    void subXYZ(const hkVector4f &xyz);
    void setBroadcastXYZ(const int, const hkVector4f &);
    void setInt24W(int value);
    int getInt24W() const;
    int getInt16W() const;
    const float &operator()(int a) const;
    float &operator()(int a);
    const hkSimdFloat32 getComponent(const int I) const;
    const hkSimdFloat32 getW() const;
    float *getComponentAddress(int);
    const float *getComponentAddress(int) const;
    void setComponent(const int I, const hkSimdFloat32 &val);
    void broadcast(int);
    void setBroadcast(const hkVector4f &, int);
    void setBroadcast(const int, const hkVector4f &);
    static const hkVector4f &getZero();
    static const hkVector4f &getConstant(hkVectorConstant vectorConstant);
    void reduceToHalfPrecision();
    const __m128 &getQuad() const;
    __m128 &getQuad();
    void add4(const hkVector4f &v);
    void sub4(const hkVector4f &v);
    void mul4(const hkSimdFloat32 &a);
    void mul4(const hkVector4f &a);
    void div4(const hkVector4f &);
    void div4fast(const hkVector4f &);
    hkSimdFloat32 dot3(const hkVector4f &v) const;
    hkSimdFloat32 dot4(const hkVector4f &) const;
    float dot3fpu(const hkVector4f &) const;
    void setMul4(const hkSimdFloat32 &a, const hkVector4f &b);
    void setMul4(const hkVector4f &a, const hkVector4f &b);
    void _setMul3(const hkMatrix3f &, const hkVector4f &);
    void setMul3(const hkMatrix3f &a, const hkVector4f &b);
    void subMul4(const hkSimdFloat32 &a, const hkVector4f &b);
    void subMul4(const hkVector4f &a, const hkVector4f &b);
    void setSubMul4(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    void setSubMul4(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setDot3(const hkVector4f &, const hkVector4f &);
    void setDot4(const hkVector4f &, const hkVector4f &);
    void setSelect4(const hkVector4fComparison &, const hkVector4f &, const hkVector4f &);
    void select32(const hkVector4f &, const hkVector4f &, const hkVector4fComparison &);
    void setBroadcast3clobberW(const hkVector4f &, int);
    void setXYZW(const hkVector4f &, const hkSimdFloat32 &);
    void setXYZW(const hkVector4f &, const hkVector4f &);
    void setXYZ0(const hkVector4f &);
    void addMul4(const hkSimdFloat32 &a, const hkVector4f &b);
    void addMul4(const hkVector4f &a, const hkVector4f &b);
    void setZero4();
    void zeroElement(int);
    void setAll3(float x);
    void setSwapXY(const hkVector4f &);
    void setNeg3(const hkVector4f &);
    void setNeg4(const hkVector4f &v);
    void setNegMask4(const hkVector4f &, int);
    void setDiv4(const hkVector4f &, const hkVector4f &);
    void setDiv4fast(const hkVector4f &, const hkVector4f &);
    hkSimdFloat32 getSimdAt(int i) const;
    void normalize3();
    void normalize4();
    void fastNormalize3();
    void setFastNormalize3NonZero(const hkVector4f &);
    hkSimdFloat32 normalizeWithLength3();
    hkSimdFloat32 normalizeWithLength4();
    hkSimdFloat32 fastNormalizeWithLength3();
    void fastNormalize3NonZero();
    hkResult normalize3IfNotZero();
    hkBool isNormalized3(float) const;
    hkBool isNormalized4(float) const;
    hkSimdFloat32 length3() const;
    hkSimdFloat32 length4() const;
    hkSimdFloat32 lengthSquared3() const;
    hkSimdFloat32 lengthSquared4() const;
    hkSimdFloat32 lengthInverse3() const;
    hkSimdFloat32 lengthInverse4() const;
    void setMulSigns4(const hkVector4f &, const hkSimdFloat32 &);
    void setMulSigns4(const hkVector4f &, const hkVector4f &);
    void setAdd4(const hkVector4f &, const hkVector4f &);
    void setSub4(const hkVector4f &a, const hkVector4f &b);
    void setSqrtInverse4(const hkVector4f &);
    void setSqrtInverse4_7BitAccuracy(const hkVector4f &);
    void setReciprocal3(const hkVector4f &);
    void setReciprocal4(const hkVector4f &);
    void setAddMul4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &r);
    void setAddMul4(const hkVector4f &a, const hkVector4f &b, const hkVector4f &r);
    void setAbs4(const hkVector4f &);
    void setMin4(const hkVector4f &a, const hkVector4f &b);
    void setMax4(const hkVector4f &a, const hkVector4f &b);
    unsigned int equals3(const hkVector4f &v, float epsilon) const;
    unsigned int equals4(const hkVector4f &v, float epsilon) const;
    hkVector4fComparison compareEqual4(const hkVector4f &) const;
    hkVector4fComparison compareLessThan4(const hkVector4f &) const;
    hkVector4fComparison compareLessThanEqual4(const hkVector4f &) const;
    hkVector4fComparison compareGreaterThan4(const hkVector4f &) const;
    hkVector4fComparison compareGreaterThanEqual4(const hkVector4f &) const;
    hkVector4fComparison compareLessThanZero4() const;
    unsigned int allLessThan3(const hkVector4f &) const;
    unsigned int allLessThan4(const hkVector4f &) const;
    void setInterpolate4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &t);
    hkSimdFloat32 distanceTo3(const hkVector4f &) const;
    hkSimdFloat32 distanceToSquared3(const hkVector4f &) const;
    hkSimdFloat32 horizontalAdd3() const;
    void setHorizontalMax4(const hkVector4f &);
    hkSimdFloat32 getHorizontalMin3() const;
    hkSimdFloat32 getHorizontalMax3() const;
    void _setMul4xyz1(const hkTransformf &, const hkVector4f &);
    void add3clobberW(const hkVector4f &a);
    hkBool isOk3() const;
    hkBool isOk4() const;
    const hkVector4fComparison isNegative() const;
    const hkVector4fComparison isPositive() const;
    void load3(const double *);
    void load3(const float *);
    void load4(const double *);
    void load4(const float *);
    void load4a(const double *);
    void load4a(const float *);
    void store3(double *) const;
    void store3(float *) const;
    void store4(double *) const;
    void store4(float *) const;
    void store4a(double *) const;
    void store4a(float *) const;
    void storeX(double *) const;
    void storeX(float *) const;
    hkSimdFloat32 horizontalAdd4() const;
    int getMaxElementIndex4() const;
    int getMajorAxis3() const;
    template <int N, hkMathAccuracyMode A> const hkSimdFloat32 setNormalizedEnsureUnitLength(const hkVector4f &v);
    template <int N> const hkSimdFloat32 setNormalizedEnsureUnitLength(const hkVector4f &v);
    template <int N> int findComponent(const hkSimdFloat32 &s) const;
    template <int N> int getIndexOfMaxAbsComponent() const;
    template <int N> int getIndexOfMinAbsComponent() const;
    template <int N> int getIndexOfMaxComponent() const;
    template <int N> int getIndexOfMinComponent() const;
    void storeUncached(void *) const;
    void _setMul4(const hkMatrix3f &, const hkVector4f &);
    void sub3clobberW(const hkVector4f &a);
    void setAnd(const hkVector4f &, const hkVector4f &);

    template <int vectorConstant> void setConstant();
    template <int I> void zeroComponent();
    template <int M> void setSelect(const hkVector4f &trueValue, const hkVector4f &falseValue);
    template <int N> const hkSimdFloat32 dot(const hkVector4f &a) const;
    template <int N> const hkSimdFloat32 horizontalAdd() const;
    template <int N> const hkSimdFloat32 horizontalMul() const;
    template <int N> const hkSimdFloat32 horizontalMax() const;
    template <int N> const hkSimdFloat32 horizontalMin() const;
    template <int I> const hkSimdFloat32 getComponent() const;
    template <int I> void setComponent(const hkSimdFloat32 &val);
    template <int N> unsigned int isOk() const;
    template <hkVectorPermutation::Permutation P> void setPermutation(const hkVector4f &v);
    template <int N> void setNeg(const hkVector4f &v);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setReciprocal(const hkVector4f &a);
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> void setSqrt(const hkVector4f &a);
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> void setSqrtInverse(const hkVector4f &a);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setDiv(const hkVector4f &a, const hkVector4f &b);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void div(const hkVector4f &a);
    template <int N, hkMathIoMode A> void load(const float *p);
    template <int N> void load(const float *p);
    template <int N, hkMathIoMode A> void load(const double *p);
    template <int N> void load(const double *p);
    template <int N, hkMathIoMode A> void load(const hkHalf *p);
    template <int N> void load(const hkHalf *p);
    template <int N, hkMathIoMode A> void store(float *p) const;
    template <int N> void store(float *p) const;
    template <int N, hkMathIoMode A> void store(double *p) const;
    template <int N> void store(double *p) const;
    template <int N, hkMathIoMode A> void store(hkHalf *p) const;
    template <int N> void store(hkHalf *p) const;
    template <int N, hkMathIoMode A, hkMathRoundingMode R> void store(hkHalf *p) const;
    template <int N> unsigned int allExactlyEqual(const hkVector4f &a) const;
    template <int N> unsigned int allExactlyEqualZero() const;
    template <int N> unsigned int allEqual(const hkVector4f &a, const hkSimdFloat32 &epsilon) const;
    template <int N> unsigned int allEqualZero(const hkSimdFloat32 &epsilon) const;
    template <int N> unsigned int allLess(const hkVector4f &a) const;
    template <int N> unsigned int allComponentsEqual() const;
    template <int I> void setBroadcast(const hkVector4f &v);
    template <int I> void broadcast();
    template <int I> const float * getComponentAddress() const;
    template <int I> float * getComponentAddress();
    template <int vectorConstant> static const hkVector4f & getConstant();
    template <int N> const hkSimdFloat32 lengthSquared() const;
    template <int N> void setDot(const hkVector4f &a, const hkVector4f &b);
    template <int N> void setHorizontalAdd(const hkVector4f &v);
    template <int N> void setHorizontalMin(const hkVector4f &v);
    template <int N> void setHorizontalMax(const hkVector4f &v);
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdFloat32 length() const;
    template <int N> const hkSimdFloat32 length() const;
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdFloat32 lengthInverse() const;
    template <int N> const hkSimdFloat32 lengthInverse() const;
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> void normalize();
    template <int N> void normalize();
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdFloat32 normalizeWithLength();
    template <int N> const hkSimdFloat32 normalizeWithLength();
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdFloat32 distanceTo(const hkVector4f &p) const;
    template <int N> bool isNormalized(float epsilon = 1.0e-4f) const;
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> unsigned int normalizeIfNotZero();
    template <int N> unsigned int normalizeIfNotZero();
    __m128 m_quad;
};

#include "havok/common/base/math/vector/sse/hkssevector4.inl"
#include "havok/common/base/math/vector/hkvector4f.inl"
