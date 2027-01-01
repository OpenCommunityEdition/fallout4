#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/thread/task/hktask.h"

class hkStringBuf;
class hknpHybridBroadPhaseTaskContext;
struct hknpBodyIdPair;

class __declspec(align(16)) hknpHBPUpdateDirtyBodiesTask : public hkTask {
public:
    hknpHBPUpdateDirtyBodiesTask(hknpHybridBroadPhaseTaskContext *ctx);
    virtual void process();
    virtual void getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const;
    const hknpHybridBroadPhaseTaskContext *m_context;
};

class hknpHBPUpdateTreeTask : public hkTask {
public:
    hknpHBPUpdateTreeTask(hknpHybridBroadPhaseTaskContext *ctx, int treeIndex);
    virtual void process();
    virtual void getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const;
    const hknpHybridBroadPhaseTaskContext *m_context;
    const int m_treeIndex;
};

class hknpHBPTreeVsTreeTask : public hkTask {
public:
    hknpHBPTreeVsTreeTask(hknpHybridBroadPhaseTaskContext *ctx, int treePairIndex);
    virtual void process();
    virtual void getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const;
    const hknpHybridBroadPhaseTaskContext *m_context;
    const int m_treePairIndex;
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;
};

class __declspec(align(16)) hknpHBPFinishUpdateTask : public hkTask {
public:
    hknpHBPFinishUpdateTask(hknpHybridBroadPhaseTaskContext *ctx);
    virtual void process();
    virtual void getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const;
    hknpHybridBroadPhaseTaskContext *m_context;
};

namespace {

struct TreeState {
    bool operator<(const TreeState &) const;
    int m_treeIndex;
    int m_cost;
};

struct TreePairState {
    bool operator<(const TreePairState &) const;
    int m_pairIndex;
    int m_treeIndexA;
    int m_treeIndexB;
    int m_cost;
};

}  // namespace
