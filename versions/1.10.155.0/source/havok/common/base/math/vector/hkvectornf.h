#pragma once
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkSimdFloat32;
class hkVector4f;
class hkVectorNf;

class hkVectorNf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVectorNf);
    float *getElements() { return reinterpret_cast<float *>(m_elements); }
    const float *getElements() const;
    const float &operator[](int) const;
    float &operator[](int);
    void setSub(const hkVectorNf &, const hkVectorNf &);
    void setAdd(const hkVectorNf &, const hkVectorNf &);
    void add(const hkVectorNf &);
    void sub(const hkVectorNf &);
    void setMul(const hkSimdFloat32 &, const hkVectorNf &);
    void mul(const hkSimdFloat32 &);
    hkSimdFloat32 dot(const hkVectorNf &) const;
    hkBool equals(const hkVectorNf &, float) const;
    hkBool equalsStrided(const float *, int, int, float) const;
    hkSimdFloat32 lengthSquared() const;
    hkSimdFloat32 length() const;
    hkSimdFloat32 normalize();
    hkSimdFloat32 horizontalAdd() const;
    void set(const float *, int);
    void setSize(int);
    void setSizeAndZero(int);
    void setZero();
    void negate();
    hkBool isOk() const;
protected:
    hkVectorNf(hkVector4f *, int);
public:
    hkVectorNf(const hkVectorNf &);
    hkVectorNf() : m_elements(0), m_size(0), m_flags(0) {}
    hkVectorNf(const float *, int);
    hkVectorNf(int);
    void operator=(const hkVectorNf &);
    int getSize() const { return m_size; }
    int getNumVectors() const;
    hkBool isAllocated() const { return hkBool((m_flags & ~0x7FFFFFFF) != 0); }
    hkVector4f *getVectors() { return m_elements; }
    const hkVector4f *getVectors() const { return m_elements; }
    void alias(hkVector4f *, int);
    void unalias();
    static void calcUnitAxes(const hkVectorNf &, const hkVectorNf &, const hkVectorNf &, hkVectorNf &, hkVectorNf &);
    static hkSimdFloat32 calcPlaneDistanceSquared(const hkVectorNf &, hkVectorNf &, hkVectorNf &, const hkVectorNf &);
    ~hkVectorNf();
protected:
    static void _setValues(hkVector4f *, const float *, int);
    void _setSize(int);
    void _setSizeAndZeroLast(int);
    static const hkVector4ComparisonMask::Mask s_zeroMask[4];
    hkVector4f *m_elements;
    int m_size;
    int m_flags;
};
