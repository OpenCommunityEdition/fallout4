#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkAabb;
class hkBool;
class hkTransformf;
class hkVector4f;
class hkcdShape;
class hkpCollisionDispatcher;
class hkpConvexShape;
class hkpConvexVerticesShape;
class hkpShape;
class hkpStaticCompoundShape;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hkpShapeConnectedCalculator : public hkReferencedObject {
public:
    virtual hkBool isConnected(const hkpShape *, const hkTransformf &, const hkpShape *, const hkTransformf &);
    HK_DECLARE_CLASS_ALLOCATOR(hkpShapeConnectedCalculator);
    hkpShapeConnectedCalculator(hkpCollisionDispatcher *, float);
protected:
    static hkBool calculateClosestDistance(hkpCollisionDispatcher *, const hkpShape *, const hkTransformf &, const hkpShape *, const hkTransformf &, float, float &);
    hkpCollisionDispatcher *m_dispatcher;
    float m_maxDistanceForConnection;
};

class hkpShapeCutterUtil {
public:
    struct SubtractShapeInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SubtractShapeInput);
        SubtractShapeInput();
        hkpCollisionDispatcher *m_dispatcher;
        const hkpConvexVerticesShape *m_subtractShape;
        hkTransformf m_transform;
        float m_extraConvexRadiusForImplicitShapes;
        float m_allowedPenetration;
        float m_smallestSphereInside;
    };
    struct IntersectShapeInput {
        IntersectShapeInput();
        const hkVector4f *m_planeEquations;
        int m_numPlaneEquations;
        hkTransformf m_transform;
        float m_expandPlaneEquations;
        float m_extraConvexRadiusForImplicitShapes;
    };
    struct ConvexShapeCollector {
        virtual ~ConvexShapeCollector();
        virtual void collect(const hkpConvexShape *, const hkTransformf &) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConvexShapeCollector);
    };
    typedef hkpStaticCompoundShape StaticCompoundShape;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeCutterUtil);
    static void cut(const hkcdShape *, const hkVector4f &, float, const hkcdShape **, const hkcdShape **);
    static const hkcdShape *cut(const hkcdShape *, const hkVector4f &, float);
    static const hkcdShape *subtractConvexShape(const hkcdShape *, const SubtractShapeInput &);
    static const hkcdShape *intersectWithConvexShape(const hkcdShape *, const IntersectShapeInput &);
    static const hkpConvexVerticesShape *ensureConvexVerticesShape(const hkpConvexShape *, float);
    static int approxSphereRows(float, int, float);
    static const hkpShape *createCompound(const hkpConvexShape *const *, const hkTransformf *, int);
    static const hkpShape *createCompoundExtendedMesh(const hkpConvexShape *const *, const hkTransformf *, int);
    static hkpConvexVerticesShape *createAabbConvexVerticesShape(const hkAabb &, float);
    static hkpConvexVerticesShape *createSphereConvexVerticesShape(float, float, int);
    static hkpConvexVerticesShape *createCylinderConvexVerticesShape(float, float, const hkVector4f &, const hkVector4f &, int);
    static hkpConvexVerticesShape *createCylinderConvexVerticesShape(float, float, float, int, const hkTransformf &);
    static hkpConvexVerticesShape *createCapsuleConvexVerticesShape(const hkVector4f &, const hkVector4f &, float, float, int, int);
    static const hkpShape *transformConvexShape(const hkpConvexShape *, const hkTransformf &);
    static const hkpShape *transformNonConvexShape(const hkpShape *, const hkTransformf &);
    static const hkpShape *transformShape(const hkpShape *, const hkTransformf &);
    static hkResult flattenIntoConvexShapes(const hkcdShape *, const hkTransformf &, hkArray<const hkpConvexShape *, hkContainerHeapAllocator> &, hkArray<hkTransformf, hkContainerHeapAllocator> &);
    static void findConnectedIslands(hkpShapeConnectedCalculator *, const hkArray<const hkpConvexShape *, hkContainerHeapAllocator> &, const hkArray<hkTransformf, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    static int findShapeSideOfPlane(const hkpConvexShape *, const hkVector4f &);
    static int findShapeSideOfPlane(const hkpShape *, const hkVector4f &);
    static void iterateConvexLeafShapes(const hkcdShape *, const hkTransformf &, ConvexShapeCollector &);
    static const hkcdShape *_subtractConvexShape(const hkcdShape *, const hkVector4f *, int, float);
};
