#pragma once
#include "havok/source/common/base/thread/task/hktaskgraph.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpHybridBroadPhaseTaskContext();
    ~hknpHybridBroadPhaseTaskContext();
    hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld * world, hknpSimulationContext * simulationContext, hkBlockStream<hknpBodyIdPair> * newPairsStream, hkTaskGraph * taskGraphOut);
    hknpSimulationContext * m_simulationContext;  // 0x0
    hknpHybridBroadPhase * m_broadPhase;  // 0x8
    hknpBody * m_bodies;  // 0x10
    const hkAabb16 * m_previousAabbs;  // 0x18
    hknpBodyManager * m_bodyManager;  // 0x20
    hknpHBPUpdateDirtyBodiesTask * m_updateDirtyBodiesTask;  // 0x28
    hknpHBPUpdateTreeTask * m_updateTreeTaskPool[8];  // 0x30
    hknpHBPTreeVsTreeTask * m_treeVsTreeTaskPool[16];  // 0x70
    hknpHBPFinishUpdateTask * m_finishUpdateTask;  // 0xf0
    hkBlockStream<hknpBodyIdPair> * m_newPairsStream;  // 0xf8
};
