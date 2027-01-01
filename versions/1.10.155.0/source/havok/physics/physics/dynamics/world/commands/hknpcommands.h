#pragma once
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/hknptypes.h"

class hkCommand;
class hkOstream;
class hknpShape;
class hknpWorld;
struct hknpBodyId;

class hknpApiCommand : public hkCommand {
public:
    enum SecondaryType {
        CMD_CREATE_BODY,
        CMD_ADD_BODY,
        CMD_DESTROY_BODY,
        CMD_REMOVE_BODY,
        CMD_ATTACH_BODY,
        CMD_DETACH_BODY,
        CMD_SET_BODY_TRANSFORM,
        CMD_SET_BODY_POSITION,
        CMD_SET_BODY_ORIENTATION,
        CMD_SET_BODY_VELOCITY,
        CMD_SET_BODY_LINEAR_VELOCITY,
        CMD_SET_BODY_ANGULAR_VELOCITY,
        CMD_APPLY_LINEAR_IMPULSE,
        CMD_APPLY_ANGULAR_IMPULSE,
        CMD_APPLY_POINT_IMPULSE,
        CMD_SET_POINT_VELOCITY,
        CMD_REINTEGRATE_BODY,
        CMD_SET_BODY_MOTION,
        CMD_SET_BODY_MASS,
        CMD_SET_BODY_CENTER_OF_MASS,
        CMD_SET_BODY_SHAPE,
        CMD_SET_BODY_MOTION_PROPERTIES,
        CMD_SET_BODY_MATERIAL,
        CMD_SET_BODY_QUALITY,
        CMD_ACTIVATE_BODY,
        CMD_SET_BODY_FILTER_INFO,
        CMD_UPDATE_BODY_FLAGS,
        CMD_REBUILD_BODY_COLLISION_CACHES,
        CMD_UPDATE_BODY_COLLISION_CACHES,
        CMD_ENABLE_BODY_DEACTIVATION,
        CMD_SET_BODY_COLLISION_LOOKAHEAD_DISTANCE,
        CMD_RESERVED_1,
        CMD_RESERVED_2,
        CMD_RESERVED_3,
        CMD_RESERVED_4,
        CMD_RESERVED_5,
        CMD_RESERVED_6,
        CMD_RESERVED_7,
        CMD_RESERVED_8,
        CMD_RESERVED_9,
        CMD_SET_WORLD_GRAVITY,
        CMD_SET_MATERIAL_FRICTION,
        CMD_SET_MATERIAL_RESTITUTION,
        CMD_MAX,
    };
    hknpApiCommand(hknpBodyId, unsigned short, int);
    hknpBodyId m_bodyId;
};

struct hknpEmptyCommand : public hknpApiCommand {
    hknpEmptyCommand(hknpBodyId);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    void checkIsEmptyCommand() const;
};

class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpApiCommandProcessor);
    hknpApiCommandProcessor(hknpWorld *);
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
    hknpWorld *m_world;
};

struct hknpCreateBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCreateBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpCreateBodyCommand(hknpBodyId, hknpMotionId);
    hknpMotionId m_motionId;
};

struct hknpDestroyBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDestroyBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpDestroyBodyCommand(hknpBodyId);
};

struct hknpAddBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAddBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpAddBodyCommand(hknpBodyId, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, bool);
    hknpWorld::AdditionMode m_additionMode;
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;
    hkBool m_isLastInBatch;
};

struct hknpRemoveBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpRemoveBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpRemoveBodyCommand(hknpBodyId, bool);
    hkBool m_isLastInBatch;
};

struct hknpDetachBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDetachBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpDetachBodyCommand(hknpBodyId, int);
    int m_updateInertia;
};

struct hknpAttachBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAttachBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpAttachBodyCommand(hknpBodyId, hknpBodyId, int);
    hknpBodyId m_compoundBodyId;
    int m_updateInertia;
};

struct hknpSetBodyTransformCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyTransformCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyTransformCommand(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};

struct hknpSetBodyPositionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyPositionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyPositionCommand(hknpBodyId, const hkVector4f &, hknpActivationBehavior::Enum);
    hknpActivationBehavior::Enum m_activationBehavior;
    hkVector4f m_position;
};

struct hknpSetBodyOrientationCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyOrientationCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyOrientationCommand(hknpBodyId, const hkQuaternionf &, hknpWorld::PivotLocation, hknpActivationBehavior::Enum);
    hknpWorld::PivotLocation m_pivot;
    hknpActivationBehavior::Enum m_activationBehavior;
    hkQuaternionf m_orientation;
};

struct hknpSetBodyVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyVelocityCommand(hknpBodyId, const hkVector4f &, const hkVector4f &);
    hkVector4f m_linVelocity;
    hkVector4f m_angVelocity;
};

struct hknpSetBodyLinearVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyLinearVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyLinearVelocityCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_linearVelocity;
};

struct hknpSetBodyAngularVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyAngularVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyAngularVelocityCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_angularVelocity;
};

