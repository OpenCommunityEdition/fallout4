#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkpbroadphaselistener.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/simulation/continuous/hkpcontinuoussimulation.h"

class hkThreadPool;
class hkpEntity;
class hkpPostCollideJob;
class hkpSimulation;
class hkpTypedBroadPhaseHandlePair;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkpAgentNnEntry;
struct hkpIslandsAgentEntriesInfo;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
template <class T, class U, class V> class hkPointerMap;

class hkpMultiThreadedSimulation : public hkpContinuousSimulation {
public:
    class MtEntityEntityBroadPhaseListener : public hkpBroadPhaseListener {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MtEntityEntityBroadPhaseListener);
        MtEntityEntityBroadPhaseListener();
        virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair &);
        virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair &);
        hkpMultiThreadedSimulation *m_simulation;
    };
    class MtPhantomBroadPhaseListener : public hkpBroadPhaseListener {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MtPhantomBroadPhaseListener);
        MtPhantomBroadPhaseListener();
        virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair &);
        virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair &);
        hkCriticalSection *m_criticalSection;
    };
    class MtBroadPhaseBorderListener : public hkpBroadPhaseListener {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MtBroadPhaseBorderListener);
        MtBroadPhaseBorderListener();
        virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair &);
        virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair &);
        hkCriticalSection *m_criticalSection;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpMultiThreadedSimulation);
    hkpMultiThreadedSimulation(hkpWorld *);
    virtual ~hkpMultiThreadedSimulation();
    static hkpSimulation *create(hkpWorld *);
    virtual void assertThereIsNoCollisionInformationForEntities(hkpEntity **, int, hkpWorld *);
    virtual void assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry *);
    virtual hkpStepResult stepBeginSt(hkJobQueue *, float);
    virtual hkpStepResult finishMtStep(hkJobQueue *, hkThreadPool *);
    virtual void getMultithreadConfig(hkpMultithreadConfig &);
    virtual void setMultithreadConfig(const hkpMultithreadConfig &, hkJobQueue *);
    static hkJobQueue::JobStatus processNextJob(hkJobQueue &, hkJobQueue::JobQueueEntry &);
    void processAgentNnEntries(hkpAgentNnEntry **, int, const hkpProcessCollisionInput &, hkpIslandsAgentEntriesInfo &, hkpContinuousSimulation::CollisionQualityOverride);
    void processAgentNnEntriesFromMultipleIslands(hkpAgentNnEntry **, int, hkpIslandsAgentEntriesInfo *, int, const hkpProcessCollisionInput &, hkpContinuousSimulation::CollisionQualityOverride);
    void processAgentNnEntries_oneInfo(hkpAgentNnEntry **, const hkpProcessCollisionInput &, hkpIslandsAgentEntriesInfo &, hkpContinuousSimulation::CollisionQualityOverride, hkpPostCollideJob *);
    void addToiEventWithCriticalSectionLock(const hkpProcessCollisionOutput &, const hkpAgentNnEntry &, hkCriticalSection *);
protected:
    virtual void collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(hkpEntity **, int, const hkpProcessCollisionInput &, hkPointerMap<unsigned int, hkpEntity *, hkContainerHeapAllocator> &);
    virtual void collideEntitiesNeedingPsiCollisionDetectionNarrowPhase_toiOnly(const hkpProcessCollisionInput &, hkPointerMap<unsigned int, hkpEntity *, hkContainerHeapAllocator> &);
public:
    MtEntityEntityBroadPhaseListener m_entityEntityBroadPhaseListener;
    MtPhantomBroadPhaseListener m_phantomBroadPhaseListener;
    MtBroadPhaseBorderListener m_broadPhaseBorderListener;
    hkBool m_crossIslandPairsCollectingActive;
    hkArray<hkpTypedBroadPhaseHandlePair, hkContainerHeapAllocator> m_addedCrossIslandPairs;
    hkCriticalSection m_addCrossIslandPairCriticalSection;
    hkArray<hkpTypedBroadPhaseHandlePair, hkContainerHeapAllocator> m_removedCrossIslandPairs;
    hkCriticalSection m_removeCrossIslandPairCriticalSection;
    hkpMultithreadConfig m_multithreadConfig;
    int m_numActiveIslandsAtBeginningOfStep;
    int m_numInactiveIslandsAtBeginningOfStep;
    hkJobQueue *m_jobQueueHandleForToiSolve;
    __declspec(align(64)) hkCriticalSection m_toiQueueCriticalSection;
    __declspec(align(64)) hkCriticalSection m_phantomCriticalSection;
};
