#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphase.h"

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
template <class T, class U, class V> class hknpHybridAabbTree;
template <class T, int U, class V> struct hkHandle;

class hknpHybridBroadPhase : public hknpBroadPhase {
public:
    typedef unsigned int HybridTreeNodeIndex;
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> HybridTree;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpHybridBroadPhase(int maxNumBodies, const hknpBroadPhaseConfig * broadPhaseConfig);
    virtual ~hknpHybridBroadPhase();
    bool isDirty() const;
    void checkConsistency();
    virtual void addBodies(const hknpBodyId * ids, int numIds, hknpBody * bodies);
    virtual void removeBodies(const hknpBodyId * ids, int numIds, hknpBody * bodies);
    virtual void markBodiesDirty(hknpBodyId * ids, int numIds);
    virtual void update(hknpBody * bodies, hknpBroadPhase::UpdateMode mode);
    virtual void optimize(hknpBody * bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld * world, hknpSimulationContext * simulationContext, hkBlockStream<hknpBodyIdPair> * newPairsStream, hkTaskGraph * taskGraphOut);
    virtual void getExtents(hkAabb16 & extents) const;
    virtual void findAllPairs(const hknpSimulationThreadContext & context, hkBlockStream<hknpBodyIdPair>::Writer * newPairsWriter);
    virtual void findNewPairs(const hknpSimulationThreadContext & context, hknpBody * bodies, const hkAabb16 * previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer * newPairsWriter);
    virtual void queryAabb(const hknpBroadPhase::AabbQuery & query, hkArray<hknpBodyId, hkContainerHeapAllocator> & hits) const;
    virtual void queryAabbNmp(const hknpBroadPhase::AabbQuery & query, const hkAabb16 & expandedAabb, hkAabb * nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator> & hits) const;
    virtual void castRay(const hknpRayCastQuery & query, const hknpBody * bodies, const hknpWorld & world, const hkIntSpaceUtil & intSpaceUtil, hknpCollisionQueryCollector * collector) const;
    virtual void castShape(const hknpShapeCastQuery & query, const hkRotationf & queryShapeOrientation, const hknpBody * bodies, const hknpWorld & world, const hkIntSpaceUtil & intSpaceUtil, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector) const;
    virtual void queryPoint(const hknpPointQuery & query, const hknpBody * bodies, const hknpWorld & world, const hkIntSpaceUtil & intSpaceUtil, hknpCollisionQueryCollector * collector) const;
    virtual void getClosestPoints(const hknpClosestPointsQuery & query, const hkTransformf & queryShapeTransform, const hknpBody * bodies, const hknpWorld & world, const hkIntSpaceUtil & intSpaceUtil, hknpCollisionQueryCollector * collector) const;
    void updateDirtyBodies(hknpBody * bodies);
    void updateVolatileTree(hknpBody * bodies, int treeIndex);
    void updateNonVolatileTree(hknpBody * bodies, int treeIndex, bool updateAll);
    static void setTreeLeafIdx(hknpBody & body, unsigned int idx);
    static unsigned int getTreeLeafIdx(const hknpBody & body);
    static void setTreeIdx(hknpBody & body, int idx);
    static int getTreeIdx(const hknpBody & body);
    static bool isInTree(const hknpBody & body);
    static const unsigned int s_treeLeafIdxMask;
    static const unsigned int s_treeIdxMask;
    static const int s_treeIdxShift;
    static const int s_maxNumTrees;
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;  // 0x8
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * m_trees[8];  // 0x10
    hkBool m_isTreeVolatile[8];  // 0x50
    hkBool m_isTreeDirty[8];  // 0x58
    int m_numLayers;  // 0x60
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;  // 0x68
    hkBitField m_dirtyBodies;  // 0x78
    unsigned int m_minDirtyBodiesBit;  // 0x90
    unsigned int m_maxDirtyBodiesBit;  // 0x94
    hknpHybridBroadPhaseTaskContext * m_taskContext;  // 0x98
};
