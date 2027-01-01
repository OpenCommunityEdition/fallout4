#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent3/machine/nn/hkpagentnntrack.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

class hkBool;
class hkClass;
class hkUnionFind;
class hkpAction;
class hkpConstraintInstance;
class hkpEntity;
class hkpWorld;

class hkpSimulationIsland : public hkpConstraintOwner {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpSimulationIsland);
    const hkArray<hkpEntity *, hkContainerHeapAllocator> &getEntities() const { return m_entities; }
    const hkArray<hkpAction *, hkContainerHeapAllocator> &getActions() const { return m_actions; }
    hkBool wasActiveLastFrame() const;
    hkBool isFixed() const { return hkBool(m_storageIndex == 0xFFFF); }
    hkpWorld *getWorld() { return m_world; }
    int getMemUsageForIntegration();
    virtual const hkClass *getClassType() const;
protected:
    bool isFullyConnected(hkUnionFind &);
public:
    bool isFullyConnected();
protected:
    hkpSimulationIsland(hkpWorld *);
    virtual ~hkpSimulationIsland();
    void internalAddEntity(hkpEntity *);
    void internalRemoveEntity(hkpEntity *);
    virtual void addConstraintToCriticalLockedIsland(hkpConstraintInstance *);
    virtual void removeConstraintFromCriticalLockedIsland(hkpConstraintInstance *);
    virtual void addCallbackRequest(hkpConstraintInstance *, int);
    void addAction(hkpAction *);
    void removeAction(hkpAction *);
public:
    int getStorageIndex() { return m_storageIndex; }
    void markForWrite();
    void unmarkForWrite() {}
    void isValid();
    void mergeConstraintInfo(hkpSimulationIsland &);
    void markAllEntitiesReadOnly() const;
    void unmarkAllEntitiesReadOnly() const;
    hkMultiThreadCheck &getMultiThreadCheck() const;
    hkpAgentNnTrack *getAgentNnTrack(hkpAgentNnTrackType);
    hkpWorld *m_world;
    int m_numConstraints;
    unsigned short m_storageIndex;
    unsigned short m_dirtyListIndex;
    unsigned char m_splitCheckFrameCounter;
    bool m_splitCheckRequested : 2;
    bool m_isSparse : 2;
    bool m_actionListCleanupNeeded : 2;
    bool m_allowIslandLocking : 2;
    bool m_isInActiveIslandsArray : 2;
    bool m_activeMark : 2;
    bool m_tryToIncreaseIslandSizeMark : 2;
    bool m_inIntegrateJob : 2;
protected:
    hkMultiThreadCheck m_multiThreadCheck;
public:
    float m_timeSinceLastHighFrequencyCheck;
    float m_timeSinceLastLowFrequencyCheck;
    hkArray<hkpAction *, hkContainerHeapAllocator> m_actions;
    float m_timeOfDeactivation;
    hkInplaceArray<hkpEntity *, 1, hkContainerHeapAllocator> m_entities;
    hkpAgentNnTrack m_midphaseAgentTrack;
    hkpAgentNnTrack m_narrowphaseAgentTrack;
};
