#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkContactPoint;
class hkSimdFloat32;
struct hkInternalClassMember;

class hkContactPoint {
public:
    static const hkClass &staticClass();
    const hkVector4f &getPosition() const;
    void setPosition(const hkVector4f &position);
    const hkVector4f &getNormal() const;
    const hkVector4f &getSeparatingNormal() const;
    void setSeparatingNormal(const hkVector4f &normal);
    void setSeparatingNormal(const hkVector4f &normal, const hkSimdFloat32 &dist);
    void setSeparatingNormal(const hkVector4f &normal, float dist);
    void setNormalOnly(const hkVector4f &normal);
    float getDistance() const;
    hkSimdFloat32 getDistanceSimdReal() const;
    void setDistance(float newValue);
    void setDistanceSimdReal(const hkSimdFloat32 &newValue);
    void set(const hkVector4f &position, const hkVector4f &normal, float dist);
    void setPositionNormalAndDistance(const hkVector4f &position, const hkVector4f &normal, const hkSimdFloat32 &dist);
    void setFlipped(const hkContactPoint &cp);
    void flip();
protected:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContactPoint);
public:
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.inl"
