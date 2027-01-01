#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkClass;
class hkContactPoint;
class hkSimdFloat32;
struct hkInternalClassMember;

class hkContactPoint {
public:
    static const hkClass & staticClass();
    const hkVector4f & getPosition() const;
    void setPosition(const hkVector4f & position);
    const hkVector4f & getNormal() const;
    const hkVector4f & getSeparatingNormal() const;
    void setSeparatingNormal(const hkVector4f &);
    void setSeparatingNormal(const hkVector4f &, const hkSimdFloat32 &);
    void setSeparatingNormal(const hkVector4f &, float);
    void setNormalOnly(const hkVector4f & normal);
    float getDistance() const;
    hkSimdFloat32 getDistanceSimdReal() const;
    void setDistance(float);
    void setDistanceSimdReal(const hkSimdFloat32 &);
    void set(const hkVector4f &, const hkVector4f &, float);
    void setPositionNormalAndDistance(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    void setFlipped(const hkContactPoint &);
    void flip();
protected:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkVector4f m_position;  // 0x0
    hkVector4f m_separatingNormal;  // 0x10
};
