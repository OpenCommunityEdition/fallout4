#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/math/matrix/hktransformutil.h"
#include "havok/common/base/monitor/hkmonitorstream.inl"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/geometry/aabb/hkaabbutil.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/physics/internal/collide/query/hknpspatialqueryutil.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/collide/shape/hknpshapeutil.h"
#include "havok/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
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

#ifndef HK_TIME_CODE_BLOCK
#define HK_TIME_CODE_BLOCK_NAME2(NAME, LINE) NAME##LINE
#define HK_TIME_CODE_BLOCK_NAME(NAME, LINE) HK_TIME_CODE_BLOCK_NAME2(NAME, LINE)
#define HK_TIME_CODE_BLOCK(NAME) \
    hkMonitorStream *HK_TIME_CODE_BLOCK_NAME(_timerStreamPtr, __LINE__) = hkMonitorStream::getInstancePtr(); \
    if (HK_TIME_CODE_BLOCK_NAME(_timerStreamPtr, __LINE__)->memoryAvailable()) { \
        hkMonitorStream::TimerCommand *command = reinterpret_cast<hkMonitorStream::TimerCommand *>(HK_TIME_CODE_BLOCK_NAME(_timerStreamPtr, __LINE__)->getEnd()); \
        command->m_commandAndMonitor = "Tt" NAME; \
        command->setTime(); \
        HK_TIME_CODE_BLOCK_NAME(_timerStreamPtr, __LINE__)->setEnd(reinterpret_cast<char *>(command + 1)); \
    } \
    hkTimeFunctionHelper h(HK_TIME_CODE_BLOCK_NAME(_timerStreamPtr, __LINE__))
#endif

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6 {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStaticCompoundShapeTree);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeTree() {}
    hknpStaticCompoundShapeTree(hkFinishLoadedObjectFlag flag) : DefaultTreeStorage6(flag) {}
    static const hkInternalClassMember Members[];
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDynamicCompoundShapeTree);
    static const hkClass &staticClass();
    hknpDynamicCompoundShapeTree() {}
    hknpDynamicCompoundShapeTree(hkFinishLoadedObjectFlag flag) : DefaultTree32Storage(flag) {}
    static const hkInternalClassMember Members[];
};

struct hknpStaticCompoundShapeData : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpStaticCompoundShapeData);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeData() {}
    hknpStaticCompoundShapeData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_aabbTree(flag) {}
    static const hkInternalClassMember Members[];
    hknpStaticCompoundShapeTree m_aabbTree;
};

struct hknpDynamicCompoundShapeData : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpDynamicCompoundShapeData);
    static const hkClass &staticClass();
    hknpDynamicCompoundShapeData() {}
    hknpDynamicCompoundShapeData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_aabbTree(flag) {}
    static const hkInternalClassMember Members[];
    hknpDynamicCompoundShapeTree m_aabbTree;
};

// How far the faces of an aabb are at least from those of the near miss aabb around it.
inline hkSimdFloat32 hknpCompoundShapeComputeNmpRadius(const hkAabb &aabb, const hkAabb &nmpAabb) {
    hkVector4f dMin;
    dMin.setSub(aabb.m_min, nmpAabb.m_min);
    hkVector4f dMax;
    dMax.setSub(nmpAabb.m_max, aabb.m_max);
    hkVector4f dAll;
    dAll.setMin(dMin, dMax);
    return dAll.horizontalMin<3>();
}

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

