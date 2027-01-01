#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkMatrixdNm;
class hkSimdDouble64;
class hkVector4d;
class hkVectorNd;
struct hkContainerHeapAllocator;
struct hkResult;

class hkMatrixdNm {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrixdNm);
    hkBool isSquare() const;
    void setIdentity();
    hkBool isIdentity(double) const;
    void setSize(int, int);
    hkBool isOk() const;
    hkBool isSymmetric(double) const;
    void set(int, int, const double *);
    void operator=(const hkMatrixdNm &);
    void setTranspose(const hkMatrixdNm &);
    void add(const hkMatrixdNm &);
    void setAdd(const hkMatrixdNm &, const hkMatrixdNm &);
    void sub(const hkMatrixdNm &);
    void setSub(const hkMatrixdNm &, const hkMatrixdNm &);
    hkBool equals(const hkMatrixdNm &, const double) const;
    void mul(const hkSimdDouble64 &);
    void getColumn(int, hkVectorNd &) const;
    void getRow(int, hkVectorNd &) const;
    void getColumnAlias(int, hkVectorNd &);
    void setOuterProduct(const hkVectorNd &, const hkVectorNd &);
    int getNumRows() const;
    int getNumColumns() const;
    int getVectorStride() const;
    int getRealStride() const;
    const double *getRealElements() const;
    double *getRealElements();
    const double &operator()(int, int) const;
    double &operator()(int, int);
    const hkVector4d *getVectors() const;
    hkVector4d *getVectors();
    void multiply(const hkVectorNd &, hkVectorNd &) const;
    hkResult invert();
    void setMul(const hkMatrixdNm &, const hkMatrixdNm &);
    void setFpuMul(const hkMatrixdNm &, const hkMatrixdNm &);
    hkMatrixdNm(int, int, const double *);
    hkMatrixdNm();
    hkMatrixdNm(const hkMatrixdNm &);
    hkMatrixdNm(int, int);
protected:
    void _setSize(int, int);
    static void _setValues(int, int, const double *, hkVector4d *);
    static const hkVector4ComparisonMask::Mask s_zeroMask[4];
    hkArray<hkVector4d, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};
