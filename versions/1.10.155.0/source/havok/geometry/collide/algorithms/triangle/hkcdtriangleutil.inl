#pragma once

inline void hkcdTriangleUtil::calcUnitNormal(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC, hkVector4f &normal) {
    hkVector4f vAB;
    vAB.setSub(vB, vA);
    hkVector4f vAC;
    vAC.setSub(vC, vA);
    hkVector4f vN;
    vN.setCross(vAB, vAC);
    vN.normalize<3>();
    normal = vN;
}

inline void hkcdTriangleUtil::calcUnitPlaneEquation(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC, hkVector4f &planeEquation) {
    hkVector4f normal;
    hkVector4UtilImpl<float>::setNormalOfTriangle(normal, vA, vB, vC);
    normal.normalize<3>();
    planeEquation.setXYZ_W(normal, -normal.dot<3>(vA));
}

inline void hkcdTriangleUtil::calcNonUnitPlaneEquation(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC, hkVector4f &planeEquation) {
    hkVector4f normal;
    hkVector4UtilImpl<float>::setNormalOfTriangle(normal, vA, vB, vC);
    planeEquation.setXYZ_W(normal, -normal.dot<3>(vA));
}

inline hkSimdFloat32 hkcdTriangleUtil::calcDoubleArea(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC) {
    hkVector4f vAB;
    vAB.setSub(vB, vA);
    hkVector4f vAC;
    vAC.setSub(vC, vA);
    hkVector4f vN;
    vN.setCross(vAB, vAC);
    return vN.length<3>();
}

inline hkSimdFloat32 hkcdTriangleUtil::calcConvexity(const hkVector4f &normalA, const hkVector4f &normalB, const hkVector4f &edgePoint0, const hkVector4f &edgePoint1) {
    hkVector4f edge;
    edge.setSub(edgePoint1, edgePoint0);
    hkVector4f cross;
    cross.setCross(normalA, normalB);
    edge.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    return edge.dot<3>(cross);
}