template <class COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape *compound, const hknpShape *model, int instanceIndex, const hknpShapeInstance &instanceValue, const hknpShapeKeyMask *mask, hknpCompoundShapeAabbOverlapsProcessInstanceData *output, hkAabb *__restrict nmpAabbInOut, COLLECTOR *collector) {
    hknpQueryFilterData targetChildShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath targetChildShapeKeyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec) {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body, output->m_targetShapeInfo->m_rootShape,
                                        compound, targetChildShapeKeyPath.getKey(), instanceValue.getShape(), &targetChildShapeFilterData);
        if (output->m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData = output->m_query->m_filterData;
            shapeFilterInputA.m_body = output->m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            shapeFilterInputA.m_shape = 0;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData = targetChildShapeFilterData;
            shapeFilterInputB.m_body = output->m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = compound;
            shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.getKey();
            shapeFilterInputB.m_shape = instanceValue.getShape();
            if (!output->m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB)) {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE) {
        hknpAabbQueryUtil::addHit(output->m_queryShapeInfo->m_body, output->m_query->m_filterData, output->m_targetShapeInfo->m_body, targetChildShapeKeyPath.getKey(),
                                  targetChildShapeFilterData, collector);
    } else {
        hknpAabbQuery subQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE) {
            hkTransformf invTransform;
            instanceValue.getFullTransformInverse(invTransform);
            hkAabbUtil::calcAabb(invTransform, output->m_transformedAabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), subQuery.m_aabb);
        } else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION) {
            hkAabbUtil::transformAabbIntoLocalSpace(instanceValue.getTransform(), output->m_transformedAabb, subQuery.m_aabb);
        } else {
            subQuery.m_aabb.m_min.setSub(output->m_transformedAabb.m_min, instanceValue.getTransform().getTranslation());
            subQuery.m_aabb.m_max.setSub(output->m_transformedAabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo targetChildShapeInfo(output->m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = model;
        targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
        targetChildShapeInfo.m_shapeKeyMask = mask;

        hkAabb nmpAabb;
        nmpAabb.m_max.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>());
        nmpAabb.m_min.setNeg<4>(nmpAabb.m_max);
        model->queryAabbImpl(output->m_queryContext, subQuery, *output->m_queryShapeInfo, targetChildShapeFilterData, targetChildShapeInfo, collector, &nmpAabb);

        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE))) {
            nmpAabb.m_min.add(instanceValue.getTransform().getTranslation());
            nmpAabb.m_max.add(instanceValue.getTransform().getTranslation());
        } else {
            hkSimdFloat32 nmpRadius = hknpCompoundShapeComputeNmpRadius(subQuery.m_aabb, nmpAabb);
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE) {
                const hkVector4f scale = instanceValue.getScale();
                const hkSimdFloat32 maxScale = scale.horizontalMin<3>();
                nmpRadius = nmpRadius * maxScale;
            }
            nmpAabb = output->m_transformedAabb;
            nmpAabb.expandBy(nmpRadius);
        }
        nmpAabbInOut->setIntersection(nmpAabb, *nmpAabbInOut);
    }
}

struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask {
    typedef hknpShapeInstance Instance;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompoundShapeInternalsKeyMask);
    template <class NODE>
    unsigned int getNode(const NODE &node) const { return hkcdStaticTree::Filtering<1>::get(m_filter.begin(), node.m_index); }
    static const hkClass &staticClass();
    hknpCompoundShapeInternalsKeyMask(const hknpCompoundShape *shape) {}
    virtual ~hknpCompoundShapeInternalsKeyMask() {
        for (int i = 0; i < m_instanceMasks.getSize(); i++) {
            delete m_instanceMasks[i];
        }
    }
    hknpCompoundShapeInternalsKeyMask(hkFinishLoadedObjectFlag f) : hknpCompoundShapeKeyMask(f), m_instanceMasks(f), m_filter(f) {}
    const hknpShapeKeyMask *getInstanceMask(int index) const { return m_instanceMasks[index]; }
    hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> keyToInstanceId(unsigned int key) const {
        return hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>(key >> 32 - m_shape->getNumShapeKeyBits());
    }
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled) {
        const hknpShapeInstanceId id = keyToInstanceId(key);
        hknpShapeKeyMask *instanceMask = m_instanceMasks[id.value()];
        if (instanceMask) {
            instanceMask->setShapeKeyEnabled(key << m_shape->getNumShapeKeyBits(), isEnabled);
        } else {
            const int node = m_shape->getInstance(id).getLeafIndex();
            hkcdStaticTree::Filtering<1>::set(m_filter.begin(), node, isEnabled);
        }
    }
    virtual bool commitChanges() { return false; }
    virtual bool isShapeKeyEnabled(unsigned int key) const {
        const hknpShapeInstanceId id = keyToInstanceId(key);
        const hknpShapeKeyMask *instanceMask = m_instanceMasks[id.value()];
        if (instanceMask) {
            return instanceMask->isShapeKeyEnabled(key << m_shape->getNumShapeKeyBits());
        }

        const int node = m_shape->getInstance(id).getLeafIndex();
        return hkcdStaticTree::Filtering<1>::get(m_filter.begin(), node) != 0;
    }
    virtual unsigned int isInstanceEnabled(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> id) const {
        const int node = m_shape->getInstance(id).getLeafIndex();
        return hkcdStaticTree::Filtering<1>::get(m_filter.begin(), node);
    }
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
        ScaleAndTransformCollector() {}
        void init(const hkTransformf *transform, const hkVector4f &scale, const hkVector4f &invScale, hknpCollisionQueryCollector *childCollector) {
            m_scale = scale;
            m_invScale = invScale;
            m_childCollector = childCollector;
            m_transform = transform;
            m_hints = childCollector->m_hints;
            m_earlyOutThreshold = childCollector->getEarlyOutThreshold();
        }
        virtual void reset() { m_childCollector->reset(); }
        virtual bool hasHit() const { return m_childCollector->hasHit(); }
        virtual int getNumHits() const { return m_childCollector->getNumHits(); }
        virtual const hknpCollisionResult *getHits() const { return m_childCollector->getHits(); }
        virtual void addHit(const hknpCollisionResult &flippedHit) {
            hknpCollisionResult hit = flippedHit;
            hit.m_position.mul(m_scale);
            hit.m_position._setTransformedPos(*m_transform, hit.m_position);
            hit.m_normal.mul(m_invScale);
            hit.m_normal._setRotatedDir(m_transform->getRotation(), hit.m_normal);
            hit.m_normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            m_childCollector->addHit(hit);
            m_earlyOutThreshold = m_childCollector->getEarlyOutThreshold();
        }
    protected:
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf *m_transform;
        hknpCollisionQueryCollector *m_childCollector;
    };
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
        void initialize(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, COLLECTOR *collector) {
            Accessor<MODE>::initialize(&targetShape, targetShapeInfo.m_shapeKeyMask);
            m_data.m_queryContext = queryContext;
            m_data.m_query = &query;
            m_data.m_queryShapeInfo = &queryShapeInfo;
            m_data.m_targetShapeInfo = &targetShapeInfo;
            m_data.m_targetShapeFilterData = &targetShapeFilterData;
            m_data.m_shapeTagCodec = queryContext->m_shapeTagCodec;
            m_collector = collector;
        }
        template <class NODE>
        __forceinline void processLeafNmp(const NODE &leaf, hkAabb *__restrict nmpAabb) {
            const int instanceIndex = leaf->getData();
            const hknpShapeInstance &instance = this->getInstance(instanceIndex, 0);
            if (instance.isEnabled()) {
                processInstance(instance.getShape(), instanceIndex, instance, nmpAabb);
            }
        }
        template <class NODE>
        __forceinline void processLeaf(const NODE &leaf) {
            const int instanceIndex = leaf->getData();
            const hknpShapeInstance &instance = this->getInstance(instanceIndex, 0);
            if (instance.isEnabled()) {
                hkAabb nmpAabb;
                processInstance(instance.getShape(), instanceIndex, instance, &nmpAabb);
            }
        }
        __forceinline void processInstance(const hknpShape *model, int instanceIndex, const hknpShapeInstance &instanceValue, hkAabb *__restrict nmpAabb) {
            hknpCompoundShapeAabbOverlapsProcessInstance(this->m_targetShape, model, instanceIndex, instanceValue, this->getInstanceMask(instanceIndex), &m_data, nmpAabb, m_collector);
        }
        void finalize() {}
        COLLECTOR *m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
    template <int MODE>
    struct RayCast : public Accessor<MODE> {
        void initialize(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query, const typename IMPL::ShapeType &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *collector) {
            Accessor<MODE>::initialize(&targetShape, targetShapeInfo.m_shapeKeyMask);
            m_query = &query;
            m_queryContext = queryContext;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_targetShapeInfo = &targetShapeInfo;
            m_collector = collector;
            m_shapeTagCodec = queryContext->m_shapeTagCodec;
        }
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        template <class NODE>
        bool processLeaf(const NODE &leaf, const hkcdRay &) {
            HK_TIME_CODE_BLOCK("processLeaf");
            const int instanceIndex = leaf->getData();
            const hknpShapeInstance &instance = this->getInstance(instanceIndex, 0);
            if (instance.isEnabled()) {
                hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
                hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
                targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->getNumShapeKeyBits());

                const hknpShape *targetChildShape = instance.getShape();
                if (m_queryContext->m_shapeTagCodec) {
                    m_shapeTagCodec->decode(instance.getShapeTag(), hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape,
                                            this->m_targetShape, targetChildShapeKeyPath.getKey(), targetChildShape, &targetChildShapeFilterData);
                    if (m_query->m_filter) {
                        hknpCollisionFilter::FilterInput shapeFilterInputA;
                        shapeFilterInputA.m_filterData = m_query->m_filterData;
                        shapeFilterInputA.m_body = 0;
                        shapeFilterInputA.m_rootShape = 0;
                        shapeFilterInputA.m_parentShape = 0;
                        shapeFilterInputA.m_shapeKey = 0xFFFFFFFF;
                        shapeFilterInputA.m_shape = 0;

                        hknpCollisionFilter::FilterInput shapeFilterInputB;
                        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                        shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                        shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                        shapeFilterInputB.m_parentShape = this->m_targetShape;
                        shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.getKey();
                        shapeFilterInputB.m_shape = targetChildShape;
                        if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB)) {
                            return !m_collector->hasHit();
                        }
                    }
                }

                const hkVector4f scale = instance.getScale();
                hkVector4f invScale;
                invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);

                hkTransformf targetChildShapeToWorld;
                hkTransformfUtil::_mulTransformTransform(*m_targetShapeInfo->m_shapeToWorld, instance.getTransform(), &targetChildShapeToWorld);

                hknpRayCastQuery targetChildShapeQuery = *m_query;
                hkVector4f origin;
                hkVector4f direction;
                origin._setTransformedInversePos(instance.getTransform(), m_query->m_ray.m_origin);
                direction._setRotatedInverseDir(instance.getTransform().getRotation(), m_query->m_ray.m_direction);
                origin.mul(invScale);
                direction.mul(invScale);
                targetChildShapeQuery.m_ray.setOriginDirection(origin, direction, m_collector->getEarlyOutThreshold());

                hkTransformf identity;
                identity.setIdentity();
                hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
                targetChildShapeInfo.m_shapeToWorld = &identity;
                targetChildShapeInfo.m_parentShape = this->m_targetShape;
                targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
                targetChildShapeInfo.m_shapeKeyMask = this->getInstanceMask(instanceIndex);

                m_scaleAndTransformCollector.init(&targetChildShapeToWorld, scale, invScale, m_collector);
                targetChildShape->castRayImpl(m_queryContext, targetChildShapeQuery, targetChildShapeFilterData, targetChildShapeInfo, &m_scaleAndTransformCollector);
            }
            return !m_collector->hasHit();
        }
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
        void initialize(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
            Accessor<MODE>::initialize(&targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeInfo = &targetShapeInfo;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
            m_startCollector = startCollector;
        }
        hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
        template <class NODE>
        void processLeaf(const NODE &leaf, const hkcdRay &) {
            const int instanceIndex = leaf->getData();
            const hknpShapeInstance &instance = this->getInstance(instanceIndex, 0);
            if (instance.isEnabled()) {
                hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
                hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
                targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->getNumShapeKeyBits());

                const hknpShape *targetChildShape = instance.getShape();
                if (m_queryContext->m_shapeTagCodec) {
                    m_targetShapeTagCodec->decode(instance.getShapeTag(), hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape,
                                                  this->m_targetShape, targetChildShapeKeyPath.getKey(), targetChildShape, &targetChildShapeFilterData);
                    if (m_query->m_filter) {
                        hknpCollisionFilter::FilterInput shapeFilterInputA;
                        shapeFilterInputA.m_filterData = m_query->m_filterData;
                        shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                        shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                        shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                        shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                        shapeFilterInputA.m_shape = m_query->m_shape;

                        hknpCollisionFilter::FilterInput shapeFilterInputB;
                        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                        shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                        shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                        shapeFilterInputB.m_parentShape = this->m_targetShape;
                        shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.getKey();
                        shapeFilterInputB.m_shape = targetChildShape;
                        if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB)) {
                            return;
                        }
                    }
                }

                hkTransformf targetChildShapeToWorld;
                hkTransformfUtil::_mulTransformTransform(*m_targetShapeInfo->m_shapeToWorld, instance.getTransform(), &targetChildShapeToWorld);

                hknpShapeCastQuery targetChildShapeQuery = *m_query;
                hkVector4f castDirectionChildSpace;
                castDirectionChildSpace._setRotatedInverseDir(instance.getTransform().getRotation(), m_query->m_ray.m_direction);
                targetChildShapeQuery.m_ray.setOriginDirection(hkVector4f::getZero(), castDirectionChildSpace, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

                hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
                targetChildShapeInfo.m_shapeToWorld = &targetChildShapeToWorld;
                targetChildShapeInfo.m_parentShape = this->m_targetShape;
                targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
                targetChildShapeInfo.m_shapeKeyMask = this->getInstanceMask(instanceIndex);
                targetChildShapeInfo.m_shapeConvexRadius = targetChildShape->m_convexRadius;

                const hkVector4f &scale = instance.getScale();
                if (!scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                    targetChildShapeInfo.m_shapeIsScaled = 1;
                    targetChildShapeInfo.m_shapeScale = scale;
                    targetChildShapeInfo.m_shapeScaleOffset.setZero();
                    targetChildShapeInfo.m_shapeScaleMode = instance.getScaleMode();
                    if (targetChildShape->getFlags().anyIsSet(hknpShape::IS_CONVEX_SHAPE)) {
                        hknpShapeUtil::calcScalingParameters(*static_cast<const hknpConvexShape *>(targetChildShape), instance.getScaleMode(), &targetChildShapeInfo.m_shapeScale,
                                                             &targetChildShapeInfo.m_shapeConvexRadius.ref(), &targetChildShapeInfo.m_shapeScaleOffset);
                    }
                }

                hkTransformf queryToTargetChild;
                queryToTargetChild._setMulInverseMul(targetChildShapeToWorld, *m_queryShapeInfo->m_shapeToWorld);
                m_queryContext->m_dispatcher->castShape(m_queryContext, targetChildShapeQuery, *m_queryShapeInfo, targetChildShape, targetChildShapeFilterData, targetChildShapeInfo,
                                                        queryToTargetChild, m_queryAndTargetSwapped, m_collector, m_startCollector);
            }
        }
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
        void initialize(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
            Accessor<MODE>::initialize(&targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
        template <class NODE>
        void processLeaf(const NODE &leaf, const hkAabb &, hkSimdFloat32 &distanceSquared) {
            const int instanceIndex = leaf->getData();
            const hknpShapeInstance &instance = this->getInstance(instanceIndex, 0);
            if (instance.isEnabled()) {
                hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
                hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
                targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->getNumShapeKeyBits());

                const hknpShape *targetChildShape = instance.getShape();
                if (m_queryContext->m_shapeTagCodec) {
                    m_targetShapeTagCodec->decode(instance.getShapeTag(), hknpCollisionQueryType::GET_CLOSEST_POINTS, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape,
                                                  this->m_targetShape, targetChildShapeKeyPath.getKey(), targetChildShape, &targetChildShapeFilterData);
                    if (m_query->m_filter) {
                        hknpCollisionFilter::FilterInput shapeFilterInputA;
                        shapeFilterInputA.m_filterData = m_query->m_filterData;
                        shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                        shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                        shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                        shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                        shapeFilterInputA.m_shape = m_query->m_shape;

                        hknpCollisionFilter::FilterInput shapeFilterInputB;
                        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                        shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                        shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                        shapeFilterInputB.m_parentShape = this->m_targetShape;
                        shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.getKey();
                        shapeFilterInputB.m_shape = targetChildShape;
                        if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB)) {
                            return;
                        }
                    }
                }

                hkTransformf targetChildShapeToWorld;
                hkTransformfUtil::_mulTransformTransform(*m_targetShapeInfo->m_shapeToWorld, instance.getTransform(), &targetChildShapeToWorld);

                hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
                targetChildShapeInfo.m_parentShape = this->m_targetShape;
                targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
                targetChildShapeInfo.m_shapeToWorld = &targetChildShapeToWorld;
                targetChildShapeInfo.m_shapeKeyMask = this->getInstanceMask(instanceIndex);
                targetChildShapeInfo.m_shapeConvexRadius = targetChildShape->m_convexRadius;

                if (instance.getFlags() & hknpShapeInstance::HAS_SCALE) {
                    const hkVector4f &scale = instance.getScale();
                    targetChildShapeInfo.m_shapeIsScaled = 1;
                    targetChildShapeInfo.m_shapeScale = scale;
                    targetChildShapeInfo.m_shapeScaleOffset.setZero();
                    targetChildShapeInfo.m_shapeScaleMode = instance.getScaleMode();
                    if (targetChildShape->getFlags().anyIsSet(hknpShape::IS_CONVEX_SHAPE)) {
                        hknpShapeUtil::calcScalingParameters(*static_cast<const hknpConvexShape *>(targetChildShape), instance.getScaleMode(), &targetChildShapeInfo.m_shapeScale,
                                                             &targetChildShapeInfo.m_shapeConvexRadius.ref(), &targetChildShapeInfo.m_shapeScaleOffset);
                    }
                }

                hkTransformf queryToTargetChild;
                queryToTargetChild._setMulInverseMul(instance.getTransform(), m_queryToTarget);
                m_queryContext->m_dispatcher->getClosestPoints(m_queryContext, *m_query, *m_queryShapeInfo, targetChildShape, targetChildShapeFilterData, targetChildShapeInfo,
                                                               queryToTargetChild, m_queryAndTargetSwapped, m_collector);

                hkSimdFloat32 threshold;
                threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->getEarlyOutThreshold());
                distanceSquared = threshold * threshold;
            }
        }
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
    template <class TREE>
    static void calcAabbImpl(const typename IMPL::ShapeType *shape, hkAabb &aabbOut) {
        aabbOut.setEmpty();
        const TREE &tree = IMPL::getTree(*shape);
        if (!tree.isEmpty()) {
            hkInplaceArray<typename TREE::NodeContext, 32, hkContainerHeapAllocator> stack;
            tree.initializeRootContext(stack.expandOne(), true);
            do {
                const typename TREE::NodeContext node = stack.back();
                stack.popBack();
                if (node->isInternal()) {
                    tree.fetchChildren(node, stack.expandBy(2), true);
                } else {
                    if (shape->getInstance(hknpShapeInstanceId(node->getData())).isEnabled()) {
                        aabbOut.includeAabb(node.m_aabb);
                    }
                }
            } while (stack.getSize());

            if (aabbOut.m_min.greater(aabbOut.m_max).template anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
                hkStringBuf str;
                str.printf("The compound shape at 0x%p has no enabled instances. Setting a dummy AABB.", shape);
                hkAabb domainAabb;
                tree.getDomain(domainAabb);
                hkVector4f center;
                domainAabb.getCenter(center);
                aabbOut.includePoint(center);
            }
        } else {
            hkStringBuf str;
            str.printf("The compound shape at 0x%p has no instances. Setting a dummy AABB.", shape);
            aabbOut.includePoint(hkVector4f::getZero());
        }
    }
    template <int MODE>
    static void castRayImpl(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query, const typename IMPL::ShapeType &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *collector) {
        HK_TIME_CODE_BLOCK("CompoundCastRay");
        RayCast<MODE> cmpQuery;
        cmpQuery.initialize(queryContext, query, targetShape, targetShapeInfo, targetShapeFilterData, collector);
        if (collector->m_hints & hknpCollisionQueryCollector::HINT_STOP_AT_FIRST_HIT) {
            hkcdDefaultTreeQueries::visible(IMPL::getTree(targetShape), query.m_ray, cmpQuery);
        } else {
            hkcdDefaultTreeQueries::rayCastExternal(IMPL::getTree(targetShape), query.m_ray, cmpQuery);
        }
    }
    template <int MODE>
    static void castShapeImpl(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
        HK_TIME_CODE_BLOCK("CompoundCastShape");
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        hkTransformf queryToTargetWithScale;
        hknpSpatialQueryUtil::setTransformWithScale(queryToTarget, queryShapeInfo.m_shapeScale, queryShapeInfo.m_shapeScaleOffset, &queryToTargetWithScale);

        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        hkSimdFloat32 aabbExpansion;
        aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
        localQueryAabb.expandBy(aabbExpansion);

        hkcdRay localRay;
        hkVector4f rayStart;
        localQueryAabb.getCenter(rayStart);
        localRay.setOriginDirection(rayStart, query.m_ray.m_direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkVector4f localQueryAabbHalfExtents;
        localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);

        ShapeCast<MODE> cmpQuery;
        cmpQuery.initialize(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
        hkcdDefaultTreeQueries::aabbCastExternal(IMPL::getTree(targetShape), localRay, localQueryAabbHalfExtents, cmpQuery);
    }
    template <int MODE>
    static void getClosestPointsImpl(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        HK_TIME_CODE_BLOCK("CompoundGetClosestPoints");
        ClosestPointsToConvexQuery<MODE> cmpQuery;
        cmpQuery.initialize(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);

        hkTransformf queryToTargetWithScale;
        hknpSpatialQueryUtil::setTransformWithScale(queryToTarget, queryShapeInfo.m_shapeScale, queryShapeInfo.m_shapeScaleOffset, &queryToTargetWithScale);
        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);

        hkSimdFloat32 squaredDistance;
        squaredDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector->getEarlyOutThreshold());
        squaredDistance = squaredDistance * squaredDistance;
        hkcdDefaultTreeQueries::closest(IMPL::getTree(targetShape), localQueryAabb, cmpQuery, squaredDistance);
    }
    template <int MODE, class COLLECTOR>
    static void queryAabbImpl(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const typename IMPL::ShapeType &targetShape, const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData, COLLECTOR *collector, hkAabb *nmpAabb) {
        AabbOverlaps<MODE, COLLECTOR> cmpQuery;
        cmpQuery.initialize(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector);
        cmpQuery.m_data.m_transformedAabb = query.m_aabb;
        if (nmpAabb) {
            hkcdDefaultTreeQueries::aabbOverlapsNearMiss(IMPL::getTree(targetShape), cmpQuery.m_data.m_transformedAabb, cmpQuery, *nmpAabb);
        } else {
            hkcdDefaultTreeQueries::aabbOverlapsNoEarlyExit(IMPL::getTree(targetShape), cmpQuery.m_data.m_transformedAabb, cmpQuery);
        }
    }
    typedef typename IMPL::ShapeType ShapeType;
    typedef hknpCompoundShapeInternalsKeyMask KeyMask;
    typedef hknpShapeInstance Instance;
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompoundShapeInternals);
    static const hkClass &staticClass();
    hknpCompoundShapeInternals(hkFinishLoadedObjectFlag);
    hknpCompoundShapeInternals();
    static const hkInternalClassMember Members[];
};
