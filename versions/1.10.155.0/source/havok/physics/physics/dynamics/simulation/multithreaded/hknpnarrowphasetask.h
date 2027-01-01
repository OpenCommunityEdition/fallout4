#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/collide/hknpcollideshareddata.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/hknptypes.h"

class hkBlockStreamAllocator;
class hkStringBuf;
class hknpBodyQuality;
class hknpCollideTimers;
class hknpCollisionCacheManager;
class hknpInternalCollideSharedData;
struct hknpLinkUniqueId;
class hknpMaterial;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hkContainerHeapAllocator;
struct hknpNarrowPhaseWriters;

class hknpNarrowPhaseData : public hknpInternalCollideSharedData {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpNarrowPhaseData);
    hkPadSpu<const hknpBodyQuality *> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<const hknpMaterial *> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hknpSimulationContext *> m_simulationContext;
};

class hknpNarrowPhaseTask : public hkTask {
public:
    enum InputType {
        NEW_PAIRS,
        EXISTING_PAIRS,
    };
    struct ExistingPairsSubTask {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ExistingPairsSubTask);
        bool operator<(const ExistingPairsSubTask &other) const { return m_relativeCost > other.m_relativeCost; }
        hkBlockStreamBase::Range m_crossGridJacobianRange;
        int m_relativeCost;
        hkHandle<unsigned char, 255, hknpLinkUniqueId> m_linkIndex;
        unsigned char m_cellIndex;
    };
    struct NewPairSubTask {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(NewPairSubTask);
        hknpCollisionCacheRange m_cacheRange;
        hknpCsContactJacRange m_jacobianRange;
        hkBlockStreamBase::LinkedRange m_commandRange;
    };
    struct ThreadOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ThreadOutput);
        ThreadOutput();
        void init(const hknpSimulationThreadContext &, InputType);
        void clear(const hknpSimulationThreadContext &, InputType);
        hknpCollisionCacheStream m_cacheStream;
        hknpCollisionCacheStream m_childCacheStream;
        hknpCollisionCacheStream m_inactiveCacheStream;
        hknpCollisionCacheStream m_inactiveChildCacheStream;
        hknpCollisionCacheStream m_crossGridCacheStream;
        hknpCollisionCacheStream m_crossGridChildCacheStream;
        hkBlockStream<unsigned char> m_crossGridJacobianStream;
        hkBool m_isInitialized;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpNarrowPhaseTask);
    hknpNarrowPhaseTask(InputType inputType) : m_inputType(inputType), m_runOnPpu(true) {}
    void init(hknpSimulationContext &, hknpSolverData *, hknpCollisionCacheManager &, bool);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    void createSubTasksForExistingPairs(hknpSimulationContext &, hknpCollisionCacheManager &);
    void processExistingPairsSubTask(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpSolverData *, unsigned int, hknpNarrowPhaseWriters &, hknpCollideTimers *);
    void processNewPairSubTask(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpSolverData *, unsigned int, hknpNarrowPhaseWriters &, hknpCollideTimers *);
public:
    hknpNarrowPhaseData m_sharedData;
    InputType m_inputType;
    hkArray<ExistingPairsSubTask, hkContainerHeapAllocator> m_existingPairsSubTasks;
    hkArray<NewPairSubTask, hkContainerHeapAllocator> m_newPairSubTasks;
    hkPadSpu<unsigned int> m_currentSubTaskIndex;
    hkPadSpu<unsigned int *> m_currentSubTaskIndexPpu;
    hkArray<ThreadOutput, hkContainerHeapAllocator> m_threadOutputs;
    hkPadSpu<hknpSolverData *> m_solverData;
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamIn;
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamIn;
    unsigned char m_firstThread;
    hkBool m_runOnPpu;
    hkBool m_waitForCacheDeactivation;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn2;
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamIn2;
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamIn2;
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridOut;
    hknpGridEntries<hkBlockStreamBase::Range> m_inactiveCacheGridOut;
};