struct hknpReintegrateBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReintegrateBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReintegrateBodyCommand(hknpBodyId, float);
    float m_t;
};

struct hknpApplyLinearImpulseCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpApplyLinearImpulseCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyLinearImpulseCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_impulse;
};

struct hknpApplyAngularImpulseCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpApplyAngularImpulseCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyAngularImpulseCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_impulse;
};

struct hknpApplyPointImpulseCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpApplyPointImpulseCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyPointImpulseCommand(hknpBodyId, const hkVector4f &, const hkVector4f &);
    hkVector4f m_impulse;
    hkVector4f m_position;
};

struct hknpSetPointVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetPointVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetPointVelocityCommand(hknpBodyId, const hkVector4f &, const hkVector4f &);
    hkVector4f m_velocity;
    hkVector4f m_position;
};

struct hknpSetBodyMassCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMassCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMassCommand(hknpBodyId, float);
    float m_massOrNegativeDensity;
};

struct hknpSetBodyMotionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMotionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMotionCommand(hknpBodyId, hknpMotionId, hknpWorld::RebuildCachesMode);
    hknpMotionId m_motionId;
    unsigned char m_cacheBehavior;
};

struct hknpSetBodyCenterOfMassCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyCenterOfMassCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCenterOfMassCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_com;
};

struct hknpSetBodyShapeCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyShapeCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyShapeCommand(hknpBodyId, const hknpShape *);
    const hknpShape *m_shape;
};

struct hknpSetBodyMotionPropertiesCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMotionPropertiesCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMotionPropertiesCommand(hknpBodyId, hknpMotionPropertiesId);
    hknpMotionPropertiesId m_motionProperties;
};

struct hknpSetBodyMaterialCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMaterialCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMaterialCommand(hknpBodyId, hknpMaterialId, int);
    hknpMaterialId m_material;
    unsigned char m_collisionCacheBehavior;
};

struct hknpSetBodyQualityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyQualityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyQualityCommand(hknpBodyId, hknpBodyQualityId, int);
    hknpBodyQualityId m_qualityId;
    unsigned char m_collisionCacheBehavior;
};

struct hknpActivateBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpActivateBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpActivateBodyCommand(hknpBodyId, bool);
    hkBool m_active;
};

struct hknpSetBodyCollisionFilterInfoCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyCollisionFilterInfoCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCollisionFilterInfoCommand(hknpBodyId, unsigned int);
    unsigned int m_collisionFilterInfo;
};

struct hknpUpdateBodyFlagsCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpUpdateBodyFlagsCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpUpdateBodyFlagsCommand(hknpBodyId, unsigned int, bool);
    hkBool m_enable;
    unsigned int m_flags;
};

struct hknpRebuildBodyCollisionCachesCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpRebuildBodyCollisionCachesCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpRebuildBodyCollisionCachesCommand(hknpBodyId);
};

struct hknpUpdateBodyCollisionCachesCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpUpdateBodyCollisionCachesCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpUpdateBodyCollisionCachesCommand(hknpBodyId);
};

struct hknpEnableBodyDeactivationCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpEnableBodyDeactivationCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpEnableBodyDeactivationCommand(hknpBodyId, bool);
    hkBool m_enableDeactivation;
};

struct hknpSetWorldGravityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetWorldGravityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetWorldGravityCommand(const hkVector4f &);
    hkVector4f m_gravity;
};

struct hknpSetMaterialFrictionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetMaterialFrictionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetMaterialFrictionCommand(hknpMaterialId, float);
    hknpMaterialId m_materialId;
    hkHalf m_dynamicFriction;
};

struct hknpSetMaterialRestitutionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetMaterialRestitutionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetMaterialRestitutionCommand(hknpMaterialId, float);
    hknpMaterialId m_materialId;
    hkHalf m_restitution;
};

struct hknpSetBodyCollisionLookAheadDistanceCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyCollisionLookAheadDistanceCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCollisionLookAheadDistanceCommand(hknpBodyId, float, const hkVector4f &);
    float m_distance;
    hkVector4f m_tempExpansionVelocity;
};

struct hknpReserved1VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved1VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved1VelocityCommand(hknpBodyId);
};

struct hknpReserved2VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved2VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved2VelocityCommand(hknpBodyId);
};

struct hknpReserved3VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved3VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved3VelocityCommand(hknpBodyId);
};

struct hknpReserved4VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved4VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved4VelocityCommand(hknpBodyId);
};

struct hknpReserved5VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved5VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved5VelocityCommand(hknpBodyId);
};

struct hknpReserved6VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved6VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved6VelocityCommand(hknpBodyId);
};

struct hknpReserved7VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved7VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved7VelocityCommand(hknpBodyId);
};

struct hknpReserved8VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved8VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved8VelocityCommand(hknpBodyId);
};

struct hknpReserved9VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved9VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved9VelocityCommand(hknpBodyId);
};
