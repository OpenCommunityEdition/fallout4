#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/util/shapevirtualtable/hkcdshapevirtualtableutil.h"

struct hkpShapeVirtualTableUtil : public hkcdShapeVirtualTableUtil {
    enum Profile {
        PROFILE_INTEGRATE,
        PROFILE_COLLIDE,
        PROFILE_COLLIDE_STATIC_COMPOUND,
        PROFILE_RAYCAST_QUERY,
        PROFILE_COLLISION_QUERY,
        PROFILE_CHARACTER_PROXY,
        PROFILE_AI_DYNAMIC_NAV_MESH,
    };
    enum FunctionId {
        FUNCTION_ID_getSupportingVertex = 1,
        FUNCTION_ID_convertVertexIdsToVertices,
        FUNCTION_ID_weldContactPoint = 4,
        FUNCTION_ID_getCentre = 8,
        FUNCTION_ID_getNumCollisionSpheres = 16,
        FUNCTION_ID_getCollisionSpheres = 32,
        FUNCTION_ID_getAabb = 64,
        FUNCTION_ID_castRay = 128,
        FUNCTION_ID_castRayWithCollector = 256,
        FUNCTION_ID_castRayBundle = 512,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeVirtualTableUtil);
};
