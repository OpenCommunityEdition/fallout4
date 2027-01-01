#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hknpBody;
struct hkInternalClassMember;
struct hknpBodyCinfo;

struct hknpMotionCinfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMotionCinfo(hkFinishLoadedObjectFlag);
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
    static const hkInternalClassMember Members[0];
    hknpMotionPropertiesId m_motionPropertiesId;  // 0x0
    hkBool m_enableDeactivation;  // 0x2
    float m_inverseMass;  // 0x4
    float m_massFactor;  // 0x8
    float m_maxLinearAccelerationDistancePerStep;  // 0xc
    float m_maxRotationToPreventTunneling;  // 0x10
    hkVector4f m_inverseInertiaLocal;  // 0x20
    hkVector4f m_centerOfMassWorld;  // 0x30
    hkQuaternionf m_orientation;  // 0x40
    hkVector4f m_linearVelocity;  // 0x50
    hkVector4f m_angularVelocity;  // 0x60
};
