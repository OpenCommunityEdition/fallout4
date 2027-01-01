#pragma once
#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkMatrix6d;
class hkSimdDouble64;
class hkVector8d;

class hkVector8d {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setAll(double);
    void setAll6(double);
    void setZero8();
    void add8(const hkVector8d &);
    void add6clobberW(const hkVector8d &);
    void setSub8(const hkVector8d &, const hkVector8d &);
    void mul8(const hkSimdDouble64 &);
    void setNeg8();
    void addMul8(const hkSimdDouble64 &, const hkVector8d &);
    void _setMul6(const hkMatrix6d &, const hkVector8d &);
    hkVector4d m_lin;  // 0x0
    hkVector4d m_ang;  // 0x20
};

class hkMatrix6d {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMatrix6d();
    void operator=(const hkMatrix6d &);
    void setZero();
    void setIdentity();
    void setTranspose(const hkMatrix6d &);
    void setMul(const hkMatrix6d &, const hkMatrix6d &);
    void add(const hkMatrix6d &);
    void sub(const hkMatrix6d &);
    void mul(const hkSimdDouble64 &);
    void mul(const hkMatrix6d &);
    void setInvert(const hkMatrix6d &);
    hkMatrix3d m_m[2][2];  // 0x0
};
