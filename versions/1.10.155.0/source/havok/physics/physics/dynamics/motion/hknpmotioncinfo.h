#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hknpBody;
struct hkInternalClassMember;
struct hknpBodyCinfo;

struct hknpMotionCinfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMotionCinfo);
    static const hkClass &staticClass();
    hknpMotionCinfo(hkFinishLoadedObjectFlag) {}
    hknpMotionCinfo();
    void initialize(const hknpBodyCinfo *, int);
    void initializeWithMass(const hknpBodyCinfo *, int, float);
    void initializeWithDensity(const hknpBodyCinfo *, int, float);
    void initializeAsKeyFramed(const hknpBodyCinfo *, int);
    void fixRotation();
    void fixPosition();
    void setBoxInertia(const hkVector4f &, float);
    void setOrientationAndInertiaLocal(const hkQuaternionf &, const hkMatrix3f &);
    void initializeFromBody(const hknpBody &);
    void initializeFromBody(const hknpBody &, float);
    static const hkInternalClassMember Members[];
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};
