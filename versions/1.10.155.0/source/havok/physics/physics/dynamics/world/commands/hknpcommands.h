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
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"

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
    hknpApiCommand(hknpBodyId bodyId, unsigned short subType, int size)
        : hkCommand(hkCommand::TYPE_PHYSICS_API, subType, size), m_bodyId(bodyId) {}
    hknpBodyId m_bodyId;
};

struct hknpEmptyCommand : public hknpApiCommand {
    hknpEmptyCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_MAX, sizeof(hknpEmptyCommand)) {}
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    void checkIsEmptyCommand() const {}
};

class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpApiCommandProcessor);
    hknpApiCommandProcessor(hknpWorld *world) : m_world(world) {}
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
    hknpWorld *m_world;
};

struct hknpCreateBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCreateBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpCreateBodyCommand(hknpBodyId bodyId, hknpMotionId motionId)
        : hknpApiCommand(bodyId, CMD_CREATE_BODY, sizeof(hknpCreateBodyCommand)) {
        m_motionId = motionId;
    }
    hknpMotionId m_motionId;
};

struct hknpDestroyBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDestroyBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpDestroyBodyCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_DESTROY_BODY, sizeof(hknpDestroyBodyCommand)) {}
};

struct hknpAddBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAddBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpAddBodyCommand(hknpBodyId bodyId, hknpWorld::AdditionMode additionMode, hkFlags<hknpWorld::AdditionFlagsEnum,
                       unsigned char> additionFlags, bool isLastInBatch)
        : hknpApiCommand(bodyId, CMD_ADD_BODY, sizeof(hknpAddBodyCommand)) {
        m_additionMode = additionMode;
        m_additionFlags = additionFlags;
        m_isLastInBatch = isLastInBatch;
    }
    hknpWorld::AdditionMode m_additionMode;
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;
    hkBool m_isLastInBatch;
};

struct hknpRemoveBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpRemoveBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpRemoveBodyCommand(hknpBodyId bodyId, bool isLastInBatch) : hknpApiCommand(bodyId, CMD_REMOVE_BODY, sizeof(hknpRemoveBodyCommand)) {
        m_isLastInBatch = isLastInBatch;
    }
    hkBool m_isLastInBatch;
};

struct hknpDetachBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDetachBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpDetachBodyCommand(hknpBodyId bodyId, int updateInertia) : hknpApiCommand(bodyId, CMD_DETACH_BODY, sizeof(hknpDetachBodyCommand)) {
        m_updateInertia = updateInertia;
    }
    int m_updateInertia;
};

struct hknpAttachBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAttachBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpAttachBodyCommand(hknpBodyId bodyId, hknpBodyId compoundBodyId, int updateInertia)
        : hknpApiCommand(bodyId, CMD_ATTACH_BODY, sizeof(hknpAttachBodyCommand)) {
        m_compoundBodyId = compoundBodyId;
        m_updateInertia = updateInertia;
    }
    hknpBodyId m_compoundBodyId;
    int m_updateInertia;
};

struct hknpSetBodyTransformCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyTransformCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyTransformCommand(hknpBodyId bodyId, const hkTransformf &transform, hknpActivationBehavior::Enum activationBehavior)
        : hknpApiCommand(bodyId, CMD_SET_BODY_TRANSFORM, sizeof(hknpSetBodyTransformCommand)) {
        m_transform = transform;
        m_activationBehavior = activationBehavior;
    }
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};

struct hknpSetBodyPositionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyPositionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyPositionCommand(hknpBodyId bodyId, const hkVector4f &position, hknpActivationBehavior::Enum activationBehavior)
        : hknpApiCommand(bodyId, CMD_SET_BODY_POSITION, sizeof(hknpSetBodyPositionCommand)) {
        m_position = position;
        m_activationBehavior = activationBehavior;
    }
    hknpActivationBehavior::Enum m_activationBehavior;
    hkVector4f m_position;
};

struct hknpSetBodyOrientationCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyOrientationCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyOrientationCommand(hknpBodyId bodyId, const hkQuaternionf &orientation, hknpWorld::PivotLocation pivot,
                                  hknpActivationBehavior::Enum activationBehavior)
        : hknpApiCommand(bodyId, CMD_SET_BODY_ORIENTATION, sizeof(hknpSetBodyOrientationCommand)) {
        m_orientation = orientation;
        m_pivot = pivot;
        m_activationBehavior = activationBehavior;
    }
    hknpWorld::PivotLocation m_pivot;
    hknpActivationBehavior::Enum m_activationBehavior;
    hkQuaternionf m_orientation;
};

struct hknpSetBodyVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyVelocityCommand(hknpBodyId bodyId, const hkVector4f &linVelocity, const hkVector4f &angVelocity)
        : hknpApiCommand(bodyId, CMD_SET_BODY_VELOCITY, sizeof(hknpSetBodyVelocityCommand)) {
        m_linVelocity = linVelocity;
        m_angVelocity = angVelocity;
    }
    hkVector4f m_linVelocity;
    hkVector4f m_angVelocity;
};

struct hknpSetBodyLinearVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyLinearVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyLinearVelocityCommand(hknpBodyId bodyId, const hkVector4f &linearVelocity)
        : hknpApiCommand(bodyId, CMD_SET_BODY_LINEAR_VELOCITY, sizeof(hknpSetBodyLinearVelocityCommand)) {
        m_linearVelocity = linearVelocity;
    }
    hkVector4f m_linearVelocity;
};

struct hknpSetBodyAngularVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyAngularVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyAngularVelocityCommand(hknpBodyId bodyId, const hkVector4f &angularVelocity)
        : hknpApiCommand(bodyId, CMD_SET_BODY_ANGULAR_VELOCITY, sizeof(hknpSetBodyAngularVelocityCommand)) {
        m_angularVelocity = angularVelocity;
    }
    hkVector4f m_angularVelocity;
};

struct hknpReintegrateBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReintegrateBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReintegrateBodyCommand(hknpBodyId bodyId, float t)
        : hknpApiCommand(bodyId, CMD_REINTEGRATE_BODY, sizeof(hknpReintegrateBodyCommand)) {
        m_t = t;
    }
    float m_t;
};

struct hknpApplyLinearImpulseCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpApplyLinearImpulseCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyLinearImpulseCommand(hknpBodyId bodyId, const hkVector4f &impulse)
        : hknpApiCommand(bodyId, CMD_APPLY_LINEAR_IMPULSE, sizeof(hknpApplyLinearImpulseCommand)) {
        m_impulse = impulse;
    }
    hkVector4f m_impulse;
};

struct hknpApplyAngularImpulseCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpApplyAngularImpulseCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyAngularImpulseCommand(hknpBodyId bodyId, const hkVector4f &impulse)
        : hknpApiCommand(bodyId, CMD_APPLY_ANGULAR_IMPULSE, sizeof(hknpApplyAngularImpulseCommand)) {
        m_impulse = impulse;
    }
    hkVector4f m_impulse;
};

struct hknpApplyPointImpulseCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpApplyPointImpulseCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyPointImpulseCommand(hknpBodyId bodyId, const hkVector4f &impulse, const hkVector4f &position)
        : hknpApiCommand(bodyId, CMD_APPLY_POINT_IMPULSE, sizeof(hknpApplyPointImpulseCommand)) {
        m_impulse = impulse;
        m_position = position;
    }
    hkVector4f m_impulse;
    hkVector4f m_position;
};

struct hknpSetPointVelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetPointVelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetPointVelocityCommand(hknpBodyId bodyId, const hkVector4f &velocity, const hkVector4f &position)
        : hknpApiCommand(bodyId, CMD_SET_POINT_VELOCITY, sizeof(hknpSetPointVelocityCommand)) {
        m_velocity = velocity;
        m_position = position;
    }
    hkVector4f m_velocity;
    hkVector4f m_position;
};

struct hknpSetBodyMassCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMassCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMassCommand(hknpBodyId bodyId, float massOrNegativeDensity)
        : hknpApiCommand(bodyId, CMD_SET_BODY_MASS, sizeof(hknpSetBodyMassCommand)) {
        m_massOrNegativeDensity = massOrNegativeDensity;
    }
    float m_massOrNegativeDensity;
};

