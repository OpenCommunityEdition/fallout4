#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix3d;
class hkQuaterniond;
class hkRotationd;
class hkSimdDouble64;
struct hkResult;

namespace hkCompileError {

template <int N>
struct HK_MATRIX3d_FUNC_NOT_IMPLEMENTED {
};

}  // namespace hkCompileError

class hkMatrix3d {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix3d);
    HK_DECLARE_POD_TYPE();
    template <int I> const hkVector4d &getColumn() const;
    template <int I> hkVector4d &getColumn();
    template <int I> void setColumn(const hkVector4d &c);
    template <int ROW, int COL> const hkSimdDouble64 getElement() const;
    template <int ROW, int COL> void setElement(const hkSimdDouble64 &s);
    const hkVector4d &getColumn(int x) const;
    hkVector4d &getColumn(int x);
    void getRow(int, hkVector4d &) const;
    const double &operator()(int, int) const;
    double &operator()(int, int);
    void setRows(const hkVector4d &r0, const hkVector4d &r1, const hkVector4d &r2);
    void getRows(hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setCols(const hkVector4d &c0, const hkVector4d &c1, const hkVector4d &c2);
    void getCols(hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setZero();
    void setIdentity();
    static const hkMatrix3d &getIdentity();
    bool isApproximatelyEqual(const hkMatrix3d &, double) const;
    bool isApproximatelyEqualSimd(const hkMatrix3d &, const hkSimdDouble64 &) const;
    bool isSymmetric(double) const;
    void setCrossSkewSymmetric(const hkVector4d &);
    hkResult invert(double);
    void setInverseSymmetric(const hkMatrix3d &src);
    void setInverse(const hkMatrix3d &);
    void solveSymmetric(const hkVector4d &b, hkVector4d &v);
    void invertSymmetric();
    hkSimdDouble64 frobeniusNormSqr() const;
    void _invertSymmetric();
    void transpose();
    void setTranspose(const hkMatrix3d &);
    void _setTranspose(const hkMatrix3d &s);
    void setMul(const hkSimdDouble64 &qa, const hkMatrix3d &b);
    void setMul(const hkQuaterniond &qa, const hkMatrix3d &b);
    void setMul(const hkMatrix3d &qa, const hkMatrix3d &b);
    void _setMul(const hkSimdDouble64 &, const hkMatrix3d &);
    void _setMul(const hkMatrix3d &, const hkMatrix3d &);
    void setMulInverse(const hkMatrix3d &, const hkRotationd &);
    void setMulInverseMul(const hkRotationd &, const hkMatrix3d &);
    void setDiagonalMul(const hkVector4d &, const hkMatrix3d &);
    void addDiagonal(const hkSimdDouble64 &diag);
    void setTransposeMul(const hkMatrix3d &, const hkMatrix3d &);
    void addMul(const hkSimdDouble64 &, const hkMatrix3d &);
    void _addMul(const hkSimdDouble64 &, const hkMatrix3d &);
    void _setSubDiag(const hkMatrix3d &, const hkSimdDouble64 &);
    void _setSubDiag(const hkMatrix3d &, const hkVector4d &);
    void changeBasis(const hkRotationd &);
    void add(const hkMatrix3d &);
    void _add(const hkMatrix3d &);
    void sub(const hkMatrix3d &);
    void _sub(const hkMatrix3d &);
    void mul(const hkSimdDouble64 &);
    void mul(const hkMatrix3d &);
    void _mul(const hkSimdDouble64 &scale);
    void operator=(const hkMatrix3d &a);
    bool isOk() const;
    void multiplyVector(const hkVector4d &, hkVector4d &) const;
    const hkSimdDouble64 getDeterminant() const;
    hkResult diagonalizeSymmetric(hkRotationd &, hkVector4d &, int, double) const;
    hkResult diagonalizeSymmetricWarmStart(hkMatrix3d &, hkVector4d &, int, double) const;
    void diagonalizeSymmetricApproximation(hkRotationd &, hkVector4d &, int) const;
protected:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

#include "havok/common/base/math/matrix/hkmatrix3d.inl"
