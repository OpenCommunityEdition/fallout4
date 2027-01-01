#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/types/hkcdray.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkIntVector;
class hkSimdFloat32;
class hknpCollisionQueryCollector;
class hknpConvexShape;
class hknpExternMeshShapeGeometry;
class hknpShapeTagCodec;
struct hkInternalClassMember;
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpExternMeshShapeBuildContext;
struct hknpExternMeshShapeData;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
namespace hkcdStaticTree { class DynamicStorage6; }

struct hknpExternMeshShapeBuildContext : public hkcdSimdTree::BuildContext {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpExternMeshShapeBuildContext);
    hkcdSimdTree m_backBuffer;
    hknpShapeSignals m_signals;
};

struct hknpExternMeshShapeData : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpExternMeshShapeData);
    static const hkClass &staticClass();
    hknpExternMeshShapeData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_aabbTree(flag), m_simdTree(flag) {}
    hknpExternMeshShapeData();
    virtual ~hknpExternMeshShapeData() {}
    bool hasSimdTree() const { return !m_simdTree.isEmpty(); }
    static const hkInternalClassMember Members[];
    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
    hkcdSimdTree m_simdTree;
    hknpExternMeshShapeBuildContext *m_buildContext;
};

struct hknpExternMeshShapeInternals : public hknpExternMeshShape {
    struct BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BaseQuery);
        void initialize(const hknpExternMeshShape &targetShape) { m_targetShape = &targetShape; }
        const hknpExternMeshShape *m_targetShape;
    };
    template <class T>
    struct AabbOverlaps : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbOverlaps);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpExternMeshShape &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, T *collector);
        unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &leaf);
        unsigned int processLeaf(int leaf);
        unsigned int processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &leaf, hkAabb *nmpAabb);
        void processSimdTreeLeaf(unsigned int leafData);
        void processSimdTreeLeaves(const hkIntVector &leavesData, int numLeaves);
        hknpCollisionQueryContext *m_queryContext;
        const hknpAabbQuery *m_query;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpShapeTagCodec *m_shapeTagCodec;
        const hknpQueryFilterData *m_targetShapeFilterData;
        T *m_collector;
    };
    struct RayCastQuery : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RayCastQuery);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &rayQuery, const hknpExternMeshShape &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *collector);
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &leaf, const hkcdRay &ray);
        void processLeaf(int leaf, const hkcdRay &ray);
        bool processSimdTreeLeaf(const unsigned int leafData, const hkcdRay &ray);
        hknpCollisionQueryContext *m_queryContext;
        const hknpRayCastQuery *m_query;
        const hknpShapeTagCodec *m_shapeTagCodec;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hknpCollisionQueryCollector *m_collector;
    };
    struct GetClosestPointsToConvexQueryBase : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToConvexQueryBase);
        template <class NODE>
        unsigned int processLeaf(const NODE &leaf) { return processLeaf(leaf->getData()); }
        unsigned int processLeaf(int leafShapeKey);
        hknpCollisionQueryContext *m_queryContext;
        const hknpClosestPointsQuery *m_query;
        const hknpConvexShape *m_queryShape;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector *m_collector;
        bool m_isPoint;
    };
    struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToConvexQueryUnscaled);
        template <class NODE>
        unsigned int processLeaf(const NODE &leaf, const hkAabb &, hkSimdFloat32 &distanceSquaredOut) {
            return processLeaf(leaf->getData(), distanceSquaredOut);
        }
        unsigned int processLeaf(int leafData, hkSimdFloat32 &distanceSquaredOut);
        unsigned int processSimdTreeLeaf(unsigned int leafData, const hkAabb &aabb, hkSimdFloat32 &distanceSquaredOut) {
            return processLeaf(leafData, distanceSquaredOut);
        }
    };
    struct GetClosestPointsToConvexQueryScaled : public GetClosestPointsToConvexQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToConvexQueryScaled);
        template <class TREE, class NODE>
        unsigned int processNode(const NODE &) const;
        template <class T, class U>
        hkSimdFloat32 aabbAabbDistanceSquared(const hkAabb &, const hkAabb &) const;
        hkTransformf m_targetToWorldWithScale;
        hkAabb m_queryAabb;
        int m_selectResult;
    };
    struct ShapeCastQueryBase : public BaseQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeCastQueryBase);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpExternMeshShape &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &leaf);
        void processLeaf(int leaf);
        hkTransformf m_queryToMesh;
        hknpCollisionQueryContext *m_queryContext;
        const hknpShapeCastQuery *m_query;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpQueryFilterData *m_targetShapeFilterData;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector *m_collector;
        hknpCollisionQueryCollector *m_startCollector;
    };
    struct ShapeCastQueryUnscaled : public ShapeCastQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeCastQueryUnscaled);
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &, const hkcdRay &);
        bool processSimdTreeLeaf(unsigned int, const hkcdRay &, const hkVector4f &);
    };
    struct ShapeCastQueryScaled : public ShapeCastQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeCastQueryScaled);
        template <class NODE>
        int select(const NODE *) const { return m_selectResult; }
        template <class TREE, class NODE>
        unsigned int processNode(const NODE &) const;
        template <class TREE, class NODE>
        int processChildren(const NODE *);
        void initialize(hknpCollisionQueryContext *queryContext, const hkcdRay &ray, const hkVector4f &halfExtent, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpExternMeshShape &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToMesh, const hkTransformf &targetToWorldWithScale, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpExternMeshShapeInternals);
private:
    hknpExternMeshShapeInternals(const hknpExternMeshShapeGeometry *, const hknpExternMeshShapeData *);
};
