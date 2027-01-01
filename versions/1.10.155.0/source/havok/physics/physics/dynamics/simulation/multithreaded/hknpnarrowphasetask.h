#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/hknpcollideshareddata.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkBlockStreamAllocator;
class hkStringBuf;
class hknpBodyQuality;
class hknpCollideTimers;
class hknpCollisionCacheManager;
class hknpInternalCollideSharedData;
class hknpLinkUniqueId;
class hknpMaterial;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hkContainerHeapAllocator;
struct hknpNarrowPhaseWriters;

class hknpNarrowPhaseData : public hknpInternalCollideSharedData {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<const hknpBodyQuality *> m_qualities;  // 0x70
    hkPadSpu<unsigned int> m_numQualities;  // 0x78
    hkPadSpu<const hknpMaterial *> m_materials;  // 0x80
    hkPadSpu<unsigned int> m_numMaterials;  // 0x88
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;  // 0x90
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;  // 0x98
    hkPadSpu<hknpSimulationContext *> m_simulationContext;  // 0xa0
};

class hknpNarrowPhaseTask : public hkTask {
public:
    enum InputType {
        NEW_PAIRS,
        EXISTING_PAIRS,
    };
    struct ExistingPairsSubTask {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        bool operator<(const hknpNarrowPhaseTask::ExistingPairsSubTask &) const;
        hkBlockStreamBase::Range m_crossGridJacobianRange;  // 0x0
        int m_relativeCost;  // 0x10
        hkHandle<unsigned char, 255, hknpLinkUniqueId> m_linkIndex;  // 0x14
        unsigned char m_cellIndex;  // 0x15
    };
    struct NewPairSubTask {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpCollisionCacheRange m_cacheRange;  // 0x0
        hknpCsContactJacRange m_jacobianRange;  // 0x10
        hkBlockStreamBase::LinkedRange m_commandRange;  // 0x60
    };
    struct ThreadOutput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ThreadOutput();
        void init(const hknpSimulationThreadContext &, hknpNarrowPhaseTask::InputType);
        void clear(const hknpSimulationThreadContext &, hknpNarrowPhaseTask::InputType);
        hknpCollisionCacheStream m_cacheStream;  // 0x0
        hknpCollisionCacheStream m_childCacheStream;  // 0x100
        hknpCollisionCacheStream m_inactiveCacheStream;  // 0x200
        hknpCollisionCacheStream m_inactiveChildCacheStream;  // 0x300
        hknpCollisionCacheStream m_crossGridCacheStream;  // 0x400
        hknpCollisionCacheStream m_crossGridChildCacheStream;  // 0x500
        hkBlockStream<unsigned char> m_crossGridJacobianStream;  // 0x600
        hkBool m_isInitialized;  // 0x700
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpNarrowPhaseTask(hknpNarrowPhaseTask::InputType);
    void init(hknpSimulationContext &, hknpSolverData *, hknpCollisionCacheManager &, bool);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    void createSubTasksForExistingPairs(hknpSimulationContext &, hknpCollisionCacheManager &);
    void processExistingPairsSubTask(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpSolverData *, unsigned int, hknpNarrowPhaseWriters &, hknpCollideTimers *);
    void processNewPairSubTask(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpSolverData *, unsigned int, hknpNarrowPhaseWriters &, hknpCollideTimers *);
public:
    hknpNarrowPhaseData m_sharedData;  // 0x10
    hknpNarrowPhaseTask::InputType m_inputType;  // 0xc0
    hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask, hkContainerHeapAllocator> m_existingPairsSubTasks;  // 0xc8
    hkArray<hknpNarrowPhaseTask::NewPairSubTask, hkContainerHeapAllocator> m_newPairSubTasks;  // 0xd8
    hkPadSpu<unsigned int> m_currentSubTaskIndex;  // 0xe8
    hkPadSpu<unsigned int *> m_currentSubTaskIndexPpu;  // 0xf0
    hkArray<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator> m_threadOutputs;  // 0xf8
    hkPadSpu<hknpSolverData *> m_solverData;  // 0x108
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamIn;  // 0x110
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamIn;  // 0x118
    unsigned char m_firstThread;  // 0x120
    hkBool m_runOnPpu;  // 0x121
    hkBool m_waitForCacheDeactivation;  // 0x122
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn;  // 0x128
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn2;  // 0x130
    hkPadSpu<hknpCollisionCacheStream *> m_cacheStreamIn2;  // 0x138
    hkPadSpu<hknpCollisionCacheStream *> m_childCacheStreamIn2;  // 0x140
    hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridOut;  // 0x148
    hknpGridEntries<hkBlockStreamBase::Range> m_inactiveCacheGridOut;  // 0x150
};
