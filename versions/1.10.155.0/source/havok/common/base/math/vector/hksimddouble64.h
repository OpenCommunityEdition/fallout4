#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"

class hkHalf;
class hkSimdDouble64;
class hkVector4dComparison;

namespace hkCompileError {

template <int T>
struct HK_SIMDDOUBLE_TEMPLATE_CONFIGURATION_NOT_IMPLEMENTED {
};

template <int T>
struct HK_SIMDDOUBLE_ILLEGAL_DIMENSION_USED {
};

template <int T>
struct HK_SIMDDOUBLE_ILLEGAL_CONSTANT_REQUEST {
};

}  // namespace hkCompileError

class hkSimdDouble64 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkSimdDouble64 convert(const __m128d &);
    static hkSimdDouble64 fromFloat(const double &);
    static hkSimdDouble64 fromHalf(const hkHalf &);
    static hkSimdDouble64 fromUint16(const unsigned short &);
    static hkSimdDouble64 fromUint8(const unsigned char &);
    static hkSimdDouble64 fromInt32(const int &);
    void operator=(const hkSimdDouble64 &);
    void setFromFloat(const double &);
    void setFromFloat(const float &);
    void setFromHalf(const hkHalf &);
    void setFromUint16(const unsigned short &);
    void setFromUint8(const unsigned char &);
    void setFromInt32(const int &);
    void setZero();
    double getReal() const;
    void storeSaturateInt32(int *) const;
    void storeSaturateUint16(unsigned short *) const;
    static const hkSimdDouble64 getConstant(hkVectorConstant);
    void setMax(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setMin(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setClamped(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setClampedZeroOne(const hkSimdDouble64 &);
    void setAbs(const hkSimdDouble64 &);
    void setFloor(const hkSimdDouble64 &);
    void setMod(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setFlipSign(const hkSimdDouble64 &, const hkVector4dComparison &);
    void setFlipSign(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setSelect(const hkVector4dComparison &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void zeroIfFalse(const hkVector4dComparison &);
    void zeroIfTrue(const hkVector4dComparison &);
    const hkSimdDouble64 operator-(const hkSimdDouble64 &) const;
    const hkSimdDouble64 operator-() const;
    const hkSimdDouble64 operator+(const hkSimdDouble64 &) const;
    const hkSimdDouble64 operator*(const hkSimdDouble64 &) const;
    const hkSimdDouble64 operator/(const hkSimdDouble64 &) const;
    void add(const hkSimdDouble64 &);
    void sub(const hkSimdDouble64 &);
    void mul(const hkSimdDouble64 &);
    void div(const hkSimdDouble64 &);
    void setAdd(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setSub(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setMul(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setDiv(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void addMul(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void subMul(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setAddMul(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setSubMul(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setInterpolate(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    bool operator<(const hkSimdDouble64 &) const;
    bool operator<=(const hkSimdDouble64 &) const;
    bool operator>(const hkSimdDouble64 &) const;
    bool operator>=(const hkSimdDouble64 &) const;
    bool operator==(const hkSimdDouble64 &) const;
    bool operator!=(const hkSimdDouble64 &) const;
    unsigned int isSignBitSet() const;
    unsigned int isSignBitClear() const;
    unsigned int isLess(const hkSimdDouble64 &) const;
    unsigned int isLessEqual(const hkSimdDouble64 &) const;
    unsigned int isGreater(const hkSimdDouble64 &) const;
    unsigned int isGreaterEqual(const hkSimdDouble64 &) const;
    unsigned int isEqual(const hkSimdDouble64 &) const;
    unsigned int isNotEqual(const hkSimdDouble64 &) const;
    unsigned int isLessZero() const;
    unsigned int isLessEqualZero() const;
    unsigned int isGreaterZero() const;
    unsigned int isGreaterEqualZero() const;
    unsigned int isEqualZero() const;
    unsigned int isNotEqualZero() const;
    unsigned int isOk() const;
    const hkVector4dComparison signBitSet() const;
    const hkVector4dComparison signBitClear() const;
    const hkVector4dComparison less(const hkSimdDouble64 &) const;
    const hkVector4dComparison lessEqual(const hkSimdDouble64 &) const;
    const hkVector4dComparison greater(const hkSimdDouble64 &) const;
    const hkVector4dComparison greaterEqual(const hkSimdDouble64 &) const;
    const hkVector4dComparison equal(const hkSimdDouble64 &) const;
    const hkVector4dComparison notEqual(const hkSimdDouble64 &) const;
    const hkVector4dComparison lessZero() const;
    const hkVector4dComparison lessEqualZero() const;
    const hkVector4dComparison greaterZero() const;
    const hkVector4dComparison greaterEqualZero() const;
    const hkVector4dComparison equalZero() const;
    const hkVector4dComparison notEqualZero() const;
    bool approxEqual(const hkSimdDouble64 &, const hkSimdDouble64 &) const;
    const hkSimdDouble64 sqrt() const;
    const hkSimdDouble64 sqrtInverse() const;
    void setReciprocal(const hkSimdDouble64 &);
    const hkSimdDouble64 reciprocal() const;
    __m128d m_real;  // 0x0
};
