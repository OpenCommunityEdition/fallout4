#pragma once
#include "havok/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/physics/physics/collide/query/collector/hknpclosesthitcollector.h"
#include "bshavok/bhkallocator.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bshavok/bhkcharproxymanager.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "bshavok/bhkcollisionfilter.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/hknptypes.h"
#include "havok/source/cloth/cloth/world/hclworld.h"

class BSTArrayHeapAllocator;
class CFilter;
class INISettingCollection;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
class NiRTTI;
class bhkCharacterController;
class bhkCollisionFilter;
class bhkCollisionQueryRequest;
class bhkIWorldStepListener;
class bhkNPCollisionObject;
class bhkPickData;
class bhkTrapListener;
class bhkWorld;
class hclBSClothParameterizedWindAction;
class hclBSWorld;
class hclClothInstance;
class hkQuaternionf;
class hkSimdFloat32;
class hkTaskQueue;
class hkTransformf;
class hkVector4f;
class hkbnpPhysicsInterface;
class hknpActionManager;
class hknpAllHitsCollector;
class hknpBSWorld;
class hknpBody;
class hknpClosestHitCollector;
class hknpCollisionQueryCollector;
class hknpConstraintCinfo;
class hknpMotion;
class hknpPhysicsSystem;
class hknpPhysicsSystemData;
class hknpRagdoll;
class hknpRagdollData;
class hknpScaledConvexShape;
class hknpSolverData;
class hknpWorld;
struct WindUpdateData;
struct bhkIAddToWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpCollisionResult;
struct hknpConstraintIdDiscriminant;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpWorldCinfo;
template <class T, class U> class BSTArray;
template <class T, T U, class V> struct hkHandle;
template <class T, template <class> class U> class BSAutoLock;
template <class T> class SettingT;
template <class T> class hkRefPtr;
template <class T> struct BSAutoLockReadLockPolicy;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct hkMultiMapOperations;
namespace BSClothUtils { class BSTransformSet; }
namespace BSJobs { class JobList; }
namespace bhkWorldNS { struct ObjectRecData; }

class hclBSWorld : public hclWorld {
public:
    hclBSWorld(const hclWorld::Options &options) : hclWorld(options) {}
    void AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> &arClothInstanceA);
    void RemoveClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> &arClothInstanceA);
    void GetReadLock(BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> &arReadLock);
protected:
    BSReadWriteLock WorldLock;
};

