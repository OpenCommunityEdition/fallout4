#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "bshavokmigration/bshavokmigrationenums.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/hkpworldcinfo.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint3;
class NiRTTI;
class bhkAction;
class bhkEntityListener;
class bhkIWorldStepListener;
class bhkMigrationWorld;
class bhkMouseSpringAction;
class bhkNiCollisionObject;
class bhkWorldObject;
class hkFixedBlockStreamAllocator;
class hkReferencedObject;
class hkSerializableCinfo;
class hkpAction;
class hkpConstraintInstance;
class hkpEntity;
class hkpPhantom;
class hkpRigidBody;
class hkpWorld;
class hkpWorldCinfo;
class hkpWorldObject;
struct hkContainerHeapAllocator;
template <class T> class NiPointer;
template <class T> class NiTPrimitiveArray;
namespace bhkMigrationWorldNS { struct ObjectRecData; }

class ahkpWorld : public hkpWorld {
public:
    HK_DECLARE_CLASS_ALLOCATOR(ahkpWorld);
    ahkpWorld(const hkpWorldCinfo &arInfo, unsigned int aiVersion) : hkpWorld(arInfo, aiVersion), m_userData(0) {}
    virtual ~ahkpWorld() {}
    void *getUserData() { return m_userData; }
    void setUserData(void *apData) { m_userData = apData; }
protected:
    void *m_userData;
};

struct bhkWorldCinfo : public hkSerializableCinfo, public hkpWorldCinfo {
    HK_DECLARE_CLASS_ALLOCATOR(bhkWorldCinfo);
    bhkWorldCinfo();
    static void SetSimulationType(unsigned int aiType);
    static hkpWorldCinfo::SimulationType eDefaultSimType;
};

namespace bhkMigrationWorldNS {

struct ObjectRecData {
    bhkMigrationWorld *pWorld;
    bool bRecurse;
    bhkMigrationWorldNS::OBJECTACTION eAction;
};

}  // namespace bhkMigrationWorldNS

