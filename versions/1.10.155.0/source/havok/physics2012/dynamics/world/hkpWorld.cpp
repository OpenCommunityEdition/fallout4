#include <windows.h>
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphase.h"
#include "havok/physics2012/dynamics/action/hkpactionlistener.h"
#include "havok/physics2012/dynamics/collide/contactlistener/hkpcontactlistener.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpcontactimpulselimitbreachedlistener.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/entity/hkpentitylistener.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"
#include "havok/physics2012/dynamics/world/broadphaseborder/hkpbroadphaseborder.h"
#include "havok/physics2012/dynamics/world/hkpsimulationisland.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/listener/hkpislandactivationlistener.h"
#include "havok/physics2012/dynamics/world/listener/hkpislandpostcollidelistener.h"
#include "havok/physics2012/dynamics/world/listener/hkpislandpostintegratelistener.h"
#include "havok/physics2012/dynamics/world/listener/hkpworlddeletionlistener.h"
#include "havok/physics2012/dynamics/world/listener/hkpworldpostcollidelistener.h"
#include "havok/physics2012/dynamics/world/listener/hkpworldpostintegratelistener.h"
#include "havok/physics2012/dynamics/world/listener/hkpworldpostsimulationlistener.h"
#include "havok/physics2012/dynamics/world/memory/hkpworldmemoryavailablewatchdog.h"
#include "havok/physics2012/dynamics/world/simulation/hkpsimulation.h"
#include "havok/physics2012/dynamics/world/util/hkpbodyoperation.h"
#include "havok/physics2012/dynamics/world/util/hkpworldmemoryutil.h"
#include "havok/physics2012/dynamics/world/util/hkpworldoperationqueue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/hkpconstraintlistener.h"
#include "havok/source/physics2012/dynamics/phantom/hkpphantomlistener.h"
#include "havok/source/physics2012/dynamics/world/hkpworld.h"

hkpMultithreadConfig::hkpMultithreadConfig() :
    m_maxNumConstraintsSolvedSingleThreaded(70) {
}

hkpConstraintInstance *hkpWorld::createAndAddConstraintInstance(hkpRigidBody *apRigidBody, hkpRigidBody *apRigidBody2,
                                                                hkpConstraintData *apConstraintData) {
    hkpConstraintInstance *pConstraintInstance = new hkpConstraintInstance(apRigidBody, apRigidBody2, apConstraintData,
        hkpConstraintInstance::PRIORITY_PSI);
    pConstraintInstance->m_userData = apConstraintData->m_userData;
    addConstraint(pConstraintInstance);
    return pConstraintInstance;
}

void hkpWorld::setGravity(const hkVector4f &arVector4f) {
    m_gravity = arVector4f;
}

void hkpWorld::addActionListener(hkpActionListener *apActionListener) {
    m_actionListeners.pushBack(apActionListener);
}

void hkpWorld::addConstraintListener(hkpConstraintListener *apConstraintListener) {
    m_constraintListeners.pushBack(apConstraintListener);
}

void hkpWorld::addEntityListener(hkpEntityListener *apEntityListener) {
    m_entityListeners.pushBack(apEntityListener);
}

void hkpWorld::addPhantomListener(hkpPhantomListener *apPhantomListener) {
    m_phantomListeners.pushBack(apPhantomListener);
}

void hkpWorld::addIslandActivationListener(hkpIslandActivationListener *apIslandActivationListener) {
    m_islandActivationListeners.pushBack(apIslandActivationListener);
}

void hkpWorld::addWorldPostCollideListener(hkpWorldPostCollideListener *apWorldPostCollideListener) {
    m_worldPostCollideListeners.pushBack(apWorldPostCollideListener);
}

void hkpWorld::addWorldPostSimulationListener(hkpWorldPostSimulationListener *apWorldPostSimulationListener) {
    m_worldPostSimulationListeners.pushBack(apWorldPostSimulationListener);
}

