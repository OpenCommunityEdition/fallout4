#include <xmmintrin.h>
#include "bscore/bsautolock.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bhkworld.local.h"
#include "bshavok/hclbsclothparameterizedwindaction.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"

namespace BSRandom { unsigned int UnsignedInt(unsigned int); }
extern hkMemorySystem *pmemSysS;
extern const float fBS2HkScaleSC;
namespace bhkUtilFunctions { NiAVObject *GetAVObjectFromBodyID(const hknpBSWorld &, hknpBodyId); }

SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);
SettingT<INISettingCollection> bEnableThreadSafetyChecks("bEnableThreadSafetyChecks:HAVOK", false);

namespace {

SettingT<INISettingCollection> bDebugMultithreaded("bDebugMultithreaded:HAVOK", false);
SettingT<INISettingCollection> bUseWorldLockS("bUseWorldLock:HAVOK", true);
SettingT<INISettingCollection> bEnableContactCaching("bEnableContactCaching:HAVOK", true);

void onBodyBufferFullSignal(hknpWorld *apHknpWorld, hknpBodyManager *apHknpBodyManager) {
    apHknpBodyManager->relocateBodyBuffer(0, apHknpBodyManager->getNumAllocatedBodies() + 0x1000);
}

void onMotionBufferFullSignal(hknpWorld *apHknpWorld, hknpMotionManager *apHknpMotionManager) {
    apHknpMotionManager->relocateMotionBuffer(0, apHknpMotionManager->getNumAllocatedMotions() + 0x1000);
}

void onConstarintBufferFullSignal(hknpWorld *apHknpWorld, hknpConstraintManager *apHknpConstraintManager) {
    apHknpConstraintManager->relocateConstraintBuffer(0, apHknpConstraintManager->getNumAllocatedConstraints() + 0x1000);
}

bhkTaskSchedule::~bhkTaskSchedule() {}

unsigned int bhkTaskSchedule::QTotalRuns() const {
    return TotalRuns;
}

BSCriticalSection bhkTaskSchedule::TaskArrayLock;

void ProcessTaskScheduleFn(void *apData) {
    static_cast<bhkTaskSchedule *>(apData)->Process();
}

}  // namespace

namespace BSClothJobs {

SettingT<INISettingCollection> uNumSimSettleSteps("uNumSimSettleSteps:Cloth", 10u);

}  // namespace BSClothJobs

SettingT<INISettingCollection> bhkWorld::bFindContactPointsOnAddS("bFindContactPointsOnAdd:HAVOK", false);
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);

hclBSClothParameterizedWindAction *bhkWorld::GetRandomWindActionFromPool() {
    return WindActionPoolA[BSRandom::UnsignedInt(uiactionPoolSize)];
}

void bhkSystemFree(void *p) {
    MemoryManager::Instance().DeallocateAligned(p);
}

void bhkWorld::GarbageCollectHavokMemory() {
    if (pmemSysS && hkMemoryRouter::getInstancePtr())
        pmemSysS->garbageCollect();
}

void bhkWorld::ClearPickData() {
    iCurrentPickCount = 0;
    fCurrentPickTime = 0.0f;
}

void bhkWorld::SetPickCountOverride(bool abVal) {
    bPickCountOverride = abVal;
}

void bhkWorld::FinishClothStep() {
    if (spClothWorld)
        spClothWorld->firePostSimulateCallback(0.016f);
}

void bhkWorld::SetGlobalWindActivated(bool bActivated) {
    if (bActivated != bGlobalWindActivated) {
        bGlobalWindActivated = bActivated;
        unsigned int uiUiactionPoolSize = uiactionPoolSize;
        for (unsigned int i = 0; i < uiUiactionPoolSize; ++i) {
            unsigned int uiValue = uiUiactionPoolSize;
            if (WindActionPoolA[i]) {
                WindActionPoolA[i]->setActive(bActivated);
                uiValue = uiactionPoolSize;
            }
            uiUiactionPoolSize = uiValue;
        }
    }
}

void bhkWorld::SetOrigin(const NiPoint3 &arOrigin) {
    hkVector4f kVector4f;
    kVector4f.m_quad.m128_f32[0] = fBS2HkScaleSC * arOrigin.x;
    kVector4f.m_quad.m128_f32[1] = fBS2HkScaleSC * arOrigin.y;
    kVector4f.m_quad.m128_f32[2] = fBS2HkScaleSC * arOrigin.z;
    kVector4f.m_quad.m128_f32[3] = 0.0f;
    SethkOrigin(kVector4f);
}

NiAVObject *bhkPickData::GetNiAVObject() const {
    if (npResult.m_hitResult.val() != 0 && spCastWorld)
        return bhkUtilFunctions::GetAVObjectFromBodyID(*spCastWorld, npResult.m_hitBodyInfo.m_bodyId);
    return 0;
}

hknpBodyId bhkPickData::QBodyId() const {
    return hknpBodyId(static_cast<hknpBodyId::Preset>(npResult.m_hitBodyInfo.m_bodyId.value()));
}

void bhkPickData::SortAllCollectorHits() {
    if (eCollectorType == ALL_HIT)
        static_cast<hknpAllHitsCollector *>(pnpCollector)->sortHits();
}

int bhkPickData::GetAllCollectorRayHitSize() const {
    if (eCollectorType == ALL_HIT)
        return pnpCollector->getNumHits();
    return 0;
}

