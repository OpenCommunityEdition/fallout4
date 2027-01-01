#pragma once
#include "havok/common/base/math/vector/hkvector4d.h"

class hkMatrix3d;
class hkQuaterniond;
class hkRotationd;
class hkSimdDouble64;
struct hkResult;
namespace hkTrait { template <int T> struct TraitBool; }

namespace hkCompileError {

template <int T>
struct HK_MATRIX3d_FUNC_NOT_IMPLEMENTED {
};

}  // namespace hkCompileError

class hkMatrix3d {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    const hkVector4d & getColumn(int) const;
    hkVector4d & getColumn(int);
    void getRow(int, hkVector4d &) const;
    const double & operator()(int, int) const;
    double & operator()(int, int);
    void setRows(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void getRows(hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setCols(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void getCols(hkVector4d &, hkVector4d &, hkVector4d &) const;
    void setZero();
    void setIdentity();
    static const hkMatrix3d & getIdentity();
    bool isApproximatelyEqual(const hkMatrix3d &, double) const;
    bool isApproximatelyEqualSimd(const hkMatrix3d &, const hkSimdDouble64 &) const;
    bool isSymmetric(double) const;
    void setCrossSkewSymmetric(const hkVector4d &);
    hkResult invert(double);
    void setInverse(const hkMatrix3d &);
    void setInverseSymmetric(const hkMatrix3d &);
    void solveSymmetric(const hkVector4d &, hkVector4d &);
    void invertSymmetric();
    hkSimdDouble64 frobeniusNormSqr() const;
    void _invertSymmetric();
    void transpose();
    void setTranspose(const hkMatrix3d &);
    void _setTranspose(const hkMatrix3d &);
    void setMul(const hkSimdDouble64 &, const hkMatrix3d &);
    void setMul(const hkQuaterniond &, const hkMatrix3d &);
    void setMul(const hkMatrix3d &, const hkMatrix3d &);
    void _setMul(const hkSimdDouble64 &, const hkMatrix3d &);
    void _setMul(const hkMatrix3d &, const hkMatrix3d &);
    void setMulInverse(const hkMatrix3d &, const hkRotationd &);
    void setMulInverseMul(const hkRotationd &, const hkMatrix3d &);
    void setDiagonalMul(const hkVector4d &, const hkMatrix3d &);
    void addDiagonal(const hkSimdDouble64 &);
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
    void _mul(const hkSimdDouble64 &);
    void operator=(const hkMatrix3d &);
    bool isOk() const;
    void multiplyVector(const hkVector4d &, hkVector4d &) const;
    const hkSimdDouble64 getDeterminant() const;
    hkResult diagonalizeSymmetric(hkRotationd &, hkVector4d &, int, double) const;
    hkResult diagonalizeSymmetricWarmStart(hkMatrix3d &, hkVector4d &, int, double) const;
    void diagonalizeSymmetricApproximation(hkRotationd &, hkVector4d &, int) const;
protected:
    hkVector4d m_col0;  // 0x0
    hkVector4d m_col1;  // 0x20
    hkVector4d m_col2;  // 0x40
};
