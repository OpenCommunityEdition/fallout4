#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix4d;
class hkQTransformd;
class hkQsTransformd;
class hkSimdDouble64;
class hkTransformd;
struct hkResult;

namespace hkCompileError {

template <int N>
struct HK_MATRIX4d_FUNC_NOT_IMPLEMENTED {
};

}  // namespace hkCompileError

class hkMatrix4d {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix4d);
    HK_DECLARE_POD_TYPE();
    hkVector4d &getColumn(int i);
    const hkVector4d &getColumn(int i) const;
    template <int I> const hkVector4d &getColumn() const;
    template <int I> void setColumn(const hkVector4d &c);
    void setColumn(int i, const hkVector4d &c);
    template <int ROW, int COL> const hkSimdDouble64 getElement() const;
    template <int I> void getRow(hkVector4d &r) const;
    void getRow(int i, hkVector4d &r) const;
    void setRow(int, const hkVector4d &);
    const double &operator()(int, int) const;
    double &operator()(int, int);
    void setRows(const hkVector4d &r0, const hkVector4d &r1, const hkVector4d &r2, const hkVector4d &r3);
    void getRows(hkVector4d &, hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setCols(const hkVector4d &c0, const hkVector4d &c1, const hkVector4d &c2, const hkVector4d &c3);
    void getCols(hkVector4d &, hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setZero();
    void setDiagonal(const hkVector4d &);
    void setDiagonal(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setDiagonal(double, double, double, double);
    void getDiagonal(hkVector4d &) const;
    void setIdentity();
    static const hkMatrix4d &getIdentity();
    void set(const hkQsTransformd &);
    void set(const hkQTransformd &);
    void set(const hkTransformd &);
    void get(hkTransformd &) const;
    void get4x4ColumnMajor(float *) const;
    void get4x4ColumnMajor(double *) const;
    void set4x4ColumnMajor(const float *);
    void set4x4ColumnMajor(const double *);
    void get4x4RowMajor(float *) const;
    void get4x4RowMajor(double *) const;
    void set4x4RowMajor(const float *);
    void set4x4RowMajor(const double *);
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
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/matrix/hkmatrix4d.inl"
