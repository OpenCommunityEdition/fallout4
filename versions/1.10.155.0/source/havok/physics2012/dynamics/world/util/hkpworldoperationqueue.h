#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/util/hkpbodyoperation.h"

class hkAabb;
class hkVector4f;
class hkpAction;
class hkpConstraintCollisionFilter;
class hkpConstraintInstance;
class hkpEntity;
class hkpPhantom;
class hkpRigidBody;
class hkpShape;
class hkpShapeModifier;
class hkpWorld;
class hkpWorldObject;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
namespace hkWorldOperation { class UserCallback; struct BaseOperation; struct BiggestOperation; }

namespace hkWorldOperation {

enum Type {
    OPERATION_ID_ANY,
    OPERATION_ID_INVALID = 0,
    ENTITY_ADD,
    ENTITY_REMOVE,
    ENTITY_UPDATE_BROAD_PHASE,
    RIGIDBODY_SET_MOTION_TYPE,
    WORLD_OBJECT_SET_SHAPE,
    WORLD_OBJECT_UPDATE_SHAPE,
    ENTITY_BATCH_ADD,
    ENTITY_BATCH_REMOVE,
    CONSTRAINT_ADD,
    CONSTRAINT_REMOVE,
    ACTION_ADD,
    ACTION_REMOVE,
    ISLAND_MERGE,
    PHANTOM_ADD,
    PHANTOM_REMOVE,
    PHANTOM_BATCH_ADD,
    PHANTOM_BATCH_REMOVE,
    PHANTOM_UPDATE_BROAD_PHASE,
    UPDATE_FILTER_ENTITY,
    UPDATE_FILTER_ENTITY_PAIR,
    UPDATE_FILTER_PHANTOM,
    UPDATE_FILTER_WORLD,
    UPDATE_MOVED_BODY_INFO,
    ENTITY_BATCH_REINTEGRATE_AND_RECOLLIDE,
    RIGIDBODY_SET_POSITION_AND_ROTATION,
    RIGIDBODY_SET_LINEAR_VELOCITY,
    RIGIDBODY_SET_ANGULAR_VELOCITY,
    RIGIDBODY_APPLY_LINEAR_IMPULSE,
    RIGIDBODY_APPLY_POINT_IMPULSE,
    RIGIDBODY_APPLY_ANGULAR_IMPULSE,
    WORLD_OBJECT_ADD_REFERENCE,
    WORLD_OBJECT_REMOVE_REFERENCE,
    ACTIVATE_REGION,
    ACTIVATE_ENTITY,
    REQUEST_DEACTIVATE_ENTITY,
    DEACTIVATE_ENTITY,
    CONSTRAINT_FILTER_BROKEN_EVENT,
    USER_CALLBACK,
};

class UserCallback : public hkReferencedObject {
public:
    virtual void worldOperationUserCallback(unsigned __int64) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(UserCallback);
};

struct BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BaseOperation);
private:
    BaseOperation();
public:
    BaseOperation(hkWorldOperation::Type);
    hkEnum<hkWorldOperation::Type, unsigned char> m_type;
};

struct AddEntity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddEntity);
    AddEntity();
    hkpEntity *m_entity;
    hkpEntityActivation m_activation;
};

struct RemoveEntity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RemoveEntity);
    RemoveEntity();
    hkpEntity *m_entity;
};

struct SetRigidBodyMotionType : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SetRigidBodyMotionType);
    SetRigidBodyMotionType();
    hkpRigidBody *m_rigidBody;
    hkEnum<hkpMotion::MotionType, unsigned char> m_motionType;
    hkEnum<hkpEntityActivation, unsigned char> m_activation;
    hkEnum<hkpUpdateCollisionFilterOnEntityMode, unsigned char> m_collisionFilterUpdateMode;
    hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollections;
};

struct SetWorldObjectShape : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SetWorldObjectShape);
    SetWorldObjectShape();
    hkpWorldObject *m_worldObject;
    const hkpShape *m_shape;
};

