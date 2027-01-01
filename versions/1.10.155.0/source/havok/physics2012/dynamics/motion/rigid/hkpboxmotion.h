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

class hkpBoxMotion : public hkpMotion {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBoxMotion);
    static const hkClass &staticClass();
    hkpBoxMotion(hkFinishLoadedObjectFlag flag) : hkpMotion(flag) {}
    hkpBoxMotion(const hkVector4f &, const hkQuaternionf &);
    virtual void getInertiaLocal(hkMatrix3f &) const;
    virtual void getInertiaWorld(hkMatrix3f &) const;
    virtual void setInertiaLocal(const hkMatrix3f &);
    virtual void setMass(const hkSimdFloat32 &);
    virtual void setMass(float);
    virtual void setInertiaInvLocal(const hkMatrix3f &);
    virtual void getInertiaInvLocal(hkMatrix3f &) const;
    virtual void getInertiaInvWorld(hkMatrix3f &) const;
    virtual void applyPointImpulse(const hkVector4f &, const hkVector4f &);
    virtual void applyAngularImpulse(const hkVector4f &);
    virtual void applyForce(const float, const hkVector4f &, const hkVector4f &);
    virtual void applyForce(const float, const hkVector4f &);
    virtual void applyTorque(const float, const hkVector4f &);
    virtual void getProjectedPointVelocity(const hkVector4f &, const hkVector4f &, float &, float &) const;
    virtual void getProjectedPointVelocitySimd(const hkVector4f &, const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &) const;
    static const hkInternalClassMember Members[];
};
