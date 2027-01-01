#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkInternalClassMember;

namespace hkcdDynamicTree {

struct CentroidMetric {
    typedef hkVector4f MetricData;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CentroidMetric);
    CentroidMetric(hkFinishLoadedObjectFlag f) {}
    CentroidMetric() {}
    static const hkInternalClassMember Members[];
};

struct BalanceMetric {
    typedef hkVector4f MetricData;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BalanceMetric);
    BalanceMetric(hkFinishLoadedObjectFlag f) {}
    BalanceMetric() {}
    static const hkInternalClassMember Members[];
};

struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center;
        hkVector4f m_extent;
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AnisotropicMetric);
    AnisotropicMetric(hkFinishLoadedObjectFlag f) {}
    AnisotropicMetric() {}

    template <class AABB>
    void metricInitialize(const AABB &aabb, MetricData &data) const {
        data.m_center.setAdd(aabb.m_min, aabb.m_max);
        data.m_extent.setSub(aabb.m_max, aabb.m_min);
    }

    // The index of the child that grows less when the new box is added to it.
    template <class NODE>
    int metricSelect(const MetricData &data, const NODE *__restrict left, const NODE *__restrict right) const {
        hkAabb leftAabb;
        left->getAabb(leftAabb);
        hkAabb rightAabb;
        right->getAabb(rightAabb);
        MetricData l;
        metricInitialize(leftAabb, l);
        MetricData r;
        metricInitialize(rightAabb, r);
        l.m_center.sub(data.m_center);
        r.m_center.sub(data.m_center);
        l.m_extent.add(data.m_extent);
        r.m_extent.add(data.m_extent);
        const hkSimdFloat32 leftCost = l.m_center.lengthSquared<3>() * l.m_extent.horizontalAdd<3>();
        const hkSimdFloat32 rightCost = r.m_center.lengthSquared<3>() * r.m_extent.horizontalAdd<3>();
        return rightCost < leftCost;
    }

    static const hkInternalClassMember Members[];
};

}  // namespace hkcdDynamicTree
