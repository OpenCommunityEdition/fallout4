#pragma once
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphase.h"

class hkAabb;
class hkIntSpaceUtil;
class hkRotationf;
class hkTransformf;
class hknpBody;
class hknpBroadPhaseConfig;
class hknpCollisionQueryCollector;
class hknpHybridBroadPhaseTaskContext;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpWorld;
struct hkAabb16;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpClosestPointsQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
template <class KEY, class VALUE, class AABB> class hknpHybridAabbTree;
template <class T, int U, class V> struct hkHandle;

class hknpHybridBroadPhase : public hknpBroadPhase {
public:
    typedef unsigned int HybridTreeNodeIndex;
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> HybridTree;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpHybridBroadPhase);
    hknpHybridBroadPhase(int maxNumBodies, const hknpBroadPhaseConfig *broadPhaseConfig);
    virtual ~hknpHybridBroadPhase();
    bool isDirty() const;
    void checkConsistency();
    virtual void addBodies(const hknpBodyId *ids, int numIds, hknpBody *bodies);
    virtual void removeBodies(const hknpBodyId *ids, int numIds, hknpBody *bodies);
    virtual void markBodiesDirty(hknpBodyId *ids, int numIds);
    virtual void update(hknpBody *bodies, hknpBroadPhase::UpdateMode mode);
    virtual void optimize(hknpBody *bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld *world, hknpSimulationContext *simulationContext, hkBlockStream<hknpBodyIdPair> *newPairsStream, hkTaskGraph *taskGraphOut);
    virtual void getExtents(hkAabb16 &extents) const;
    virtual void findAllPairs(const hknpSimulationThreadContext &context, hkBlockStream<hknpBodyIdPair>::Writer *newPairsWriter);
    virtual void findNewPairs(const hknpSimulationThreadContext &context, hknpBody *bodies, const hkAabb16 *previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer *newPairsWriter);
    virtual void queryAabb(const hknpBroadPhase::AabbQuery &query, hkArray<hknpBodyId, hkContainerHeapAllocator> &hits) const;
    virtual void queryAabbNmp(const hknpBroadPhase::AabbQuery &query, const hkAabb16 &expandedAabb, hkAabb *nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator> &hits) const;
    virtual void castRay(const hknpRayCastQuery &query, const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) const;
    virtual void castShape(const hknpShapeCastQuery &query, const hkRotationf &queryShapeOrientation, const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) const;
    virtual void queryPoint(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) const;
    virtual void getClosestPoints(const hknpClosestPointsQuery &query, const hkTransformf &queryShapeTransform, const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) const;
    void updateDirtyBodies(hknpBody *bodies);
    void updateVolatileTree(hknpBody *bodies, int treeIndex);
    void updateNonVolatileTree(hknpBody *bodies, int treeIndex, bool updateAll);
    static void setTreeLeafIdx(hknpBody &body, unsigned int idx) {
        body.m_broadPhaseId &= ~0x1FFFFFFF;
        body.m_broadPhaseId |= idx;
    }
    static unsigned int getTreeLeafIdx(const hknpBody &body) { return body.m_broadPhaseId & 0x1FFFFFFF; }
    static void setTreeIdx(hknpBody &body, int idx) {
        body.m_broadPhaseId &= ~0xE0000000;
        body.m_broadPhaseId |= idx << 29;
    }
    static int getTreeIdx(const hknpBody &body) { return body.m_broadPhaseId >> 29; }
    static bool isInTree(const hknpBody &body) { return body.m_broadPhaseId != 0xFFFFFFFF; }
    static const unsigned int s_treeLeafIdxMask;
    static const unsigned int s_treeIdxMask;
    static const int s_treeIdxShift;
    static const int s_maxNumTrees;
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext *m_taskContext;
};
