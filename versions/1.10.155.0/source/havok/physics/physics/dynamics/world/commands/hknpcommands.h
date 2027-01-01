#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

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
    hknpBodyId m_bodyId;  // 0x8
};

struct hknpEmptyCommand : public hknpApiCommand {
    hknpEmptyCommand(hknpBodyId);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    void checkIsEmptyCommand() const;
};

class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpApiCommandProcessor(hknpWorld *);
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
    hknpWorld * m_world;  // 0x10
};

struct hknpCreateBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpCreateBodyCommand(hknpBodyId, hknpMotionId);
    hknpMotionId m_motionId;  // 0xc
};

struct hknpDestroyBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpDestroyBodyCommand(hknpBodyId);
};

struct hknpAddBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpAddBodyCommand(hknpBodyId, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, bool);
    hknpWorld::AdditionMode m_additionMode;  // 0xc
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;  // 0x10
    hkBool m_isLastInBatch;  // 0x11
};

struct hknpRemoveBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpRemoveBodyCommand(hknpBodyId, bool);
    hkBool m_isLastInBatch;  // 0xc
};

struct hknpDetachBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpDetachBodyCommand(hknpBodyId, int);
    int m_updateInertia;  // 0xc
};

struct hknpAttachBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpAttachBodyCommand(hknpBodyId, hknpBodyId, int);
    hknpBodyId m_compoundBodyId;  // 0xc
    int m_updateInertia;  // 0x10
};

struct hknpSetBodyTransformCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyTransformCommand(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
    hknpActivationBehavior::Enum m_activationBehavior;  // 0xc
    hkTransformf m_transform;  // 0x10
};

struct hknpSetBodyPositionCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyPositionCommand(hknpBodyId, const hkVector4f &, hknpActivationBehavior::Enum);
    hknpActivationBehavior::Enum m_activationBehavior;  // 0xc
    hkVector4f m_position;  // 0x10
};

struct hknpSetBodyOrientationCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyOrientationCommand(hknpBodyId, const hkQuaternionf &, hknpWorld::PivotLocation, hknpActivationBehavior::Enum);
    hknpWorld::PivotLocation m_pivot;  // 0xc
    hknpActivationBehavior::Enum m_activationBehavior;  // 0x10
    hkQuaternionf m_orientation;  // 0x20
};

struct hknpSetBodyVelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyVelocityCommand(hknpBodyId, const hkVector4f &, const hkVector4f &);
    hkVector4f m_linVelocity;  // 0x10
    hkVector4f m_angVelocity;  // 0x20
};

struct hknpSetBodyLinearVelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyLinearVelocityCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_linearVelocity;  // 0x10
};

struct hknpSetBodyAngularVelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyAngularVelocityCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_angularVelocity;  // 0x10
};

struct hknpReintegrateBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReintegrateBodyCommand(hknpBodyId, float);
    float m_t;  // 0xc
};

struct hknpApplyLinearImpulseCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyLinearImpulseCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_impulse;  // 0x10
};

struct hknpApplyAngularImpulseCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyAngularImpulseCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_impulse;  // 0x10
};

struct hknpApplyPointImpulseCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpApplyPointImpulseCommand(hknpBodyId, const hkVector4f &, const hkVector4f &);
    hkVector4f m_impulse;  // 0x10
    hkVector4f m_position;  // 0x20
};

struct hknpSetPointVelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetPointVelocityCommand(hknpBodyId, const hkVector4f &, const hkVector4f &);
    hkVector4f m_velocity;  // 0x10
    hkVector4f m_position;  // 0x20
};

struct hknpSetBodyMassCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMassCommand(hknpBodyId, float);
    float m_massOrNegativeDensity;  // 0xc
};

struct hknpSetBodyMotionCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMotionCommand(hknpBodyId, hknpMotionId, hknpWorld::RebuildCachesMode);
    hknpMotionId m_motionId;  // 0xc
    unsigned char m_cacheBehavior;  // 0x10
};

struct hknpSetBodyCenterOfMassCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCenterOfMassCommand(hknpBodyId, const hkVector4f &);
    hkVector4f m_com;  // 0x10
};

struct hknpSetBodyShapeCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyShapeCommand(hknpBodyId, const hknpShape *);
    const hknpShape * m_shape;  // 0x10
};

struct hknpSetBodyMotionPropertiesCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMotionPropertiesCommand(hknpBodyId, hknpMotionPropertiesId);
    hknpMotionPropertiesId m_motionProperties;  // 0xc
};

struct hknpSetBodyMaterialCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyMaterialCommand(hknpBodyId, hknpMaterialId, int);
    hknpMaterialId m_material;  // 0xc
    unsigned char m_collisionCacheBehavior;  // 0xe
};

struct hknpSetBodyQualityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyQualityCommand(hknpBodyId, hknpBodyQualityId, int);
    hknpBodyQualityId m_qualityId;  // 0xc
    unsigned char m_collisionCacheBehavior;  // 0xd
};

struct hknpActivateBodyCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpActivateBodyCommand(hknpBodyId, bool);
    hkBool m_active;  // 0xc
};

struct hknpSetBodyCollisionFilterInfoCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCollisionFilterInfoCommand(hknpBodyId, unsigned int);
    unsigned int m_collisionFilterInfo;  // 0xc
};

struct hknpUpdateBodyFlagsCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpUpdateBodyFlagsCommand(hknpBodyId, unsigned int, bool);
    hkBool m_enable;  // 0xc
    unsigned int m_flags;  // 0x10
};

struct hknpRebuildBodyCollisionCachesCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpRebuildBodyCollisionCachesCommand(hknpBodyId);
};

struct hknpUpdateBodyCollisionCachesCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpUpdateBodyCollisionCachesCommand(hknpBodyId);
};

struct hknpEnableBodyDeactivationCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpEnableBodyDeactivationCommand(hknpBodyId, bool);
    hkBool m_enableDeactivation;  // 0xc
};

struct hknpSetWorldGravityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetWorldGravityCommand(const hkVector4f &);
    hkVector4f m_gravity;  // 0x10
};

struct hknpSetMaterialFrictionCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetMaterialFrictionCommand(hknpMaterialId, float);
    hknpMaterialId m_materialId;  // 0xc
    hkHalf m_dynamicFriction;  // 0xe
};

struct hknpSetMaterialRestitutionCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetMaterialRestitutionCommand(hknpMaterialId, float);
    hknpMaterialId m_materialId;  // 0xc
    hkHalf m_restitution;  // 0xe
};

struct hknpSetBodyCollisionLookAheadDistanceCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpSetBodyCollisionLookAheadDistanceCommand(hknpBodyId, float, const hkVector4f &);
    float m_distance;  // 0xc
    hkVector4f m_tempExpansionVelocity;  // 0x10
};

struct hknpReserved1VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved1VelocityCommand(hknpBodyId);
};

struct hknpReserved2VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved2VelocityCommand(hknpBodyId);
};

struct hknpReserved3VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved3VelocityCommand(hknpBodyId);
};

struct hknpReserved4VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved4VelocityCommand(hknpBodyId);
};

struct hknpReserved5VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved5VelocityCommand(hknpBodyId);
};

struct hknpReserved6VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved6VelocityCommand(hknpBodyId);
};

struct hknpReserved7VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved7VelocityCommand(hknpBodyId);
};

struct hknpReserved8VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved8VelocityCommand(hknpBodyId);
};

struct hknpReserved9VelocityCommand : public hknpApiCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void executeCommand(hknpWorld *) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hknpReserved9VelocityCommand(hknpBodyId);
};