class bhkMigrationWorld : public bhkRefObject {
public:
    enum UPDATE_WORLD_FLAGS {
        UWF_NOLISTENERS = 1,
    };
    typedef void (*POBJECTRECFUNC)(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &);
    virtual bool Update(unsigned int);
    virtual void SetDebugDisplay(NiAVObject *, bool);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkMigrationWorld(const bhkWorldCinfo &arInfo);
    virtual ~bhkMigrationWorld();
    ahkpWorld *GetahkpWorld() const { return (ahkpWorld *)GethkWorld(); }
    ahkpWorld *operator*() const { return (ahkpWorld *)GethkWorld(); }
    bhkWorldCinfo &GetCinfo() {
        bool bc;
        return static_cast<bhkWorldCinfo &>(CreateCinfo(bc));
    }
    virtual void SethkObject(hkReferencedObject *aphkObject);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    void AddWorldObject(hkpWorldObject *apObject);
    void AddConstraintInstance(hkpConstraintInstance *apObject);
    void AddAction(hkpAction *apObject);
    bool AddRefObject(bhkRefObject *);
    void AddEntityListener(bhkEntityListener *apListener);
    bool RemoveRefObject(bhkRefObject *);
    bool RemoveEntity(hkpEntity *apEntity);
    bool RemovePhantom(hkpPhantom *apPhantom);
    bool RemoveAction(hkpAction *apAction);
    bool RemoveConstraintInstance(hkpConstraintInstance *apConstraint);
    void RegisterAllAgents();
    virtual const hkpWorld *GethkWorld() const;
    virtual hkpWorld *GethkWorldRw() const;
    bool QEnabled() const { return bEnabled; }
    void SetEnabled(bool);
    const hkpRigidBody *GetFixedhkpRigidBody() const;
    const hkArray<bhkEntityListener *, hkContainerHeapAllocator> &GetEntityListeners() { return pEntityListenerA; }
    static void InitSystem();
    static void QuitSystem();
    static void GarbageCollectHavokThreadMemory();
    static void GarbageCollectHavokMemory();
    operator ahkpWorld *();
    static bool RemoveObjects(NiAVObject *apObject, bool abRecurse, bool abForce);
    static bool SetMotion(NiAVObject *, hkpMotion::MotionType, bool, bool, bool);
    static bool Enable(NiAVObject *, bool, bool, bool);
    static bool Activate(NiAVObject *, bool, bool, bool);
    static bool IsActive(NiAVObject *, bool, bool);
    static bool EnableCollision(NiAVObject *, bool, bool, bool);
    static bool SetRestitution(NiAVObject *, float, bool, bool);
    static bool SetFriction(NiAVObject *, float, bool, bool);
    static bool SetDisabled(NiAVObject *, bool, bool, bool);
    static bhkMigrationWorld *Getbhk(const hkpWorld *apWorld);
    virtual unsigned int QCinfoSize() const { return 256; }
    virtual void Init(const hkSerializableCinfo &arInfo);
    static float QDeltaTime() { return fDeltaTime; }
    static float QBSInvDeltaTime() { return fBSInvDeltaTimeS; }
    bool QDebugDisplay() const;
    static void (*GetRecFunction(bhkMigrationWorldNS::OBJECTACTION aeAction))(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &);
protected:
    static void DoObjects(NiAVObject *apObject, bhkMigrationWorldNS::ObjectRecData &arData);
public:
    static bool DoObjects(NiAVObject *apObject, bhkMigrationWorldNS::ObjectRecData &arData, void (*apFunc)(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &));
    static void DoObjectRec(NiAVObject *apObject, bhkMigrationWorldNS::ObjectRecData &arData, void (*apFunc)(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &));
    static void RemoveObject(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &);
    static void NI2HKObject(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &);
    static void KillHavokOnObject(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &);
    static void FixedToKeyframedObject(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &);
    bool SaveSnapshot(const char *apFileName);
    static void SetInitGroupDuringAdd(bool);
    static bool QInitGroupDuringAdd();
    static void SetAddBipedWhenKeyframed(bool);
    static bool QAddBipedWhenKeyframed() { return bAddBipedWhenKeyframed; }
    static void SetDebrisMaxVelocity(float);
    static float QDebrisMaxVelocity() { return fDebrisMaxVelocity; }
    static void SetDebrisMinExtent(float);
    static float QDebrisMinExtent() { return fDebrisMinExtent; }
    static float QMaxPickTime();
    static void SetMaxPickTimeNormal(float);
    static float QMaxPickTimeNormal();
    static void SetMaxPickTimeVATS(float);
    static float QMaxPickTimeVATS();
    static void SetVatsReplay(bool);
    static bool QVatsReplay();
    static void ClearPickData();
    static void SetPickCountOverride(bool);
    static bool QPickCountOverride();
    static bool QPickTimeOverMax();
    static void SetEntityBatchRemoveRate(unsigned int);
    static void SetEntityBatcAddRate(unsigned int);
    void StartBatchingAdds();
    void StopBatchingAdds(bool abAllowPartial);
    void ProcessBatchAdds(bool abAllowPartial, bool abIgnoreFrameLimit);
    bool IsBatchingAdds() { return iBatchAdd > 0; }
    void StartBatchingRemovals();
    void StopBatchingRemovals(bool abAllowPartial);
    void ProcessBatchRemovals(bool abAllowPartial);
    bool IsBatchingRemovals() { return iBatchRemove > 0; }
    void RemoveBatchedEntities();
    void RemoveBatchedEntitiesPartial();
    void RemoveBatchedPhantoms();
    void RemoveBatchedActions();
    void RemoveBatchedConstraints();
    void AddBatchedEntities();
    void AddBatchedEntitiesPartial(bool, bool);
    void AddBatchedPhantoms();
    void AddBatchedActions();
    void AddBatchedConstraints();
    unsigned int GetEntityRemoveBatchCount();
    unsigned int GetEntityAddBatchCount();
    bhkMouseSpringAction *CreateMouseSpringAction(hkpRigidBody *apBody, const NiPoint3 &aToPoint, float afSpringDamping, float afElasticity, float afObjectDamping, float afMaxRelativeForce);
    static void ResetBatchProcessed();
    bool RemoveFromBatchAdd(hkpWorldObject &arWorldObject);
    void AddPhysicsStepListener(bhkIWorldStepListener &arListener);
    void UpdateCollisionFilter(bhkWorldObject &arObject);
    void LockForRead();
    void UnlockForRead();
    void LockForWrite();
    void UnlockForWrite();
protected:
    void AddEntities(hkpEntity **apEntityA, unsigned int auiNumEntities);
    bool RemoveFromBatchA(hkpPhantom &arPhantom);
    void ScaleSolverInfo();
    virtual void Link(bool abAttach);
    void CopyCinfo(bhkWorldCinfo &arInfo);
    void UpdateListeners(float afDelta);
    void UpdateActions(float afDelta);
    static bool SetCollisionGroup(bhkWorldObject *, bhkMigrationWorldNS::ObjectRecData &);
public:
    static const NiRTTI ms_RTTI;
    static const float fMinStepTimeSC;
    static unsigned int iCount;
    static float fTauRatio;
protected:
    static void (*pRecFunctionA[4])(bhkNiCollisionObject *, bhkMigrationWorldNS::ObjectRecData &);
    static float fBSDeltaTime;
    static float fBSInvDeltaTimeS;
    static float fDeltaTime;
    static float fStepTime;
    static float fPrevStepTime;
    static float fTimeRemainder;
    static float fDebrisMinExtent;
    static float fDebrisMaxVelocity;
    static float fMaxPickTime;
    static float fMaxPickTimeVATS;
    static float fCurrentPickTime;
    static unsigned int iEntityBatchRemoveRate;
    static unsigned int iEntityBatchAddRate;
    static unsigned int iCurrentPickCount;
    static bool bAllowDeactivationWhileWarmStarting;
    static bool bFindContactPointsOnAddS;
    static bool bPickCountOverride;
    static bool bFrameBatchProcessed;
    static bool bVatsReplay;
    static bool bInitGroupDuringAdd;
    static bool bAddBipedWhenKeyframed;
    hkpAction *pActionBatch[100];
    hkpConstraintInstance *pConstraintInstanceBatch[200];
    hkpEntity *pEntityRemoveBatch[3000];
    hkpEntity *pEntityBatch[3000];
    BSTArray<hkpPhantom *, BSTArrayHeapAllocator> PhantomAddBatchA;
    BSTArray<hkpPhantom *, BSTArrayHeapAllocator> PhantomRemoveBatchA;
    BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> StepListenerA;
    BSTArray<NiPointer<bhkAction>, BSTArrayHeapAllocator> ActionA;
    hkArray<bhkEntityListener *, hkContainerHeapAllocator> pEntityListenerA;
    BSReadWriteLock WorldLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkFixedBlockStreamAllocator *pStepLocalAlloc;
    bhkEntityListener *pAcousticSpaceListener;
    unsigned int iBatchAdd;
    unsigned int iBatchRemove;
    unsigned int iActionBatchCount;
    unsigned int iConstraintInstanceBatchCount;
    unsigned int iEntityRemoveBatchCount;
    unsigned int iEntityBatchCount;
    bool bEnabled;
    bool bDebugDisplay;
};
