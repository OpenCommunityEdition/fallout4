#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"

// The normal points from the triangle to the point. The plane of the triangle counts when the point is above its inside, else the
// nearest edge.
inline hkSimdFloat32 hkcdPointTriangleDistanceSquared(const hkVector4f &p, const hkVector4f &vA, const hkVector4f &vB,
                                                      const hkVector4f &vC, hkVector4f *__restrict normalOut,
                                                      hkVector4f *__restrict barycentricOut) {
    hkVector4f point;
    point.setXYZ_W(p, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f edgeAB;
    hkVector4f edgeAC;
    edgeAB.setSub(vB, vA);
    edgeAC.setSub(vC, vA);

    hkVector4f plane;
    plane.setCross(edgeAB, edgeAC);
    plane.normalize<3>();
    plane.setPlaneConstant(vA);

    const hkSimdFloat32 distance = plane.dot<4>(point);
    hkVector4f projected;
    projected.setSubMul(point, plane, distance);
    hkVector4f direction;
    direction.setFlipSign(plane, distance);

    const hkVector4f epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    hkVector4f areas;
    {
        hkVector4f toA;
        hkVector4f toB;
        hkVector4f toC;
        toA.setSub(vA, projected);
        toB.setSub(vB, projected);
        toC.setSub(vC, projected);
        hkVector4f crossA;
        hkVector4f crossB;
        hkVector4f crossC;
        hkVector4fUtil::cross_3vs1(toA, toB, toC, plane, crossA, crossB, crossC);
        hkVector4fUtil::dot3_3vs3(crossC, toB, crossA, toC, crossB, toA, areas);
    }

    if (barycentricOut) {
        hkSimdFloat32 scale;
        scale.setReciprocal(areas.horizontalAdd<3>());
        barycentricOut->setMul(areas, scale);
    }

    if (areas.greater(epsilon).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        *normalOut = direction;
        return distance * distance;
    }

    hkVector4f edgeBC;
    hkVector4f edgeCA;
    edgeBC.setSub(vC, vB);
    edgeCA.setSub(vA, vC);
    hkVector4f fromA;
    hkVector4f fromB;
    hkVector4f fromC;
    fromA.setSub(point, vA);
    fromB.setSub(point, vB);
    fromC.setSub(point, vC);

    hkVector4f projections;
    hkVector4f lengths;
    hkVector4fUtil::dot3_3vs3(fromA, edgeAB, fromB, edgeBC, fromC, edgeCA, projections);
    hkVector4fUtil::dot3_3vs3(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, lengths);
    lengths.setMax(lengths, epsilon);
    hkVector4f fractions;
    fractions.setDiv(projections, lengths);
    fractions.setClampedZeroOne(fractions);

    hkVector4f normals[3];
    normals[0].setSubMul(fromA, edgeAB, fractions.getComponent<0>());
    normals[1].setSubMul(fromB, edgeBC, fractions.getComponent<1>());
    normals[2].setSubMul(fromC, edgeCA, fractions.getComponent<2>());
    hkVector4f distances;
    hkVector4fUtil::dot3_3vs3(normals[0], normals[0], normals[1], normals[1], normals[2], normals[2], distances);

    const hkSimdFloat32 minDistance = distances.horizontalMin<3>();
    hkVector4f minDistances;
    minDistances.setAll(minDistance);
    const hkVector4fComparison isMin = distances.equal(minDistances);
    const int edge = isMin.anyIsSet<hkVector4ComparisonMask::MASK_XYZ>() ? isMin.getIndexOfFirstComponentSet() : -1;
    const hkVector4f normal = normals[edge];

    if (barycentricOut) {
        hkVector4f complement;
        complement.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fractions);
        hkVector4f zero;
        zero.setZero();
        hkMatrix3f coordinates;
        coordinates.setRows(complement, fractions, zero);
        coordinates.getColumn<1>().setPermutation<hkVectorPermutation::ZXYZ>(coordinates.getColumn<1>());
        coordinates.getColumn<2>().setPermutation<hkVectorPermutation::YZXZ>(coordinates.getColumn<2>());
        const hkVector4f barycentrics[3] = { coordinates.getColumn<0>(), coordinates.getColumn<1>(), coordinates.getColumn<2>() };
        *barycentricOut = barycentrics[edge];
    }

    *normalOut = normal;
    return minDistance;
}

// The nearest point of the triangle. True when it is inside, not on an edge.
__forceinline unsigned int hkcdPointTriangleProject(const hkVector4f &p, const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC,
                                                    hkVector4f *__restrict projectionOut, hkVector4f *__restrict normalOut = 0) {
    // w has limits that are always kept.
    hkVector4f lower;
    lower.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f upper;
    upper.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    hkVector4f edgeAB;
    edgeAB.setSub(vB, vA);
    hkVector4f edgeBC;
    edgeBC.setSub(vC, vB);
    hkVector4f edgeCA;
    edgeCA.setSub(vA, vC);
    hkVector4f fromA;
    fromA.setSub(p, vA);
    hkVector4f fromB;
    fromB.setSub(p, vB);
    hkVector4f fromC;
    fromC.setSub(p, vC);

    hkVector4f normal;
    normal.setCross(edgeAB, edgeBC);
    hkVector4f crossA;
    crossA.setCross(edgeAB, fromA);
    hkVector4f crossB;
    crossB.setCross(edgeBC, fromB);
    hkVector4f crossC;
    crossC.setCross(edgeCA, fromC);
    hkVector4f sides;
    hkVector4fUtil::dot3_3vs3(normal, crossA, normal, crossB, normal, crossC, sides);

    unsigned int isInside;
    if (sides.greater(lower).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 height;
        height.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(fromA), normal.lengthSquared<3>());
        projectionOut->setSubMul(p, normal, height);
        isInside = true;
    } else {
        isInside = false;

        hkVector4f lengths;
        hkVector4fUtil::dot3_3vs3(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, lengths);
        hkVector4f projections;
        hkVector4fUtil::dot3_3vs3(edgeAB, fromA, edgeBC, fromB, edgeCA, fromC, projections);
        hkVector4f fractions;
        fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(projections, lengths);
        fractions.setClamped(fractions, lower, upper);

        hkVector4f offsetA;
        hkVector4f offsetB;
        hkVector4f offsetC;
        offsetA.setSubMul(fromA, edgeAB, fractions.getComponent<0>());
        offsetB.setSubMul(fromB, edgeBC, fractions.getComponent<1>());
        offsetC.setSubMul(fromC, edgeCA, fractions.getComponent<2>());
        hkVector4f nearest = offsetA;
        nearest.setSelect(nearest.lengthSquared<3>().less(offsetB.lengthSquared<3>()), nearest, offsetB);
        nearest.setSelect(nearest.lengthSquared<3>().less(offsetC.lengthSquared<3>()), nearest, offsetC);
        projectionOut->setSub(p, nearest);
    }

    if (normalOut) {
        *normalOut = normal;
    }
    return isInside;
}
