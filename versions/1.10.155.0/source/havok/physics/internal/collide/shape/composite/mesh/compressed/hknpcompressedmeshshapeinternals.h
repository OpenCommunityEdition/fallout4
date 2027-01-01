#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/types/hkcdray.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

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
template <class LOCAL_TYPE, class SHARED_TYPE, int LOCAL_BITS, int SHARED_BITS> struct hkcdStaticMeshTreeCommonConfig;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hkcdStaticTree { class DynamicStorage4; class DynamicStorage5; }

struct hknpCompressedMeshShapeTreeDataRunData {
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass &staticClass();
    hknpCompressedMeshShapeTreeDataRunData(int data);
    hknpCompressedMeshShapeTreeDataRunData(unsigned short data) : m_data(data) {}
    hknpCompressedMeshShapeTreeDataRunData() {}
    operator unsigned short() const;
    static const hkInternalClassMember Members[];
    unsigned short m_data;
};

struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> {
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompressedMeshShapeTree);
    static const hkClass &staticClass();
    hknpCompressedMeshShapeTree(hkFinishLoadedObjectFlag flag) :
        hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>(flag) {
    }
    hknpCompressedMeshShapeTree();
    static const hkInternalClassMember Members[];
};

struct hknpCompressedMeshShapeData : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompressedMeshShapeData);
    static const hkClass &staticClass();
    hknpCompressedMeshShapeData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_meshTree(flag), m_simdTree(flag) {}
    hknpCompressedMeshShapeData();
    bool hasSimdTree() const { return !m_simdTree.isEmpty(); }
    static const hkInternalClassMember Members[];
    hknpCompressedMeshShapeTree m_meshTree;
    hkcdSimdTree m_simdTree;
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
            float m_f32;
            int m_i32;
        };
    };
    struct GeometryProvider {
        struct PrimitiveCache {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PrimitiveCache);
            PrimitiveCache() { m_aabb.setEmpty(); }
            hkAabb m_aabb;
            hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GeometryProvider);
        template <class T>
        void getCustomPrimitiveData(int, T &) const;
        template <class T>
        void getTriangleData(int, T &) const;
        GeometryProvider(const hknpCompressedMeshShapeCinfo &cinfo);
        ~GeometryProvider() {}
        void overrideDomain(hkAabb &domain) const {}
        int getNumVertices() const;
        int getNumTriangles() const;
        void getVertex(int vi, hkVector4f &vertexOut) const;
        void getIndices(int ti, int *indices) const;
        unsigned char getTriangleLayerData(int ti) const { return 0; }
        int getNumCustomPrimitives() const;
        void getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos &buildInfo) const;
        void getCustomPrimitiveVertex(int cpi, int vi, hkVector4f &vertexOut) const;
    protected:
        const hknpCompressedMeshShapeCinfo &m_cInfo;
        hkArray<GeometryProvider::PrimitiveCache *, hkContainerHeapAllocator> m_primitiveCaches;
    };
    struct KeyMask : public hknpShapeKeyMask {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(KeyMask);
        static const hkClass &staticClass();
        KeyMask(hkFinishLoadedObjectFlag flag) : hknpShapeKeyMask(flag), m_filter(flag) {}
        KeyMask(const hknpCompressedMeshShape *shape);
        unsigned int get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &node) const;
        int keyToIndex(unsigned int key) const;
        virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
        virtual bool isShapeKeyEnabled(unsigned int key) const;
        virtual bool commitChanges();
        virtual int calcSize() const { return 32; }
        static const hkInternalClassMember Members[];
        const hknpCompressedMeshShape *m_shape;
        hkArray<unsigned int, hkContainerHeapAllocator> m_filter;
    };
    struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BaseUnaryQuery);
        void initialize(const hknpCompressedMeshShapeTree *mesh, const hknpShapeKeyMask *mask);
        bool filterPrimitiveKey(const hknpShapeKeyMask *mask, unsigned int key) const {
            return !mask || mask->isShapeKeyEnabled(key << m_bitsShift);
        }
        unsigned int enterSubTree(const hknpCompressedMeshShapeTree &from, const hkcdStaticMeshTreeBase::Section *&to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &ctx);
        int prepareSimdTreeLeaf(unsigned int key, hkAabb *leafAabb);
        int m_bitsShift;
        const KeyMask *m_mask;
    };
    template <class T>
    struct AabbOverlaps : public BaseUnaryQuery, public hkcdSimdTree::LeafCollector {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbOverlaps);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpCompressedMeshShape &targetShape, const hknpCompressedMeshShapeTree *mesh, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, T *collector);
        unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &leaf);
        unsigned int processLeaf(int leaf);
        unsigned int processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &leaf, hkAabb *nmpAabb);
        virtual void addLeaves(const unsigned int *leaves, int numLeaves);
        hknpCollisionQueryContext *m_queryContext;
        const hknpAabbQuery *m_query;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpCompressedMeshShape *m_targetShape;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpShapeTagCodec *m_shapeTagCodec;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hkPadSpu<T *> m_collector;
    };
    struct RayCastQueryBase : public BaseUnaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RayCastQueryBase);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query, const hknpCompressedMeshShape &targetShape, const hknpCompressedMeshShapeTree *mesh, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *collector);
        unsigned int enterSubTree(const hknpCompressedMeshShapeTree &from, const hkcdStaticMeshTreeBase::Section *&to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &ctx, hkcdRay &ray);
        void leaveSubTree(const hkcdStaticMeshTreeBase::Section &from, const hknpCompressedMeshShapeTree &to, const hkcdRay &ray) const {}
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        hknpCollisionQueryContext *m_queryContext;
        const hknpRayCastQuery *m_query;
        const hknpCompressedMeshShape *m_targetShape;
        const hknpShapeTagCodec *m_shapeTagCodec;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hknpCollisionQueryCollector *m_collector;
        hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_queryFlags;
    };
    template <int T>
    struct RayCastQuery : public RayCastQueryBase {
        unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &, const hkcdRay &);
        unsigned int processLeaf(int, const hkAabb &, const hkcdRay &);
        unsigned int processSimdTreeLeaf(unsigned int, const hkcdRay &);
    };
    struct ShapeCastQueryBase : public BaseUnaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeCastQueryBase);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpCompositeShape &targetShape, const hknpCompressedMeshShapeTree *mesh, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
        unsigned int enterSubTree(const hknpCompressedMeshShapeTree &from, const hkcdStaticMeshTreeBase::Section *&to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &ctx);
        void leaveSubTree(const hkcdStaticMeshTreeBase::Section &from, const hknpCompressedMeshShapeTree &to) const {}
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &leaf);
        void processLeaf(int leaf);
        hkTransformf m_queryToMesh;
        hknpCollisionQueryContext *m_queryContext;
        const hknpShapeCastQuery *m_query;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpQueryFilterData *m_targetShapeFilterData;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpCompositeShape *m_targetShape;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector *m_collector;
        hknpCollisionQueryCollector *m_startCollector;
    };
    struct ShapeCastQueryUnscaled : public ShapeCastQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeCastQueryUnscaled);
        void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext &, const hkcdRay &);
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
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
    struct BaseBinaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BaseBinaryQuery);
        void initialize(const hknpCompressedMeshShapeTree *meshA, const hknpCompressedMeshShapeTree *meshB);
        bool filterPrimitiveKeyInA(const hknpShapeKeyMask *mask, unsigned int key) const {
            return !mask || mask->isShapeKeyEnabled(key << m_bitsShiftA);
        }
        bool filterPrimitiveKeyInB(const hknpShapeKeyMask *mask, unsigned int key) const {
            return !mask || mask->isShapeKeyEnabled(key << m_bitsShiftB);
        }
        int m_bitsShiftA;
        int m_bitsShiftB;
    };
    struct GetClosestPointsToMeshQueryBase : public BaseBinaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToMeshQueryBase);
        template <class NODE>
        void processLeaves(const NODE &, const NODE &);
        hknpCollisionQueryContext *m_queryContext;
        const hknpClosestPointsQuery *m_query;
        const hknpCompressedMeshShape *m_queryShape;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpShapeTagCodec *m_queryShapeTagCodec;
        const hknpCompressedMeshShape *m_targetShape;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        hkTransformf m_targetToQuery;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector *m_collector;
    };
    struct GetClosestPointsToMeshQueryUnscaled : public GetClosestPointsToMeshQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToMeshQueryUnscaled);
        template <class NODE>
        unsigned int processNodes(const NODE &, const NODE &) const;
        hkSimdFloat32 distanceSquared(const hkAabb &aabbA, const hkAabb &aabbB) const;
    };
    struct GetClosestPointsToMeshQueryScaled : public GetClosestPointsToMeshQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToMeshQueryScaled);
        template <class NODE>
        unsigned int processNodes(const NODE &, const NODE &) const;
        hkSimdFloat32 distanceSquared(const hkAabb &aabbA, const hkAabb &aabbB) const;
    };
    struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToConvexQueryBase);
        template <class NODE>
        unsigned int processLeaf(const NODE &leaf) { return processLeaf(leaf->getData()); }
        unsigned int processLeaf(int primitiveIndex);
        hknpCollisionQueryContext *m_queryContext;
        const hknpClosestPointsQuery *m_query;
        const hknpConvexShape *m_queryShape;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpCompositeShape *m_targetShape;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        bool m_isQueryShapePoint;
        hknpCollisionQueryCollector *m_collector;
    };
    struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToConvexQueryUnscaled);
        template <class NODE>
        unsigned int processLeaf(const NODE &, const hkAabb &, hkSimdFloat32 &);
        unsigned int processSimdTreeLeaf(unsigned int, const hkAabb &, hkSimdFloat32 &);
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
    struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToHeightFieldQueryBase);
        template <class NODE>
        unsigned int processLeaf(const NODE &leaf);
        template <class NODE>
        int select(const NODE *) const { return m_selectResult; }
        hknpCollisionQueryContext *m_queryContext;
        const hknpClosestPointsQuery *m_query;
        const hknpHeightFieldShape *m_queryShape;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpCompressedMeshShape *m_targetShape;
        const hknpQueryFilterData *m_targetShapeFilterData;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        hknpCollisionQueryCollector *m_collector;
        hknpClosestPointsQuery m_flippedQuery;
        hkTransformf m_queryToTarget;
        hkTransformf m_targetToQuery;
        bool m_queryAndTargetSwapped;
        int m_selectResult;
    };
    struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToHeightFieldQueryUnscaled);
        template <class TREE, class NODE>
        unsigned int processNode(const NODE &) const;
        template <class TREE, class NODE>
        int processChildren(const NODE *);
    };
    struct GetClosestPointsToHeightFieldQueryScaled0 : public GetClosestPointsToHeightFieldQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToHeightFieldQueryScaled0);
        template <class TREE, class NODE>
        unsigned int processNode(const NODE &) const;
        template <class TREE, class NODE>
        int processChildren(const NODE *);
        hkTransformf m_heightfieldToWorld;
        hkTransformf m_worldToHeightfield;
    };
    struct GetClosestPointsToHeightFieldQueryScaled1 : public GetClosestPointsToHeightFieldQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToHeightFieldQueryScaled1);
        template <class TREE, class NODE>
        unsigned int processNode(const NODE &) const;
        template <class TREE, class NODE>
        int processChildren(const NODE *);
        hkTransformf m_targetToQueryWithScale;
    };
    struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointsToHeightFieldQueryScaled2);
        template <class TREE, class NODE>
        unsigned int processNode(const NODE &) const;
        template <class TREE, class NODE>
        int processChildren(const NODE *);
        hkTransformf m_heightfieldToWorld;
        hkTransformf m_worldToHeightfield;
        hkTransformf m_targetToWorldWithScale;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompressedMeshShapeInternals);
    static short encode16(const float &valueReal);
    static float decode16(const short &valueI16);
    static const hknpCompressedMeshShapeTree &getMesh(const hknpCompressedMeshShape &shape);
    static hknpCompressedMeshShapeTree &getMesh(hknpCompressedMeshShape &shape);
    static const hkcdSimdTree &getSimdTree(const hknpCompressedMeshShape &shape);
    static hkcdSimdTree &getSimdTree(hknpCompressedMeshShape &shape);
    static unsigned int isTrianglePartOfQuad(const hknpCompressedMeshShape *shape, unsigned int primitiveKey);
    static unsigned int isTriangleInterior(const hknpCompressedMeshShape *shape, unsigned int primitiveKey);
    static hknpShapeType::Enum getShapeTypeForCustomPrimitive(CustomPrimitiveType customPrimitiveType);
    hknpConvexShape *decodeCustomPrimitive(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder &decoder, int primitiveIndex, const hkVector4f &scale, unsigned char *buffer, int bufferSize) const;
    int decodePrimitiveVertices(hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Decoder &decoder, int primitiveIndex, hkcdStaticMeshTreeBase::Primitive::Type primitiveType, hkcdVertex *vertexBuffer, int *numVerticesOut, float *convexRadiusOut) const;
private:
    hknpCompressedMeshShapeInternals(const hknpCompressedMeshShapeCinfo &);
protected:
    static const hknpShapeType::Enum s_customPrimitiveToShapeType[3];
};

#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.inl"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl"
