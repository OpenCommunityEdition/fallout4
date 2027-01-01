#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphase.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class hkAabb;
class hkIntSpaceUtil;
class hkTransformf;
class hkVector4f;
class hknpBody;
class hknpCollisionQueryCollector;
class hknpWorld;
struct KeyCenter2;
struct hkAabb16;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkcdRay;
struct hknpBodyId;
struct hknpClosestPointsQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpThreadContext;
template <class T, class U, class V> class hknpHybridAabbTree;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

namespace `anonymous-namespace' {

struct RayCastVisitor {
    RayCastVisitor(const hknpRayCastQuery &, const hkcdRay &, const hknpBody *, hknpCollisionQueryCollector *);
    hkSimdFloat32 getEarlyOutHitFraction();
    bool visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkVector4f m_rayStartPoint;  // 0x0
    hkVector4f m_rayDirection;  // 0x10
    hkSimdFloat32 m_hitFraction;  // 0x20
    unsigned int m_stopAtFirstHit;  // 0x30
    hknpInplaceTriangleShape m_targetTriangle;  // 0x40
    hknpCollisionQueryContext m_queryContext;  // 0x130
    hknpRayCastQuery m_targetQuery;  // 0x160
    const hkcdRay & m_rayInTreeSpace;  // 0x1c0
    const hknpBody * m_bodies;  // 0x1c8
    hknpCollisionQueryCollector * m_collector;  // 0x1d0
};

}  // namespace `anonymous-namespace'

