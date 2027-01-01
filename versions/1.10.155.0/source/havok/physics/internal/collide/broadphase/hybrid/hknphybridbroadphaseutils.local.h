#pragma once
#include "havok/common/base/algorithm/sort/hkradixsort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphase.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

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
template <class KEY, class VALUE, class AABB> class hknpHybridAabbTree;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

namespace {

struct RayCastVisitor {
    RayCastVisitor(const hknpRayCastQuery &, const hkcdRay &, const hknpBody *, hknpCollisionQueryCollector *);
    hkSimdFloat32 getEarlyOutHitFraction();
    bool visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkVector4f m_rayStartPoint;
    hkVector4f m_rayDirection;
    hkSimdFloat32 m_hitFraction;
    unsigned int m_stopAtFirstHit;
    hknpInplaceTriangleShape m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hknpRayCastQuery m_targetQuery;
    const hkcdRay &m_rayInTreeSpace;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
};

}  // namespace

class hknpHybridBroadPhaseUtils {
public:
    static void build(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, hknpBody *bodies, hknpBodyId *ids, int numObjects);
    static void checkConsistency(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, hknpBody *bodies, hknpBodyId *idx, int numObjects);
    static void addBody(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, hknpBodyId idx, hknpBody *bodies);
    static void removeBody(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, hknpBodyId idx, hknpBody *bodies);
    static void addBodyBatch(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned char treeIndex, const hknpBodyId *idx, int numIdx, hknpBody *bodies);
    static void removeBodyBatch(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, const hknpBodyId *idx, int numIdx, hknpBody *bodies);
    static void update(hknpThreadContext *threadContext, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, hknpBody *bodies, hkAabb16 *previousAabbsCurrentlyUnused, bool staticBodies, const int numLeavesToUpdate);
    static void buildInternal(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int rootIdx, hkAabb16 &rootSpace, hknpBody *bodies, hknpBodyId *ids, int numObjects);
    static void buildLeaf(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int nodeIdx, hknpBody *bodies, hknpBodyId *ids, int numObjects);
    static void queryAabb(const hknpBroadPhase::AabbQuery &query, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int rootIdx, hkArray<hknpBodyId, hkContainerHeapAllocator> &hits);
    static void queryAabbWithNmp(const hknpBroadPhase::AabbQuery &query, const hkAabb16 &expandedAabb, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int rootIdx, hkAabb &nmpAabb, hkArray<hknpBodyId, hkContainerHeapAllocator> &hits);
    static void castRay(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int rootIdx, const hknpRayCastQuery &query, const hkcdRay &rayInTreeSpace, const hknpWorld &world, RayCastVisitor &visitor, hknpCollisionQueryCollector *collector);
    static void castShape(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int rootIdx, const hkcdRay &rayInTreeSpace, const hkVector4f &halfExtentInTreeSpace, const hknpShapeCastQuery &query, const hkTransformf &queryToWorld, const hknpBody *bodies, const hknpWorld &world, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
    static void queryPoint(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int rootIdx, const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector);
    static void getClosestPoints(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int rootIdx, const hkVector4f &pointInWorldSpace, const hkVector4f &halfExtentInWorldSpace, const hknpClosestPointsQuery &query, const hkTransformf &queryShapeTransform, const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector);
private:
    static void insertToLeaf(hknpBodyId *idx, int numIdx, hknpBody *bodies, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int leafNodeIdx);
    static void removeFromLeaf(hknpBodyId *idx, int numIdx, hknpBody *bodies, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int leafNodeIdx);
    static void cleanupLeaf(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> *tree, unsigned int leafIndex);
};

struct TreeSortData {
    unsigned int m_key;
    unsigned int m_userData;
};

struct KeyCenter2 {
    hknpBodyId m_key;
    unsigned int m_center2[3];
};

struct BuildWorkStruct {
    unsigned int m_nodeIdx;
    KeyCenter2 *m_singleBodyInfos;
    int m_numSingleBodies;
    int m_bufferSize;
};

struct UpdateWorkStruct {
    unsigned int m_nodeIdx;
    int m_bufferStartIdx;
    int m_numValidEntries;
    int m_bufferSize;
    int m_writeIdxBufferIdx;
    int m_tHelperIdx;
};

class UpdateHelper {
public:
    UpdateHelper(int numLeaves, int freeListSize, const hkArrayBase<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *> &leaves);
    void setEmpty();
    void includePoint(int, unsigned int *);
    void set(const hkAabb16 &, unsigned int);
    hkAabb16 &getAabb(unsigned int leafIdx);
    const hkAabb16 &getAabb(unsigned int leafIdx) const;
    char getLeafOpened(unsigned int leafIdx) const;
    char &getLeafOpened(unsigned int leafIdx);
private:
    hkInplaceArray<int, 128, hkContainerTempAllocator> m_idxMap;
    hkInplaceArray<char, 1024, hkContainerTempAllocator> m_leafOpened;
    hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator> m_leafSpace;
};

template <class KEY, class VALUE, class AABB>
class TraverseHelper {
public:
    struct LevelData {
        int m_startIdx;
        int m_numLeft;
        int m_numRight;
        int m_lIdx;
        int m_rIdx;
    };
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node TreeNode;
    TraverseHelper(int numLeaves, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *root, const hknpHybridAabbTree<KEY, KEY, AABB> *tree);
    int fillAndReturn(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *node, int &dataLocation, int leafLocation);
    void checkConsistency(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, int);
    int getLeftStartIdx(int idx) const;
    int getRightStartIdx(int idx) const;
    int getNumLeft(int idx) const;
    int getNumRight(int idx) const;
    hkInplaceArray<TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData, 32, hkContainerTempAllocator> m_treeStructure;
    hkInplaceArray<const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, 128, hkContainerTempAllocator> m_leaves;
    const hknpHybridAabbTree<KEY, KEY, AABB> *m_tree;
};

// hknpHybridAabbTree.cpp has a template of the same name.
#ifndef HKNP_HYBRID_AABB_TREE_OPTIMIZE_STRUCT
struct OptimizeStruct {
    hkAabb16 m_centerSpace;
    int m_leafStartIdx;
    int m_numLeaves;
    unsigned int m_internalNodeIdx;
    int m_childIdx;
};
#endif

class Less {
public:
    unsigned int operator()(const hkRadixSort::SortData32 &a, const hkRadixSort::SortData32 &b);
};

namespace {

struct PointQueryVisitor {
    PointQueryVisitor(const hknpPointQuery &, const hknpBody *, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
    hkSimdFloat32 maxDistSquared();
    void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle;
    hknpInplaceTriangleShape m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery &m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil &m_intSpaceUtil;
};

struct ClosestPointVisitor {
    ClosestPointVisitor(const hknpClosestPointsQuery &, const hkVector4f &, const hkVector4f &, const hknpBody *, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
    hkSimdFloat32 maxDistSquared();
    void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkVector4f m_queryStartPoint;
    hkVector4f m_posInWorldSpace;
    hkVector4f m_halfExtentInWorldSpace;
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle;
    hknpInplaceTriangleShape m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpClosestPointsQuery &m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    hknpShapeQueryInfo m_queryShapeInfo;
    const hkIntSpaceUtil &m_intSpaceUtil;
};

struct ShapeCastVisitor {
    ShapeCastVisitor(const hknpShapeCastQuery &, const hkcdRay &, const hkVector4f &, const hknpBody *, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    hkSimdFloat32 getEarlyOutHitFraction();
    void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &);
    hkVector4f m_queryStartPoint;
    hkVector4f m_queryDirection;
    hkVector4f m_halfExtentInTreeSpace;
    hkSimdFloat32 m_hitFraction;
    hknpInplaceTriangleShape m_queryTriangle;
    hknpInplaceTriangleShape m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hknpShapeCastQuery m_localQuery;
    const hkcdRay &m_rayInTreeSpace;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    hknpCollisionQueryCollector *m_startCollector;
    hknpShapeQueryInfo m_queryShapeInfo;
};

}  // namespace

#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphaseutils.inl"
