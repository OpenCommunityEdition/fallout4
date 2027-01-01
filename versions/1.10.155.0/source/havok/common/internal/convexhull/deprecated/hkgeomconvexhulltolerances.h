#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkGeomConvexHullTolerances {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGeomConvexHullTolerances);
    hkGeomConvexHullTolerances();
    hkBool m_postFilter;
    hkBool m_runConvertToUnitCube;
    hkBool m_accurateButSlow;
    float m_weld_tolerance;
    float m_degenerate_tolerance;
    float m_coplanar_vertices_tolerance;
    float m_coplanar_plane_tolerance;
    float m_coplanar_tolerance;
    float m_oppositeNormal_tolerance;
    float m__min_proj;
    float m__maxAngle;
    float m__planeEqnMinLength;
    float m__tol;
    float m__tol2;
    float m__tol3;
};
