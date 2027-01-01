#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventtype.h"
#include "havok/physics/physics/dynamics/world/hknpworldcinfo.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"
#include "havok/physics/physics/hknptypes.h"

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
template <class T, T U, class V> struct hkHandle;

class __declspec(align(16)) hknpWorld : public hkReferencedObject {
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
    typedef hkFlags<AdditionFlagsEnum, unsigned char> AdditionFlags;
    HK_DECLARE_CLASS_ALLOCATOR(hknpWorld);
    template <class T>
    T *getBodyProperty(hknpBodyId bodyId, unsigned short key) const;
    template <class T>
    void setBodyProperty(hknpBodyId bodyId, unsigned short key, const T &value);
    hknpWorld(const hknpWorldCinfo &);
    virtual ~hknpWorld();
    void setGravity(const hkVector4f &);
    const hkVector4f &getGravity() const;
    void setCollisionFilter(hknpCollisionFilter *);
    hknpCollisionFilter *getCollisionFilter() const;
    void setShapeTagCodec(hknpShapeTagCodec *);
    const hknpShapeTagCodec *getShapeTagCodec() const;
    const hknpSolverInfo &getSolverInfo() const;
    hknpContactSolverType::Enum getContactSolverType() const;
    void getCinfo(hknpWorldCinfo &) const;
    void generateCollideTasks(const hknpStepInput &, hkTaskGraph *, hknpSolverData *&);
    void generateSolveTasks(hknpSolverData *&, hkTaskGraph *);
    void stepCollide(const hknpStepInput &, hkTaskQueue *, hknpSolverData *&);
    void stepSolve(hknpSolverData *&, hkTaskQueue *);
    unsigned int getStepCount() const;
    const hknpMaterialLibrary *getMaterialLibrary() const;
    hknpMaterialLibrary *accessMaterialLibrary();
    const hknpMotionPropertiesLibrary *getMotionPropertiesLibrary() const;
    hknpMotionPropertiesLibrary *accessMotionPropertiesLibrary();
    const hknpBodyQualityLibrary *getBodyQualityLibrary() const;
    hknpBodyQualityLibrary *accessBodyQualityLibrary();
    hknpBodyId reserveBodyId();
    hknpBodyId createStaticBody(const hknpBodyCinfo &, AdditionMode, hkFlags<AdditionFlagsEnum, unsigned char>);
    hknpBodyId createDynamicBody(const hknpBodyCinfo &bodyCinfo, const hknpMotionCinfo &motionCinfo, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags);
    hknpBodyId createAttachedBodies(const hknpBodyCinfo *, int, const hknpMotionCinfo &, AdditionMode, hkFlags<AdditionFlagsEnum, unsigned char>);
    hknpBodyId createBody(const hknpBodyCinfo &, AdditionMode, hkFlags<AdditionFlagsEnum, unsigned char>);
    void addBodies(const hknpBodyId *, int, AdditionMode, hkFlags<AdditionFlagsEnum, unsigned char>);
    void commitAddBodies();
    void removeBodies(const hknpBodyId *, int, hknpActivationMode::Enum);
    void destroyBodies(const hknpBodyId *, int, hknpActivationMode::Enum);
    unsigned int getNumBodies() const;
    unsigned int getBodyCapacity() const;
    unsigned int isBodyValid(hknpBodyId bodyId) const;
    unsigned int isBodyAdded(hknpBodyId bodyId) const;
    const hknpBody &getBody(hknpBodyId bodyId) const;
    const hknpBody &getBodyUnchecked(hknpBodyId bodyId) const;
    const hknpBody &getSimulatedBody(hknpBodyId bodyId) const;
    hknpBodyManager::BodyIterator getBodyIterator() const;
    hknpBody &accessBody(hknpBodyId bodyId);
    void getBodyAabb(hknpBodyId, hkAabb &) const;
    void getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo &cinfo) const;
    const hkTransformf &getBodyTransform(hknpBodyId bodyId) const;
    void predictBodyTransform(hknpBodyId, float, hkTransformf &) const;
    void setBodyPosition(hknpBodyId, const hkVector4f &, hknpActivationBehavior::Enum);
    void setBodyOrientation(hknpBodyId, const hkQuaternionf &, PivotLocation, hknpActivationBehavior::Enum);
    void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
    const hkVector4f &getBodyLinearVelocity(hknpBodyId) const;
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
    void attachBodies(hknpBodyId, const hknpBodyId *, int, UpdateMassPropertiesMode);
    void detachBodies(const hknpBodyId *, int, UpdateMassPropertiesMode);
    void setBodyShape(hknpBodyId, const hknpShape *);
    void setBodyCollisionFilterInfo(hknpBodyId, unsigned int, RebuildCachesMode);
    void setBodyMaterial(hknpBodyId, hknpMaterialId, RebuildCachesMode);
    void setBodyQuality(hknpBodyId, hknpBodyQualityId, RebuildCachesMode);
    void setBodyCollisionLookAheadDistance(hknpBodyId, float, const hkVector4f &);
    void setBodyMotionProperties(hknpBodyId, hknpMotionPropertiesId);
    void setBodyCenterOfMass(hknpBodyId, const hkVector4f &);
    void setBodyInertia(hknpBodyId, const hkVector4f &);
    void setBodyMass(hknpBodyId, float);
    void setBodyMotion(hknpBodyId, hknpMotionId, RebuildCachesMode);
    void setBodyStatic(hknpBodyId bodyId, RebuildCachesMode cacheBehavior);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode cacheBehavior);
    void enableBodyFlags(hknpBodyId, hknpCollisionFlags, RebuildCachesMode);
    void disableBodyFlags(hknpBodyId, hknpCollisionFlags, RebuildCachesMode);
    void enableBodySpuFlags(hknpBodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char>, RebuildCachesMode);
    void disableBodySpuFlags(hknpBodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char>, RebuildCachesMode);
    void clearBodyProperty(hknpBodyId bodyId, unsigned short key);
    void clearPropertyFromAllBodies(unsigned short);
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
    void clearAllPropertiesFromAllBodies();
    hknpMotionId createMotion(const hknpMotionCinfo &);
    void destroyMotions(hknpMotionId *, int);
    const hknpMotion &getMotion(hknpMotionId motionId) const;
    void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo &cinfo) const;
    hknpMotion &accessMotion(hknpMotionId motionId);
    hknpMotion &accessMotionUnchecked(hknpMotionId motionId);
    void rebuildMotionMassProperties(hknpMotionId, RebuildMassPropertiesMode);
    void reintegrateBody(hknpBodyId, float);
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> createConstraint(const hknpConstraintCinfo &);
    void destroyConstraints(const hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int);
    void disableConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void enableConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hknpActivationMode::Enum);
    bool isConstraintValid(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const;
    bool isConstraintEnabled(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const;
    unsigned int getNumConstraints() const;
    hknpConstraintManager::Iterator getConstraintIterator() const;
    const hknpConstraint &getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const;
    hknpConstraint &accessConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId);
    void findBodyConstraints(hknpBodyId, hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> &) const;
    unsigned int isDeactivationEnabled() const;
    void setBodyDeactivationEnabled(hknpBodyId, bool);
    void activateBody(hknpBodyId);
    void activateBodiesInAabb(const hkAabb16 &);
    void activateBodiesInAabb(const hkAabb &);
    void linkBodyDeactivation(hknpBodyId, hknpBodyId);
    void unlinkBodyDeactivation(hknpBodyId, hknpBodyId);
    const hkArray<hknpBodyId, hkContainerHeapAllocator> &getActiveBodies();
    void rebuildBodyCollisionCaches(hknpBodyId);
    void updateBodyCollisionCaches(hknpBodyId);
    void forceBodyPairCollisions(hknpBodyIdPair *, int);
    void rebuildDynamicBodyCollisionCachesInAabb(const hkAabb &);
    void garbageCollectInactiveCacheStreams();
    void deleteAllCaches();
    hknpModifierManager *getModifierManager();
    hknpEventDispatcher *getEventDispatcher() const;
    hknpEventSignal &getEventSignal(hknpEventType::Enum, hknpBodyId);
    hknpEventSignal &getEventSignal(hknpEventType::Enum);
    void queryAabb(const hknpAabbQuery &, hknpCollisionQueryCollector *) const;
    void queryAabb(const hknpAabbQuery &, hkArray<hknpBodyId, hkContainerHeapAllocator> &) const;
    void castRay(const hknpRayCastQuery &, hknpCollisionQueryCollector *) const;
    void castShape(const hknpShapeCastQuery &, const hkRotationf &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) const;
    void queryPoint(const hknpPointQuery &, hknpCollisionQueryCollector *) const;
    void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &, hknpCollisionQueryCollector *) const;
    hknpActionManager *getActionManager();
    void shiftWorld(const hkVector4f &);
    void shiftBroadPhase(const hkVector4f &, hkVector4f &, hkArray<hknpBodyId, hkContainerHeapAllocator> *);
    void updateBroadPhase();
    void optimizeBroadPhase();
    void freeDestroyedObjects();
    void checkNotInSimulation(int allowedStates = SIMULATION_DONE) const;
    void setConsistencyChecksEnabled(bool);
    unsigned int areConsistencyChecksEnabled() const;
    void checkConsistency();
    void checkBodyConsistency(hknpWorld *, hknpBodyId) const;
    hkSecondaryCommandDispatcher *setTraceDispatcher(hkSecondaryCommandDispatcher *);
    void setAsDebugInstance() const;
protected:
    void addBodyToMotion(hknpBodyId, hknpMotionId, const hkQuaternionf *);
    void removeBodyFromMotion(hknpBody *);
    void synchronizeBodiesFromMotion(hknpBodyId, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void updateMotionAndAttachedBodiesAfterModifyingTransform(hknpBodyId, const hkQuaternionf *, PivotLocation, hknpActivationBehavior::Enum);
    void registerBodyAtActiveList(hknpBodyId, hknpMotionId);
    void unregisterBodyAtActiveList(hknpBody *);
    void addTrace(const hknpApiCommand &) {}
public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager *m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    hknpSimulation *m_simulation;
    hknpSpaceSplitter *m_spaceSplitter;
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager *m_collisionCacheManager;
    hknpCollisionDispatcher *m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver *m_contactSolver;
    hknpConstraintAtomSolver *m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager *m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher *m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
protected:
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec *m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask *m_postCollideTask;
    hknpPostSolveTask *m_postSolveTask;
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    hknpSimulationContext *m_simulationContext;
    hknpActionManager *m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
#if !HK_SOURCE_STATE
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
#endif
};

#include "havok/physics/physics/dynamics/world/hknpworld.inl"
