#pragma once
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"
#include "havok/common/base/math/types/sse/hkssemathtypes.h"

class hkBool;
class hkMatrix3d;
class hkQTransformd;
class hkQsTransformd;
class hkQuaterniond;
class hkSimdDouble64;
class hkTransformd;
class hkVector4d;
class hkVector4dComparison;
struct hkResult;
namespace hkTrait { template <int T> struct TraitBool; }

namespace hkCompileError {

template <int T>
struct HK_VECTOR4d_TEMPLATE_CONFIGURATION_NOT_IMPLEMENTED {
};

template <int T>
struct HK_VECTOR4d_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int T>
struct HK_VECTOR4d_NOT_IMPLEMENTED_FOR_THIS_VECTOR_LENGTH {
};

template <int T>
struct HK_VECTOR4d_UNSUPPORTED_VECTOR_LENGTH {
};

template <int T>
struct HK_VECTOR4d_UNKNOWN_CONSTANT {
};

}  // namespace hkCompileError

class hkVector4d {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    void operator=(const hkQuadDouble64 &);
    void operator=(const hkVector4d &);
    void set(double, double, double, double);
    void set(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setAll(const double &);
    void setAll(const hkSimdDouble64 &);
    void setZero();
    void zeroComponent(const int);
    void add(const hkVector4d &);
    void sub(const hkVector4d &);
    void mul(const hkSimdDouble64 &);
    void mul(const hkVector4d &);
    void div(const hkVector4d &);
    void setAdd(const hkVector4d &, const hkSimdDouble64 &);
    void setAdd(const hkVector4d &, const hkVector4d &);
    void setSub(const hkVector4d &, const hkSimdDouble64 &);
    void setSub(const hkVector4d &, const hkVector4d &);
    void setMul(const hkSimdDouble64 &, const hkVector4d &);
    void setMul(const hkVector4d &, const hkSimdDouble64 &);
    void setMul(const hkVector4d &, const hkVector4d &);
    void setDiv(const hkVector4d &, const hkVector4d &);
    void setReciprocal(const hkVector4d &);
    void setSqrt(const hkVector4d &);
    void setSqrtInverse(const hkVector4d &);
    void addMul(const hkSimdDouble64 &, const hkVector4d &);
    void addMul(const hkVector4d &, const hkSimdDouble64 &);
    void addMul(const hkVector4d &, const hkVector4d &);
    void setAddMul(const hkVector4d &, const hkVector4d &, const hkSimdDouble64 &);
    void setAddMul(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void subMul(const hkSimdDouble64 &, const hkVector4d &);
    void subMul(const hkVector4d &, const hkSimdDouble64 &);
    void subMul(const hkVector4d &, const hkVector4d &);
    void setSubMul(const hkVector4d &, const hkVector4d &, const hkSimdDouble64 &);
    void setSubMul(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void setCross(const hkVector4d &, const hkVector4d &);
    void setInterpolate(const hkVector4d &, const hkVector4d &, const hkSimdDouble64 &);
    const hkVector4dComparison less(const hkVector4d &) const;
    const hkVector4dComparison lessEqual(const hkVector4d &) const;
    const hkVector4dComparison greater(const hkVector4d &) const;
    const hkVector4dComparison greaterEqual(const hkVector4d &) const;
    const hkVector4dComparison equal(const hkVector4d &) const;
    const hkVector4dComparison notEqual(const hkVector4d &) const;
    const hkVector4dComparison lessZero() const;
    const hkVector4dComparison lessEqualZero() const;
    const hkVector4dComparison greaterZero() const;
    const hkVector4dComparison greaterEqualZero() const;
    const hkVector4dComparison equalZero() const;
    const hkVector4dComparison notEqualZero() const;
    const hkVector4dComparison signBitSet() const;
    const hkVector4dComparison signBitClear() const;
    void setSelect(const hkVector4dComparison &, const hkVector4d &, const hkVector4d &);
    void zeroIfFalse(const hkVector4dComparison &);
    void zeroIfTrue(const hkVector4dComparison &);
    void setFlipSign(const hkVector4d &, const hkSimdDouble64 &);
    void setFlipSign(const hkVector4d &, const hkVector4d &);
    void setFlipSign(const hkVector4d &, const hkVector4dComparison &);
    void setAbs(const hkVector4d &);
    void setMin(const hkVector4d &, const hkVector4d &);
    void setMax(const hkVector4d &, const hkVector4d &);
    void setClamped(const hkVector4d &, const hkSimdDouble64 &);
    void setClamped(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void setClampedZeroOne(const hkVector4d &);
    void setClampedToMaxLength(const hkVector4d &, const hkSimdDouble64 &);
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
    void _setRotatedDir(const hkQuaterniond &, const hkVector4d &);
    void _setRotatedDir(const hkMatrix3d &, const hkVector4d &);
    void _setRotatedInverseDir(const hkQuaterniond &, const hkVector4d &);
    void _setRotatedInverseDir(const hkMatrix3d &, const hkVector4d &);
    void _setTransformedPos(const hkQTransformd &, const hkVector4d &);
    void _setTransformedPos(const hkQsTransformd &, const hkVector4d &);
    void _setTransformedPos(const hkTransformd &, const hkVector4d &);
    void _setTransformedInversePos(const hkQTransformd &, const hkVector4d &);
    void _setTransformedInversePos(const hkQsTransformd &, const hkVector4d &);
    void _setTransformedInversePos(const hkTransformd &, const hkVector4d &);
    void setPlaneConstant(const hkVector4d &);
    const hkSimdDouble64 dot4xyz1(const hkVector4d &) const;
    const hkSimdDouble64 distanceTo(const hkVector4d &) const;
    const hkSimdDouble64 distanceToSquared(const hkVector4d &) const;
    void setXYZ_W(const hkVector4d &, const hkSimdDouble64 &);
    void setXYZ_W(const hkVector4d &, const hkVector4d &);
    void setW(const hkSimdDouble64 &);
    void setW(const hkVector4d &);
    void setXYZ(const hkSimdDouble64 &);
    void setXYZ(double);
    void setXYZ(const hkVector4d &);
    void setXYZ_0(const hkVector4d &);
    void addXYZ(const hkVector4d &);
    void subXYZ(const hkVector4d &);
    void setBroadcastXYZ(const int, const hkVector4d &);
    void setInt24W(int);
    int getInt24W() const;
    int getInt16W() const;
    const double & operator()(int) const;
    double & operator()(int);
    const hkSimdDouble64 getComponent(const int) const;
    const hkSimdDouble64 getW() const;
    double * getComponentAddress(int);
    const double * getComponentAddress(int) const;
    void setComponent(const int, const hkSimdDouble64 &);
    void broadcast(int);
    void setBroadcast(const hkVector4d &, int);
    void setBroadcast(const int, const hkVector4d &);
    static const hkVector4d & getZero();
    static const hkVector4d & getConstant(hkVectorConstant);
    void reduceToHalfPrecision();
    const hkQuadDouble64 & getQuad() const;
    hkQuadDouble64 & getQuad();
    void add4(const hkVector4d &);
    void sub4(const hkVector4d &);
    void mul4(const hkSimdDouble64 &);
    void mul4(const hkVector4d &);
    void div4(const hkVector4d &);
    void div4fast(const hkVector4d &);
    hkSimdDouble64 dot3(const hkVector4d &) const;
    hkSimdDouble64 dot4(const hkVector4d &) const;
    double dot3fpu(const hkVector4d &) const;
    void setMul4(const hkSimdDouble64 &, const hkVector4d &);
    void setMul4(const hkVector4d &, const hkVector4d &);
    void _setMul3(const hkMatrix3d &, const hkVector4d &);
    void setMul3(const hkMatrix3d &, const hkVector4d &);
    void subMul4(const hkSimdDouble64 &, const hkVector4d &);
    void subMul4(const hkVector4d &, const hkVector4d &);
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
    void addMul4(const hkSimdDouble64 &, const hkVector4d &);
    void addMul4(const hkVector4d &, const hkVector4d &);
    void setZero4();
    void zeroElement(int);
    void setAll3(double);
    void setSwapXY(const hkVector4d &);
    void setNeg3(const hkVector4d &);
    void setNeg4(const hkVector4d &);
    void setNegMask4(const hkVector4d &, int);
    void setDiv4(const hkVector4d &, const hkVector4d &);
    void setDiv4fast(const hkVector4d &, const hkVector4d &);
    hkSimdDouble64 getSimdAt(int) const;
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
    void setSub4(const hkVector4d &, const hkVector4d &);
    void setSqrtInverse4(const hkVector4d &);
    void setSqrtInverse4_7BitAccuracy(const hkVector4d &);
    void setReciprocal3(const hkVector4d &);
    void setReciprocal4(const hkVector4d &);
    void setAddMul4(const hkVector4d &, const hkVector4d &, const hkSimdDouble64 &);
    void setAddMul4(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void setAbs4(const hkVector4d &);
    void setMin4(const hkVector4d &, const hkVector4d &);
    void setMax4(const hkVector4d &, const hkVector4d &);
    unsigned int equals3(const hkVector4d &, double) const;
    unsigned int equals4(const hkVector4d &, double) const;
    hkVector4dComparison compareEqual4(const hkVector4d &) const;
    hkVector4dComparison compareLessThan4(const hkVector4d &) const;
    hkVector4dComparison compareLessThanEqual4(const hkVector4d &) const;
    hkVector4dComparison compareGreaterThan4(const hkVector4d &) const;
    hkVector4dComparison compareGreaterThanEqual4(const hkVector4d &) const;
    hkVector4dComparison compareLessThanZero4() const;
    unsigned int allLessThan3(const hkVector4d &) const;
    unsigned int allLessThan4(const hkVector4d &) const;
    void setInterpolate4(const hkVector4d &, const hkVector4d &, const hkSimdDouble64 &);
    hkSimdDouble64 distanceTo3(const hkVector4d &) const;
    hkSimdDouble64 distanceToSquared3(const hkVector4d &) const;
    hkSimdDouble64 horizontalAdd3() const;
    void setHorizontalMax4(const hkVector4d &);
    hkSimdDouble64 getHorizontalMin3() const;
    hkSimdDouble64 getHorizontalMax3() const;
    void _setMul4xyz1(const hkTransformd &, const hkVector4d &);
    void add3clobberW(const hkVector4d &);
    hkBool isOk3() const;
    hkBool isOk4() const;
    const hkVector4dComparison isNegative() const;
    const hkVector4dComparison isPositive() const;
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
    hkSimdDouble64 horizontalAdd4() const;
    int getMaxElementIndex4() const;
    int getMajorAxis3() const;
    void storeUncached(void *) const;
    void _setMul4(const hkMatrix3d &, const hkVector4d &);
    void sub3clobberW(const hkVector4d &);
    void setAnd(const hkVector4d &, const hkVector4d &);
    hkQuadDouble64 m_quad;  // 0x0
};
