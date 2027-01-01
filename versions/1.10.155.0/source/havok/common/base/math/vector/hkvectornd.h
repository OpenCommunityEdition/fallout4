#pragma once
#include "havok/common/base/math/header/hkmathheaderenums.h"

class hkBool;
class hkSimdDouble64;
class hkVector4d;
class hkVectorNd;

class hkVectorNd {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    double * getElements();
    const double * getElements() const;
    const double & operator[](int) const;
    double & operator[](int);
    void setSub(const hkVectorNd &, const hkVectorNd &);
    void setAdd(const hkVectorNd &, const hkVectorNd &);
    void add(const hkVectorNd &);
    void sub(const hkVectorNd &);
    void setMul(const hkSimdDouble64 &, const hkVectorNd &);
    void mul(const hkSimdDouble64 &);
    hkSimdDouble64 dot(const hkVectorNd &) const;
    hkBool equals(const hkVectorNd &, double) const;
    hkBool equalsStrided(const double *, int, int, double) const;
    hkSimdDouble64 lengthSquared() const;
    hkSimdDouble64 length() const;
    hkSimdDouble64 normalize();
    hkSimdDouble64 horizontalAdd() const;
    void set(const double *, int);
    void setSize(int);
    void setSizeAndZero(int);
    void setZero();
    void negate();
    hkBool isOk() const;
protected:
    hkVectorNd(hkVector4d *, int);
public:
    hkVectorNd(const hkVectorNd &);
    hkVectorNd();
    hkVectorNd(const double *, int);
    hkVectorNd(int);
    void operator=(const hkVectorNd &);
    int getSize() const;
    int getNumVectors() const;
    hkBool isAllocated() const;
    hkVector4d * getVectors();
    const hkVector4d * getVectors() const;
    void alias(hkVector4d *, int);
    void unalias();
    static void calcUnitAxes(const hkVectorNd &, const hkVectorNd &, const hkVectorNd &, hkVectorNd &, hkVectorNd &);
    static hkSimdDouble64 calcPlaneDistanceSquared(const hkVectorNd &, hkVectorNd &, hkVectorNd &, const hkVectorNd &);
    ~hkVectorNd();
protected:
    static void _setValues(hkVector4d *, const double *, int);
    void _setSize(int);
    void _setSizeAndZeroLast(int);
    static const hkVector4ComparisonMask::Mask s_zeroMask[4];
    hkVector4d * m_elements;  // 0x0
    int m_size;  // 0x8
    int m_flags;  // 0xc
};
