#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdSimdTree m_backBuffer;  // 0x30
    hknpShapeSignals m_signals;  // 0x48
};

struct hknpExternMeshShapeData : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpExternMeshShapeData(hkFinishLoadedObjectFlag flag);
    hknpExternMeshShapeData();
    virtual ~hknpExternMeshShapeData();
    bool hasSimdTree() const;
    static const hkInternalClassMember Members[0];
    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;  // 0x10
    hkcdSimdTree m_simdTree;  // 0x40
    hknpExternMeshShapeBuildContext * m_buildContext;  // 0x58
};

struct hknpExternMeshShapeInternals : public hknpExternMeshShape {
    struct BaseQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(const hknpExternMeshShape & targetShape);
        const hknpExternMeshShape * m_targetShape;  // 0x0
    };
    template <class T>
    struct AabbOverlaps : public hknpExternMeshShapeInternals::BaseQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpExternMeshShape & targetShape, const hknpShapeQueryInfo & targetShapeInfo, const hknpQueryFilterData & targetShapeFilterData, T * collector);
        unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext & leaf);
        unsigned int processLeaf(int leaf);
        unsigned int processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext & leaf, hkAabb * nmpAabb);
        void processSimdTreeLeaf(unsigned int leafData);
        void processSimdTreeLeaves(const hkIntVector & leavesData, int numLeaves);
        hknpCollisionQueryContext * m_queryContext;
        const hknpAabbQuery * m_query;
        const hknpShapeQueryInfo * m_queryShapeInfo;
        const hknpShapeQueryInfo * m_targetShapeInfo;
        const hknpShapeTagCodec * m_shapeTagCodec;
        const hknpQueryFilterData * m_targetShapeFilterData;
        T * m_collector;
    };
    struct RayCastQuery : public hknpExternMeshShapeInternals::BaseQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & rayQuery, const hknpExternMeshShape & targetShape, const hknpShapeQueryInfo & targetShapeInfo, const hknpQueryFilterData & targetShapeFilterData, hknpCollisionQueryCollector * collector);
        hkSimdFloat32 getFraction() const;
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext & leaf, const hkcdRay & ray);
        void processLeaf(int leaf, const hkcdRay & ray);
        bool processSimdTreeLeaf(const unsigned int leafData, const hkcdRay & ray);
        hknpCollisionQueryContext * m_queryContext;  // 0x8
        const hknpRayCastQuery * m_query;  // 0x10
        const hknpShapeTagCodec * m_shapeTagCodec;  // 0x18
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0x20
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0x28
        hknpCollisionQueryCollector * m_collector;  // 0x30
    };
    struct GetClosestPointsToConvexQueryBase : public hknpExternMeshShapeInternals::BaseQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned int processLeaf(int leafShapeKey);
        hknpCollisionQueryContext * m_queryContext;  // 0x8
        const hknpClosestPointsQuery * m_query;  // 0x10
        const hknpConvexShape * m_queryShape;  // 0x18
        const hknpShapeQueryInfo * m_queryShapeInfo;  // 0x20
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0x28
        const hknpShapeTagCodec * m_targetShapeTagCodec;  // 0x30
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0x38
        hkTransformf m_queryToTarget;  // 0x40
        bool m_queryAndTargetSwapped;  // 0x80
        hknpCollisionQueryCollector * m_collector;  // 0x88
        bool m_isPoint;  // 0x90
    };
    struct GetClosestPointsToConvexQueryUnscaled : public hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned int processLeaf(int leafData, hkSimdFloat32 & distanceSquaredOut);
        unsigned int processSimdTreeLeaf(unsigned int leafData, const hkAabb & aabb, hkSimdFloat32 & distanceSquaredOut);
    };
    struct GetClosestPointsToConvexQueryScaled : public hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTransformf m_targetToWorldWithScale;  // 0xa0
        hkAabb m_queryAabb;  // 0xe0
        int m_selectResult;  // 0x100
    };
    struct ShapeCastQueryBase : public hknpExternMeshShapeInternals::BaseQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpExternMeshShape & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
        hkSimdFloat32 getFraction() const;
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext & leaf);
        void processLeaf(int leaf);
        hkTransformf m_queryToMesh;  // 0x10
        hknpCollisionQueryContext * m_queryContext;  // 0x50
        const hknpShapeCastQuery * m_query;  // 0x58
        const hknpShapeQueryInfo * m_queryShapeInfo;  // 0x60
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0x68
        const hknpShapeTagCodec * m_targetShapeTagCodec;  // 0x70
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0x78
        bool m_queryAndTargetSwapped;  // 0x80
        hknpCollisionQueryCollector * m_collector;  // 0x88
        hknpCollisionQueryCollector * m_startCollector;  // 0x90
    };
    struct ShapeCastQueryUnscaled : public hknpExternMeshShapeInternals::ShapeCastQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &, const hkcdRay &);
        bool processSimdTreeLeaf(unsigned int, const hkcdRay &, const hkVector4f &);
    };
    struct ShapeCastQueryScaled : public hknpExternMeshShapeInternals::ShapeCastQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(hknpCollisionQueryContext * queryContext, const hkcdRay & ray, const hkVector4f & halfExtent, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpExternMeshShape & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToMesh, const hkTransformf & targetToWorldWithScale, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
        hkcdRay m_ray;  // 0xa0
        hkVector4f m_halfExtent;  // 0xd0
        hkTransformf m_targetToWorldWithScale;  // 0xe0
        int m_selectResult;  // 0x120
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hknpExternMeshShapeInternals(const hknpExternMeshShapeGeometry *, const hknpExternMeshShapeData *);
};