void hkpWorld::addWorldPostIntegrateListener(hkpWorldPostIntegrateListener *apWorldPostIntegrateListener) {
    m_worldPostIntegrateListeners.pushBack(apWorldPostIntegrateListener);
}

void hkpWorld::addIslandPostCollideListener(hkpIslandPostCollideListener *apIslandPostCollideListener) {
    m_islandPostCollideListeners.pushBack(apIslandPostCollideListener);
}

void hkpWorld::addIslandPostIntegrateListener(hkpIslandPostIntegrateListener *apIslandPostIntegrateListener) {
    m_islandPostIntegrateListeners.pushBack(apIslandPostIntegrateListener);
}

void hkpWorld::addContactListener(hkpContactListener *apContactListener) {
    m_contactListeners.pushBack(apContactListener);
}

void hkpWorld::addWorldDeletionListener(hkpWorldDeletionListener *apWorldDeletionListener) {
    m_worldDeletionListeners.pushBack(apWorldDeletionListener);
}

void hkpWorld::addContactImpulseLimitBreachedListener(hkpContactImpulseLimitBreachedListener *apContactImpulseLimitBreachedListener) {
    m_contactImpulseLimitBreachedListeners.pushBack(apContactImpulseLimitBreachedListener);
}

hkpStepResult hkpWorld::stepDeltaTime(float afValue) {
    lock();
    hkpWorldMemoryUtil::watchHeapMemory(this);
    hkpStepResult eStepDeltaTime = m_simulation->stepDeltaTime(afValue);
    if (m_broadPhase->getType() == hkpBroadPhase::BROADPHASE_TREE_16BIT)
        hkpBroadPhase::s_updateTreeBroadPhaseFunction(m_broadPhase, afValue);
    else if (m_broadPhase->getType() == hkpBroadPhase::BROADPHASE_TREE_32BIT)
        hkpBroadPhase::s_updateTreeBroadPhaseFunction32(m_broadPhase, afValue);
    unlock();
    return eStepDeltaTime;
}

hkpStepResult hkpWorld::integrate(float afValue) {
    lock();
    hkpStepResult eIntegrate = m_simulation->integrate(afValue);
    unlock();
    return eIntegrate;
}

hkpStepResult hkpWorld::collide() {
    lock();
    hkpStepResult eCollide = m_simulation->collide();
    unlock();
    return eCollide;
}

hkpStepResult hkpWorld::advanceTime() {
    lock();
    hkpStepResult eAdvanceTime = m_simulation->advanceTime();
    unlock();
    return eAdvanceTime;
}

void hkpWorld::setFrameTimeMarker(float afValue) {
    m_simulation->setFrameTimeMarker(afValue);
}

bool hkpWorld::isSimulationAtMarker() const {
    return m_simulation->isSimulationAtMarker();
}

bool hkpWorld::isSimulationAtPsi() const {
    return m_simulation->isSimulationAtPsi();
}

hkpStepResult hkpWorld::stepMultithreaded(hkJobQueue *apJobQueue, hkThreadPool *apThreadPool, float afValue) {
    hkpStepResult eInitMtStep = initMtStep(apJobQueue, afValue);
    if (eInitMtStep == HK_STEP_RESULT_SUCCESS) {
        apThreadPool->processJobQueue(apJobQueue, HK_JOB_TYPE_MAX);
        apJobQueue->processAllJobs(true);
        apThreadPool->waitForCompletion();
        return finishMtStep(apJobQueue, apThreadPool);
    }
    return eInitMtStep;
}

hkpStepResult hkpWorld::initMtStep(hkJobQueue *apJobQueue, float afValue) {
    if (m_memoryWatchDog) {
        lock();
        hkpWorldMemoryUtil::watchHeapMemory(this);
        unlock();
    }
    return m_simulation->stepBeginSt(apJobQueue, afValue);
}

void hkpWorld::getMultithreadConfig(hkpMultithreadConfig &arMultithreadConfig) {
    m_simulation->getMultithreadConfig(arMultithreadConfig);
}