struct UpdateWorldObjectShape : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateWorldObjectShape);
    UpdateWorldObjectShape();
    hkpWorldObject *m_worldObject;
    hkpShapeModifier *m_shapeModifier;
};

struct AddEntityBatch : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddEntityBatch);
    AddEntityBatch();
    hkpEntity **m_entities;
    unsigned short m_numEntities;
    hkEnum<hkpEntityActivation, unsigned char> m_activation;
};

struct RemoveEntityBatch : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RemoveEntityBatch);
    RemoveEntityBatch();
    hkpEntity **m_entities;
    unsigned short m_numEntities;
};

struct AddConstraint : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddConstraint);
    AddConstraint();
    hkpConstraintInstance *m_constraint;
};

struct RemoveConstraint : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RemoveConstraint);
    RemoveConstraint();
    hkpConstraintInstance *m_constraint;
};

struct AddAction : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddAction);
    AddAction();
    hkpAction *m_action;
};

struct RemoveAction : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RemoveAction);
    RemoveAction();
    hkpAction *m_action;
};

struct MergeIslands : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MergeIslands);
    MergeIslands();
    hkpEntity *m_entities[2];
};

struct AddPhantom : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddPhantom);
    AddPhantom();
    hkpPhantom *m_phantom;
};

struct RemovePhantom : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RemovePhantom);
    RemovePhantom();
    hkpPhantom *m_phantom;
};

struct AddPhantomBatch : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddPhantomBatch);
    AddPhantomBatch();
    hkpPhantom **m_phantoms;
    unsigned short m_numPhantoms;
};

struct RemovePhantomBatch : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RemovePhantomBatch);
    RemovePhantomBatch();
    hkpPhantom **m_phantoms;
    unsigned short m_numPhantoms;
};

struct UpdateEntityBP : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateEntityBP);
    UpdateEntityBP();
    hkpEntity *m_entity;
};

struct UpdatePhantomBP : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdatePhantomBP);
    UpdatePhantomBP();
    hkpPhantom *m_phantom;
    hkAabb *m_aabb;
};

struct UpdateFilterOnEntity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateFilterOnEntity);
    UpdateFilterOnEntity();
    hkpEntity *m_entity;
    hkEnum<hkpUpdateCollisionFilterOnEntityMode, unsigned char> m_collisionFilterUpdateMode;
    hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollections;
};

struct UpdateFilterOnEntityPair : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateFilterOnEntityPair);
    UpdateFilterOnEntityPair();
    hkpEntity *m_entityA;
    hkpEntity *m_entityB;
};

struct UpdateFilterOnPhantom : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateFilterOnPhantom);
    UpdateFilterOnPhantom();
    hkpPhantom *m_phantom;
    hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollections;
};

struct UpdateFilterOnWorld : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateFilterOnWorld);
    UpdateFilterOnWorld();
    hkEnum<hkpUpdateCollisionFilterOnWorldMode, unsigned char> m_collisionFilterUpdateMode;
    hkEnum<hkpUpdateCollectionFilterMode, unsigned char> m_updateShapeCollections;
};

struct ReintegrateAndRecollideEntityBatch : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ReintegrateAndRecollideEntityBatch);
    ReintegrateAndRecollideEntityBatch();
    hkpEntity **m_entities;
    unsigned short m_numEntities;
    unsigned char m_mode;
    hkEnum<hkpEntityActivation, unsigned char> m_activation;
};

struct UpdateMovedBodyInfo : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateMovedBodyInfo);
    UpdateMovedBodyInfo();
    hkpEntity *m_entity;
};

struct SetRigidBodyPositionAndRotation : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SetRigidBodyPositionAndRotation);
    SetRigidBodyPositionAndRotation();
    hkpRigidBody *m_rigidBody;
    hkVector4f *m_positionAndRotation;
};

struct SetRigidBodyLinearVelocity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SetRigidBodyLinearVelocity);
    SetRigidBodyLinearVelocity();
    hkpRigidBody *m_rigidBody;
    float m_linearVelocity[3];
};

