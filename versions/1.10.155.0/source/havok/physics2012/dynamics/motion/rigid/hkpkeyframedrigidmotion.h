#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;
class hkpMaxSizeMotion;
struct hkInternalClassMember;

class hkpKeyframedRigidMotion : public hkpMotion {
public:
    virtual void setStepPosition(float, float);
    virtual void setStoredMotion(hkpMaxSizeMotion *);
    HK_DECLARE_CLASS_ALLOCATOR(hkpKeyframedRigidMotion);
    static const hkClass &staticClass();
    hkpKeyframedRigidMotion(hkFinishLoadedObjectFlag flag) : hkpMotion(flag) {}
protected:
    hkpKeyframedRigidMotion() { m_savedMotion = 0; }
public:
    hkpKeyframedRigidMotion(const hkVector4f &, const hkQuaternionf &);
    virtual ~hkpKeyframedRigidMotion();
    virtual void setMass(const hkSimdFloat32 &);
    virtual void setMass(float);
    virtual void setMassInv(const hkSimdFloat32 &);
    virtual void setMassInv(float);
    virtual void getInertiaLocal(hkMatrix3f &) const;
    virtual void setInertiaLocal(const hkMatrix3f &);
    virtual void getInertiaWorld(hkMatrix3f &) const;
    virtual void setInertiaInvLocal(const hkMatrix3f &);
    virtual void getInertiaInvLocal(hkMatrix3f &) const;
    virtual void getInertiaInvWorld(hkMatrix3f &) const;
    virtual void getProjectedPointVelocity(const hkVector4f &, const hkVector4f &, float &, float &) const;
    virtual void getProjectedPointVelocitySimd(const hkVector4f &, const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &) const;
    virtual void applyLinearImpulse(const hkVector4f &);
    virtual void applyPointImpulse(const hkVector4f &, const hkVector4f &);
    virtual void applyAngularImpulse(const hkVector4f &);
    virtual void applyForce(const float, const hkVector4f &, const hkVector4f &);
    virtual void applyForce(const float, const hkVector4f &);
    virtual void applyTorque(const float, const hkVector4f &);
    static const hkInternalClassMember Members[];
};

class hkpMaxSizeMotion : public hkpKeyframedRigidMotion {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMaxSizeMotion);
    static const hkClass &staticClass();
private:
    hkpMaxSizeMotion(const hkpMaxSizeMotion &);
public:
    hkpMaxSizeMotion(hkFinishLoadedObjectFlag flag) : hkpKeyframedRigidMotion(flag) {}
    hkpMaxSizeMotion() { m_savedMotion = 0; }
private:
    void operator=(const hkpMaxSizeMotion &);
public:
    static const hkInternalClassMember Members[];
};
