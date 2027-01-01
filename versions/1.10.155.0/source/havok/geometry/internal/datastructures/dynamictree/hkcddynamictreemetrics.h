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
        hkVector4f leftExtent;
        leftExtent.setSub(leftAabb.m_max, leftAabb.m_min);
        leftExtent.add(data.m_extent);
        hkVector4f rightExtent;
        rightExtent.setSub(rightAabb.m_max, rightAabb.m_min);
        rightExtent.add(data.m_extent);
        hkVector4f leftCenter;
        leftCenter.setAdd(leftAabb.m_max, leftAabb.m_min);
        leftCenter.sub(data.m_center);
        hkVector4f rightCenter;
        rightCenter.setAdd(rightAabb.m_max, rightAabb.m_min);
        rightCenter.sub(data.m_center);
        const hkSimdFloat32 leftCost = leftCenter.lengthSquared<3>() * leftExtent.horizontalAdd<3>();
        const hkSimdFloat32 rightCost = rightCenter.lengthSquared<3>() * rightExtent.horizontalAdd<3>();
        return leftCost > rightCost ? 1 : 0;
    }

    static const hkInternalClassMember Members[];
};

}  // namespace hkcdDynamicTree