class hknpBSWorld : public hknpWorld {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSWorld);
    hknpBSWorld(const hknpWorldCinfo &arInfo);
    virtual ~hknpBSWorld() {}
    static void DeferPhysicsCommands(bool aDefer);
    static void RegisterDeferredCommandThread();
    static void ProcessDeferredCommands();
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform, hknpActivationBehavior::Enum activationBehavior);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f &position, hknpActivationBehavior::Enum activationBehavior);
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f &linearVelocity, const hkVector4f &angularVelocity);
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f &linearVelocity);
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f &angularVelocity);
    void applyBodyLinearImpulse(hknpBodyId bodyId, const hkVector4f &linearImpulse);
    void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f &angularImpulse);
    void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f &impulse, const hkVector4f &position);
    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f &targetPosition, const hkQuaternionf &targetOrientation, float deltaTime);
    void activateBody(hknpBodyId aBodyId);
    void clearBodyProperty(hknpBodyId bodyId, unsigned short key);
    void setBodyCollisionFilterInfo(hknpBodyId bodyId, unsigned int collisionFilterInfo, hknpWorld::RebuildCachesMode cacheBehavior);
    hknpMotion &accessMotion(hknpMotionId motionId);
    hknpMotionId createMotion(const hknpMotionCinfo &motionCinfo);
    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, hknpWorld::RebuildCachesMode cacheBehavior);
    void setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
    void setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
    void setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity);
    void setScaledConvexShapeScale(hknpBodyId aBodyId, hknpScaledConvexShape *apScaledConvexShape, const hkVector4f &arScale, hknpShape::ScaleMode aMode);
    void attachBodies(hknpBodyId targetBodyId, const hknpBodyId *bodyIds, int numIds, hknpWorld::UpdateMassPropertiesMode updateMassProperties);
    void detachBodies(const hknpBodyId *bodyIds, int numIds, hknpWorld::UpdateMassPropertiesMode updateMassProperties);
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    hknpActionManager *getActionManager();
    void *getUserData() const { return m_userData; }
    void setUserData(void *apData) { m_userData = apData; }
    void markForWrite() const;
    void unmarkForWrite() const;
    void markForRead() const;
    void unmarkForRead() const;
    void registerForSignals();
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);
    void activatePendingBodiesPostCollide(hknpWorld *, hknpSolverData *);
    void addBodyManageConstrainedActivation(hknpWorld *, hknpBodyId);
    void addConstraintBodyMapEntry(hknpWorld *, const hknpConstraintCinfo *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void removeConstraintBodyMapEntry(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    static bool ShouldDeferCmds;
    void *m_userData;
    mutable BSReadWriteLock WorldLock;
    BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> ActivateBodyPostCollideSet;
    BSSpinLock ActivateBodyPostCollideLock;
    hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator> ConstrainedBodyFromBody;
};

union UDATA {
    union {
        unsigned int i;
        float f;
        void *p;
        struct {
            unsigned short top;
            unsigned short bottom;
        } s;
    };
};

namespace bhkWorldNS {

enum OBJECTACTION {
    OA_ADD,
    OA_REMOVE,
    OA_NI2HK,
    OA_ENABLE,
    OA_KILLHAVOK,
    OA_MOTION,
    OA_GROUP,
    OA_QACTIVE,
    OA_ACTIVATE,
    OA_ENABLECOLLISION,
    OA_DISMEMBERED_LIMB,
    OA_TOTAL,
};

struct ObjectRecData {
    bhkWorld *pWorld;
    bhkWorldNS::OBJECTACTION eAction;
    UDATA uDataA[5];
    bool bRecurse;
};

}  // namespace bhkWorldNS

struct WindUpdateData {
    bool operator==(const WindUpdateData &other) {
        return fWindDirectionX == other.fWindDirectionX && fWindDirectionY == other.fWindDirectionY && fWindMinSpeed == other.fWindMinSpeed &&
               fWindMaxSpeed == other.fWindMaxSpeed && fWindFrequency == other.fWindFrequency;
    }
    float fWindDirectionX;
    float fWindDirectionY;
    float fWindMinSpeed;
    float fWindMaxSpeed;
    float fWindFrequency;
};

struct bhkIAddToWorld {
    virtual bool ShouldAddToWorld(bhkNPCollisionObject *) const = 0;
};

class bhkWorld : public NiObject {
public:
    enum UPDATE_WORLD_FLAGS {
        UWF_NOLISTENERS = 1,
    };
    typedef void (*POBJECTRECFUNC)(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
    virtual bool Update(unsigned int auiUpdateFlags);
    virtual void Init(const hknpWorldCinfo &arhknpWInfo);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkWorld(const hknpWorldCinfo &arhknpWInfo);
    virtual ~bhkWorld();
    void KillCinfo(bool);
    void SetOrigin(const NiPoint3 &arOrigin);
    void GetOrigin(NiPoint3 &arOrigin) const;
    const hkVector4f &GethkOrigin() const { return Origin; }
    void SethkOrigin(const hkVector4f &arOrigin);
    const hkVector4f &GetGravity() const;
    void AddTrapListener(bhkTrapListener *apListener);
    static void SetDeltaTime(float afDeltaTime, bool abQuickSimulate, bool abSimulateEveryFrame);
    void InitializeClothJobs(unsigned int auiThreadCount);
    void BuildClothJobsForStep(BSJobs::JobList *apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet *));
    void FinishClothStep();
    bool IsBodyAdded(hknpBodyId bodyId) const;
    bool QEnabled() const { return bEnabled; }
    void SetEnabled(bool abTF) { bEnabled = abTF; }
    bhkTrapListener *QTrapListener() const { return pTrapListener; }
    static void InitSystem();
    static void QuitSystem();
    static void GarbageCollectHavokThreadMemory();
    static void GarbageCollectHavokMemory();
    bool PickObject(bhkPickData &arPickData);
    bool AddObjects(NiAVObject *apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce, const bhkIAddToWorld *apAddToWorld);
    bool AddObjectsAndMoveController(NiAVObject *apObject, NiAVObject *apRoot);
    static bool RemoveObjects(NiAVObject *apObject, bool abRecurse, bool abForce);
    static bool SetCollisionGroup(NiAVObject *apObject, unsigned int aiGroup, bool abRecurse, bool abForce);
    static bool SetMotion(NiAVObject *apObject, hknpMotionPropertiesId::Preset aeType, bool abRecurse, bool abForce, bool abAllowActivate);
    static bool UpdatePosition(NiAVObject *apObject, bool abRecurse, bool abForce);
    static bool Enable(NiAVObject *apObject, bool abEnable, bool abRecurse, bool abForce);
    static bool SetDismemberedLimb(NiAVObject *apObject, bool abTF, bool abRecurse);
    static bool KillHavok(NiAVObject *apObject, bool abForce);
    static bool Activate(NiAVObject *apObject, bool abActivate, bool abRecurse, bool abForce);
    static bool IsActive(NiAVObject *apObject, bool abRecurse, bool abForce);
    static bool EnableCollision(NiAVObject *apObject, bool abEnable, bool abRecurse, bool abForce);
    static bhkWorld *Getbhk(const hknpWorld *apWorld);
    static bhkWorld *Getbhk(const hknpBSWorld *apWorld) {
        if (apWorld)
            return static_cast<bhkWorld *>(apWorld->getUserData());
        return 0;
    }
    bool QAdded();
    static void SetRecFunction(bhkWorldNS::OBJECTACTION aeAction, void (*apFunc)(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &)) {
        pRecFunctionA[aeAction] = apFunc;
    }
    static void (*GetRecFunction(bhkWorldNS::OBJECTACTION aeAction))(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
protected:
    static void DoObjects(NiAVObject *apObject, bhkWorldNS::ObjectRecData &arData);
public:
    static bool DoObjects(NiAVObject *apObject, bhkWorldNS::ObjectRecData &arData, void (*apFunc)(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &));
    static void DoObjectRec(NiAVObject *apObject, bhkWorldNS::ObjectRecData &arData, void (*apFunc)(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &));
    static void AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
    static void RemoveObject(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
    static void NI2HKObject(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
    static void EnableObject(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
    static void DismemberedLimbObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
    static void KillHavokOnObject(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
    static void SetMotionOnObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
    static void GroupObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
    static void QActiveObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
    static void ActivateObject(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
    static void DoEnableCollision(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
    bool SaveSnapshot(const char *apFileName);
    static void SetInitGroupDuringAdd(bool);
    static bool QInitGroupDuringAdd() { return bInitGroupDuringAdd; }
    static void SetAddBipedWhenKeyframed(bool ab) { bAddBipedWhenKeyframed = ab; }
    static bool QAddBipedWhenKeyframed() { return bAddBipedWhenKeyframed; }
    static void SetDebrisMaxVelocity(float af) { fDebrisMaxVelocity = af; }
    static float QDebrisMaxVelocity();
    static void SetDebrisMinExtent(float af) { fDebrisMinExtent = af; }
    static float QDebrisMinExtent();
    static float QMaxPickTime() {
        if (bVatsReplay)
            return fMaxPickTimeVATS;
        return fMaxPickTime;
    }
    static void SetMaxPickTimeNormal(float afTime) { fMaxPickTime = afTime; }
    static float QMaxPickTimeNormal();
    static void SetMaxPickTimeVATS(float afTime) { fMaxPickTimeVATS = afTime; }
    static float QMaxPickTimeVATS();
    static void SetVatsReplay(bool abValue) { bVatsReplay = abValue; }
    static bool QVatsReplay();
    static void ClearPickData();
    static void SetPickCountOverride(bool abVal);
    static bool QPickCountOverride() { return bPickCountOverride; }
    static bool QPickTimeOverMax();
    void AddPhysicsStepListener(bhkIWorldStepListener &arListener);
    bool RemovePhysicsStepListener(bhkIWorldStepListener &arListener);
    hknpBSWorld *AccessNPWorld() const { return spWorldNP; }
    const hknpBSWorld *GetNPWorld() const { return spWorldNP; }
    bool RegisterCharacterForNextUpdate(bhkCharacterController &arCon);
    bool UnregisterCharacterForNextUpdate(bhkCharacterController &arCon);
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController &arCon);
    void AddPhysicsSystem(hknpPhysicsSystem &arPhysicsSystem, bool aStartActive);
    void RemovePhysicsSystem(hknpPhysicsSystem &arPhysicsSystem);
    hknpPhysicsSystem *CreatePhysicsSystemInstance(hknpPhysicsSystemData &arPhysicsSystem, const hkTransformf &arInitialTransf);
    hknpRagdoll *CreateRagdollInstance(hknpRagdollData &arPhysicsSystem, const hkTransformf &arInitialTransf);
    hkbnpPhysicsInterface *QPhysicsInterface() const { return spBehaviorInterface; }
    static float QPrevUpdateTimeRemainder() { return fPrevFramePhysicsUpdateReminderS; }
    static float QUpdateTimeRemainder() { return fPhysicsUpdateRemainderS; }
    static float QUpdateTime() { return fPhysicsUpdateTimeS; }
    static unsigned int QNumUpdateSteps() { return uiNumPhysicsStepsS; }
    static unsigned int QNumClothUpdateSteps() { return uiNumClothStepsS; }
    static float QStepTime() { return fStepTimeS; }
    static float QDeltaTime() { return fDeltaTimeS; }
    static hclBSClothParameterizedWindAction *GetRandomWindActionFromPool();
    hclBSWorld *QClothWorld() { return spClothWorld; }
    void SetBodyAdditionMode(hknpWorld::AdditionMode aeAdditionMode);
    void UpdateGlobalWindValues(const WindUpdateData &arUpdateData);
    void SetGlobalWindActivated(bool bActivated);
    bool QGlobalWindActivated() const;
protected:
    void ScaleSolverInfo();
    void ResizeClothBuffer(unsigned int auiThreadCount);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
    static float fTauRatio;
    static const float fMaxStepTimeSC;
    static const float fMinStepTimeSC;
    static const float fDeltaTimeHighThresholdSC;
    static const float fInitialStepTimeSC;
    static const float fStepTimeChangeFactorSC;
    static const unsigned int uiMaxNumPhysicsStepsSC;
    static const unsigned int uiMaxNumClothStepsSC;
protected:
    static void (*pRecFunctionA[11])(bhkNPCollisionObject *, bhkWorldNS::ObjectRecData &);
    static bhkCollisionFilter *pFilter;
    static BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>, BSTArrayHeapAllocator> WindActionPoolA;
    static unsigned int uiactionPoolSize;
    static WindUpdateData CachedWindValues;
#ifdef BETAVERSION
    static float fCurrentHavokWindMultiplier;
#endif
    static bool bWorldUpdatedLastFrame;
    static float fDeltaTimeS;
    static float fStepTimeS;
    static float fPreviousFrameRealStepTimeS;
    static float fPhysicsUpdateRemainderS;
    static float fPrevFramePhysicsUpdateReminderS;
    static float fPhysicsUpdateTimeS;
    static float fClothUpdateRemainderS;
    static unsigned int uiNumPhysicsStepsS;
    static unsigned int uiNumClothStepsS;
    static float fDebrisMinExtent;
    static float fDebrisMaxVelocity;
    static float fMaxPickTime;
    static float fMaxPickTimeVATS;
    static float fCurrentPickTime;
    static unsigned int iCurrentPickCount;
    static SettingT<INISettingCollection> bFindContactPointsOnAddS;
    static bool bPickCountOverride;
    static bool bVatsReplay;
    static bool bInitGroupDuringAdd;
    static bool bAddBipedWhenKeyframed;
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char *pClothStepBuffer;
    int iClothStepBufferSize;
    hknpWorld::AdditionMode eAdditionMode;
    bhkTrapListener *pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
#ifdef BETAVERSION
    bool bDebugDisplay;
#endif
#ifdef BETAVERSION
public:
    bool QDebugDisplay() const;
#endif
};

class bhkPickData {
public:
    enum COLLECTOR_TYPE {
        ALL_HIT,
        CLOSEST_HIT,
        ALL_HIT_TEMP,
        INVALID,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(bhkPickData);
    bhkPickData(const bhkCollisionQueryRequest &arRequest, bhkWorld *apWorld);
    bhkPickData(CFilter aiFilter, const NiPoint3 &arStart, const NiPoint3 &arDir, float afLen);
    bhkPickData(CFilter aiFilter, const hkVector4f &arStart, const hkVector4f &arDir, const hkSimdFloat32 &afLen);
    bhkPickData(CFilter aiFilter, const NiPoint3A &arFrom, const NiPoint3A &arTo);
    bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo);
    bhkPickData(CFilter aiFilter, const hkVector4f &arFrom, const hkVector4f &arTo);
    bhkPickData();
    void SetStartDirectionLen(const NiPoint3 &arStart, const NiPoint3 &arDir, float afLen);
    void SetStartDirectionLen(const hkVector4f &arStart, const hkVector4f &arDir, const hkSimdFloat32 &afLen);
    void SetStartEnd(const NiPoint3 &arStart, const NiPoint3 &arEnd);
    void SetStartEnd(const hkVector4f &arStart, const hkVector4f &arEnd);
    void SetClosestCollector(hknpClosestHitCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = CLOSEST_HIT;
    }
    void SetAllCollector(hknpAllHitsCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = ALL_HIT;
    }
    void SetFilter(CFilter aiFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter; }
    CFilter GetFilter() const { return npCastQuery.m_filterData.m_collisionFilterInfo; }
    void SetCustomCollideLayers(unsigned __int64 aCustomCollideLayers) { CustomCollideLayers = aCustomCollideLayers; }
    bool UsesCustomCollideLayers() const { return CustomCollideLayers != 0; }
    unsigned __int64 QCustomCollideLayers() const { return CustomCollideLayers; }
    void SetQueryFlags(unsigned int uiFlags) { npCastQuery.m_flags = uiFlags; }
    void Reset();
    const hknpRayCastQuery &QQuery() const { return npCastQuery; }
    const hknpRayCastQueryResult &QResult() const { return npResult; }
    const hknpBody *GetBody() const;
    hknpBodyId QBodyId() const;
    NiAVObject *GetNiAVObject(const hknpRayCastQueryResult &arResult) const;
    NiAVObject *GetNiAVObject() const;
    const hknpBSWorld *QCastWorld() const;
    hknpCollisionQueryCollector *QCollector() const { return pnpCollector; }
    bool HasAllCollector() const { return (eCollectorType & 0xFFFFFFFD) == 0; }
    int GetAllCollectorRayHitSize() const;
    bool GetAllCollectorRayHitAt(unsigned int auiIdx, hknpRayCastQueryResult &arOut) const;
    void SortAllCollectorHits();
    void AddAllCollectorRayHit(const hknpCollisionResult &hit);
    void SetHitFraction(float afFraction);
    void SetIncrementPickTime(bool aValue) { IncrementPickTime = aValue; }
    void SetAllowFailedPicks(bool aValue) { AllowFailedPicks = aValue; }
    bool GetPickFailed() const { return bPickFailed; }
    bool HasHit() const;
    float GetHitFraction(const hknpRayCastQueryResult &arResult) const;
    float GetHitFraction() const;
    bool IsHitTriggerVolume(const hknpRayCastQueryResult &arResult) const;
    bool IsMotionDynamic(const hknpRayCastQueryResult &arResult) const;
protected:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

class bhkTrapListener {
public:
    virtual void Update(float) = 0;
    virtual bool contactPointAddedCallback(const hknpCollisionResult &) { return false; }
    virtual bool contactPointRemovedCallback(const hknpCollisionResult &) { return false; }
private:
    virtual void onBodyRemovedSignalImpl(hknpBSWorld *, hknpBodyId) = 0;
    virtual void onBodyAddedSignalImpl(hknpBSWorld *, hknpBodyId) = 0;
public:
    bhkTrapListener() : pWorld(0) {}
    void SetWorld(bhkWorld *apWorld) { pWorld = apWorld; }
    void onBodyRemovedSignal(hknpWorld *apWorld, hknpBodyId aBodyID) {
        onBodyRemovedSignalImpl(static_cast<hknpBSWorld *>(apWorld), aBodyID);
    }
    void onBodyAddedSignal(hknpWorld *apWorld, hknpBodyId aBodyID) { onBodyAddedSignalImpl(static_cast<hknpBSWorld *>(apWorld), aBodyID); }
protected:
    const bhkWorld *pWorld;
};
