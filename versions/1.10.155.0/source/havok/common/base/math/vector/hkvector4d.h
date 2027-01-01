#pragma once
#include "havok/common/base/types/hktrait.h"
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/types/sse/hkssemathtypes.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkMatrix3d;
class hkQTransformd;
class hkQsTransformd;
class hkQuaterniond;
class hkTransformd;
struct hkResult;

namespace hkCompileError {

template <int N>
struct HK_VECTOR4d_TEMPLATE_CONFIGURATION_NOT_IMPLEMENTED {
};

template <int N>
struct HK_VECTOR4d_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int N>
struct HK_VECTOR4d_NOT_IMPLEMENTED_FOR_THIS_VECTOR_LENGTH {
};

template <int N>
struct HK_VECTOR4d_UNSUPPORTED_VECTOR_LENGTH {
};

template <int N>
struct HK_VECTOR4d_UNKNOWN_CONSTANT {
};

}  // namespace hkCompileError

class __declspec(align(32)) hkVector4d {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVector4d);
    HK_DECLARE_POD_TYPE();
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkVector4d() {}
    hkVector4d(double a, double b, double c, double d);
    hkVector4d(const hkVector4d &v);
#endif
    void operator=(const hkVector4d &r);
    void set(double a, double b, double c, double d);
    void set(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &c, const hkSimdDouble64 &d);
    void setAll(const double &a);
    void setAll(const hkSimdDouble64 &a);
    void setZero();
    void zeroComponent(const int);
    void add(const hkVector4d &a);
    void sub(const hkVector4d &a);
    void mul(const hkSimdDouble64 &a);
    void mul(const hkVector4d &a);
    void div(const hkVector4d &);
    void setAdd(const hkVector4d &v0, const hkSimdDouble64 &v1);
    void setAdd(const hkVector4d &v0, const hkVector4d &v1);
    void setSub(const hkVector4d &v0, const hkSimdDouble64 &v1);
    void setSub(const hkVector4d &v0, const hkVector4d &v1);
    void setMul(const hkSimdDouble64 &r, const hkVector4d &v1);
    void setMul(const hkVector4d &r, const hkSimdDouble64 &v1);
    void setMul(const hkVector4d &r, const hkVector4d &v1);
    void setDiv(const hkVector4d &, const hkVector4d &);
    void setReciprocal(const hkVector4d &a);
    void setSqrt(const hkVector4d &);
    void setSqrtInverse(const hkVector4d &a);
    void addMul(const hkSimdDouble64 &x, const hkVector4d &y);
    void addMul(const hkVector4d &x, const hkSimdDouble64 &y);
    void addMul(const hkVector4d &x, const hkVector4d &y);
    void setAddMul(const hkVector4d &a, const hkVector4d &x, const hkSimdDouble64 &y);
    void setAddMul(const hkVector4d &a, const hkVector4d &x, const hkVector4d &y);
    void subMul(const hkSimdDouble64 &x, const hkVector4d &y);
    void subMul(const hkVector4d &x, const hkSimdDouble64 &y);
    void subMul(const hkVector4d &x, const hkVector4d &y);
    void setSubMul(const hkVector4d &a, const hkVector4d &x, const hkSimdDouble64 &y);
    void setSubMul(const hkVector4d &a, const hkVector4d &x, const hkVector4d &y);
    void setCross(const hkVector4d &v0, const hkVector4d &v1);
    void setInterpolate(const hkVector4d &v0, const hkVector4d &v1, const hkSimdDouble64 &t);
    const hkVector4dComparison less(const hkVector4d &a) const;
    const hkVector4dComparison lessEqual(const hkVector4d &a) const;
    const hkVector4dComparison greater(const hkVector4d &a) const;
    const hkVector4dComparison greaterEqual(const hkVector4d &a) const;
    const hkVector4dComparison equal(const hkVector4d &a) const;
    const hkVector4dComparison notEqual(const hkVector4d &a) const;
    const hkVector4dComparison lessZero() const;
    const hkVector4dComparison lessEqualZero() const;
    const hkVector4dComparison greaterZero() const;
    const hkVector4dComparison greaterEqualZero() const;
    const hkVector4dComparison equalZero() const;
    const hkVector4dComparison notEqualZero() const;
    const hkVector4dComparison signBitSet() const;
    const hkVector4dComparison signBitClear() const;
    void setSelect(const hkVector4dComparison &comp, const hkVector4d &trueValue, const hkVector4d &falseValue);
    void zeroIfFalse(const hkVector4dComparison &comp);
    void zeroIfTrue(const hkVector4dComparison &comp);
    void setFlipSign(const hkVector4d &v, const hkSimdDouble64 &sSign);
    void setFlipSign(const hkVector4d &v, const hkVector4d &sSign);
    void setFlipSign(const hkVector4d &v, const hkVector4dComparison &sSign);
    void setAbs(const hkVector4d &v);
    void setMin(const hkVector4d &a, const hkVector4d &b);
    void setMax(const hkVector4d &a, const hkVector4d &b);
    void setClamped(const hkVector4d &, const hkSimdDouble64 &);
    void setClamped(const hkVector4d &a, const hkVector4d &minVal, const hkVector4d &maxVal);
    void setClampedZeroOne(const hkVector4d &a);
    template <int N, hkMathAccuracyMode A> void setClampedToMaxLength(const hkVector4d &vSrc, const hkSimdDouble64 &maxLen);
    void setClampedToMaxLength(const hkVector4d &vSrc, const hkSimdDouble64 &maxLen);
    void setRotatedDir(const hkQuaterniond &, const hkVector4d &);
    void setRotatedDir(const hkMatrix3d &, const hkVector4d &);
    void setRotatedInverseDir(const hkQuaterniond &, const hkVector4d &);
    void setRotatedInverseDir(const hkMatrix3d &, const hkVector4d &);
    void setTransformedPos(const hkQTransformd &, const hkVector4d &);
    void setTransformedPos(const hkQsTransformd &, const hkVector4d &);
    void setTransformedPos(const hkTransformd &, const hkVector4d &);
    void setTransformedInversePos(const hkQTransformd &, const hkVector4d &);
    void setTransformedInversePos(const hkQsTransformd &, const hkVector4d &);
    void setTransformedInversePos(const hkTransformd &, const hkVector4d &);
    void _setRotatedDir(const hkQuaterniond &r, const hkVector4d &b);
    void _setRotatedDir(const hkMatrix3d &r, const hkVector4d &b);
    void _setRotatedInverseDir(const hkQuaterniond &r, const hkVector4d &b);
    void _setRotatedInverseDir(const hkMatrix3d &r, const hkVector4d &b);
    void _setTransformedPos(const hkQTransformd &t, const hkVector4d &b);
    void _setTransformedPos(const hkQsTransformd &t, const hkVector4d &b);
    void _setTransformedPos(const hkTransformd &t, const hkVector4d &b);
    void _setTransformedInversePos(const hkQTransformd &, const hkVector4d &);
    void _setTransformedInversePos(const hkQsTransformd &, const hkVector4d &);
    void _setTransformedInversePos(const hkTransformd &, const hkVector4d &);
    void setPlaneConstant(const hkVector4d &p);
    const hkSimdDouble64 dot4xyz1(const hkVector4d &) const;
    const hkSimdDouble64 distanceTo(const hkVector4d &p) const;
    const hkSimdDouble64 distanceToSquared(const hkVector4d &p) const;
    void setXYZ_W(const hkVector4d &xyz, const hkSimdDouble64 &w);
    void setXYZ_W(const hkVector4d &xyz, const hkVector4d &w);
    void setW(const hkSimdDouble64 &w);
    void setW(const hkVector4d &w);
    void setXYZ(const hkSimdDouble64 &xyz);
    void setXYZ(double xyz);
    void setXYZ(const hkVector4d &xyz);
    void setXYZ_0(const hkVector4d &);
    void addXYZ(const hkVector4d &xyz);
    void subXYZ(const hkVector4d &xyz);
    void setBroadcastXYZ(const int, const hkVector4d &);
    void setInt24W(int value);
    int getInt24W() const;
    int getInt16W() const;
    const double &operator()(int a) const;
    double &operator()(int a);
    const hkSimdDouble64 getComponent(const int I) const;
    const hkSimdDouble64 getW() const;
    double *getComponentAddress(int);
    const double *getComponentAddress(int) const;
    void setComponent(const int I, const hkSimdDouble64 &val);
    void broadcast(int);
    void setBroadcast(const hkVector4d &, int);
    void setBroadcast(const int, const hkVector4d &);
    static const hkVector4d &getZero();
    static const hkVector4d &getConstant(hkVectorConstant vectorConstant);
    void reduceToHalfPrecision();
    void add4(const hkVector4d &v);
    void sub4(const hkVector4d &v);
    void mul4(const hkSimdDouble64 &a);
    void mul4(const hkVector4d &a);
    void div4(const hkVector4d &);
    void div4fast(const hkVector4d &);
    hkSimdDouble64 dot3(const hkVector4d &v) const;
    hkSimdDouble64 dot4(const hkVector4d &) const;
    double dot3fpu(const hkVector4d &) const;
    void setMul4(const hkSimdDouble64 &a, const hkVector4d &b);
    void setMul4(const hkVector4d &a, const hkVector4d &b);
    void _setMul3(const hkMatrix3d &, const hkVector4d &);
    void setMul3(const hkMatrix3d &a, const hkVector4d &b);
    void subMul4(const hkSimdDouble64 &a, const hkVector4d &b);
    void subMul4(const hkVector4d &a, const hkVector4d &b);
    void setSubMul4(const hkVector4d &, const hkVector4d &, const hkSimdDouble64 &);
    void setSubMul4(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void setDot3(const hkVector4d &, const hkVector4d &);
    void setDot4(const hkVector4d &, const hkVector4d &);
    void setSelect4(const hkVector4dComparison &, const hkVector4d &, const hkVector4d &);
    void select32(const hkVector4d &, const hkVector4d &, const hkVector4dComparison &);
    void setBroadcast3clobberW(const hkVector4d &, int);
    void setXYZW(const hkVector4d &, const hkSimdDouble64 &);
    void setXYZW(const hkVector4d &, const hkVector4d &);
    void setXYZ0(const hkVector4d &);
    void addMul4(const hkSimdDouble64 &a, const hkVector4d &b);
    void addMul4(const hkVector4d &a, const hkVector4d &b);
    void setZero4();
    void zeroElement(int);
    void setAll3(double x);
    void setSwapXY(const hkVector4d &);
    void setNeg3(const hkVector4d &);
    void setNeg4(const hkVector4d &v);
    void setNegMask4(const hkVector4d &, int);
    void setDiv4(const hkVector4d &, const hkVector4d &);
    void setDiv4fast(const hkVector4d &, const hkVector4d &);
    hkSimdDouble64 getSimdAt(int i) const;
    void normalize3();
    void normalize4();
    void fastNormalize3();
    void setFastNormalize3NonZero(const hkVector4d &);
    hkSimdDouble64 normalizeWithLength3();
    hkSimdDouble64 normalizeWithLength4();
    hkSimdDouble64 fastNormalizeWithLength3();
    void fastNormalize3NonZero();
    hkResult normalize3IfNotZero();
    hkBool isNormalized3(double) const;
    hkBool isNormalized4(double) const;
    hkSimdDouble64 length3() const;
    hkSimdDouble64 length4() const;
    hkSimdDouble64 lengthSquared3() const;
    hkSimdDouble64 lengthSquared4() const;
    hkSimdDouble64 lengthInverse3() const;
    hkSimdDouble64 lengthInverse4() const;
    void setMulSigns4(const hkVector4d &, const hkSimdDouble64 &);
    void setMulSigns4(const hkVector4d &, const hkVector4d &);
    void setAdd4(const hkVector4d &, const hkVector4d &);
    void setSub4(const hkVector4d &a, const hkVector4d &b);
    void setSqrtInverse4(const hkVector4d &);
    void setSqrtInverse4_7BitAccuracy(const hkVector4d &);
    void setReciprocal3(const hkVector4d &);
    void setReciprocal4(const hkVector4d &);
    void setAddMul4(const hkVector4d &a, const hkVector4d &b, const hkSimdDouble64 &r);
    void setAddMul4(const hkVector4d &a, const hkVector4d &b, const hkVector4d &r);
    void setAbs4(const hkVector4d &);
    void setMin4(const hkVector4d &a, const hkVector4d &b);
    void setMax4(const hkVector4d &a, const hkVector4d &b);
    unsigned int equals3(const hkVector4d &v, double epsilon) const;
    unsigned int equals4(const hkVector4d &v, double epsilon) const;
    hkVector4dComparison compareEqual4(const hkVector4d &) const;
    hkVector4dComparison compareLessThan4(const hkVector4d &) const;
    hkVector4dComparison compareLessThanEqual4(const hkVector4d &) const;
    hkVector4dComparison compareGreaterThan4(const hkVector4d &) const;
    hkVector4dComparison compareGreaterThanEqual4(const hkVector4d &) const;
    hkVector4dComparison compareLessThanZero4() const;
    unsigned int allLessThan3(const hkVector4d &) const;
    unsigned int allLessThan4(const hkVector4d &) const;
    void setInterpolate4(const hkVector4d &a, const hkVector4d &b, const hkSimdDouble64 &t);
    hkSimdDouble64 distanceTo3(const hkVector4d &) const;
    hkSimdDouble64 distanceToSquared3(const hkVector4d &) const;
    hkSimdDouble64 horizontalAdd3() const;
    void setHorizontalMax4(const hkVector4d &);
    hkSimdDouble64 getHorizontalMin3() const;
    hkSimdDouble64 getHorizontalMax3() const;
    void _setMul4xyz1(const hkTransformd &, const hkVector4d &);
    void add3clobberW(const hkVector4d &a);
    hkBool isOk3() const;
    hkBool isOk4() const;
    const hkVector4dComparison isNegative() const;
    const hkVector4dComparison isPositive() const;
    void load3(const float *);
    void load3(const double *);
    void load4(const float *);
    void load4(const double *);
    void load4a(const float *);
    void load4a(const double *);
    void store3(float *) const;
    void store3(double *) const;
    void store4(float *) const;
    void store4(double *) const;
    void store4a(float *) const;
    void store4a(double *) const;
    void storeX(float *) const;
    void storeX(double *) const;
    hkSimdDouble64 horizontalAdd4() const;
    int getMaxElementIndex4() const;
    int getMajorAxis3() const;
    template <int N, hkMathAccuracyMode A> const hkSimdDouble64 setNormalizedEnsureUnitLength(const hkVector4d &v);
    template <int N> const hkSimdDouble64 setNormalizedEnsureUnitLength(const hkVector4d &v);
    template <int N> int findComponent(const hkSimdDouble64 &s) const;
    template <int N> int getIndexOfMaxAbsComponent() const;
    template <int N> int getIndexOfMinAbsComponent() const;
    template <int N> int getIndexOfMaxComponent() const;
    template <int N> int getIndexOfMinComponent() const;
    void storeUncached(void *) const;
    void _setMul4(const hkMatrix3d &, const hkVector4d &);
    void sub3clobberW(const hkVector4d &a);
    void setAnd(const hkVector4d &, const hkVector4d &);

    template <int vectorConstant> void setConstant();
    template <int I> void zeroComponent();
    template <int M> void setSelect(const hkVector4d &trueValue, const hkVector4d &falseValue);
    template <int N> const hkSimdDouble64 dot(const hkVector4d &a) const;
    template <int N> const hkSimdDouble64 horizontalAdd() const;
    template <int N> const hkSimdDouble64 horizontalMul() const;
    template <int N> const hkSimdDouble64 horizontalMax() const;
    template <int N> const hkSimdDouble64 horizontalMin() const;
    template <int I> const hkSimdDouble64 getComponent() const;
    template <int I> void setComponent(const hkSimdDouble64 &val);
    template <int N> unsigned int isOk() const;
    template <hkVectorPermutation::Permutation P> void setPermutation(const hkVector4d &v);
    template <int N> void setNeg(const hkVector4d &v);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setReciprocal(const hkVector4d &a);
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> void setSqrt(const hkVector4d &a);
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> void setSqrtInverse(const hkVector4d &a);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setDiv(const hkVector4d &a, const hkVector4d &b);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void div(const hkVector4d &a);
    template <int N, hkMathIoMode A> void load(const double *p);
    template <int N> void load(const double *p);
    template <int N, hkMathIoMode A> void load(const float *p);
    template <int N> void load(const float *p);
    template <int N, hkMathIoMode A> void store(double *p) const;
    template <int N> void store(double *p) const;
    template <int N, hkMathIoMode A> void store(float *p) const;
    template <int N> void store(float *p) const;
    template <int N> unsigned int allExactlyEqual(const hkVector4d &a) const;
    template <int N> unsigned int allExactlyEqualZero() const;
    template <int N> unsigned int allEqual(const hkVector4d &a, const hkSimdDouble64 &epsilon) const;
    template <int N> unsigned int allEqualZero(const hkSimdDouble64 &epsilon) const;
    template <int N> unsigned int allLess(const hkVector4d &a) const;
    template <int N> unsigned int allComponentsEqual() const;
    template <int I> void setBroadcast(const hkVector4d &v);
    template <int I> void broadcast();
    template <int I> const double * getComponentAddress() const;
    template <int I> double * getComponentAddress();
    template <int vectorConstant> static const hkVector4d & getConstant();
    template <int N> const hkSimdDouble64 lengthSquared() const;
    template <int N> void setDot(const hkVector4d &a, const hkVector4d &b);
    template <int N> void setHorizontalAdd(const hkVector4d &v);
    template <int N> void setHorizontalMin(const hkVector4d &v);
    template <int N> void setHorizontalMax(const hkVector4d &v);
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdDouble64 length() const;
    template <int N> const hkSimdDouble64 length() const;
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdDouble64 lengthInverse() const;
    template <int N> const hkSimdDouble64 lengthInverse() const;
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> void normalize();
    template <int N> void normalize();
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdDouble64 normalizeWithLength();
    template <int N> const hkSimdDouble64 normalizeWithLength();
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> const hkSimdDouble64 distanceTo(const hkVector4d &p) const;
    template <int N> bool isNormalized(double epsilon) const;
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S> unsigned int normalizeIfNotZero();
    template <int N> unsigned int normalizeIfNotZero();
    void operator=(const hkQuadDouble64 &);
    const hkQuadDouble64 &getQuad() const;
    hkQuadDouble64 &getQuad();
    hkQuadDouble64 m_quad;
};

#include "havok/common/base/math/vector/sse/hkssevector4_d.inl"
#include "havok/common/base/math/vector/hkvector4d.inl"