struct SetRigidBodyAngularVelocity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SetRigidBodyAngularVelocity);
    SetRigidBodyAngularVelocity();
    hkpRigidBody *m_rigidBody;
    float m_angularVelocity[3];
};

struct ApplyRigidBodyLinearImpulse : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ApplyRigidBodyLinearImpulse);
    ApplyRigidBodyLinearImpulse();
    hkpRigidBody *m_rigidBody;
    float m_linearImpulse[3];
};

struct ApplyRigidBodyPointImpulse : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ApplyRigidBodyPointImpulse);
    ApplyRigidBodyPointImpulse();
    hkpRigidBody *m_rigidBody;
    hkVector4f *m_pointAndImpulse;
};

struct ApplyRigidBodyAngularImpulse : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ApplyRigidBodyAngularImpulse);
    ApplyRigidBodyAngularImpulse();
    hkpRigidBody *m_rigidBody;
    float m_angularImpulse[3];
};

struct AddReference : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddReference);
    AddReference();
    hkpWorldObject *m_worldObject;
};

struct RemoveReference : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RemoveReference);
    RemoveReference();
    hkpWorldObject *m_worldObject;
};

struct ActivateRegion : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ActivateRegion);
    ActivateRegion();
    hkAabb *m_aabb;
};

struct ActivateEntity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ActivateEntity);
    ActivateEntity();
    hkpEntity *m_entity;
};

struct RequestDeactivateEntity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RequestDeactivateEntity);
    RequestDeactivateEntity();
    hkpEntity *m_entity;
};

struct DeactivateEntity : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DeactivateEntity);
    DeactivateEntity();
    hkpEntity *m_entity;
};

struct ConstraintCollisionFilterConstraintBroken : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintCollisionFilterConstraintBroken);
    ConstraintCollisionFilterConstraintBroken();
    hkpConstraintCollisionFilter *m_filter;
    hkpConstraintInstance *m_constraintInstance;
    hkBool m_constraintBroken;
};

struct UserCallbackOperation : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UserCallbackOperation);
    UserCallbackOperation();
    hkWorldOperation::UserCallback *m_userCallback;
    unsigned __int64 m_userData;
};

struct BiggestOperation : public hkWorldOperation::BaseOperation {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BiggestOperation);
    BiggestOperation();
    unsigned __int64 dummy[7];
};

}  // namespace hkWorldOperation

struct hkpBodyOperationEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBodyOperationEntry);
    hkpEntity *m_entity;
    hkpBodyOperation *m_operation;
    int m_priority;
    hkpBodyOperation::ExecutionState m_hint;
};

class hkpWorldOperationQueue {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldOperationQueue);
private:
    hkpWorldOperationQueue();
public:
    hkpWorldOperationQueue(hkpWorld *);
    ~hkpWorldOperationQueue();
    void queueOperation(const hkWorldOperation::BaseOperation &);
    void executeAllPending();
    void purgeAllPending();
    void queueBodyOperation(hkpEntity *, hkpBodyOperation *, int, hkpBodyOperation::ExecutionState);
    void executeAllPendingBodyOperations();
    hkArray<hkWorldOperation::BiggestOperation, hkContainerHeapAllocator> m_pending;
    hkpWorld *m_world;
    hkArray<hkWorldOperation::BiggestOperation, hkContainerHeapAllocator> m_islandMerges;
    hkArray<hkpBodyOperationEntry, hkContainerHeapAllocator> m_pendingBodyOperations;
};

struct hkpDebugInfoOnPendingOperationQueues {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDebugInfoOnPendingOperationQueues);
    hkpDebugInfoOnPendingOperationQueues(hkArray<hkWorldOperation::BiggestOperation, hkContainerHeapAllocator> *);
    hkArray<hkWorldOperation::BiggestOperation, hkContainerHeapAllocator> *m_pending;
    int m_nextPendingOperationIndex;
    hkpDebugInfoOnPendingOperationQueues *m_nextQueue;
    hkpDebugInfoOnPendingOperationQueues *m_prevQueue;
};
