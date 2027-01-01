#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix4f;
class hkQTransformf;
class hkQsTransformf;
class hkSimdFloat32;
class hkTransformf;
struct hkResult;

namespace hkCompileError {

template <int N>
struct HK_MATRIX4f_FUNC_NOT_IMPLEMENTED {
};

}  // namespace hkCompileError

class hkMatrix4f {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix4f);
    HK_DECLARE_POD_TYPE();
    hkVector4f &getColumn(int i);
    const hkVector4f &getColumn(int i) const;
    template <int I> const hkVector4f &getColumn() const;
    template <int I> void setColumn(const hkVector4f &c);
    void setColumn(int i, const hkVector4f &c);
    template <int ROW, int COL> const hkSimdFloat32 getElement() const;
    template <int I> void getRow(hkVector4f &r) const;
    void getRow(int i, hkVector4f &r) const;
    void setRow(int, const hkVector4f &);
    const float &operator()(int, int) const;
    float &operator()(int, int);
    void setRows(const hkVector4f &r0, const hkVector4f &r1, const hkVector4f &r2, const hkVector4f &r3);
    void getRows(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    void setCols(const hkVector4f &c0, const hkVector4f &c1, const hkVector4f &c2, const hkVector4f &c3);
    void getCols(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    void setZero();
    void setDiagonal(const hkVector4f &);
    void setDiagonal(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setDiagonal(float, float, float, float);
    void getDiagonal(hkVector4f &) const;
    void setIdentity();
    static const hkMatrix4f &getIdentity();
    void set(const hkQsTransformf &);
    void set(const hkQTransformf &);
    void set(const hkTransformf &);
    void get(hkTransformf &) const;
    void get4x4ColumnMajor(double *) const;
    void get4x4ColumnMajor(float *) const;
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void get4x4RowMajor(double *) const;
    void get4x4RowMajor(float *) const;
    void set4x4RowMajor(const double *);
    void set4x4RowMajor(const float *);
    bool isApproximatelyEqual(const hkMatrix4f &, const hkSimdFloat32 &) const;
    unsigned int isApproximatelyIdentity(const hkSimdFloat32 &) const;
    hkResult setInverse(const hkMatrix4f &, const hkSimdFloat32 &);
    void transpose();
    void setTranspose(const hkMatrix4f &);
    void setMulAffine(const hkMatrix4f &, const hkMatrix4f &);
    void setMul(const hkSimdFloat32 &, const hkMatrix4f &);
    void setMul(const hkMatrix4f &, const hkMatrix4f &);
    void add(const hkMatrix4f &);
    void _add(const hkMatrix4f &);
    void sub(const hkMatrix4f &);
    void mulAffine(const hkMatrix4f &);
    void mul(const hkSimdFloat32 &);
    void mul(const hkMatrix4f &);
    void operator=(const hkMatrix4f &);
    bool isOk() const;
    unsigned int isAffineTransformation() const;
    void resetFourthRow();
    void transformPosition(const hkVector4f &, hkVector4f &) const;
    void transformDirection(const hkVector4f &, hkVector4f &) const;
    void transformInverseDirection(const hkVector4f &, hkVector4f &) const;
    void multiplyVector(const hkVector4f &, hkVector4f &) const;
protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/matrix/hkmatrix4f.inl"
