#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidablequalitytype.h"
#include "havok/physics2012/dynamics/common/hkpmaterial.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class hkLocalFrame;
class hkTransformf;
class hkpShape;
struct hkMassProperties;

class hkpRigidBodyCinfo {
public:
    enum SolverDeactivation {
        SOLVER_DEACTIVATION_INVALID,
        SOLVER_DEACTIVATION_OFF,
        SOLVER_DEACTIVATION_LOW,
        SOLVER_DEACTIVATION_MEDIUM,
        SOLVER_DEACTIVATION_HIGH,
        SOLVER_DEACTIVATION_MAX,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRigidBodyCinfo);
    hkpRigidBodyCinfo();
    void setMassProperties(const hkMassProperties &);
    void setTransform(const hkTransformf &);
    unsigned int m_collisionFilterInfo;
    const hkpShape *m_shape;
    hkVector4f m_position;
    hkQuaternionf m_rotation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkMatrix3f m_inertiaTensor;
    hkVector4f m_centerOfMass;
    float m_mass;
    float m_linearDamping;
    float m_angularDamping;
    float m_gravityFactor;
    float m_friction;
    float m_rollingFrictionMultiplier;
    float m_restitution;
    float m_maxLinearVelocity;
    float m_maxAngularVelocity;
    hkEnum<hkpMotion::MotionType, signed char> m_motionType;
    hkBool m_enableDeactivation;
    hkEnum<SolverDeactivation, signed char> m_solverDeactivation;
    float m_allowedPenetrationDepth;
    float m_timeFactor;
    hkLocalFrame *m_localFrame;
    hkEnum<hkpMaterial::ResponseType, signed char> m_collisionResponse;
    unsigned short m_contactPointCallbackDelay;
    hkEnum<hkpCollidableQualityType, signed char> m_qualityType;
    signed char m_autoRemoveLevel;
    unsigned char m_responseModifierFlags;
    signed char m_numShapeKeysInContactPointProperties;
    hkBool m_forceCollideOntoPpu;
};
