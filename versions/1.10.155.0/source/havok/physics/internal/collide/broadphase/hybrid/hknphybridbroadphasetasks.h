#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktaskgraph.h"

class hknpBody;
class hknpBodyManager;
class hknpHBPFinishUpdateTask;
class hknpHBPTreeVsTreeTask;
class hknpHBPUpdateDirtyBodiesTask;
class hknpHBPUpdateTreeTask;
class hknpHybridBroadPhase;
class hknpSimulationContext;
class hknpWorld;
struct hkAabb16;
struct hknpBodyIdPair;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkBlockStream;

class hknpHybridBroadPhaseTaskContext {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpHybridBroadPhaseTaskContext);
    hknpHybridBroadPhaseTaskContext();
    ~hknpHybridBroadPhaseTaskContext();
    hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld *world, hknpSimulationContext *simulationContext, hkBlockStream<hknpBodyIdPair> *newPairsStream, hkTaskGraph *taskGraphOut);
    hknpSimulationContext *m_simulationContext;
    hknpHybridBroadPhase *m_broadPhase;
    hknpBody *m_bodies;
    const hkAabb16 *m_previousAabbs;
    hknpBodyManager *m_bodyManager;
    hknpHBPUpdateDirtyBodiesTask *m_updateDirtyBodiesTask;
    hknpHBPUpdateTreeTask *m_updateTreeTaskPool[8];
    hknpHBPTreeVsTreeTask *m_treeVsTreeTaskPool[16];
    hknpHBPFinishUpdateTask *m_finishUpdateTask;
    hkBlockStream<hknpBodyIdPair> *m_newPairsStream;
};