class hknpHybridBroadPhaseUtils {
public:
    static void build(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, hknpBody * bodies, hknpBodyId * ids, int numObjects);
    static void checkConsistency(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, hknpBody * bodies, hknpBodyId * idx, int numObjects);
    static void addBody(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, hknpBodyId idx, hknpBody * bodies);
    static void removeBody(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, hknpBodyId idx, hknpBody * bodies);
    static void addBodyBatch(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned char treeIndex, const hknpBodyId * idx, int numIdx, hknpBody * bodies);
    static void removeBodyBatch(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, const hknpBodyId * idx, int numIdx, hknpBody * bodies);
    static void update(hknpThreadContext * threadContext, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, hknpBody * bodies, hkAabb16 * previousAabbsCurrentlyUnused, bool staticBodies, const int numLeavesToUpdate);
    static void buildInternal(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int rootIdx, hkAabb16 & rootSpace, hknpBody * bodies, hknpBodyId * ids, int numObjects);
    static void buildLeaf(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int nodeIdx, hknpBody * bodies, hknpBodyId * ids, int numObjects);
    static void queryAabb(const hknpBroadPhase::AabbQuery & query, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int rootIdx, hkArray<hknpBodyId, hkContainerHeapAllocator> & hits);
    static void queryAabbWithNmp(const hknpBroadPhase::AabbQuery & query, const hkAabb16 & expandedAabb, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int rootIdx, hkAabb & nmpAabb, hkArray<hknpBodyId, hkContainerHeapAllocator> & hits);
    static void castRay(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int rootIdx, const hknpRayCastQuery & query, const hkcdRay & rayInTreeSpace, const hknpWorld & world, `anonymous-namespace'::RayCastVisitor & visitor, hknpCollisionQueryCollector * collector);
    static void castShape(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int rootIdx, const hkcdRay & rayInTreeSpace, const hkVector4f & halfExtentInTreeSpace, const hknpShapeCastQuery & query, const hkTransformf & queryToWorld, const hknpBody * bodies, const hknpWorld & world, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
    static void queryPoint(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int rootIdx, const hknpPointQuery & query, const hknpBody * bodies, const hknpWorld & world, const hkIntSpaceUtil & intSpaceUtil, hknpCollisionQueryCollector * collector);
    static void getClosestPoints(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int rootIdx, const hkVector4f & pointInWorldSpace, const hkVector4f & halfExtentInWorldSpace, const hknpClosestPointsQuery & query, const hkTransformf & queryShapeTransform, const hknpBody * bodies, const hknpWorld & world, const hkIntSpaceUtil & intSpaceUtil, hknpCollisionQueryCollector * collector);
private:
    static void insertToLeaf(hknpBodyId * idx, int numIdx, hknpBody * bodies, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int leafNodeIdx);
    static void removeFromLeaf(hknpBodyId * idx, int numIdx, hknpBody * bodies, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int leafNodeIdx);
    static void cleanupLeaf(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> * tree, unsigned int leafIndex);
};

struct TreeSortData {
    unsigned int m_key;  // 0x0
    unsigned int m_userData;  // 0x4
};

struct KeyCenter2 {
    hknpBodyId m_key;  // 0x0
    unsigned int m_center2[3];  // 0x4
};

struct BuildWorkStruct {
    unsigned int m_nodeIdx;  // 0x0
    KeyCenter2 * m_singleBodyInfos;  // 0x8
    int m_numSingleBodies;  // 0x10
    int m_bufferSize;  // 0x14
};

struct UpdateWorkStruct {
    unsigned int m_nodeIdx;  // 0x0
    int m_bufferStartIdx;  // 0x4
    int m_numValidEntries;  // 0x8
    int m_bufferSize;  // 0xc
    int m_writeIdxBufferIdx;  // 0x10
    int m_tHelperIdx;  // 0x14
};

class UpdateHelper {
public:
    UpdateHelper(int numLeaves, int freeListSize, const hkArrayBase<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *> & leaves);
    void setEmpty();
    void includePoint(int, unsigned int *);
    void set(const hkAabb16 &, unsigned int);
    hkAabb16 & getAabb(unsigned int leafIdx);
    const hkAabb16 & getAabb(unsigned int leafIdx) const;
    char getLeafOpened(unsigned int leafIdx) const;
    char & getLeafOpened(unsigned int leafIdx);
private:
    hkInplaceArray<int, 128, hkContainerTempAllocator> m_idxMap;  // 0x0
    hkInplaceArray<char, 1024, hkContainerTempAllocator> m_leafOpened;  // 0x210
    hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator> m_leafSpace;  // 0x620
};

template <class T, class U, class V>
class TraverseHelper {
public:
    struct LevelData {
        // TODO m_startIdx: its type differs between instantiations, such as int
        // TODO m_numLeft: its type differs between instantiations, such as int
        // TODO m_numRight: its type differs between instantiations, such as int
        // TODO m_lIdx: its type differs between instantiations, such as int
        // TODO m_rIdx: its type differs between instantiations, such as int
    };
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node TreeNode;
    // TODO TraverseHelper: DEPENDENT TraverseHelper(DEPENDENT, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, const hknpHybridAabbTree<T, T, V> *)
    // TODO fillAndReturn: DEPENDENT fillAndReturn(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, DEPENDENT &, DEPENDENT)
    // TODO checkConsistency: DEPENDENT checkConsistency(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, DEPENDENT)
    // TODO getLeftStartIdx: DEPENDENT getLeftStartIdx(DEPENDENT)
    // TODO getRightStartIdx: DEPENDENT getRightStartIdx(DEPENDENT)
    // TODO getNumLeft: DEPENDENT getNumLeft(DEPENDENT)
    // TODO getNumRight: DEPENDENT getNumRight(DEPENDENT)
    // TODO m_treeStructure: its type differs between instantiations, such as ?
    // TODO m_leaves: its type differs between instantiations, such as ?
    const hknpHybridAabbTree<T, T, V> * m_tree;
};

struct OptimizeStruct {
    hkAabb16 m_centerSpace;  // 0x0
    int m_leafStartIdx;  // 0x10
    int m_numLeaves;  // 0x14
    unsigned int m_internalNodeIdx;  // 0x18
    int m_childIdx;  // 0x1c
};

class Less {
public:
    unsigned int operator()(const hkRadixSort::SortData32 & a, const hkRadixSort::SortData32 & b);
};

namespace `anonymous-namespace' {

struct PointQueryVisitor {
    PointQueryVisitor(const hknpPointQuery &, const hknpBody *, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
    hkSimdFloat32 maxDistSquared();
    void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkSimdFloat32 m_maxDistSquared;  // 0x0
    hknpInplaceTriangleShape m_queryTriangle;  // 0x10
    hknpInplaceTriangleShape m_targetTriangle;  // 0x100
    hknpCollisionQueryContext m_queryContext;  // 0x1f0
    const hknpPointQuery & m_query;  // 0x218
    const hknpBody * m_bodies;  // 0x220
    hknpCollisionQueryCollector * m_collector;  // 0x228
    const hkIntSpaceUtil & m_intSpaceUtil;  // 0x230
};

struct ClosestPointVisitor {
    ClosestPointVisitor(const hknpClosestPointsQuery &, const hkVector4f &, const hkVector4f &, const hknpBody *, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
    hkSimdFloat32 maxDistSquared();
    void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkVector4f m_queryStartPoint;  // 0x0
    hkVector4f m_posInWorldSpace;  // 0x10
    hkVector4f m_halfExtentInWorldSpace;  // 0x20
    hkSimdFloat32 m_maxDistSquared;  // 0x30
    hknpInplaceTriangleShape m_queryTriangle;  // 0x40
    hknpInplaceTriangleShape m_targetTriangle;  // 0x130
    hknpCollisionQueryContext m_queryContext;  // 0x220
    const hknpClosestPointsQuery & m_query;  // 0x248
    const hknpBody * m_bodies;  // 0x250
    hknpCollisionQueryCollector * m_collector;  // 0x258
    hknpShapeQueryInfo m_queryShapeInfo;  // 0x260
    const hkIntSpaceUtil & m_intSpaceUtil;  // 0x2c0
};

struct ShapeCastVisitor {
    ShapeCastVisitor(const hknpShapeCastQuery &, const hkcdRay &, const hkVector4f &, const hknpBody *, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    hkSimdFloat32 getEarlyOutHitFraction();
    void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkVector4f m_queryStartPoint;  // 0x0
    hkVector4f m_queryDirection;  // 0x10
    hkVector4f m_halfExtentInTreeSpace;  // 0x20
    hkSimdFloat32 m_hitFraction;  // 0x30
    hknpInplaceTriangleShape m_queryTriangle;  // 0x40
    hknpInplaceTriangleShape m_targetTriangle;  // 0x130
    hknpCollisionQueryContext m_queryContext;  // 0x220
    hknpShapeCastQuery m_localQuery;  // 0x250
    const hkcdRay & m_rayInTreeSpace;  // 0x2d0
    const hknpBody * m_bodies;  // 0x2d8
    hknpCollisionQueryCollector * m_collector;  // 0x2e0
    hknpCollisionQueryCollector * m_startCollector;  // 0x2e8
    hknpShapeQueryInfo m_queryShapeInfo;  // 0x2f0
};

}  // namespace `anonymous-namespace'
