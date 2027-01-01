#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/thread/task/hktask.h"

class hkStringBuf;
class hknpHybridBroadPhaseTaskContext;
struct hknpBodyIdPair;

class hknpHBPUpdateDirtyBodiesTask : public hkTask {
public:
    hknpHBPUpdateDirtyBodiesTask(hknpHybridBroadPhaseTaskContext * ctx);
    virtual void process();
    virtual void getName(hkStringBuf & nameOut, hkStringBuf * nodeAttributesOut) const;
    const hknpHybridBroadPhaseTaskContext * m_context;  // 0x10
};

class hknpHBPUpdateTreeTask : public hkTask {
public:
    hknpHBPUpdateTreeTask(hknpHybridBroadPhaseTaskContext * ctx, int treeIndex);
    virtual void process();
    virtual void getName(hkStringBuf & nameOut, hkStringBuf * nodeAttributesOut) const;
    const hknpHybridBroadPhaseTaskContext * m_context;  // 0x10
    const int m_treeIndex;  // 0x18
};

class hknpHBPTreeVsTreeTask : public hkTask {
public:
    hknpHBPTreeVsTreeTask(hknpHybridBroadPhaseTaskContext * ctx, int treePairIndex);
    virtual void process();
    virtual void getName(hkStringBuf & nameOut, hkStringBuf * nodeAttributesOut) const;
    const hknpHybridBroadPhaseTaskContext * m_context;  // 0x10
    const int m_treePairIndex;  // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;  // 0x20
};

class hknpHBPFinishUpdateTask : public hkTask {
public:
    hknpHBPFinishUpdateTask(hknpHybridBroadPhaseTaskContext * ctx);
    virtual void process();
    virtual void getName(hkStringBuf & nameOut, hkStringBuf * nodeAttributesOut) const;
    hknpHybridBroadPhaseTaskContext * m_context;  // 0x10
};

namespace `anonymous-namespace' {

struct TreeState {
    bool operator<(const `anonymous-namespace'::TreeState &) const;
    int m_treeIndex;  // 0x0
    int m_cost;  // 0x4
};

struct TreePairState {
    bool operator<(const `anonymous-namespace'::TreePairState &) const;
    int m_pairIndex;  // 0x0
    int m_treeIndexA;  // 0x4
    int m_treeIndexB;  // 0x8
    int m_cost;  // 0xc
};

}  // namespace `anonymous-namespace'
