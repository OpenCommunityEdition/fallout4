#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphasetasks.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphaseutils.local.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

namespace {

hkSimdFloat32 RayCastVisitor::getEarlyOutHitFraction() {
    return m_hitFraction;
}

}  // namespace

unsigned int operator<(const TreeSortData &a, const TreeSortData &b) {
    return a.m_key < b.m_key ? 1 : 0;
}

hkAabb16 &UpdateHelper::getAabb(unsigned int leafIdx) {
    return m_leafSpace[m_idxMap[static_cast<int>(leafIdx)]];
}

hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> hknpHybridBroadPhase::buildTaskGraph(hknpWorld *world,
    hknpSimulationContext *simulationContext, hkBlockStream<hknpBodyIdPair> *newPairsStream, hkTaskGraph *taskGraphOut) {
    if (!m_taskContext)
        m_taskContext = new hknpHybridBroadPhaseTaskContext;
    return m_taskContext->buildTaskGraph(world, simulationContext, newPairsStream, taskGraphOut);
}

void hknpHybridBroadPhaseUtils::checkConsistency(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, hknpBody *bodies,
                                                 hknpBodyId *idx, int numObjects) {}

void hknpHybridBroadPhase::getExtents(hkAabb16 &extents) const {
    extents.m_min[0] = extents.m_min[1] = extents.m_min[2] = 65535;
    extents.m_key = 0;
    extents.m_max[0] = extents.m_max[1] = extents.m_max[2] = 0;
    extents.m_key1 = 0;
    for (unsigned char i = 0; i < m_numLayers; ++i) {
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *pTree = m_trees[i];
        int iNode = pTree->m_rootNodeIdx;
        if (iNode == 0x7FFFFFFF)
            continue;
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *root = pTree->m_nodeManager.getNode(iNode);
        if (!root)
            continue;
        extents.m_max[0] = extents.m_max[0] > root->m_volume.m_max[0] ? extents.m_max[0] : root->m_volume.m_max[0];
        extents.m_max[1] = extents.m_max[1] > root->m_volume.m_max[1] ? extents.m_max[1] : root->m_volume.m_max[1];
        extents.m_max[2] = extents.m_max[2] > root->m_volume.m_max[2] ? extents.m_max[2] : root->m_volume.m_max[2];
        extents.m_min[0] = extents.m_min[0] < root->m_volume.m_min[0] ? extents.m_min[0] : root->m_volume.m_min[0];
        extents.m_min[1] = extents.m_min[1] < root->m_volume.m_min[1] ? extents.m_min[1] : root->m_volume.m_min[1];
        unsigned short minZ = root->m_volume.m_min[2];
        extents.m_min[2] = extents.m_min[2] < minZ ? extents.m_min[2] : minZ;
    }
}

unsigned int Less::operator()(const hkRadixSort::SortData32 &a, const hkRadixSort::SortData32 &b) {
    return a.m_key < b.m_key;
}

namespace {

hkSimdFloat32 PointQueryVisitor::maxDistSquared() {
    return m_maxDistSquared;
}

hkSimdFloat32 ClosestPointVisitor::maxDistSquared() {
    return m_maxDistSquared;
}

hkSimdFloat32 ShapeCastVisitor::getEarlyOutHitFraction() {
    return m_hitFraction;
}

}  // namespace
