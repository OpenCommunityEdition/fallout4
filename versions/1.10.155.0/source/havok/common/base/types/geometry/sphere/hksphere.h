#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkClass;
class hkSimdFloat32;
struct hkInternalClassMember;

class hkSphere {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkSphere(const hkVector4f & pt, const hkSimdFloat32 & radius);
    hkSphere(const hkVector4f & pt, float radius);
    hkSphere();
    float getRadius() const;
    hkSimdFloat32 getRadiusSimdReal() const;
    void setRadius(const hkSimdFloat32 & newRadius);
    void setRadius(float newRadius);
    const hkVector4f & getPosition() const;
    hkVector4f & getPositionAndRadius();
    const hkVector4f & getPositionAndRadius() const;
    void setPosition(const hkVector4f & newPos);
    void setPositionAndRadius(const hkVector4f &, const hkSimdFloat32 &);
    void setPositionAndRadius(const hkVector4f &);
    static const hkInternalClassMember Members[0];
protected:
    hkVector4f m_pos;  // 0x0
};
