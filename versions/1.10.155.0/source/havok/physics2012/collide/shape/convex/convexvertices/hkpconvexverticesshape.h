#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkcdVertex;
class hkpConvexVerticesConnectivity;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkStridedVertices;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpConvexVerticesShape : public hkpConvexShape {
public:
    struct BuildConfig {
        BuildConfig();
        hkBool m_createConnectivity;
        hkBool m_shrinkByConvexRadius;
        hkBool m_useOptimizedShrinking;
        float m_convexRadius;
        int m_maxVertices;
        float m_maxRelativeShrink;
        float m_maxShrinkingVerticesDisplacement;
        float m_maxCosAngleForBevelPlanes;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexVerticesShape);
    static const hkClass &staticClass();
    virtual int getSize() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    hkpConvexVerticesShape(hkFinishLoadedObjectFlag);
    hkpConvexVerticesShape(float);
    hkpConvexVerticesShape(hkFourTransposedPointsf *, int, hkVector4f *, int, const hkAabb &, float);
    hkpConvexVerticesShape(const hkStridedVertices &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, float);
    hkpConvexVerticesShape(const hkStridedVertices &, const BuildConfig &);
    virtual ~hkpConvexVerticesShape();
    static hkpConvexVerticesShape *createInPlace(unsigned char *&, float);
    void getOriginalVertices(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    const hkArray<hkVector4f, hkContainerHeapAllocator> &getPlaneEquations() const;
    void setPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    void setRadiusUnchecked(float);
    void transformVerticesAndPlaneEquations(const hkTransformf &);
    void copyVertexData(const float *, int, int);
    const hkpConvexVerticesConnectivity *getConnectivity() const;
    void setConnectivity(const hkpConvexVerticesConnectivity *, bool);
    virtual void getFirstVertex(hkVector4f &) const;
protected:
    void sortPlanes();
public:
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const;
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    static const hkInternalClassMember Members[];
    hkVector4f m_aabbHalfExtents;
    hkVector4f m_aabbCenter;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_rotatedVertices;
    int m_numVertices;
    hkBool m_useSpuBuffer;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planeEquations;
    const hkpConvexVerticesConnectivity *m_connectivity;
};
