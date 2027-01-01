#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdvertex.h"

struct hkpGskManifoldWork {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGskManifoldWork);
    const hkVector4f &getVertexA(unsigned int) const;
    const hkVector4f &getVertexB(unsigned int) const;
    hkcdVertex m_vertices[16];
    hkVector4f m_masterNormal;
    hkPadSpu<float> m_radiusA;
    hkPadSpu<float> m_radiusB;
    hkPadSpu<float> m_keepContact;
    hkPadSpu<float> m_radiusSumSqrd;
};

enum hkpGskManifoldAddStatus {
    HK_GSK_MANIFOLD_POINT_REPLACED0,
    HK_GSK_MANIFOLD_POINT_REPLACED1,
    HK_GSK_MANIFOLD_POINT_REPLACED2,
    HK_GSK_MANIFOLD_POINT_REPLACED3,
    HK_GSK_MANIFOLD_POINT_ADDED,
    HK_GSK_MANIFOLD_POINT_REJECTED,
    HK_GSK_MANIFOLD_TWO_POINT2_REJECTED,
};

enum hkpGskManifoldUtilMgrHandling {
    HK_GSK_MANIFOLD_CREATE_ID_ALWAYS,
    HK_GSK_MANIFOLD_NO_ID_FOR_POTENTIALS,
};

enum hkpGskManifoldPointExistsFlags {
    HK_GSK_MANIFOLD_POINT_NOT_IN_MANIFOLD,
    HK_GSK_MANIFOLD_POINT_IN_MANIFOLD,
    HK_GSK_MANIFOLD_FEATURE_WITHIN_KEEP_DISTANCE_REMOVED,
};
