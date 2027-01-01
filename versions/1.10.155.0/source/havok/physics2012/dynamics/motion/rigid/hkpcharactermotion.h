#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;
struct hkInternalClassMember;

class hkpCharacterMotion : public hkpMotion {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterMotion);
    static const hkClass &staticClass();
    hkpCharacterMotion(hkFinishLoadedObjectFlag flag) : hkpMotion(flag) {}
    hkpCharacterMotion(const hkVector4f &, const hkQuaternionf &);
    virtual void getInertiaLocal(hkMatrix3f &) const;
    virtual void getInertiaWorld(hkMatrix3f &) const;
    virtual void setInertiaLocal(const hkMatrix3f &);
    virtual void setInertiaInvLocal(const hkMatrix3f &);
    virtual void getInertiaInvLocal(hkMatrix3f &) const;
    virtual void getInertiaInvWorld(hkMatrix3f &) const;
    virtual void getProjectedPointVelocity(const hkVector4f &, const hkVector4f &, float &, float &) const;
    virtual void getProjectedPointVelocitySimd(const hkVector4f &, const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &) const;
    virtual void applyPointImpulse(const hkVector4f &, const hkVector4f &);
    virtual void applyAngularImpulse(const hkVector4f &);
    virtual void applyForce(const float, const hkVector4f &, const hkVector4f &);
    virtual void applyForce(const float, const hkVector4f &);
    virtual void applyTorque(const float, const hkVector4f &);
private:
    void _applyForces(const float);
public:
    static const hkInternalClassMember Members[];
};