void bhkPickData::AddAllCollectorRayHit(const hknpCollisionResult &hit) {
    if (eCollectorType == ALL_HIT && pnpCollector)
        pnpCollector->addHit(hit);
}

void bhkWorld::DoObjects(NiAVObject *apObject, bhkWorldNS::ObjectRecData &arData) {
    if (pRecFunctionA[arData.eAction])
        DoObjectRec(apObject, arData, pRecFunctionA[arData.eAction]);
}

void bhkWorld::RemoveObject(bhkNPCollisionObject *apNPCollisionObject, bhkWorldNS::ObjectRecData &arObjectRecData) {
    if (apNPCollisionObject) {
        apNPCollisionObject->SetSyncOnUpdate(true);
        apNPCollisionObject->RemoveFromWorld();
    }
}

void bhkWorld::NI2HKObject(bhkNPCollisionObject *apNPCollisionObject, bhkWorldNS::ObjectRecData &arObjectRecData) {
    apNPCollisionObject->SetReset(true);
}

void bhkWorld::EnableObject(bhkNPCollisionObject *apNPCollisionObject, bhkWorldNS::ObjectRecData &arObjectRecData) {}

void bhkWorld::DismemberedLimbObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
    apCollision->SetDismemberdLimb(arData.uDataA[0].i != 0);
}

void bhkWorld::SetMotionOnObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
    apCollision->SetMotionType(static_cast<hknpMotionPropertiesId::Preset>(arData.uDataA[0].i));
}

void bhkWorld::QActiveObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
    if (apCollision->IsActive()) {
        ++arData.uDataA[0].i;
        arData.bRecurse = false;
    }
}

void bhkWorld::SetBodyAdditionMode(hknpWorld::AdditionMode aeAdditionMode) {
    eAdditionMode = aeAdditionMode;
}

void hknpBSWorld::addConstraintBodyMapEntry(hknpWorld *apHknpWorld, const hknpConstraintCinfo *apHknpConstraintCinfo,
                                            hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> aHandle) {
    ConstrainedBodyFromBody.insert(apHknpConstraintCinfo->m_bodyA.value(), apHknpConstraintCinfo->m_bodyB.value());
    ConstrainedBodyFromBody.insert(apHknpConstraintCinfo->m_bodyB.value(), apHknpConstraintCinfo->m_bodyA.value());
}

namespace DeferredPhysicsWorld {

void hknpBSScaleConvexShapeCommand::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {}

BSSpinLock ThreadRegisterationLock;

}  // namespace DeferredPhysicsWorld

void hknpBSWorld::applyBodyLinearImpulse(hknpBodyId bodyId, const hkVector4f &linearImpulse) {
    hknpWorld::applyBodyLinearImpulse(bodyId, linearImpulse);
    deferActivationForPendingBody(bodyId);
}

void hknpBSWorld::applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f &angularImpulse) {
    hknpWorld::applyBodyAngularImpulse(bodyId, angularImpulse);
    deferActivationForPendingBody(bodyId);
}

void hknpBSWorld::applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f &impulse, const hkVector4f &position) {
    hknpWorld::applyBodyImpulseAt(bodyId, impulse, position);
    deferActivationForPendingBody(bodyId);
}

void hknpBSWorld::setBodyCollisionFilterInfo(hknpBodyId bodyId, unsigned int collisionFilterInfo,
                                             hknpWorld::RebuildCachesMode cacheBehavior) {
    hknpWorld::setBodyCollisionFilterInfo(bodyId, collisionFilterInfo, cacheBehavior);
}

hknpMotionId hknpBSWorld::createMotion(const hknpMotionCinfo &motionCinfo) {
    return hknpWorld::createMotion(motionCinfo);
}

void hknpBSWorld::setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, hknpWorld::RebuildCachesMode cacheBehavior) {
    hknpWorld::setBodyMotion(bodyId, motionId, cacheBehavior);
}

void hknpBSWorld::setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity) {
    hknpWorld::setBodyMass(bodyId, massOrNegativeDensity);
}

void hknpBSWorld::attachBodies(hknpBodyId targetBodyId, const hknpBodyId *bodyIds, int numIds,
                               hknpWorld::UpdateMassPropertiesMode updateMassProperties) {
    hknpWorld::attachBodies(targetBodyId, bodyIds, numIds, updateMassProperties);
}

void hknpBSWorld::detachBodies(const hknpBodyId *bodyIds, int numIds, hknpWorld::UpdateMassPropertiesMode updateMassProperties) {
    hknpWorld::detachBodies(bodyIds, numIds, updateMassProperties);
}

void hknpBSWorld::rebuildBodyCollisionCaches(hknpBodyId bodyId) {
    hknpWorld::rebuildBodyCollisionCaches(bodyId);
}

hknpActionManager *hknpBSWorld::getActionManager() {
    return hknpWorld::getActionManager();
}

void hclBSWorld::RemoveClothInstances(const BSTArray<hkRefPtr<hclClothInstance>> &arClothInstanceA) {
    BSReadWriteLock *lockContext = &WorldLock;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> worldWriteLock(*lockContext);
    for (const hkRefPtr<hclClothInstance> &cursor : arClothInstanceA) {
        hclClothInstance *pcloth = cursor.val();
        int i = -1;
        for (int scan = 0; scan < m_clothInstances.getSize(); ++scan) {
            if (m_clothInstances[scan] == pcloth) {
                i = scan;
                break;
            }
        }
        if (i != -1)
            removeClothInstance(pcloth);
    }
    if (lockContext)
        ;
}
