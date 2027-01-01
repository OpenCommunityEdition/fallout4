#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix3f;
class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
struct hkResult;

namespace hkCompileError {

template <int N>
struct HK_MATRIX3f_FUNC_NOT_IMPLEMENTED {
};

}  // namespace hkCompileError

class hkMatrix3f {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix3f);
    HK_DECLARE_POD_TYPE();
    template <int I> const hkVector4f &getColumn() const;
    template <int I> hkVector4f &getColumn();
    template <int I> void setColumn(const hkVector4f &c);
    template <int ROW, int COL> const hkSimdFloat32 getElement() const;
    template <int ROW, int COL> void setElement(const hkSimdFloat32 &s);
    const hkVector4f &getColumn(int x) const;
    hkVector4f &getColumn(int x);
    void getRow(int, hkVector4f &) const;
    const float &operator()(int, int) const;
    float &operator()(int, int);
    void setRows(const hkVector4f &r0, const hkVector4f &r1, const hkVector4f &r2);
    void getRows(hkVector4f &, hkVector4f &, hkVector4f &) const;
    void setCols(const hkVector4f &c0, const hkVector4f &c1, const hkVector4f &c2);
    void getCols(hkVector4f &, hkVector4f &, hkVector4f &) const;
    void setZero();
    void setIdentity();
    static const hkMatrix3f &getIdentity();
    bool isApproximatelyEqual(const hkMatrix3f &, float) const;
    bool isApproximatelyEqualSimd(const hkMatrix3f &, const hkSimdFloat32 &) const;
    bool isSymmetric(float) const;
    void setCrossSkewSymmetric(const hkVector4f &);
    hkResult invert(float);
    void setInverseSymmetric(const hkMatrix3f &src);
    void setInverse(const hkMatrix3f &);
    void solveSymmetric(const hkVector4f &b, hkVector4f &v);
    void invertSymmetric();
    hkSimdFloat32 frobeniusNormSqr() const;
    void _invertSymmetric();
    void transpose();
    void setTranspose(const hkMatrix3f &);
    void _setTranspose(const hkMatrix3f &s);
    void setMul(const hkSimdFloat32 &qa, const hkMatrix3f &b);
    void setMul(const hkQuaternionf &qa, const hkMatrix3f &b);
    void setMul(const hkMatrix3f &qa, const hkMatrix3f &b);
    void _setMul(const hkSimdFloat32 &, const hkMatrix3f &);
    void _setMul(const hkMatrix3f &, const hkMatrix3f &);
    void setMulInverse(const hkMatrix3f &, const hkRotationf &);
    void setMulInverseMul(const hkRotationf &, const hkMatrix3f &);
    void setDiagonalMul(const hkVector4f &, const hkMatrix3f &);
    void addDiagonal(const hkSimdFloat32 &diag);
    void setTransposeMul(const hkMatrix3f &, const hkMatrix3f &);
    void addMul(const hkSimdFloat32 &, const hkMatrix3f &);
    void _addMul(const hkSimdFloat32 &, const hkMatrix3f &);
    void _setSubDiag(const hkMatrix3f &, const hkSimdFloat32 &);
    void _setSubDiag(const hkMatrix3f &, const hkVector4f &);
    void changeBasis(const hkRotationf &);
    void add(const hkMatrix3f &);
    void _add(const hkMatrix3f &);
    void sub(const hkMatrix3f &);
    void _sub(const hkMatrix3f &);
    void mul(const hkSimdFloat32 &);
    void mul(const hkMatrix3f &);
    void _mul(const hkSimdFloat32 &scale);
    void operator=(const hkMatrix3f &a);
    bool isOk() const;
    void multiplyVector(const hkVector4f &, hkVector4f &) const;
    const hkSimdFloat32 getDeterminant() const;
    hkResult diagonalizeSymmetric(hkRotationf &, hkVector4f &, int, float) const;
    hkResult diagonalizeSymmetricWarmStart(hkMatrix3f &, hkVector4f &, int, float) const;
    void diagonalizeSymmetricApproximation(hkRotationf &, hkVector4f &, int) const;
protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

#include "havok/common/base/math/matrix/hkmatrix3f.inl"
