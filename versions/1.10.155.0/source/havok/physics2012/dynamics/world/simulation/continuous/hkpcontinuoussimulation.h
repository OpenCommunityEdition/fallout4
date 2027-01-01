#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/simulation/hkpsimulation.h"

class hkStepInfo;
class hkpBroadPhaseHandlePair;
class hkpEntity;
class hkpSimulationIsland;
class hkpToiResourceMgr;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkpAgentNnEntry;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
struct hkpToiEvent;
template <class T> class hkFixedArray;

class hkpContinuousSimulation : public hkpSimulation {
public:
    enum CollisionQualityOverride {
        PROCESS_NORMALLY,
        DISABLE_TOIS,
        DISABLE_TOIS_AND_EXPAND_MANIFOLD,
    };
protected:
    virtual void collideEntitiesOfOneIslandNarrowPhaseContinuous_toiOnly(hkpEntity **, int, const hkpProcessCollisionInput &, hkPointerMap<unsigned int, hkpEntity *, hkContainerHeapAllocator> &);
    virtual void collideEntitiesNeedingPsiCollisionDetectionNarrowPhase_toiOnly(const hkpProcessCollisionInput &, hkPointerMap<unsigned int, hkpEntity *, hkContainerHeapAllocator> &);
    virtual void simulateToi(hkpWorld *, hkpToiEvent &, float, float);
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpContinuousSimulation);
    hkpContinuousSimulation(hkpWorld *);
    virtual ~hkpContinuousSimulation();
    static hkpSimulation *create(hkpWorld *);
    virtual hkpStepResult advanceTime();
    virtual void reintegrateAndRecollideEntities(hkpEntity **, int, hkpWorld *, int);
    virtual void warpTime(float);
    virtual void resetCollisionInformationForEntities(hkpEntity **, int, hkpWorld *, hkpSimulation::ResetCollisionInformation);
    virtual void assertThereIsNoCollisionInformationForEntities(hkpEntity **, int, hkpWorld *);
    virtual void removeCollisionInformationForAgent(hkpAgentNnEntry *);
    virtual void assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry *);
    void collideEntitiesBroadPhaseContinuous(hkpEntity **, int, hkpWorld *, signed char *);
    void collideEntitiesBroadPhaseContinuousFindPairs(hkpEntity **, int, hkpWorld *, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    void collideIslandNarrowPhaseContinuous(hkpSimulationIsland *, const hkpProcessCollisionInput &);
    void collideEntitiesNarrowPhaseContinuous(hkpEntity **, int, const hkpProcessCollisionInput &);
protected:
    void processAgentCollideContinuous(hkpAgentNnEntry *, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void collideInternal(const hkStepInfo &);
    hkpStepResult advanceTimeInternal();
public:
    void addToiEvent(const hkpProcessCollisionOutput &, const hkpAgentNnEntry &);
protected:
    void removeToiEventsOfEntities(hkpEntity **, int);
    void removeToiEventsOfEntity(hkpEntity *);
    void fireToiEventRemoved(hkpToiEvent &);
    hkpStepResult handleAllToisTill(float);
    void collideEntitiesOfOneIslandContinuous_toiOnly(hkpEntity **, int, hkpWorld *, const hkpProcessCollisionInput &, hkPointerMap<unsigned int, hkpEntity *, hkContainerHeapAllocator> &);
    void deleteToiEventsForActiveEntitiesInIsland(const hkpSimulationIsland *, const hkFixedArray<unsigned char> &, hkArray<hkpToiEvent, hkContainerHeapAllocator> &);
public:
    void waitForSolverExport(signed char *);
    void removeAndAddPairs(hkpWorld *, hkpEntity **, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
protected:
    void handleSimpleToi(hkpWorld *, hkpToiEvent &, float, float);
public:
    void processAgentNnEntries(hkpAgentNnEntry *const *, int, const hkpProcessCollisionInput &, hkpSimulationIsland *, CollisionQualityOverride);
    hkArray<hkpToiEvent, hkContainerHeapAllocator> m_toiEvents;
    hkPointerMap<unsigned int, hkpEntity *, hkContainerHeapAllocator> m_entitiesNeedingPsiCollisionDetection;
    hkpToiResourceMgr *m_toiResourceMgr;
    int m_toiCounter;
};
