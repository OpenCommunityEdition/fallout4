#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"

struct hkcdRay;
class hknpDynamicCompoundShape;
class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hknpCompoundShape;
class hknpShape;
class hknpShapeTagCodec;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpCollisionResult;
struct hknpCompoundShapeInternalsKeyMask;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;
template <class T, T U, class V> struct hkHandle;
namespace hkcdDynamicTree { struct DynamicStorage16; }
namespace hkcdStaticTree { class DynamicStorage6; }

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6 {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStaticCompoundShapeTree);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeTree(hkFinishLoadedObjectFlag flag) : hkcdStaticTree::DefaultTreeStorage6(flag) {}
    hknpStaticCompoundShapeTree();
    static const hkInternalClassMember Members[];
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDynamicCompoundShapeTree);
    static const hkClass &staticClass();
    hknpDynamicCompoundShapeTree(hkFinishLoadedObjectFlag flag) : hkcdDynamicTree::DefaultTree32Storage(flag) {}
    hknpDynamicCompoundShapeTree();
    static const hkInternalClassMember Members[];
};

struct hknpStaticCompoundShapeData : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpStaticCompoundShapeData);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_aabbTree(flag) {}
    hknpStaticCompoundShapeData();
    static const hkInternalClassMember Members[];
    hknpStaticCompoundShapeTree m_aabbTree;
};

struct hknpDynamicCompoundShapeData : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpDynamicCompoundShapeData);
    static const hkClass &staticClass();
    hknpDynamicCompoundShapeData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_aabbTree(flag) {}
    hknpDynamicCompoundShapeData();
    static const hkInternalClassMember Members[];
    hknpDynamicCompoundShapeTree m_aabbTree;
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompoundShapeAabbOverlapsProcessInstanceData);
    hkAabb m_transformedAabb;
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpQueryFilterData *m_targetShapeFilterData;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpShapeTagCodec *m_shapeTagCodec;
};

struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask {
    typedef hknpShapeInstance Instance;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompoundShapeInternalsKeyMask);
    template <class NODE>
    unsigned int getNode(const NODE &node) const { return hkcdStaticTree::Filtering<1>::get(m_filter.begin(), node.m_index); }
    static const hkClass &staticClass();
    hknpCompoundShapeInternalsKeyMask(hkFinishLoadedObjectFlag flag) :
        hknpCompoundShapeKeyMask(flag),
        m_instanceMasks(flag),
        m_filter(flag) {
    }
    hknpCompoundShapeInternalsKeyMask(const hknpCompoundShape *f);
    virtual ~hknpCompoundShapeInternalsKeyMask() {}
    const hknpShapeKeyMask *getInstanceMask(int index) const { return m_instanceMasks[index]; }
    hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> keyToInstanceId(unsigned int key) const {
        return hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>(key >> 32 - m_shape->getNumShapeKeyBits());
    }
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
    virtual bool commitChanges() { return false; }
    virtual bool isShapeKeyEnabled(unsigned int key) const;
    virtual unsigned int isInstanceEnabled(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> id) const;
    virtual int calcSize() const { return 48; }
    static const hkInternalClassMember Members[];
    const hknpCompoundShape *m_shape;
    hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator> m_instanceMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;
};

template <class IMPL>
struct hknpCompoundShapeInternals : public IMPL {
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ScaleAndTransformCollector);
        ScaleAndTransformCollector();
        void init(const hkTransformf *transform, const hkVector4f &scale, const hkVector4f &invScale, hknpCollisionQueryCollector *childCollector);
        virtual void reset();
        virtual bool hasHit() const;
        virtual int getNumHits() const { return m_childCollector->getNumHits(); }
        virtual const hknpCollisionResult *getHits() const { return m_childCollector->getHits(); }
        virtual void addHit(const hknpCollisionResult &flippedHit);
    protected:
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf *m_transform;
        hknpCollisionQueryCollector *m_childCollector;
    };
    template <int N, class U>
    static void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpDynamicCompoundShape &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, U *, hkAabb *);
    template <int N>
    static void getClosestPointsImpl(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpDynamicCompoundShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
    template <int N>
    static void castShapeImpl(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpDynamicCompoundShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    template <int N>
    static void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpDynamicCompoundShape &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, hknpCollisionQueryCollector *);
    template <class T>
    static void calcAabbImpl(const hknpDynamicCompoundShape *, hkAabb &);
    template <int MODE>
    struct Accessor {
        const hknpShapeInstance &getInstance(int index, signed char *buffer) const {
            return m_targetShape->getInstance(hknpShapeInstanceId(index));
        }
        void initialize(const typename IMPL::ShapeType *targetShape, const hknpShapeKeyMask *mask) {
            m_targetShape = targetShape;
            m_mask = static_cast<const hknpCompoundShapeInternalsKeyMask *>(mask);
        }
        unsigned int filterNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext &node) const {
            return MODE == 0 || !m_mask || m_mask->getNode(node);
        }
        unsigned int filterNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext &node) const { return 1; }
        const hknpShapeKeyMask *getInstanceMask(int index) const { return MODE != 0 && m_mask ? m_mask->getInstanceMask(index) : 0; }
        const typename IMPL::ShapeType *m_targetShape;
        const hknpCompoundShapeInternalsKeyMask *m_mask;
    };
    template <int MODE, class COLLECTOR>
    struct AabbOverlaps : public Accessor<MODE> {
        template <class NODE>
        void processLeaf(const NODE &);
        template <class NODE>
        void processLeafNmp(const NODE &, hkAabb *__restrict);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, COLLECTOR *collector);
        void processInstance(const hknpShape *model, int instanceIndex, const hknpShapeInstance &instanceValue, hkAabb *nmpAabb);
        void finalize();
        COLLECTOR *m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
    template <int MODE>
    struct RayCast : public Accessor<MODE> {
        template <class NODE>
        bool processLeaf(const NODE &, const hkcdRay &);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query, const typename IMPL::ShapeType &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *collector);
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        hknpCollisionQueryContext *m_queryContext;
        const hknpRayCastQuery *m_query;
        const hknpShapeTagCodec *m_shapeTagCodec;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hknpCollisionQueryCollector *m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;
    };
    template <int MODE>
    struct ShapeCast : public Accessor<MODE> {
        template <class NODE>
        void processLeaf(const NODE &, const hkcdRay &);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        hknpCollisionQueryContext *m_queryContext;
        const hknpShapeCastQuery *m_query;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpQueryFilterData *m_targetShapeFilterData;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector *m_collector;
        hknpCollisionQueryCollector *m_startCollector;
    };
    template <int MODE>
    struct ClosestPointsToConvexQuery : public Accessor<MODE> {
        template <class NODE>
        void processLeaf(const NODE &, const hkAabb &, hkSimdFloat32 &);
        void initialize(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
        hknpCollisionQueryContext *m_queryContext;
        const hknpClosestPointsQuery *m_query;
        const hknpShapeQueryInfo *m_queryShapeInfo;
        const hknpShapeQueryInfo *m_targetShapeInfo;
        const hknpShapeTagCodec *m_targetShapeTagCodec;
        const hknpQueryFilterData *m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector *m_collector;
    };
    typedef typename IMPL::ShapeType ShapeType;
    typedef hknpCompoundShapeInternalsKeyMask KeyMask;
    typedef hknpShapeInstance Instance;
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompoundShapeInternals);
    static const hkClass &staticClass();
    hknpCompoundShapeInternals(hkFinishLoadedObjectFlag);
    hknpCompoundShapeInternals();
    static const hkInternalClassMember Members[];
};
