#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpCompositeShape;
class hknpCompressedMeshShapeCinfo;
class hknpConvexShape;
class hknpHeightFieldShape;
class hknpShapeTagCodec;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
template <class T, class U, int V, int W> struct hkcdStaticMeshTreeCommonConfig;
namespace hkTrait { template <int T> struct TraitBool; }
namespace hkcdStaticTree { class DynamicStorage4; class DynamicStorage5; }

struct hknpCompressedMeshShapeTreeDataRunData {
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    hknpCompressedMeshShapeTreeDataRunData(int data);
    hknpCompressedMeshShapeTreeDataRunData(unsigned short data);
    hknpCompressedMeshShapeTreeDataRunData();
    operator unsigned short() const;
    static const hkInternalClassMember Members[0];
    unsigned short m_data;  // 0x0
};

struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> {
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> {
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCompressedMeshShapeTree(hkFinishLoadedObjectFlag flag);
    hknpCompressedMeshShapeTree();
    static const hkInternalClassMember Members[0];
};

struct hknpCompressedMeshShapeData : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCompressedMeshShapeData(hkFinishLoadedObjectFlag flag);
    hknpCompressedMeshShapeData();
    bool hasSimdTree() const;
    static const hkInternalClassMember Members[0];
    hknpCompressedMeshShapeTree m_meshTree;  // 0x10
    hkcdSimdTree m_simdTree;  // 0xb0
};

struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape {
    enum CustomPrimitiveType {
        CUSTOM_PRIMITIVE_SPHERE,
        CUSTOM_PRIMITIVE_CAPSULE,
        CUSTOM_PRIMITIVE_CONVEX,
        NUM_CUSTOM_PRIMITIVE_TYPES,
    };
    union F32I32 {
        union {
            float m_f32;  // 0x0
            int m_i32;  // 0x0
        };
    };
    struct GeometryProvider {
        struct PrimitiveCache {
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64 nbytes);
            static void operator delete(void * p, void * nbytes);
            static void operator delete(void * p, unsigned __int64 nbytes);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            PrimitiveCache();
            hkAabb m_aabb;  // 0x0
            hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;  // 0x20
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        GeometryProvider(const hknpCompressedMeshShapeCinfo & cinfo);
        ~GeometryProvider();
        void overrideDomain(hkAabb & domain) const;
        int getNumVertices() const;
        int getNumTriangles() const;
        void getVertex(int vi, hkVector4f & vertexOut) const;
        void getIndices(int ti, int * indices) const;
        unsigned char getTriangleLayerData(int ti) const;
        int getNumCustomPrimitives() const;
        void getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos & buildInfo) const;
        void getCustomPrimitiveVertex(int cpi, int vi, hkVector4f & vertexOut) const;
    protected:
        const hknpCompressedMeshShapeCinfo & m_cInfo;  // 0x0
        hkArray<hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache *, hkContainerHeapAllocator> m_primitiveCaches;  // 0x8
    };
    struct KeyMask : public hknpShapeKeyMask {
        static void * operator new(unsigned __int64 n, void * p);
        static void * operator new(unsigned __int64 nbytes);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        KeyMask(hkFinishLoadedObjectFlag shape);
        KeyMask(const hknpCompressedMeshShape * shape);
        unsigned int get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext & node) const;
        int keyToIndex(unsigned int key) const;
        virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
        virtual bool isShapeKeyEnabled(unsigned int key) const;
        virtual bool commitChanges();
        virtual int calcSize() const;
        static const hkInternalClassMember Members[0];
        const hknpCompressedMeshShape * m_shape;  // 0x8
        hkArray<unsigned int, hkContainerHeapAllocator> m_filter;  // 0x10
    };
    struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(const hknpCompressedMeshShapeTree * mesh, const hknpShapeKeyMask * mask);
        bool filterPrimitiveKey(const hknpShapeKeyMask * mask, unsigned int key) const;
        unsigned int enterSubTree(const hknpCompressedMeshShapeTree & from, const hkcdStaticMeshTreeBase::Section *& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext & ctx);
        int prepareSimdTreeLeaf(unsigned int key, hkAabb * leafAabb);
        int m_bitsShift;  // 0x90
        const hknpCompressedMeshShapeInternals::KeyMask * m_mask;  // 0x98
    };
    template <class T>
    struct AabbOverlaps : public hknpCompressedMeshShapeInternals::BaseUnaryQuery, public hkcdSimdTree::LeafCollector {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpCompressedMeshShape & targetShape, const hknpCompressedMeshShapeTree * mesh, const hknpShapeQueryInfo & targetShapeInfo, const hknpQueryFilterData & targetShapeFilterData, T * collector);
        unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext & leaf);
        unsigned int processLeaf(int leaf);
        unsigned int processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext & leaf, hkAabb * nmpAabb);
        virtual void addLeaves(const unsigned int * leaves, int numLeaves);
        hknpCollisionQueryContext * m_queryContext;
        const hknpAabbQuery * m_query;
        const hknpShapeQueryInfo * m_queryShapeInfo;
        const hknpCompressedMeshShape * m_targetShape;
        const hknpShapeQueryInfo * m_targetShapeInfo;
        const hknpShapeTagCodec * m_shapeTagCodec;
        const hknpQueryFilterData * m_targetShapeFilterData;
        hkPadSpu<T *> m_collector;
    };
    struct RayCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & query, const hknpCompressedMeshShape & targetShape, const hknpCompressedMeshShapeTree * mesh, const hknpShapeQueryInfo & targetShapeInfo, const hknpQueryFilterData & targetShapeFilterData, hknpCollisionQueryCollector * collector);
        unsigned int enterSubTree(const hknpCompressedMeshShapeTree & from, const hkcdStaticMeshTreeBase::Section *& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext & ctx, hkcdRay & ray);
        void leaveSubTree(const hkcdStaticMeshTreeBase::Section & from, const hknpCompressedMeshShapeTree & to, const hkcdRay & ray) const;
        hkSimdFloat32 getFraction() const;
        hknpCollisionQueryContext * m_queryContext;  // 0xa0
        const hknpRayCastQuery * m_query;  // 0xa8
        const hknpCompressedMeshShape * m_targetShape;  // 0xb0
        const hknpShapeTagCodec * m_shapeTagCodec;  // 0xb8
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0xc0
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0xc8
        hknpCollisionQueryCollector * m_collector;  // 0xd0
        hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_queryFlags;  // 0xd8
    };
    template <int T>
    struct RayCastQuery : public hknpCompressedMeshShapeInternals::RayCastQueryBase {
        unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &, const hkcdRay &);
        unsigned int processLeaf(int, const hkAabb &, const hkcdRay &);
        unsigned int processSimdTreeLeaf(unsigned int, const hkcdRay &);
    };
    struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpCompositeShape & targetShape, const hknpCompressedMeshShapeTree * mesh, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
        unsigned int enterSubTree(const hknpCompressedMeshShapeTree & from, const hkcdStaticMeshTreeBase::Section *& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext & ctx);
        void leaveSubTree(const hkcdStaticMeshTreeBase::Section & from, const hknpCompressedMeshShapeTree & to) const;
        hkSimdFloat32 getFraction() const;
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext & leaf);
        void processLeaf(int leaf);
        hkTransformf m_queryToMesh;  // 0xa0
        hknpCollisionQueryContext * m_queryContext;  // 0xe0
        const hknpShapeCastQuery * m_query;  // 0xe8
        const hknpShapeQueryInfo * m_queryShapeInfo;  // 0xf0
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0xf8
        const hknpShapeTagCodec * m_targetShapeTagCodec;  // 0x100
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0x108
        const hknpCompositeShape * m_targetShape;  // 0x110
        bool m_queryAndTargetSwapped;  // 0x118
        hknpCollisionQueryCollector * m_collector;  // 0x120
        hknpCollisionQueryCollector * m_startCollector;  // 0x128
    };
    struct ShapeCastQueryUnscaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &, const hkcdRay &);
        bool processSimdTreeLeaf(unsigned int, const hkcdRay &, const hkVector4f &);
    };
    struct ShapeCastQueryScaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkcdRay m_ray;  // 0x130
        hkVector4f m_halfExtent;  // 0x160
        hkTransformf m_targetToWorldWithScale;  // 0x170
        int m_selectResult;  // 0x1b0
    };
    struct BaseBinaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void initialize(const hknpCompressedMeshShapeTree * meshA, const hknpCompressedMeshShapeTree * meshB);
        bool filterPrimitiveKeyInA(const hknpShapeKeyMask * mask, unsigned int key) const;
        bool filterPrimitiveKeyInB(const hknpShapeKeyMask * mask, unsigned int key) const;
        int m_bitsShiftA;  // 0x120
        int m_bitsShiftB;  // 0x124
    };
    struct GetClosestPointsToMeshQueryBase : public hknpCompressedMeshShapeInternals::BaseBinaryQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpCollisionQueryContext * m_queryContext;  // 0x130
        const hknpClosestPointsQuery * m_query;  // 0x138
        const hknpCompressedMeshShape * m_queryShape;  // 0x140
        const hknpShapeQueryInfo * m_queryShapeInfo;  // 0x148
        const hknpShapeTagCodec * m_queryShapeTagCodec;  // 0x150
        const hknpCompressedMeshShape * m_targetShape;  // 0x158
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0x160
        const hknpShapeTagCodec * m_targetShapeTagCodec;  // 0x168
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0x170
        hkTransformf m_queryToTarget;  // 0x180
        hkTransformf m_targetToQuery;  // 0x1c0
        bool m_queryAndTargetSwapped;  // 0x200
        hknpCollisionQueryCollector * m_collector;  // 0x208
    };
    struct GetClosestPointsToMeshQueryUnscaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkSimdFloat32 distanceSquared(const hkAabb & aabbA, const hkAabb & aabbB) const;
    };
    struct GetClosestPointsToMeshQueryScaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkSimdFloat32 distanceSquared(const hkAabb & aabbA, const hkAabb & aabbB) const;
    };
    struct GetClosestPointsToConvexQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned int processLeaf(int primitiveIndex);
        hknpCollisionQueryContext * m_queryContext;  // 0xa0
        const hknpClosestPointsQuery * m_query;  // 0xa8
        const hknpConvexShape * m_queryShape;  // 0xb0
        const hknpShapeQueryInfo * m_queryShapeInfo;  // 0xb8
        const hknpCompositeShape * m_targetShape;  // 0xc0
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0xc8
        const hknpShapeTagCodec * m_targetShapeTagCodec;  // 0xd0
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0xd8
        hkTransformf m_queryToTarget;  // 0xe0
        bool m_queryAndTargetSwapped;  // 0x120
        bool m_isQueryShapePoint;  // 0x121
        hknpCollisionQueryCollector * m_collector;  // 0x128
    };
    struct GetClosestPointsToConvexQueryUnscaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned int processSimdTreeLeaf(unsigned int, const hkAabb &, hkSimdFloat32 &);
    };
    struct GetClosestPointsToConvexQueryScaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTransformf m_targetToWorldWithScale;  // 0x130
        hkAabb m_queryAabb;  // 0x170
        int m_selectResult;  // 0x190
    };
    struct GetClosestPointsToHeightFieldQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpCollisionQueryContext * m_queryContext;  // 0xa0
        const hknpClosestPointsQuery * m_query;  // 0xa8
        const hknpHeightFieldShape * m_queryShape;  // 0xb0
        const hknpShapeQueryInfo * m_queryShapeInfo;  // 0xb8
        const hknpCompressedMeshShape * m_targetShape;  // 0xc0
        const hknpQueryFilterData * m_targetShapeFilterData;  // 0xc8
        const hknpShapeTagCodec * m_targetShapeTagCodec;  // 0xd0
        const hknpShapeQueryInfo * m_targetShapeInfo;  // 0xd8
        hknpCollisionQueryCollector * m_collector;  // 0xe0
        hknpClosestPointsQuery m_flippedQuery;  // 0xe8
        hkTransformf m_queryToTarget;  // 0x120
        hkTransformf m_targetToQuery;  // 0x160
        bool m_queryAndTargetSwapped;  // 0x1a0
        int m_selectResult;  // 0x1a4
    };
    struct GetClosestPointsToHeightFieldQueryUnscaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct GetClosestPointsToHeightFieldQueryScaled0 : public hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTransformf m_heightfieldToWorld;  // 0x1b0
        hkTransformf m_worldToHeightfield;  // 0x1f0
    };
    struct GetClosestPointsToHeightFieldQueryScaled1 : public hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTransformf m_targetToQueryWithScale;  // 0x1b0
    };
    struct GetClosestPointsToHeightFieldQueryScaled2 : public hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryBase {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTransformf m_heightfieldToWorld;  // 0x1b0
        hkTransformf m_worldToHeightfield;  // 0x1f0
        hkTransformf m_targetToWorldWithScale;  // 0x230
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static short encode16(const float & valueReal);
    static float decode16(const short & valueI16);
    static const hknpCompressedMeshShapeTree & getMesh(const hknpCompressedMeshShape & shape);
    static hknpCompressedMeshShapeTree & getMesh(hknpCompressedMeshShape & shape);
    static const hkcdSimdTree & getSimdTree(const hknpCompressedMeshShape & shape);
    static hkcdSimdTree & getSimdTree(hknpCompressedMeshShape & shape);
    static unsigned int isTrianglePartOfQuad(const hknpCompressedMeshShape * shape, unsigned int primitiveKey);
    static unsigned int isTriangleInterior(const hknpCompressedMeshShape * shape, unsigned int primitiveKey);
    static hknpShapeType::Enum getShapeTypeForCustomPrimitive(hknpCompressedMeshShapeInternals::CustomPrimitiveType customPrimitiveType);
    hknpConvexShape * decodeCustomPrimitive(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder & decoder, int primitiveIndex, const hkVector4f & scale, unsigned char * buffer, int bufferSize) const;
    int decodePrimitiveVertices(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder & decoder, int primitiveIndex, hkcdStaticMeshTreeBase::Primitive::Type primitiveType, hkcdVertex * vertexBuffer, int * numVerticesOut, float * convexRadiusOut) const;
private:
    hknpCompressedMeshShapeInternals(const hknpCompressedMeshShapeCinfo &);
protected:
    static const hknpShapeType::Enum s_customPrimitiveToShapeType[3];
};
