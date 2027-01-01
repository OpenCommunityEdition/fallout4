#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphasetasks.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphasetasks.local.h"
#include "havok/source/common/base/thread/task/hktask.h"

hknpHBPUpdateDirtyBodiesTask::hknpHBPUpdateDirtyBodiesTask(hknpHybridBroadPhaseTaskContext *ctx) : m_context(ctx) {}

hknpHBPUpdateTreeTask::hknpHBPUpdateTreeTask(hknpHybridBroadPhaseTaskContext *ctx, int treeIndex) : m_context(ctx), m_treeIndex(treeIndex) {}

hknpHBPFinishUpdateTask::hknpHBPFinishUpdateTask(hknpHybridBroadPhaseTaskContext *ctx) : m_context(ctx) {}
