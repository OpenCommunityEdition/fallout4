#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkBool;
class hkVector4f;
class hkpBvTreeShape;
class hkpShapeCollection;
class hkpTriangleShape;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hkpMeshWeldingUtility {
public:
    enum WindingConsistency {
        WINDING_IGNORE_CONSISTENCY,
        WINDING_TEST_CONSISTENCY,
    };
    struct ShapeInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeInfo);
        hkTransformf m_transform;
        const hkpBvTreeShape *m_shape;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMeshWeldingUtility);
    static void computeWeldingInfo(hkpShapeCollection *, const hkpBvTreeShape *, hkpWeldingUtility::WeldingType, bool, bool);
    static void computeWeldingInfoMultiShape(const hkTransformf &, hkpShapeCollection *, hkpWeldingUtility::WeldingType, hkArray<ShapeInfo, hkContainerHeapAllocator> &, bool, bool);
    static int calcSingleEdgeBitcode(unsigned short, int);
    static unsigned short modifyCombinedEdgesBitcode(unsigned short, int, int);
    static void calcAntiClockwiseTriangleNormal(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static float calcAngleForEdge(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkResult testWindingConsistency(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkpTriangleShape *, const hkVector4f &);
    static unsigned short computeTriangleWeldingInfo(const hkVector4f *, const hkVector4f *, int, hkBool, float);
    static hkBool clipLineAgainstTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f *, const hkVector4f &, float, float &, float &);
    static hkResult calcWeldingInfoForTriangle(unsigned int, const hkpBvTreeShape *, WindingConsistency, unsigned short &);
    static hkBool isTriangleWindingValid(unsigned int, const hkpBvTreeShape *);
    static hkResult calcBitcodeForTriangleEdge(const hkpBvTreeShape *, const hkpTriangleShape *, unsigned int, int, WindingConsistency, short &);
    static int createSingularVertexArray(const hkVector4f *, const hkVector4f *, int, hkVector4f *, int *);
    static int calcEdgeAngleBitcode(const hkVector4f *);
    static float calcAngleFromVertices(const hkVector4f *, float &, float &);
};