void hkpWorld::setMultithreadConfig(const hkpMultithreadConfig &arMultithreadConfig, hkJobQueue *apJobQueue) {
    m_simulation->setMultithreadConfig(arMultithreadConfig, apJobQueue);
}

void hkpWorld::checkDeterminismOfIslandBroadPhase(const hkpSimulationIsland *apSimulationIsland) {}

void hkpWorld::checkDeterminism() {}

hkWorldMemoryAvailableWatchDog *hkpWorld::getMemoryWatchDog() const {
    return m_memoryWatchDog;
}

void hkpWorld::setMemoryWatchDog(hkWorldMemoryAvailableWatchDog *apWorldMemoryAvailableWatchDog) {
    m_memoryWatchDog = apWorldMemoryAvailableWatchDog;
}

void hkpWorld::checkAccessGetActiveSimulationIslands() const {}

void hkpWorld::setBroadPhaseBorder(hkpBroadPhaseBorder *apBroadPhaseBorder) {
    if (m_broadPhaseBorder) {
        m_broadPhaseBorder->deactivate();
        m_broadPhaseBorder->removeReference();
    }
    m_broadPhaseBorder = apBroadPhaseBorder;
    if (apBroadPhaseBorder)
        apBroadPhaseBorder->addReference();
}

hkpBroadPhaseBorder *hkpWorld::getBroadPhaseBorder() const {
    return m_broadPhaseBorder;
}

void hkpWorld::internal_executePendingOperations() {
    m_pendingOperationsCount = 0;
    m_pendingOperations->executeAllPending();
}

void hkpWorld::internal_executePendingBodyOperations() {
    m_pendingBodyOperationsCount = 0;
    m_pendingOperations->executeAllPendingBodyOperations();
}

void hkpWorld::queueOperation(const hkWorldOperation::BaseOperation &arBaseOperation) {
    m_pendingOperations->queueOperation(arBaseOperation);
}

void hkpWorld::addBodyOperation(hkpRigidBody *apRigidBody, hkpBodyOperation *apBodyOperation, int aiValue, int aiValue2) {
    m_pendingOperations->queueBodyOperation(apRigidBody, apBodyOperation, aiValue, static_cast<hkpBodyOperation::ExecutionState>(aiValue2));
}

void hkpWorld::lock() {
    hkReferencedObject::lockAll();
    ++m_isLocked;
}

void hkpWorld::unlock() {
    --m_isLocked;
    hkReferencedObject::unlockAll();
}

void hkpWorld::lockReadOnly() {}

void hkpWorld::unlockReadOnly() {}

bool hkpWorld::checkUnmarked() {
    return true;
}

void hkpWorld::lockIslandForConstraintUpdate(hkpSimulationIsland *apSimulationIsland) {
    if (m_modifyConstraintCriticalSection)
        EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_modifyConstraintCriticalSection));
}

void hkpWorld::lockForIslandSplit(hkpSimulationIsland *apSimulationIsland) {
    if (m_modifyConstraintCriticalSection)
        EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_modifyConstraintCriticalSection));
}

void hkpWorld::unlockIslandForConstraintUpdate(hkpSimulationIsland *apSimulationIsland) {
    if (m_modifyConstraintCriticalSection)
        LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_modifyConstraintCriticalSection));
}

void hkpWorld::unlockForIslandSplit(hkpSimulationIsland *apSimulationIsland) {
    if (m_modifyConstraintCriticalSection)
        LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_modifyConstraintCriticalSection));
}

hkpWorld::MtAccessChecking hkpWorld::getMultithreadedAccessChecking() const {
    if ((m_multiThreadCheck.m_markCount & 0x8000) == 0 && hkMultiThreadCheck::m_criticalSection)
        return MT_ACCESS_CHECKING_ENABLED;
    return MT_ACCESS_CHECKING_DISABLED;
}
