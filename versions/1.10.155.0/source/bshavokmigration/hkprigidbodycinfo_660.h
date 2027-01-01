#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkentity.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidablequalitytype.h"
#include "havok/physics2012/dynamics/common/hkpmaterial.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class hkBool;
class hkLocalFrame;
class hkMatrix3f;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
class hkpShape;
struct hkMassProperties;

class hkpRigidBodyCinfo_660 {
public:
    enum SolverDeactivation {
        SOLVER_DEACTIVATION_INVALID,
        SOLVER_DEACTIVATION_OFF,
        SOLVER_DEACTIVATION_LOW,
        SOLVER_DEACTIVATION_MEDIUM,
        SOLVER_DEACTIVATION_HIGH,
        SOLVER_DEACTIVATION_MAX,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRigidBodyCinfo_660);
    hkpRigidBodyCinfo_660();
    void setMassProperties(const hkMassProperties &);
    void setTransform(const hkTransformf &);
    unsigned int m_collisionFilterInfo;
    const hkpShape *m_shape;
    hkLocalFrame *m_localFrame;
    hkEnum<hkpMaterial::ResponseType, signed char> m_collisionResponse;
    unsigned short m_processContactCallbackDelay;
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
    float m_restitution;
    float m_maxLinearVelocity;
    float m_maxAngularVelocity;
    float m_allowedPenetrationDepth;
    hkEnum<hkpMotion::MotionType, signed char> m_motionType;
    hkBool m_enableDeactivation;
    hkEnum<SolverDeactivation, signed char> m_solverDeactivation;
    hkEnum<hkpCollidableQualityType, signed char> m_qualityType;
    signed char m_autoRemoveLevel;
    signed char m_numUserDatasInContactPointProperties;
    hkBool m_forceCollideOntoPpu;
};

struct bhkRigidBody660Cinfo : public hkEntityCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    int GetCollisionFilter() const { return m_collisionFilterInfo; }
    const hkpShape *GetShape() const { return hk.m_shape; }
    hkpMaterial::ResponseType GetCollisionResponse() const;
    unsigned short GetProcessContactCallbackDelay() const { return hk.m_processContactCallbackDelay; }
    const hkVector4f &GetPosition() const { return hk.m_position; }
    const hkQuaternionf &GetRotation() const { return hk.m_rotation; }
    const hkVector4f &GetLinearVelocity() const { return hk.m_linearVelocity; }
    const hkVector4f &GetAngularVelocity() const { return hk.m_angularVelocity; }
    const hkMatrix3f &GetInertiaTensor() const { return hk.m_inertiaTensor; }
    const hkVector4f &GetCenterOfMass() const { return hk.m_centerOfMass; }
    float GetMass() const { return hk.m_mass; }
    float GetLinearDamping() const { return hk.m_linearDamping; }
    float GetAngularDamping() const { return hk.m_angularDamping; }
    float GetFriction() const { return hk.m_friction; }
    float GetRestitution() const { return hk.m_restitution; }
    float GetMaxLinearVelocity() const { return hk.m_maxLinearVelocity; }
    float GetMaxAngularVelocity() const { return hk.m_maxAngularVelocity; }
    float GetAllowedPenetrationDepth() const { return hk.m_allowedPenetrationDepth; }
    hkpMotion::MotionType GetMotionType() const;
    hkBool GetEnableDeactivation() const { return hk.m_enableDeactivation; }
    hkpRigidBodyCinfo_660::SolverDeactivation GetSolverDeactivation() const;
    signed char GetAutoRemoveLevel() const { return hk.m_autoRemoveLevel; }
    hkpCollidableQualityType GetQualityType() const;
    hkLocalFrame *GetLocalFrame() const { return hk.m_localFrame; }
    float GetGravityFactor() const { return hk.m_gravityFactor; }
    const char *GetQualityTypeString();
protected:
    hkpRigidBodyCinfo_660 hk;
};
