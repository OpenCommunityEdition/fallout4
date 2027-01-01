#pragma once

class hkBool;
class hkMatrix3f;
class hkRotationf;
class hkSimdFloat32;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkMassElement;
struct hkMassProperties;
struct hkResult;
struct hkStridedVertices;
template <class T, class U> class hkArray;

class hkInertiaTensorComputer {
public:
    typedef hkResult (*ConvexHullMassPropertiesFunction)(const hkStridedVertices &, float, hkMassProperties &);
    static hkResult computeSphereVolumeMassProperties(float, float, hkMassProperties &);
    static hkResult computeBoxVolumeMassProperties(const hkVector4f &, float, hkMassProperties &);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f &, float, hkVector4f &, float &);
    static hkResult computeCapsuleVolumeMassProperties(const hkVector4f &, const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeSphereSurfaceMassProperties(float, float, float, hkMassProperties &);
    static hkResult computeBoxSurfaceMassProperties(const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeTriangleSurfaceMassProperties(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeCylinderVolumeMassProperties(const hkVector4f &, const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeConvexHullMassProperties(const hkStridedVertices &, float, hkMassProperties &);
protected:
    static hkResult computeApproximateConvexHullMassProperties(const hkStridedVertices &, float, hkMassProperties &);
public:
    static hkResult computeVertexHullVolumeMassProperties(const float *, int, int, float, hkMassProperties &);
    static hkResult computeVertexCloudMassProperties(const float *, int, int, float, hkMassProperties &);
    static hkResult computeGeometrySurfaceMassProperties(const hkGeometry *, float, hkBool, float, hkMassProperties &);
    static void computeGeometryVolumeMassProperties(const hkGeometry *, float, hkMassProperties &);
    static hkResult computeGeometryVolumeMassPropertiesChecked(const hkGeometry *, float, hkMassProperties &);
    static hkResult combineMassProperties(const hkArray<hkMassElement, hkContainerHeapAllocator> &, hkMassProperties &);
    static void simplifyInertiaTensorToOrientedParticle(hkMatrix3f &);
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3f &, hkRotationf &);
    static void shiftInertiaToCom(const hkVector4f &, const hkSimdFloat32 &, hkMatrix3f &);
    static void shiftInertiaFromCom(const hkVector4f &, const hkSimdFloat32 &, hkMatrix3f &);
    static hkResult (*s_computeConvexHullMassPropertiesFunction)(const hkStridedVertices &, float, hkMassProperties &);
};
