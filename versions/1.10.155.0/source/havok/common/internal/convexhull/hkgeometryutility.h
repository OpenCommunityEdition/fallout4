#pragma once

class hkBool;
class hkMatrix3f;
class hkSphere;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkStridedVertices;
template <class T, class Allocator> class hkArray;

enum hkGeomConvexHullMode {
    HK_GEOM_CONVEXHULL_MODE_INVALID,
    HK_GEOM_CONVEXHULL_MODE_FAST,
    HK_GEOM_CONVEXHULL_MODE_ACCURATE_BUT_SLOW,
    HK_GEOM_CONVEXHULL_MODE_MAX_ID,
};

enum hkGeomObbMode {
    HK_GEOM_OBB_MODE_INVALID,
    HK_GEOM_OBB_MODE_DEFAULT,
    HK_GEOM_OBB_MODE_BETTER_FIT_BUT_SLOWER,
    HK_GEOM_OBB_MODE_MAX_ID,
};

class hkGeometryUtility {
public:
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &);
    static void createVerticesFromPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static void createGeometryFromPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkGeometry &);
    static hkBool getAxesFromCovariance(hkMatrix3f &, hkVector4f &, hkVector4f &, hkVector4f &);
    static void calcObb(const hkStridedVertices &, hkVector4f &, hkTransformf &, hkGeomObbMode);
    static hkSphere createMinBoundingSphere(const hkStridedVertices &, const float);
    static hkSphere createMinBoundingSphere(const hkStridedVertices &);
    static void expandPlanes(hkArray<hkVector4f, hkContainerHeapAllocator> &, float);
};
