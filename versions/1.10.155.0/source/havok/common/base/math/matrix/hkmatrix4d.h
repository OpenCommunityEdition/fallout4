#pragma once
#include "havok/common/base/math/vector/hkvector4d.h"

class hkMatrix4d;
class hkQTransformd;
class hkQsTransformd;
class hkSimdDouble64;
class hkTransformd;
struct hkResult;
namespace hkTrait { template <int T> struct TraitBool; }

namespace hkCompileError {

template <int T>
struct HK_MATRIX4d_FUNC_NOT_IMPLEMENTED {
};

}  // namespace hkCompileError

class hkMatrix4d {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkVector4d & getColumn(int);
    const hkVector4d & getColumn(int) const;
    void setColumn(int, const hkVector4d &);
    void getRow(int, hkVector4d &) const;
    void setRow(int, const hkVector4d &);
    const double & operator()(int, int) const;
    double & operator()(int, int);
    void setRows(const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void getRows(hkVector4d &, hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setCols(const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void getCols(hkVector4d &, hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setZero();
    void setDiagonal(const hkVector4d &);
    void setDiagonal(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setDiagonal(double, double, double, double);
    void getDiagonal(hkVector4d &) const;
    void setIdentity();
    static const hkMatrix4d & getIdentity();
    void set(const hkQsTransformd &);
    void set(const hkQTransformd &);
    void set(const hkTransformd &);
    void get(hkTransformd &) const;
    void get4x4ColumnMajor(double *) const;
    void get4x4ColumnMajor(float *) const;
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void get4x4RowMajor(double *) const;
    void get4x4RowMajor(float *) const;
    void set4x4RowMajor(const double *);
    void set4x4RowMajor(const float *);
    bool isApproximatelyEqual(const hkMatrix4d &, const hkSimdDouble64 &) const;
    unsigned int isApproximatelyIdentity(const hkSimdDouble64 &) const;
    hkResult setInverse(const hkMatrix4d &, const hkSimdDouble64 &);
    void transpose();
    void setTranspose(const hkMatrix4d &);
    void setMulAffine(const hkMatrix4d &, const hkMatrix4d &);
    void setMul(const hkSimdDouble64 &, const hkMatrix4d &);
    void setMul(const hkMatrix4d &, const hkMatrix4d &);
    void add(const hkMatrix4d &);
    void _add(const hkMatrix4d &);
    void sub(const hkMatrix4d &);
    void mulAffine(const hkMatrix4d &);
    void mul(const hkSimdDouble64 &);
    void mul(const hkMatrix4d &);
    void operator=(const hkMatrix4d &);
    bool isOk() const;
    unsigned int isAffineTransformation() const;
    void resetFourthRow();
    void transformPosition(const hkVector4d &, hkVector4d &) const;
    void transformDirection(const hkVector4d &, hkVector4d &) const;
    void transformInverseDirection(const hkVector4d &, hkVector4d &) const;
    void multiplyVector(const hkVector4d &, hkVector4d &) const;
protected:
    hkVector4d m_col0;  // 0x0
    hkVector4d m_col1;  // 0x20
    hkVector4d m_col2;  // 0x40
    hkVector4d m_col3;  // 0x60
};
