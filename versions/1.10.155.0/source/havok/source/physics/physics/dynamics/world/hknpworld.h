#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/source/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkAabb;
class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hkQuaternionf;
class hkRotationf;
class hkSecondaryCommandDispatcher;
class hkTaskQueue;
class hkTransformf;
class hknpActionManager;
class hknpApiCommand;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
class hknpWorld;
struct hkAabb16;
struct hkContainerHeapAllocator;
struct hkTaskGraph;
struct hknpAabbQuery;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpBodyQualityId;
struct hknpClosestPointsQuery;
struct hknpCollisionFlags;
struct hknpConstraintIdDiscriminant;
struct hknpEventSignal;
struct hknpMaterialId;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionPropertiesId;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpStepInput;
template <class T, class U> class hkFlags;
template <class T, int U, class V> struct hkHandle;

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode {
        DO_NOT_ADD_BODY,
        ADD_BODY_NOW,
        ADD_BODY_IN_NEXT_STEP,
    };
    enum AdditionFlagsEnum {
        NO_FLAGS,
        START_INACTIVE,
    };
    enum RebuildCachesMode {
        REBUILD_COLLISION_CACHES,
        KEEP_COLLISION_CACHES,
    };
    enum UpdateMassPropertiesMode {
        REBUILD_MASS_PROPERTIES,
        UPDATE_MASS_PROPERTIES,
        KEEP_MASS_PROPERTIES,
    };
    enum RebuildMassPropertiesMode {
        REBUILD_NOW,
        REBUILD_DELAYED,
    };
    enum PivotLocation {
        PIVOT_BODY_POSITION,
        PIVOT_CENTER_OF_MASS,
    };
    enum SimulationStage {
        SIMULATION_DONE = 1,
        SIMULATION_PRE_COLLIDE,
        SIMULATION_COLLIDE = 4,
        SIMULATION_POST_COLLIDE = 8,
        SIMULATION_PRE_SOLVE = 16,
        SIMULATION_SOLVE = 32,
        SIMULATION_POST_SOLVE = 64,
    };
    typedef hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> AdditionFlags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpWorld(const hknpWorldCinfo &);
    virtual ~hknpWorld();
    void setGravity(const hkVector4f &);
    const hkVector4f & getGravity() const;
    void setCollisionFilter(hknpCollisionFilter *);
    hknpCollisionFilter * getCollisionFilter() const;
    void setShapeTagCodec(hknpShapeTagCodec *);
    const hknpShapeTagCodec * getShapeTagCodec() const;
    const hknpSolverInfo & getSolverInfo() const;
    hknpContactSolverType::Enum getContactSolverType() const;
    void getCinfo(hknpWorldCinfo &) const;
    void generateCollideTasks(const hknpStepInput &, hkTaskGraph *, hknpSolverData *&);
    void generateSolveTasks(hknpSolverData *&, hkTaskGraph *);
    void stepCollide(const hknpStepInput &, hkTaskQueue *, hknpSolverData *&);
    void stepSolve(hknpSolverData *&, hkTaskQueue *);
    unsigned int getStepCount();
    const hknpMaterialLibrary * getMaterialLibrary() const;
    hknpMaterialLibrary * accessMaterialLibrary();
    const hknpMotionPropertiesLibrary * getMotionPropertiesLibrary() const;
    hknpMotionPropertiesLibrary * accessMotionPropertiesLibrary();
    const hknpBodyQualityLibrary * getBodyQualityLibrary() const;
    hknpBodyQualityLibrary * accessBodyQualityLibrary();
    hknpBodyId reserveBodyId();
    hknpBodyId createStaticBody(const hknpBodyCinfo &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>);
    hknpBodyId createDynamicBody(const hknpBodyCinfo & bodyCinfo, const hknpMotionCinfo & motionCinfo, hknpWorld::AdditionMode additionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags);
    hknpBodyId createAttachedBodies(const hknpBodyCinfo *, int, const hknpMotionCinfo &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>);
    hknpBodyId createBody(const hknpBodyCinfo &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>);
    void addBodies(const hknpBodyId *, int, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>);
    void commitAddBodies();
    void removeBodies(const hknpBodyId *, int, hknpActivationMode::Enum);
    void destroyBodies(const hknpBodyId *, int, hknpActivationMode::Enum);
    unsigned int getNumBodies() const;
    unsigned int getBodyCapacity() const;
    unsigned int isBodyValid(hknpBodyId bodyId) const;
    unsigned int isBodyAdded(hknpBodyId bodyId) const;
    const hknpBody & getBody(hknpBodyId bodyId) const;
    const hknpBody & getBodyUnchecked(hknpBodyId bodyId) const;
    const hknpBody & getSimulatedBody(hknpBodyId) const;
    hknpBodyManager::BodyIterator getBodyIterator() const;
    hknpBody & accessBody(hknpBodyId bodyId);
    void getBodyAabb(hknpBodyId, hkAabb &) const;
    void getBodyCinfo(hknpBodyId, hknpBodyCinfo &) const;
    const hkTransformf & getBodyTransform(hknpBodyId bodyId) const;
    void predictBodyTransform(hknpBodyId, float, hkTransformf &) const;
    void setBodyPosition(hknpBodyId, const hkVector4f &, hknpActivationBehavior::Enum);
    void setBodyOrientation(hknpBodyId, const hkQuaternionf &, hknpWorld::PivotLocation, hknpActivationBehavior::Enum);
    void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
    const hkVector4f & getBodyLinearVelocity(hknpBodyId) const;
    void getBodyAngularVelocity(hknpBodyId, hkVector4f &) const;
    void getBodyVelocity(hknpBodyId, hkVector4f &, hkVector4f &) const;
    void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
    void setBodyAngularVelocity(hknpBodyId, const hkVector4f &);
    void setBodyVelocity(hknpBodyId, const hkVector4f &, const hkVector4f &);
    void setBodyVelocityAt(hknpBodyId, const hkVector4f &, const hkVector4f &);
    void applyBodyLinearImpulse(hknpBodyId, const hkVector4f &);
    void applyBodyAngularImpulse(hknpBodyId, const hkVector4f &);
    void applyBodyImpulseAt(hknpBodyId, const hkVector4f &, const hkVector4f &);
    void applyHardKeyFrame(hknpBodyId, const hkVector4f &, const hkQuaternionf &, float);
    void attachBodies(hknpBodyId, const hknpBodyId *, int, hknpWorld::UpdateMassPropertiesMode);
    void detachBodies(const hknpBodyId *, int, hknpWorld::UpdateMassPropertiesMode);
    void setBodyShape(hknpBodyId, const hknpShape *);
    void setBodyCollisionFilterInfo(hknpBodyId, unsigned int, hknpWorld::RebuildCachesMode);
    void setBodyMaterial(hknpBodyId, hknpMaterialId, hknpWorld::RebuildCachesMode);
    void setBodyQuality(hknpBodyId, hknpBodyQualityId, hknpWorld::RebuildCachesMode);
    void setBodyCollisionLookAheadDistance(hknpBodyId, float, const hkVector4f &);
    void setBodyMotionProperties(hknpBodyId, hknpMotionPropertiesId);
    void setBodyCenterOfMass(hknpBodyId, const hkVector4f &);
    void setBodyInertia(hknpBodyId, const hkVector4f &);
    void setBodyMass(hknpBodyId, float);
    void setBodyMotion(hknpBodyId, hknpMotionId, hknpWorld::RebuildCachesMode);
    void setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
    void setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
    void enableBodyFlags(hknpBodyId, hknpCollisionFlags, hknpWorld::RebuildCachesMode);
    void disableBodyFlags(hknpBodyId, hknpCollisionFlags, hknpWorld::RebuildCachesMode);
    void enableBodySpuFlags(hknpBodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char>, hknpWorld::RebuildCachesMode);
    void disableBodySpuFlags(hknpBodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char>, hknpWorld::RebuildCachesMode);
    void clearBodyProperty(hknpBodyId, unsigned short);
    void clearPropertyFromAllBodies(unsigned short);
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
    void clearAllPropertiesFromAllBodies();
    hknpMotionId createMotion(const hknpMotionCinfo &);
    void destroyMotions(hknpMotionId *, int);
    const hknpMotion & getMotion(hknpMotionId motionId) const;
    void getMotionCinfo(hknpMotionId, hknpMotionCinfo &) const;
    hknpMotion & accessMotion(hknpMotionId);
    hknpMotion & accessMotionUnchecked(hknpMotionId);
    void rebuildMotionMassProperties(hknpMotionId, hknpWorld::RebuildMassPropertiesMode);
    void reintegrateBody(hknpBodyId, float);
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> createConstraint(const hknpConstraintCinfo &);
    void destroyConstraints(const hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int);
    void disableConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void enableConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hknpActivationMode::Enum);
    bool isConstraintValid(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
    bool isConstraintEnabled(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
    unsigned int getNumConstraints() const;
    hknpConstraintManager::Iterator getConstraintIterator() const;
    const hknpConstraint & getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const;
    hknpConstraint & accessConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void findBodyConstraints(hknpBodyId, hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> &) const;
    unsigned int isDeactivationEnabled() const;
    void setBodyDeactivationEnabled(hknpBodyId, bool);
    void activateBody(hknpBodyId);
    void activateBodiesInAabb(const hkAabb16 &);
    void activateBodiesInAabb(const hkAabb &);
    void linkBodyDeactivation(hknpBodyId, hknpBodyId);
    void unlinkBodyDeactivation(hknpBodyId, hknpBodyId);
    const hkArray<hknpBodyId, hkContainerHeapAllocator> & getActiveBodies();
    void rebuildBodyCollisionCaches(hknpBodyId);
    void updateBodyCollisionCaches(hknpBodyId);
    void forceBodyPairCollisions(hknpBodyIdPair *, int);
    void rebuildDynamicBodyCollisionCachesInAabb(const hkAabb &);
    void garbageCollectInactiveCacheStreams();
    void deleteAllCaches();
    hknpModifierManager * getModifierManager();
    hknpEventDispatcher * getEventDispatcher() const;
    hknpEventSignal & getEventSignal(hknpEventType::Enum, hknpBodyId);
    hknpEventSignal & getEventSignal(hknpEventType::Enum);
    void queryAabb(const hknpAabbQuery &, hknpCollisionQueryCollector *) const;
    void queryAabb(const hknpAabbQuery &, hkArray<hknpBodyId, hkContainerHeapAllocator> &) const;
    void castRay(const hknpRayCastQuery &, hknpCollisionQueryCollector *) const;
    void castShape(const hknpShapeCastQuery &, const hkRotationf &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) const;
    void queryPoint(const hknpPointQuery &, hknpCollisionQueryCollector *) const;
    void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &, hknpCollisionQueryCollector *) const;
    hknpActionManager * getActionManager();
    void shiftWorld(const hkVector4f &);
    void shiftBroadPhase(const hkVector4f &, hkVector4f &, hkArray<hknpBodyId, hkContainerHeapAllocator> *);
    void updateBroadPhase();
    void optimizeBroadPhase();
    void freeDestroyedObjects();
    void checkNotInSimulation(int allowedStates) const;
    void setConsistencyChecksEnabled(bool);
    unsigned int areConsistencyChecksEnabled() const;
    void checkConsistency();
    void checkBodyConsistency(hknpWorld *, hknpBodyId) const;
    hkSecondaryCommandDispatcher * setTraceDispatcher(hkSecondaryCommandDispatcher *);
    void setAsDebugInstance() const;
protected:
    void addBodyToMotion(hknpBodyId, hknpMotionId, const hkQuaternionf *);
    void removeBodyFromMotion(hknpBody *);
    void synchronizeBodiesFromMotion(hknpBodyId, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void updateMotionAndAttachedBodiesAfterModifyingTransform(hknpBodyId, const hkQuaternionf *, hknpWorld::PivotLocation, hknpActivationBehavior::Enum);
    void registerBodyAtActiveList(hknpBodyId, hknpMotionId);
    void unregisterBodyAtActiveList(hknpBody *);
    void addTrace(const hknpApiCommand &);
public:
    hknpBodyManager m_bodyManager;  // 0x10
    hknpMotionManager m_motionManager;  // 0xd8
    hknpConstraintManager m_constraintManager;  // 0x120
    hknpModifierManager * m_modifierManager;  // 0x150
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;  // 0x158
    hkBlockStreamAllocator * m_stepLocalStreamAllocator;  // 0x160
    hknpSimulation * m_simulation;  // 0x168
    hknpSpaceSplitter * m_spaceSplitter;  // 0x170
    hknpBroadPhase * m_broadPhase;  // 0x178
    hkIntSpaceUtil m_intSpaceUtil;  // 0x180
    hkSimdFloat32 m_collisionTolerance;  // 0x1e0
    hknpCollisionCacheManager * m_collisionCacheManager;  // 0x1f0
    hknpCollisionDispatcher * m_collisionDispatcher;  // 0x1f8
    hknpCollisionQueryDispatcherBase * m_collisionQueryDispatcher;  // 0x200
    hkBool m_contactCachingEnabled;  // 0x208
    hkBlockStream<char> m_lastFrameContactData;  // 0x210
    hknpContactSolverType::Enum m_contactSolverType;  // 0x310
    hknpContactConstraintSolver * m_contactSolver;  // 0x318
    hknpConstraintAtomSolver * m_constraintAtomSolver;  // 0x320
    hknpSolverInfo m_solverInfo;  // 0x330
    hkBool m_enableSolverDynamicScheduling;  // 0x470
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;  // 0x478
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;  // 0x488
    hkBool m_deactivationEnabled;  // 0x498
    hknpDeactivationManager * m_deactivationManager;  // 0x4a0
    hkBool m_deleteCachesOnDeactivation;  // 0x4a8
    hknpWorldSignals m_signals;  // 0x4b0
    hkPrimaryCommandDispatcher * m_commandDispatcher;  // 0x598
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;  // 0x5a0
    unsigned __int64 m_userData;  // 0x5a8
protected:
    hkVector4f m_gravity;  // 0x5b0
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;  // 0x5c0
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;  // 0x5c8
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;  // 0x5d0
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;  // 0x5d8
    hkBitField m_dirtyMaterials;  // 0x5e0
    hkBitField m_dirtyQualities;  // 0x5f8
    hknpShapeManager m_shapeManager;  // 0x610
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;  // 0x638
    hknpNullShapeTagCodec * m_nullShapeTagCodec;  // 0x640
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;  // 0x648
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;  // 0x650
    hkBool m_consistencyChecksEnabled;  // 0x658
    hknpPostCollideTask * m_postCollideTask;  // 0x660
    hknpPostSolveTask * m_postSolveTask;  // 0x668
    hkEnum<hknpWorld::SimulationStage, unsigned int> m_simulationStage;  // 0x670
    hknpSimulationContext * m_simulationContext;  // 0x678
    hknpActionManager * m_actionManager;  // 0x680
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;  // 0x688
    hkBool m_mergeEventsBeforeDispatch;  // 0x689
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;  // 0x68a
};