struct hknpSetBodyMotionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMotionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMotionCommand(hknpBodyId bodyId, hknpMotionId motionId, hknpWorld::RebuildCachesMode cacheBehavior)
        : hknpApiCommand(bodyId, CMD_SET_BODY_MOTION, sizeof(hknpSetBodyMotionCommand)) {
        m_motionId = motionId;
        m_cacheBehavior = cacheBehavior;
    }
    hknpMotionId m_motionId;
    unsigned char m_cacheBehavior;
};

struct hknpSetBodyCenterOfMassCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyCenterOfMassCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCenterOfMassCommand(hknpBodyId bodyId, const hkVector4f &com)
        : hknpApiCommand(bodyId, CMD_SET_BODY_CENTER_OF_MASS, sizeof(hknpSetBodyCenterOfMassCommand)) {
        m_com = com;
    }
    hkVector4f m_com;
};

struct hknpSetBodyShapeCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyShapeCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyShapeCommand(hknpBodyId bodyId, const hknpShape *shape)
        : hknpApiCommand(bodyId, CMD_SET_BODY_SHAPE, sizeof(hknpSetBodyShapeCommand)) {
        m_shape = shape;
    }
    const hknpShape *m_shape;
};

struct hknpSetBodyMotionPropertiesCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMotionPropertiesCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMotionPropertiesCommand(hknpBodyId bodyId, hknpMotionPropertiesId motionProperties)
        : hknpApiCommand(bodyId, CMD_SET_BODY_MOTION_PROPERTIES, sizeof(hknpSetBodyMotionPropertiesCommand)) {
        m_motionProperties = motionProperties;
    }
    hknpMotionPropertiesId m_motionProperties;
};

struct hknpSetBodyMaterialCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyMaterialCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMaterialCommand(hknpBodyId bodyId, hknpMaterialId material, int collisionCacheBehavior)
        : hknpApiCommand(bodyId, CMD_SET_BODY_MATERIAL, sizeof(hknpSetBodyMaterialCommand)) {
        m_material = material;
        m_collisionCacheBehavior = collisionCacheBehavior;
    }
    hknpMaterialId m_material;
    unsigned char m_collisionCacheBehavior;
};

struct hknpSetBodyQualityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyQualityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyQualityCommand(hknpBodyId bodyId, hknpBodyQualityId qualityId, int collisionCacheBehavior)
        : hknpApiCommand(bodyId, CMD_SET_BODY_QUALITY, sizeof(hknpSetBodyQualityCommand)) {
        m_qualityId = qualityId;
        m_collisionCacheBehavior = collisionCacheBehavior;
    }
    hknpBodyQualityId m_qualityId;
    unsigned char m_collisionCacheBehavior;
};

struct hknpActivateBodyCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpActivateBodyCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpActivateBodyCommand(hknpBodyId bodyId, bool active) : hknpApiCommand(bodyId, CMD_ACTIVATE_BODY, sizeof(hknpActivateBodyCommand)) {
        m_active = active;
    }
    hkBool m_active;
};

struct hknpSetBodyCollisionFilterInfoCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyCollisionFilterInfoCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCollisionFilterInfoCommand(hknpBodyId bodyId, unsigned int collisionFilterInfo)
        : hknpApiCommand(bodyId, CMD_SET_BODY_FILTER_INFO, sizeof(hknpSetBodyCollisionFilterInfoCommand)) {
        m_collisionFilterInfo = collisionFilterInfo;
    }
    unsigned int m_collisionFilterInfo;
};

struct hknpUpdateBodyFlagsCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpUpdateBodyFlagsCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpUpdateBodyFlagsCommand(hknpBodyId bodyId, unsigned int flags, bool enable)
        : hknpApiCommand(bodyId, CMD_UPDATE_BODY_FLAGS, sizeof(hknpUpdateBodyFlagsCommand)) {
        m_flags = flags;
        m_enable = enable;
    }
    hkBool m_enable;
    unsigned int m_flags;
};

struct hknpRebuildBodyCollisionCachesCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpRebuildBodyCollisionCachesCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpRebuildBodyCollisionCachesCommand(hknpBodyId bodyId)
        : hknpApiCommand(bodyId, CMD_REBUILD_BODY_COLLISION_CACHES, sizeof(hknpRebuildBodyCollisionCachesCommand)) {}
};

struct hknpUpdateBodyCollisionCachesCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpUpdateBodyCollisionCachesCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpUpdateBodyCollisionCachesCommand(hknpBodyId bodyId)
        : hknpApiCommand(bodyId, CMD_UPDATE_BODY_COLLISION_CACHES, sizeof(hknpUpdateBodyCollisionCachesCommand)) {}
};

struct hknpEnableBodyDeactivationCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpEnableBodyDeactivationCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpEnableBodyDeactivationCommand(hknpBodyId bodyId, bool enableDeactivation)
        : hknpApiCommand(bodyId, CMD_ENABLE_BODY_DEACTIVATION, sizeof(hknpEnableBodyDeactivationCommand)) {
        m_enableDeactivation = enableDeactivation;
    }
    hkBool m_enableDeactivation;
};

struct hknpSetWorldGravityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetWorldGravityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetWorldGravityCommand(const hkVector4f &gravity)
        : hknpApiCommand(hknpBodyId::invalid(), CMD_SET_WORLD_GRAVITY, sizeof(hknpSetWorldGravityCommand)) {
        m_gravity = gravity;
    }
    hkVector4f m_gravity;
};

struct hknpSetMaterialFrictionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetMaterialFrictionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetMaterialFrictionCommand(hknpMaterialId materialId, float dynamicFriction)
        : hknpApiCommand(hknpBodyId::invalid(), CMD_SET_MATERIAL_FRICTION, sizeof(hknpSetMaterialFrictionCommand)) {
        m_materialId = materialId;
        m_dynamicFriction.setReal<false>(dynamicFriction);
    }
    hknpMaterialId m_materialId;
    hkHalf m_dynamicFriction;
};

struct hknpSetMaterialRestitutionCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetMaterialRestitutionCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetMaterialRestitutionCommand(hknpMaterialId materialId, float restitution)
        : hknpApiCommand(hknpBodyId::invalid(), CMD_SET_MATERIAL_RESTITUTION, sizeof(hknpSetMaterialRestitutionCommand)) {
        m_materialId = materialId;
        m_restitution.setReal<false>(restitution);
    }
    hknpMaterialId m_materialId;
    hkHalf m_restitution;
};

struct hknpSetBodyCollisionLookAheadDistanceCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSetBodyCollisionLookAheadDistanceCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCollisionLookAheadDistanceCommand(hknpBodyId bodyId, float distance, const hkVector4f &tempExpansionVelocity)
        : hknpApiCommand(bodyId, CMD_SET_BODY_COLLISION_LOOKAHEAD_DISTANCE, sizeof(hknpSetBodyCollisionLookAheadDistanceCommand)) {
        m_distance = distance;
        m_tempExpansionVelocity = tempExpansionVelocity;
    }
    float m_distance;
    hkVector4f m_tempExpansionVelocity;
};

struct hknpReserved1VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved1VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved1VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_1, sizeof(hknpReserved1VelocityCommand)) {}
};

struct hknpReserved2VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved2VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved2VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_2, sizeof(hknpReserved2VelocityCommand)) {}
};

struct hknpReserved3VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved3VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved3VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_3, sizeof(hknpReserved3VelocityCommand)) {}
};

struct hknpReserved4VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved4VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved4VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_4, sizeof(hknpReserved4VelocityCommand)) {}
};

struct hknpReserved5VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved5VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved5VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_5, sizeof(hknpReserved5VelocityCommand)) {}
};

struct hknpReserved6VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved6VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved6VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_6, sizeof(hknpReserved6VelocityCommand)) {}
};

struct hknpReserved7VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved7VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved7VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_7, sizeof(hknpReserved7VelocityCommand)) {}
};

struct hknpReserved8VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved8VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved8VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_8, sizeof(hknpReserved8VelocityCommand)) {}
};

struct hknpReserved9VelocityCommand : public hknpApiCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReserved9VelocityCommand);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved9VelocityCommand(hknpBodyId bodyId) : hknpApiCommand(bodyId, CMD_RESERVED_9, sizeof(hknpReserved9VelocityCommand)) {}
};

#include "havok/physics/physics/dynamics/world/commands/hknpcommands.inl"
