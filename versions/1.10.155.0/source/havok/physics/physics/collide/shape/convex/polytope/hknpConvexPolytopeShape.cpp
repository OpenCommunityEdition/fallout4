#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

hknpConvexPolytopeShape::hknpConvexPolytopeShape(hkFinishLoadedObjectFlag flag) : hknpConvexShape(flag) {
    if (flag.m_finishing)
        m_flags.orWith(3);
}

int hknpConvexPolytopeShape::calcSize() const {
    int a = (m_vertices.getSize() + 3) * 16 + m_vertices.getOffset();
    int b = (m_planes.getSize() + 4) * 16 + m_planes.getOffset();
    int c = m_faces.getOffset() + (m_faces.getSize() + 17) * 4;
    int d = m_indices.getSize() + 72 + m_indices.getOffset();
    int iValue = 80;
    if (a > b)
        b = a;
    if (c > d)
        d = c;
    if (b > d)
        d = b;
    if (d > iValue)
        iValue = d;
    return iValue + 15 & 0xFFFFFFF0;
}

float hknpConvexPolytopeShape::calcMinAngleBetweenFaces() const {
    int minAngle = 255;
    int faceTotal = m_faces.getSize();
    int faceIndex = 0;
    for (; faceIndex < faceTotal; ++faceIndex) {
        hkVector4f faceData;
        int angle;
        getFaceInfo(faceIndex, faceData, angle);
        int angleValue = angle;
        minAngle = minAngle < angleValue ? minAngle : angleValue;
    }
    return (minAngle + minAngle) * 0.006159986f;
}

int hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(int first, int second, int third, int fourth) {
    return ((second + 3 >> 2) * 64 + 15 & -16) + ((first >> 2) * 64 + 15 & -16) + (second * 4 + 15 & -16) + (third + 15 & -16) + (fourth + 15 & -16) + 15 & -16;
}

void hknpConvexPolytopeShape::checkConsistency() const {}
