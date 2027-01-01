#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrixfNm;
class hkVectorNf;
struct hkContainerHeapAllocator;
struct hkResult;

class hkMatrixfNm {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrixfNm);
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
    const float *getRealElements() const;
    float *getRealElements();
    const float &operator()(int, int) const;
    float &operator()(int, int);
    const hkVector4f *getVectors() const;
    hkVector4f *getVectors();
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
    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

#include "havok/common/base/math/matrix/hkmatrixfnm.inl"
