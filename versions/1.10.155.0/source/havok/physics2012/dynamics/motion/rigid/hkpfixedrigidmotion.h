#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpkeyframedrigidmotion.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQuaternionf;
class hkVector4f;
class hkpMotion;
struct hkInternalClassMember;

class hkpFixedRigidMotion : public hkpKeyframedRigidMotion {
public:
    virtual void getPositionAndVelocities(hkpMotion *);
    HK_DECLARE_CLASS_ALLOCATOR(hkpFixedRigidMotion);
    static const hkClass &staticClass();
    hkpFixedRigidMotion(hkFinishLoadedObjectFlag flag) : hkpKeyframedRigidMotion(flag) {}
    hkpFixedRigidMotion(const hkVector4f &, const hkQuaternionf &);
    virtual void setStepPosition(float, float);
    virtual void setLinearVelocity(const hkVector4f &);
    virtual void setAngularVelocity(const hkVector4f &);
    static const hkInternalClassMember Members[];
};
