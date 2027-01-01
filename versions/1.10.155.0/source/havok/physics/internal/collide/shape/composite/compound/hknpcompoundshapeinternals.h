#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"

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
template <class T, int U, class V> struct hkHandle;
namespace hkcdDynamicTree { struct DynamicStorage16; }
namespace hkcdStaticTree { class DynamicStorage6; }

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6 {
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpStaticCompoundShapeTree(hkFinishLoadedObjectFlag flag);
    hknpStaticCompoundShapeTree();
    static const hkInternalClassMember Members[0];
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage {
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDynamicCompoundShapeTree(hkFinishLoadedObjectFlag flag);
    hknpDynamicCompoundShapeTree();
    static const hkInternalClassMember Members[0];
};

struct hknpStaticCompoundShapeData : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpStaticCompoundShapeData(hkFinishLoadedObjectFlag flag);
    hknpStaticCompoundShapeData();
    static const hkInternalClassMember Members[0];
    hknpStaticCompoundShapeTree m_aabbTree;  // 0x10
};

struct hknpDynamicCompoundShapeData : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDynamicCompoundShapeData(hkFinishLoadedObjectFlag flag);
    hknpDynamicCompoundShapeData();
    static const hkInternalClassMember Members[0];
    hknpDynamicCompoundShapeTree m_aabbTree;  // 0x10
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkAabb m_transformedAabb;  // 0x0
    hknpCollisionQueryContext * m_queryContext;  // 0x20
    const hknpAabbQuery * m_query;  // 0x28
    const hknpShapeQueryInfo * m_queryShapeInfo;  // 0x30
    const hknpQueryFilterData * m_targetShapeFilterData;  // 0x38
    const hknpShapeQueryInfo * m_targetShapeInfo;  // 0x40
    const hknpShapeTagCodec * m_shapeTagCodec;  // 0x48
};

struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask {
    typedef hknpShapeInstance Instance;
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCompoundShapeInternalsKeyMask(hkFinishLoadedObjectFlag f);
    hknpCompoundShapeInternalsKeyMask(const hknpCompoundShape * f);
    virtual ~hknpCompoundShapeInternalsKeyMask();
    const hknpShapeKeyMask * getInstanceMask(int index) const;
    hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> keyToInstanceId(unsigned int key) const;
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
    virtual bool commitChanges();
    virtual bool isShapeKeyEnabled(unsigned int key) const;
    virtual unsigned int isInstanceEnabled(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> id) const;
    virtual int calcSize() const;
    static const hkInternalClassMember Members[0];
    const hknpCompoundShape * m_shape;  // 0x8
    hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator> m_instanceMasks;  // 0x10
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;  // 0x20
};

template <class T>
struct hknpCompoundShapeInternals : public T {
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ScaleAndTransformCollector();
        void init(const hkTransformf * transform, const hkVector4f & scale, const hkVector4f & invScale, hknpCollisionQueryCollector * childCollector);
        virtual void reset();
        virtual bool hasHit() const;
        virtual int getNumHits() const;
        virtual const hknpCollisionResult * getHits() const;
        virtual void addHit(const hknpCollisionResult & flippedHit);
    protected:
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf * m_transform;
        hknpCollisionQueryCollector * m_childCollector;
    };
    template <int U>
    struct Accessor {
        const hknpShapeInstance & getInstance(int index, signed char * buffer) const;
        void initialize(const typename T::ShapeType * targetShape, const hknpShapeKeyMask * mask);
        unsigned int filterNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext & node) const;
        unsigned int filterNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext & node) const;
        const hknpShapeKeyMask * getInstanceMask(int index) const;
        const typename T::ShapeType * m_targetShape;
        const hknpCompoundShapeInternalsKeyMask * m_mask;
    };
    template <int U, class V>
    struct AabbOverlaps : public hknpCompoundShapeInternals<T>::Accessor<U> {
        void initialize(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const typename T::ShapeType & targetShape, const hknpShapeQueryInfo & targetShapeInfo, const hknpQueryFilterData & targetShapeFilterData, V * collector);
        void processInstance(const hknpShape * model, int instanceIndex, const hknpShapeInstance & instanceValue, hkAabb * nmpAabb);
        void finalize();
        V * m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
    template <int U>
    struct RayCast : public hknpCompoundShapeInternals<T>::Accessor<U> {
        void initialize(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & query, const typename T::ShapeType & targetShape, const hknpShapeQueryInfo & targetShapeInfo, const hknpQueryFilterData & targetShapeFilterData, hknpCollisionQueryCollector * collector);
        hkSimdFloat32 getFraction() const;
        hknpCollisionQueryContext * m_queryContext;
        const hknpRayCastQuery * m_query;
        const hknpShapeTagCodec * m_shapeTagCodec;
        const hknpShapeQueryInfo * m_targetShapeInfo;
        const hknpQueryFilterData * m_targetShapeFilterData;
        hknpCollisionQueryCollector * m_collector;
        typename hknpCompoundShapeInternals<T>::ScaleAndTransformCollector m_scaleAndTransformCollector;
    };
    template <int U>
    struct ShapeCast : public hknpCompoundShapeInternals<T>::Accessor<U> {
        void initialize(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const typename T::ShapeType & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
        hkSimdFloat32 getFraction() const;
        hknpCollisionQueryContext * m_queryContext;
        const hknpShapeCastQuery * m_query;
        const hknpShapeQueryInfo * m_queryShapeInfo;
        const hknpQueryFilterData * m_targetShapeFilterData;
        const hknpShapeQueryInfo * m_targetShapeInfo;
        const hknpShapeTagCodec * m_targetShapeTagCodec;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector * m_collector;
        hknpCollisionQueryCollector * m_startCollector;
    };
    template <int U>
    struct ClosestPointsToConvexQuery : public hknpCompoundShapeInternals<T>::Accessor<U> {
        void initialize(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const typename T::ShapeType & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector);
        hknpCollisionQueryContext * m_queryContext;
        const hknpClosestPointsQuery * m_query;
        const hknpShapeQueryInfo * m_queryShapeInfo;
        const hknpShapeQueryInfo * m_targetShapeInfo;
        const hknpShapeTagCodec * m_targetShapeTagCodec;
        const hknpQueryFilterData * m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector * m_collector;
    };
    typedef typename T::ShapeType ShapeType;
    typedef hknpCompoundShapeInternalsKeyMask KeyMask;
    typedef hknpShapeInstance Instance;
    typedef typename hknpCompoundShapeInternals<T>::RayCast<0> ?$RayCast@$0A@;
    typedef typename hknpCompoundShapeInternals<T>::Accessor<0> ?$Accessor@$0A@;
    typedef typename hknpCompoundShapeInternals<T>::ShapeCast<0> ?$ShapeCast@$0A@;
    typedef typename hknpCompoundShapeInternals<T>::ClosestPointsToConvexQuery<0> ?$ClosestPointsToConvexQuery@$0A@;
    typedef typename hknpCompoundShapeInternals<T>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > ?$AabbOverlaps@$0A@V?$hkArray@IUhkContainerHeapAllocator@@@@;
    typedef typename hknpCompoundShapeInternals<T>::AabbOverlaps<0, hknpCollisionQueryCollector> ?$AabbOverlaps@$0A@VhknpCollisionQueryCollector@@;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCompoundShapeInternals(hkFinishLoadedObjectFlag);
    hknpCompoundShapeInternals();
    static const hkInternalClassMember Members[0];
};
