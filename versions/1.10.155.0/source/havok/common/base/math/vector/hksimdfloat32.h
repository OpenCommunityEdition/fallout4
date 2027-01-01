#pragma once
#include <xmmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"

class hkHalf;
class hkSimdFloat32;
class hkVector4fComparison;

namespace hkCompileError {

template <int T>
struct HK_SIMDFLOAT_TEMPLATE_CONFIGURATION_NOT_IMPLEMENTED {
};

template <int T>
struct HK_SIMDFLOAT_ILLEGAL_DIMENSION_USED {
};

template <int T>
struct HK_SIMDFLOAT_ILLEGAL_CONSTANT_REQUEST {
};

}  // namespace hkCompileError

class hkSimdFloat32 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkSimdFloat32 convert(const __m128 & x);
    static hkSimdFloat32 fromFloat(const float & x);
    static hkSimdFloat32 fromHalf(const hkHalf &);
    static hkSimdFloat32 fromUint16(const unsigned short &);
    static hkSimdFloat32 fromUint8(const unsigned char &);
    static hkSimdFloat32 fromInt32(const int & x);
    void operator=(const hkSimdFloat32 & v);
    void setFromFloat(const double & x);
    void setFromFloat(const float & x);
    void setFromHalf(const hkHalf & h);
    void setFromUint16(const unsigned short &);
    void setFromUint8(const unsigned char & x);
    void setFromInt32(const int &);
    void setZero();
    float getReal() const;
    void storeSaturateInt32(int * result) const;
    void storeSaturateUint16(unsigned short *) const;
    static const hkSimdFloat32 getConstant(hkVectorConstant vectorConstant);
    void setMax(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setMin(const hkSimdFloat32 & a, const hkSimdFloat32 & b);
    void setClamped(const hkSimdFloat32 & a, const hkSimdFloat32 & minVal, const hkSimdFloat32 & maxVal);
    void setClampedZeroOne(const hkSimdFloat32 & a);
    void setAbs(const hkSimdFloat32 & a);
    void setFloor(const hkSimdFloat32 & a);
    void setMod(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setFlipSign(const hkSimdFloat32 &, const hkVector4fComparison &);
    void setFlipSign(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setSelect(const hkVector4fComparison & comp, const hkSimdFloat32 & trueValue, const hkSimdFloat32 & falseValue);
    void zeroIfFalse(const hkVector4fComparison & comp);
    void zeroIfTrue(const hkVector4fComparison & comp);
    const hkSimdFloat32 operator-(const hkSimdFloat32 & r) const;
    const hkSimdFloat32 operator-() const;
    const hkSimdFloat32 operator+(const hkSimdFloat32 & r) const;
    const hkSimdFloat32 operator*(const hkSimdFloat32 & r) const;
    const hkSimdFloat32 operator/(const hkSimdFloat32 & r) const;
    void add(const hkSimdFloat32 & a);
    void sub(const hkSimdFloat32 &);
    void mul(const hkSimdFloat32 & a);
    void div(const hkSimdFloat32 &);
    void setAdd(const hkSimdFloat32 & a, const hkSimdFloat32 & b);
    void setSub(const hkSimdFloat32 & a, const hkSimdFloat32 & b);
    void setMul(const hkSimdFloat32 & a, const hkSimdFloat32 & b);
    void setDiv(const hkSimdFloat32 & a, const hkSimdFloat32 & b);
    void addMul(const hkSimdFloat32 & a, const hkSimdFloat32 & b);
    void subMul(const hkSimdFloat32 & a, const hkSimdFloat32 & b);
    void setAddMul(const hkSimdFloat32 & a, const hkSimdFloat32 & b, const hkSimdFloat32 & c);
    void setSubMul(const hkSimdFloat32 & a, const hkSimdFloat32 & b, const hkSimdFloat32 & c);
    void setInterpolate(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    bool operator<(const hkSimdFloat32 & r) const;
    bool operator<=(const hkSimdFloat32 & r) const;
    bool operator>(const hkSimdFloat32 &) const;
    bool operator>=(const hkSimdFloat32 & r) const;
    bool operator==(const hkSimdFloat32 &) const;
    bool operator!=(const hkSimdFloat32 &) const;
    unsigned int isSignBitSet() const;
    unsigned int isSignBitClear() const;
    unsigned int isLess(const hkSimdFloat32 & a) const;
    unsigned int isLessEqual(const hkSimdFloat32 & a) const;
    unsigned int isGreater(const hkSimdFloat32 & a) const;
    unsigned int isGreaterEqual(const hkSimdFloat32 & a) const;
    unsigned int isEqual(const hkSimdFloat32 &) const;
    unsigned int isNotEqual(const hkSimdFloat32 &) const;
    unsigned int isLessZero() const;
    unsigned int isLessEqualZero() const;
    unsigned int isGreaterZero() const;
    unsigned int isGreaterEqualZero() const;
    unsigned int isEqualZero() const;
    unsigned int isNotEqualZero() const;
    unsigned int isOk() const;
    const hkVector4fComparison signBitSet() const;
    const hkVector4fComparison signBitClear() const;
    const hkVector4fComparison less(const hkSimdFloat32 & a) const;
    const hkVector4fComparison lessEqual(const hkSimdFloat32 & a) const;
    const hkVector4fComparison greater(const hkSimdFloat32 & a) const;
    const hkVector4fComparison greaterEqual(const hkSimdFloat32 &) const;
    const hkVector4fComparison equal(const hkSimdFloat32 &) const;
    const hkVector4fComparison notEqual(const hkSimdFloat32 &) const;
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison lessEqualZero() const;
    const hkVector4fComparison greaterZero() const;
    const hkVector4fComparison greaterEqualZero() const;
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison notEqualZero() const;
    bool approxEqual(const hkSimdFloat32 & v, const hkSimdFloat32 & epsilon) const;
    const hkSimdFloat32 sqrt() const;
    const hkSimdFloat32 sqrtInverse() const;
    void setReciprocal(const hkSimdFloat32 &);
    const hkSimdFloat32 reciprocal() const;
    __m128 m_real;  // 0x0
};
