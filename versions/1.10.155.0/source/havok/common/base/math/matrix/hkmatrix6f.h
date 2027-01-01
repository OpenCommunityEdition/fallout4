#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkMatrix6f;
class hkSimdFloat32;
class hkVector8f;

class hkVector8f {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setAll(float);
    void setAll6(float);
    void setZero8();
    void add8(const hkVector8f &);
    void add6clobberW(const hkVector8f &);
    void setSub8(const hkVector8f &, const hkVector8f &);
    void mul8(const hkSimdFloat32 &);
    void setNeg8();
    void addMul8(const hkSimdFloat32 &, const hkVector8f &);
    void _setMul6(const hkMatrix6f &, const hkVector8f &);
    hkVector4f m_lin;  // 0x0
    hkVector4f m_ang;  // 0x10
};

class hkMatrix6f {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMatrix6f();
    void operator=(const hkMatrix6f &);
    void setZero();
    void setIdentity();
    void setTranspose(const hkMatrix6f &);
    void setMul(const hkMatrix6f &, const hkMatrix6f &);
    void add(const hkMatrix6f &);
    void sub(const hkMatrix6f &);
    void mul(const hkSimdFloat32 &);
    void mul(const hkMatrix6f &);
    void setInvert(const hkMatrix6f &);
    hkMatrix3f m_m[2][2];  // 0x0
};
