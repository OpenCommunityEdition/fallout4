#include "f4_common.h"
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#include "hkPlanarPrelude.h"

// @f4 0x14188f910
// dualGJK_init   hkcddistancepointconvex.cpp:163
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14188f920 {
// dualGJK_init  // src: PC_PDB_2019 0x14188f920
// Written after the Havok 2014.1.0 SDK (hkcdInternal: DistancePointConvex).
// Starts the dual GJK iteration of a point against a convex set of planes: the furthest plane becomes the first active
// plane (one active plane), the other two active slots take the zero-max constant, and the point, with a w of one,
// is the starting point returned in x1Out.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// the constant the SDK's source holds as g_zeroMax (a hkVector4f of this unit)
extern "C" { extern const hkVector4f g_zeroMax_f; }

// src: PC_PDB_2019 0x1418902e0 (function name)
// @f4-second-body 0x1418902e0
// The furthest-plane search the game inlines here, written as its own function
__forceinline void findFurthestPlaneAndDistance(const hkVector4f& x0, const hkVector4f* __restrict planes, int numPlanes, hkVector4f& maxPlane, hkSimdReal& maxDist)
{
    hkVector4f x;
    x.setXYZ_W(x0, hkSimdReal::getConstant<HK_QUADREAL_1>());

    maxPlane.setZero();
    maxPlane.setW(hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>());

    const hkVector4f* plane = planes;
    for (int i = (numPlanes >> 2) - 1; i >= 0; i--)
    {
        hkVector4f dots;
        hkVector4UtilImpl<float>::dot4_1vs4(x, plane[0], plane[1], plane[2], plane[3], dots);

        const int ixMax = dots.getIndexOfMaxComponent<4>();
        const hkSimdReal maxSignDist = dots.getComponent(ixMax);
        const hkSimdReal mpW = maxPlane.getW();
        const hkVector4fComparison cmp = maxSignDist.greater(mpW);

        hkVector4f normalDist;
        normalDist.setXYZ_W(plane[ixMax], maxSignDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane += 4;
    }

    for (int i = (numPlanes & 3) - 1; i >= 0; i--)
    {
        const hkSimdReal signDist = plane->dot<4>(x);
        const hkSimdReal mpW = maxPlane.getW();
        const hkVector4fComparison cmp = signDist.greater(mpW);

        hkVector4f normalDist;
        normalDist.setXYZ_W(*plane, signDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane++;
    }

    maxDist = maxPlane.getW();
    const hkSimdReal d = maxPlane.dot<3>(x);
    maxPlane.setW(maxDist - d);
}

void dualGJK_init(const hkVector4f& x, const hkVector4f* __restrict planes, int numPlanes, hkVector4f* __restrict activePlanesOut, int& numActiveOut, hkVector4f& lambdasOut, hkVector4f& x1Out)
{
    numActiveOut = 1;

    hkSimdReal maxDist;
    findFurthestPlaneAndDistance(x, planes, numPlanes, activePlanesOut[0], maxDist);
    activePlanesOut[1] = g_zeroMax_f;
    activePlanesOut[2] = g_zeroMax_f;
    x1Out.setXYZ_W(x, hkSimdReal::getConstant<HK_QUADREAL_1>());
}
}   // namespace f4m_14188f920
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418902d0
// findFurthestPlaneAndDistance   hkcddistancepointconvex.cpp:64
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1418902e0 {
// findFurthestPlaneAndDistance  // src: PC_PDB_2019 0x1418902e0
// Written after the Havok 2014.1.0 SDK (Common/Internal/GeometricsAlgorithms/DistancePointConvex, hkcdInternal).
// Finds, among a set of planes, the one the point lies furthest in front of: returns that plane with the signed distance
// in its w and, in maxDist, the distance of the point to it measured against the plane's offset. The planes are tested
// four at a time, then the remaining ones one by one.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

void findFurthestPlaneAndDistance(const hkVector4f& x0, const hkVector4f* __restrict planes, int numPlanes, hkVector4f& maxPlane, hkSimdReal& maxDist)
{
    hkVector4f x;
    x.setXYZ_W(x0, hkSimdReal::getConstant<HK_QUADREAL_1>());

    maxPlane.setZero();
    maxPlane.setW(hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>());

    const hkVector4f* plane = planes;
    for (int i = (numPlanes >> 2) - 1; i >= 0; i--)
    {
        hkVector4f dots;
        hkVector4UtilImpl<float>::dot4_1vs4(x, plane[0], plane[1], plane[2], plane[3], dots);

        const int ixMax = dots.getIndexOfMaxComponent<4>();
        const hkSimdReal maxSignDist = dots.getComponent(ixMax);
        const hkSimdReal mpW = maxPlane.getW();
        const hkVector4fComparison cmp = maxSignDist.greater(mpW);

        hkVector4f normalDist;
        normalDist.setXYZ_W(plane[ixMax], maxSignDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane += 4;
    }

    for (int i = (numPlanes & 3) - 1; i >= 0; i--)
    {
        const hkSimdReal signDist = plane->dot<4>(x);
        const hkSimdReal mpW = maxPlane.getW();
        const hkVector4fComparison cmp = signDist.greater(mpW);

        hkVector4f normalDist;
        normalDist.setXYZ_W(*plane, signDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane++;
    }

    maxDist = maxPlane.getW();
    const hkSimdReal d = maxPlane.dot<3>(x);
    maxPlane.setW(maxDist - d);
}
}   // namespace f4m_1418902e0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
