#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphasetasks.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphasetasks.local.h"
#include "havok/source/common/base/thread/task/hktask.h"

hknpHBPUpdateDirtyBodiesTask::hknpHBPUpdateDirtyBodiesTask(hknpHybridBroadPhaseTaskContext *ctx) : m_context(ctx) {}

void hknpHBPUpdateDirtyBodiesTask::getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const {
    nameOut = "Broad phase: Update dirty bodies";
}

hknpHBPUpdateTreeTask::hknpHBPUpdateTreeTask(hknpHybridBroadPhaseTaskContext *ctx, int treeIndex) : m_context(ctx),
                                             m_treeIndex(treeIndex) {}

void hknpHBPUpdateTreeTask::getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const {
    nameOut.printf("Broad phase: Update layer %i", m_treeIndex);
}

hknpHBPFinishUpdateTask::hknpHBPFinishUpdateTask(hknpHybridBroadPhaseTaskContext *ctx) : m_context(ctx) {}

void hknpHBPFinishUpdateTask::getName(hkStringBuf &nameOut, hkStringBuf *nodeAttributesOut) const {
    nameOut = "Broad phase: Export new pairs";
}

hknpHybridBroadPhaseTaskContext::~hknpHybridBroadPhaseTaskContext() {
    delete m_updateDirtyBodiesTask;
    delete m_finishUpdateTask;
    for (unsigned int i = 0; i < 8; ++i)
        delete m_updateTreeTaskPool[i];
    for (unsigned int j = 0; j < 16; ++j)
        delete m_treeVsTreeTaskPool[j];
}
