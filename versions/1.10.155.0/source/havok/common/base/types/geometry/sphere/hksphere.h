#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkSimdFloat32;
struct hkInternalClassMember;

class hkSphere {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSphere);
    static const hkClass &staticClass();
    hkSphere(const hkVector4f &pt, const hkSimdFloat32 &radius) { m_pos.setXYZ_W(pt, radius); }
    hkSphere(const hkVector4f &pt, float radius) : m_pos(pt) { m_pos.m_quad.m128_f32[3] = radius; }
    hkSphere() {}
    float getRadius() const { return m_pos.m_quad.m128_f32[3]; }
    hkSimdFloat32 getRadiusSimdReal() const { return m_pos.getW(); }
    void setRadius(const hkSimdFloat32 &newRadius) { m_pos.setW(newRadius); }
    void setRadius(float newRadius) { m_pos.m_quad.m128_f32[3] = newRadius; }
    const hkVector4f &getPosition() const { return m_pos; }
    hkVector4f &getPositionAndRadius() { return m_pos; }
    const hkVector4f &getPositionAndRadius() const { return m_pos; }
    void setPosition(const hkVector4f &newPos) { m_pos.setXYZ(newPos); }
    void setPositionAndRadius(const hkVector4f &newPos, const hkSimdFloat32 &newRadius) { m_pos.setXYZ_W(newPos, newRadius); }
    void setPositionAndRadius(const hkVector4f &newPosAndRadius) { m_pos = newPosAndRadius; }
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_pos;
};
