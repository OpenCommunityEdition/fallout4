#pragma once
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkMatrixfNm;
class hkSimdFloat32;
class hkVector4f;
class hkVectorNf;
struct hkContainerHeapAllocator;
struct hkResult;

class hkMatrixfNm {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBool isSquare() const;
    void setIdentity();
    hkBool isIdentity(float) const;
    void setSize(int, int);
    hkBool isOk() const;
    hkBool isSymmetric(float) const;
    void set(int, int, const float *);
    void operator=(const hkMatrixfNm &);
    void setTranspose(const hkMatrixfNm &);
    void add(const hkMatrixfNm &);
    void setAdd(const hkMatrixfNm &, const hkMatrixfNm &);
    void sub(const hkMatrixfNm &);
    void setSub(const hkMatrixfNm &, const hkMatrixfNm &);
    hkBool equals(const hkMatrixfNm &, const float) const;
    void mul(const hkSimdFloat32 &);
    void getColumn(int, hkVectorNf &) const;
    void getRow(int, hkVectorNf &) const;
    void getColumnAlias(int, hkVectorNf &);
    void setOuterProduct(const hkVectorNf &, const hkVectorNf &);
    int getNumRows() const;
    int getNumColumns() const;
    int getVectorStride() const;
    int getRealStride() const;
    const float * getRealElements() const;
    float * getRealElements();
    const float & operator()(int, int) const;
    float & operator()(int, int);
    const hkVector4f * getVectors() const;
    hkVector4f * getVectors();
    void multiply(const hkVectorNf &, hkVectorNf &) const;
    hkResult invert();
    void setMul(const hkMatrixfNm &, const hkMatrixfNm &);
    void setFpuMul(const hkMatrixfNm &, const hkMatrixfNm &);
    hkMatrixfNm(int, int, const float *);
    hkMatrixfNm();
    hkMatrixfNm(const hkMatrixfNm &);
    hkMatrixfNm(int, int);
protected:
    void _setSize(int, int);
    static void _setValues(int, int, const float *, hkVector4f *);
    static const hkVector4ComparisonMask::Mask s_zeroMask[4];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;  // 0x0
    int m_numRows;  // 0x10
    int m_numCols;  // 0x14
};
