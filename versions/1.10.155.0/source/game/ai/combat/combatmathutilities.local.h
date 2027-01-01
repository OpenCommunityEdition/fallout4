#pragma once
#include <float.h>
#include <string.h>
#include "bscore/bscrc32.h"
#ifdef BETAVERSION
#include "bsmain/bsgeometryconstructor.h"
#include "bsmain/bsshapeconstructor.h"
#endif
#include "game/ai/combat/combatmathutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

// The shape templates of combatmathutilities.cpp, after the functions for single shapes that the compiler inlines into them.
namespace CombatMathUtilities {

inline float CalculateDistanceSquared(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2) {
    NiPoint3 vec = arPoint1 - arPoint2;
    return vec.SqrLength();
}

inline bool CheckIntersection(const Sphere &arSphere, const Point &arPoint) {
    float fDistanceSquared = CalculateDistanceSquared(arPoint.QPoint(), arSphere.QCenter());
    return fDistanceSquared <= arSphere.QRadius() * arSphere.QRadius();
}

inline bool CheckIntersection(const Sphere &arSphere1, const Sphere &arSphere2) {
    float fDistanceSquared = CalculateDistanceSquared(arSphere1.QCenter(), arSphere2.QCenter());
    float fRadiusSum = arSphere1.QRadius() + arSphere2.QRadius();
    return fDistanceSquared <= fRadiusSum * fRadiusSum;
}

inline bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint) {
    float fRadius = arCapsule.QRadius();
    return CalculateDistanceSquared(arCapsule.QSegment(), arPoint.QPoint()) <= fRadius * fRadius;
}

inline bool CheckIntersection(const Capsule &arCapsule, const Sphere &arSphere) {
    float fRadiusSum = arCapsule.QRadius() + arSphere.QRadius();
    return CalculateDistanceSquared(arCapsule.QSegment(), arSphere.QCenter()) <= fRadiusSum * fRadiusSum;
}

inline bool CheckIntersection(const Capsule &arCapsule1, const Capsule &arCapsule2) {
    float fRadiusSum = arCapsule1.QRadius() + arCapsule2.QRadius();
    return CalculateDistanceSquared(arCapsule1.QSegment(), arCapsule2.QSegment()) <= fRadiusSum * fRadiusSum;
}

inline bool CheckIntersection(const SweptShape<Capsule> &arSweptCapsule, const Capsule &arCapsule) {
    Parallelogram parallelogram(arSweptCapsule.QShape().QSegment(), arSweptCapsule.QTranslation());
    float fDistanceSquared = CalculateDistanceSquared(parallelogram, arCapsule.QSegment());
    float fRadiusSum = arSweptCapsule.QShape().QRadius() + arCapsule.QRadius();
    return fDistanceSquared <= fRadiusSum * fRadiusSum;
}

inline bool CheckIntersection(const Cone &arCone, const Point &arPoint) {
    bool bResult = false;
    NiPoint3 baseVec = arPoint.QPoint() - arCone.QBase();
    float fDot = baseVec.Dot(arCone.QSegment().QVector());
    if (fDot >= 0.0f && fDot <= arCone.QSegment().QSquaredLength()) {
        float fPosition = fDot / arCone.QSegment().QSquaredLength();
        float fRadius = arCone.QRadius1() + (arCone.QRadius2() - arCone.QRadius1()) * fPosition;
        if (baseVec.SqrLength() - fDot * fPosition <= fRadius * fRadius)
            bResult = true;
    }

    return bResult;
}

inline bool CheckIntersection(const Cone &arCone, const Sphere &arSphere) {
    float fDistanceSquared = CalculateDistanceSquared(arCone, arSphere.QCenter());
    return fDistanceSquared <= arSphere.QRadius() * arSphere.QRadius();
}

inline bool CheckIntersection(const AABB &arAABB, const Point &arPoint) {
    return arPoint.QPoint().x >= arAABB.QMin().x && arPoint.QPoint().x <= arAABB.QMax().x && arPoint.QPoint().y >= arAABB.QMin().y &&
           arPoint.QPoint().y <= arAABB.QMax().y && arPoint.QPoint().z >= arAABB.QMin().z && arPoint.QPoint().z <= arAABB.QMax().z;
}

inline bool CheckIntersection(const AABB &arAABB, const Sphere &arSphere) {
    float fRadius = arSphere.QRadius();
    return CalculateDistanceSquared(arAABB, arSphere.QCenter()) <= fRadius * fRadius;
}

inline bool CheckIntersection(const AABB &arAABB1, const AABB &arAABB2) {
    return arAABB1.QMax().x >= arAABB2.QMin().x && arAABB1.QMin().x <= arAABB2.QMax().x && arAABB1.QMax().y >= arAABB2.QMin().y &&
           arAABB1.QMin().y <= arAABB2.QMax().y && arAABB1.QMax().z >= arAABB2.QMin().z && arAABB1.QMin().z <= arAABB2.QMax().z;
}

inline bool CheckIntersection(const Box &arBox, const Point &arPoint) {
    NiPoint3 point = arBox.TransformPoint(arPoint.QPoint());
    return point.x >= -arBox.QHalfExtents().x && point.x <= arBox.QHalfExtents().x && point.y >= -arBox.QHalfExtents().y &&
           point.y <= arBox.QHalfExtents().y && point.z >= -arBox.QHalfExtents().z && point.z <= arBox.QHalfExtents().z;
}

inline bool CheckIntersection(const Box &arBox, const Sphere &arSphere) {
    float fDistanceSquared = CalculateDistanceSquared(arBox, arSphere.QCenter());
    return fDistanceSquared <= arSphere.QRadius() * arSphere.QRadius();
}

inline bool CheckIntersection(const HalfSpace &arHalfSpace, const Point &arPoint) {
    return arHalfSpace.QNormal().Dot(arPoint.QPoint()) <= arHalfSpace.QPosition();
}

inline bool CheckIntersection(const HalfSpace &arHalfSpace, const Sphere &arSphere) {
    float fSignedDistance = arHalfSpace.QNormal().Dot(arSphere.QCenter()) - arHalfSpace.QPosition();
    return fSignedDistance <= arSphere.QRadius();
}

inline float CalculateDistance(const Sphere &arSphere, const Point &arPoint) {
    float fDistanceSquared = CalculateDistanceSquared(arSphere.QCenter(), arPoint.QPoint());
    return fDistanceSquared <= arSphere.QRadius() * arSphere.QRadius() ? 0.0f : BSSqrt(fDistanceSquared) - arSphere.QRadius();
}

inline float CalculateDistance(const Sphere &arSphere1, const Sphere &arSphere2) {
    float fDistanceSquared = CalculateDistanceSquared(arSphere1.QCenter(), arSphere2.QCenter());
    float fRadiusSum = arSphere1.QRadius() + arSphere2.QRadius();
    return fDistanceSquared <= fRadiusSum * fRadiusSum ? 0.0f : BSSqrt(fDistanceSquared) - fRadiusSum;
}

inline float CalculateDistance(const Capsule &arCapsule, const Point &arPoint) {
    float fDistanceSquared = CalculateDistanceSquared(arCapsule.QSegment(), arPoint.QPoint());
    return fDistanceSquared <= arCapsule.QRadius() * arCapsule.QRadius() ? 0.0f : BSSqrt(fDistanceSquared) - arCapsule.QRadius();
}

inline float CalculateDistance(const Capsule &arCapsule, const Sphere &arSphere) {
    float fDistanceSquared = CalculateDistanceSquared(arCapsule.QSegment(), arSphere.QCenter());
    float fRadiusSum = arCapsule.QRadius() + arSphere.QRadius();
    return fDistanceSquared <= fRadiusSum * fRadiusSum ? 0.0f : BSSqrt(fDistanceSquared) - fRadiusSum;
}

inline float CalculateDistance(const Capsule &arCapsule1, const Capsule &arCapsule2) {
    float fDistanceSquared = CalculateDistanceSquared(arCapsule1.QSegment(), arCapsule2.QSegment());
    float fRadiusSum = arCapsule1.QRadius() + arCapsule2.QRadius();
    return fDistanceSquared <= fRadiusSum * fRadiusSum ? 0.0f : BSSqrt(fDistanceSquared) - fRadiusSum;
}

inline float CalculateDistance(const SweptShape<Capsule> &arSweptCapsule, const Capsule &arCapsule) {
    Parallelogram parallelogram(arSweptCapsule.QShape().QSegment(), arSweptCapsule.QTranslation());
    float fDistanceSquared = CalculateDistanceSquared(parallelogram, arCapsule.QSegment());
    float fRadiusSum = arSweptCapsule.QShape().QRadius() + arCapsule.QRadius();
    return fDistanceSquared <= fRadiusSum * fRadiusSum ? 0.0f : BSSqrt(fDistanceSquared) - fRadiusSum;
}

inline float CalculateDistance(const Cone &arCone, const Point &arPoint) {
    float fDistanceSquared = CalculateDistanceSquared(arCone, arPoint.QPoint());
    return fDistanceSquared <= 0.0f ? 0.0f : BSSqrt(fDistanceSquared);
}

inline float CalculateDistance(const Cone &arCone, const Sphere &arSphere) {
    float fDistanceSquared = CalculateDistanceSquared(arCone, arSphere.QCenter());
    return fDistanceSquared <= arSphere.QRadius() * arSphere.QRadius() ? 0.0f : BSSqrt(fDistanceSquared) - arSphere.QRadius();
}

inline float CalculateDistance(const AABB &arAABB, const Point &arPoint) {
    float fDistanceSquared = CalculateDistanceSquared(arAABB, arPoint.QPoint());
    return fDistanceSquared <= 0.0f ? 0.0f : BSSqrt(fDistanceSquared);
}

inline float CalculateDistance(const AABB &arAABB, const Sphere &arSphere) {
    float fDistanceSquared = CalculateDistanceSquared(arAABB, arSphere.QCenter());
    return fDistanceSquared <= arSphere.QRadius() * arSphere.QRadius() ? 0.0f : BSSqrt(fDistanceSquared) - arSphere.QRadius();
}

inline float CalculateDistance(const AABB &arAABB1, const AABB &arAABB2) {
    float fDistanceSquared = CalculateDistanceSquared(arAABB1, arAABB2);
    return fDistanceSquared <= 0.0f ? 0.0f : BSSqrt(fDistanceSquared);
}

inline float CalculateDistance(const Box &arBox, const Point &arPoint) {
    float fDistanceSquared = CalculateDistanceSquared(arBox, arPoint.QPoint());
    return fDistanceSquared <= 0.0f ? 0.0f : BSSqrt(fDistanceSquared);
}

inline float CalculateDistance(const Box &arBox, const Sphere &arSphere) {
    float fDistanceSquared = CalculateDistanceSquared(arBox, arSphere.QCenter());
    return fDistanceSquared <= arSphere.QRadius() * arSphere.QRadius() ? 0.0f : BSSqrt(fDistanceSquared) - arSphere.QRadius();
}

inline float CalculateDistance(const HalfSpace &arHalfSpace, const Point &arPoint) {
    return BSMAX(arHalfSpace.QNormal().Dot(arPoint.QPoint()) - arHalfSpace.QPosition(), 0.0f);
}

inline float CalculateDistance(const HalfSpace &arHalfSpace, const Sphere &arSphere) {
    float fSignedDistance = arHalfSpace.QNormal().Dot(arSphere.QCenter()) - arHalfSpace.QPosition();
    return fSignedDistance > arSphere.QRadius() ? fSignedDistance - arSphere.QRadius() : 0.0f;
}

inline void CalculateClosestPoint(const LineSegment &arSegment, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint) {
    NiPoint3 baseVec = arPoint - arSegment.QStart();
    float fDot = arSegment.QVector().Dot(baseVec);
    if (fDot <= 0.0f)
        arClosestPoint = arSegment.QStart();
    else if (fDot >= arSegment.QSquaredLength())
        arClosestPoint = arSegment.QEnd();
    else
        arClosestPoint = arSegment.GetLocation(fDot / arSegment.QSquaredLength());
}

// The closest point is first vertex + edge1 * fParam1 + edge2 * fParam2.
inline void CalculateClosestPoint(const Triangle &arTriangle, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint) {
    LineSegment edge1(arTriangle.QVertex(0), arTriangle.QVertex(1));
    LineSegment edge2(arTriangle.QVertex(0), arTriangle.QVertex(2));
    NiPoint3 baseVec = arTriangle.QVertex(0) - arPoint;
    float fEdgeDot = edge1.QVector().Dot(edge2.QVector());
    float fEdge1VecDot = edge1.QVector().Dot(baseVec);
    float fEdge2VecDot = edge2.QVector().Dot(baseVec);
    float fDeterminant = edge1.QSquaredLength() * edge2.QSquaredLength() - fEdgeDot * fEdgeDot;
    float fParam1 = fEdgeDot * fEdge2VecDot - edge2.QSquaredLength() * fEdge1VecDot;
    float fParam2 = fEdgeDot * fEdge1VecDot - edge1.QSquaredLength() * fEdge2VecDot;

    if (fParam1 + fParam2 < fDeterminant) {
        if (fParam1 >= 0.0f && fParam2 >= 0.0f) {
            fParam1 /= fDeterminant;
            fParam2 /= fDeterminant;
        } else {
            bool bSide = (fParam1 >= 0.0f || fParam2 < 0.0f) && (fEdge1VecDot < 0.0f || fParam2 < 0.0f);
            fParam1 = bSide ? BSLimit(-fEdge1VecDot / edge1.QSquaredLength(), 0.0f, 1.0f) : 0.0f;
            fParam2 = bSide ? 0.0f : BSLimit(-fEdge2VecDot / edge2.QSquaredLength(), 0.0f, 1.0f);
        }
    } else if (fParam1 < 0.0f) {
        bool bSide = fEdgeDot + fEdge1VecDot > edge2.QSquaredLength() + fEdge2VecDot;
        fParam1 = bSide ? BSLimit((fEdgeDot + fEdge1VecDot - edge2.QSquaredLength() - fEdge2VecDot) /
                                      (edge1.QSquaredLength() - 2.0f * fEdgeDot + edge2.QSquaredLength()),
                                  0.0f, 1.0f)
                        : 0.0f;
        fParam2 = bSide ? 1.0f - fParam1 : BSLimit(-fEdge2VecDot / edge2.QSquaredLength(), 0.0f, 1.0f);
    } else {
        bool bSide = fParam2 >= 0.0f || edge1.QSquaredLength() + fEdge1VecDot > fEdgeDot + fEdge2VecDot;
        fParam1 = BSLimit(bSide ? (edge2.QSquaredLength() + fEdge2VecDot - fEdgeDot - fEdge1VecDot) /
                                      (edge1.QSquaredLength() - 2.0f * fEdgeDot + edge2.QSquaredLength())
                                : -fEdge2VecDot / edge2.QSquaredLength(),
                          0.0f, 1.0f);
        fParam2 = bSide ? 1.0f - fParam1 : 0.0f;
    }

    arClosestPoint = arTriangle.QVertex(0) + edge1.QVector() * fParam1 + edge2.QVector() * fParam2;
}

inline float Sign(float afValue) {
    return afValue > 0.0f ? 1.0f : (afValue < 0.0f ? -1.0f : 0.0f);
}

// A half space has no farthest point in most directions: one this far away stands for it.
const float fHalfSpaceSize = 10240.0f;

// The point of a shape that is farthest in a direction.
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &arDirection) {
    return arPoint.QPoint();
}

inline NiPoint3 CalculateSupport(const Sphere &arSphere, const NiPoint3 &arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.QCenter() + dir * arSphere.QRadius();
}

inline NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return (dir.Dot(arCapsule.QVector()) > 0.0f ? arCapsule.QSegment().QEnd() : arCapsule.QSegment().QStart()) + dir * arCapsule.QRadius();
}

inline NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
    NiPoint3 dir = arCone.QSegment().QVector().Cross(arDirection).UnitCross(arCone.QSegment().QVector());
    NiPoint3 point1 = arCone.QSegment().QStart() + dir * arCone.QRadius1();
    NiPoint3 point2 = arCone.QSegment().QEnd() + dir * arCone.QRadius2();
    return arDirection.Dot(point2 - point1) < 0.0f ? point1 : point2;
}

inline NiPoint3 CalculateSupport(const AABB &arBox, const NiPoint3 &arDirection) {
    return NiPoint3(arDirection.x > 0.0f ? arBox.QMax().x : arBox.QMin().x, arDirection.y > 0.0f ? arBox.QMax().y : arBox.QMin().y,
                    arDirection.z > 0.0f ? arBox.QMax().z : arBox.QMin().z);
}

inline NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection) {
    NiPoint3 support = arBox.QCenter();
    for (unsigned int i = 0; i < AXIS_COUNT; i++) {
        NiPoint3 orientationVector;
        arBox.QOrientation().GetCol(i, orientationVector);
        float fDot = arDirection.Dot(orientationVector);
        support += orientationVector * arBox.QHalfExtents()[i] * Sign(fDot);
    }

    return support;
}

inline NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection) {
    NiPoint3 support = NiPoint3::ZERO;
    float fDot = arDirection.Dot(arHalfSpace.QNormal());
    if (fDot < 0.0f) {
        support = arHalfSpace.QPoint() + arDirection * (fHalfSpaceSize / arDirection.Length());
    } else {
        NiPoint3 vec1 = arHalfSpace.QNormal().UnitCross(NiPoint3::UNIT_Z);
        NiPoint3 vec2 = arHalfSpace.QNormal().UnitCross(vec1);
        vec1 *= Sign(arDirection.Dot(vec1)) * fHalfSpaceSize;
        vec2 *= Sign(arDirection.Dot(vec2)) * fHalfSpaceSize;
        support = arHalfSpace.QPoint() + vec1 + vec2;
    }

    return support;
}

template <class T>
NiPoint3 CalculateSupport(const SweptShape<T> &arSweptShape, const NiPoint3 &arDirection) {
    NiPoint3 support = CalculateSupport(arSweptShape.QShape(), arDirection);
    if (arDirection.Dot(arSweptShape.QTranslation()) > 0.0f)
        support += arSweptShape.QTranslation();
    return support;
}

// The same for the Minkowski difference of two shapes: all vectors from a point of the second to a point of the first.
template <class T, class U>
NiPoint3 CalculateSupport(const T &arShape1, const U &arShape2, const NiPoint3 &arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);

    return support1 - support2;
}

bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

// Finds the point of a simplex that is closest to the origin, and leaves out a vertex that is on the other side of it. True if the
// origin is inside.
inline bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arClosestPoint) {
    bool bResult = false;
    if (arSimplex.QSize() == 4) {
        NiPoint3 edgeArray[5] = {
            arSimplex[1] - arSimplex[0], arSimplex[2] - arSimplex[0], arSimplex[3] - arSimplex[0],
            arSimplex[2] - arSimplex[1], arSimplex[3] - arSimplex[1],
        };
        float fDirection = edgeArray[0].Dot(edgeArray[3].Cross(edgeArray[4])) >= 0.0f ? 1.0f : -1.0f;
        Plane planeArray[4] = {
            Plane(arSimplex[0], edgeArray[1].Cross(edgeArray[0] * fDirection)),
            Plane(arSimplex[1], edgeArray[0].Cross(edgeArray[2] * fDirection)),
            Plane(arSimplex[2], edgeArray[2].Cross(edgeArray[1] * fDirection)),
            Plane(arSimplex[3], edgeArray[3].Cross(edgeArray[4] * fDirection)),
        };
        // The vertices of each side, and the one opposite to it.
        unsigned int uiVertexArray[4][4] = {{0, 2, 1, 3}, {0, 1, 3, 2}, {0, 3, 2, 1}, {1, 2, 3, 0}};

        unsigned int uiClosestSide = 0;
        float fClosestDistanceSquared = FLT_MAX;
        for (unsigned int i = 0; i < 4; i++) {
            if (planeArray[i].CheckSide(NiPoint3::ZERO)) {
                NiPoint3 closestPoint;
                Triangle triangle(arSimplex[uiVertexArray[i][0]], arSimplex[uiVertexArray[i][1]], arSimplex[uiVertexArray[i][2]]);
                CalculateClosestPoint(triangle, NiPoint3::ZERO, closestPoint);
                float fDistanceSquared = closestPoint.SqrLength();
                if (fDistanceSquared < fClosestDistanceSquared) {
                    arClosestPoint = closestPoint;
                    uiClosestSide = i;
                    fClosestDistanceSquared = fDistanceSquared;
                }
            }
        }

        arSimplex.Remove(uiVertexArray[uiClosestSide][3]);
        bResult = fClosestDistanceSquared >= FLT_MAX;
    } else if (arSimplex.QSize() == 3) {
        CalculateClosestPoint(Triangle(arSimplex[0], arSimplex[1], arSimplex[2]), NiPoint3::ZERO, arClosestPoint);
    } else {
        CalculateClosestPoint(LineSegment(arSimplex[0], arSimplex[1]), NiPoint3::ZERO, arClosestPoint);
    }

    return bResult;
}


const unsigned int uiMaxIterations = 20;
const float fRelativeTolerance = 0.0001f;

// Two shapes intersect if their Minkowski difference contains the origin. This is the algorithm of Gilbert, Johnson and Keerthi.
template <class T, class U>
bool CheckIntersection(const T &arShape1, const U &arShape2) {
    BSTSmallArray<NiPoint3, 4> simplex;
    simplex.Add(CalculateSupport(arShape1, arShape2, NiPoint3::UNIT_X));

    NiPoint3 dir = -simplex.GetLast();
    signed char cResult = -1;
    unsigned int uiIterations = 0;
    while (cResult == -1 && uiIterations < uiMaxIterations) {
        // The next point is the one farthest in the direction of the origin.
        simplex.Add(CalculateSupport(arShape1, arShape2, dir));

        if (dir.Dot(simplex.GetLast()) < 0.0f)
            cResult = 0;
        else if (UpdateSimplex(simplex, dir))
            cResult = 1;

        uiIterations++;
    }

    return cResult == 1;
}

template <class T, class U>
float CalculateDistance(const T &arShape1, const U &arShape2) {
    BSTSmallArray<NiPoint3, 4> simplex;
    simplex.Add(CalculateSupport(arShape1, arShape2, NiPoint3::UNIT_X));

    NiPoint3 currentPoint = simplex.GetLast();
    signed char cResult = -1;
    unsigned int uiIterations = 0;
    float fDistanceThreshold = 0.0f;
    float fCurrentDistance = FLT_MAX;
    while (cResult == -1 && uiIterations < uiMaxIterations) {
        // The next point is the one farthest in the direction of the origin.
#ifdef BETAVERSION
        // The same as below; the order in which the coordinates are used first decides the order of the sum in Length().
        simplex.Add(CalculateSupport(arShape1, arShape2, NiPoint3(-currentPoint.x, -currentPoint.y, -currentPoint.z)));
#else
        simplex.Add(CalculateSupport(arShape1, arShape2, -currentPoint));
#endif

        // No point of the difference is nearer to the origin than the plane through the new one.
        fCurrentDistance = currentPoint.Length();
        fDistanceThreshold = BSMAX(fDistanceThreshold, currentPoint.Dot(simplex.GetLast()) / fCurrentDistance);
        if (fCurrentDistance < 0.01 || fCurrentDistance < fDistanceThreshold + fCurrentDistance * fRelativeTolerance)
            cResult = 0;
        else if (UpdateClosestPoint(simplex, currentPoint))
            cResult = 1;

        uiIterations++;
    }

    return cResult < 1 && fCurrentDistance > 0.01 ? fCurrentDistance : 0.0f;
}

template <class T>
void GetShapeLocation(const Shape &arShape, NiPoint3 &arLocation) {
    static_cast<const T &>(arShape).GetLocation(arLocation);
}

template <class T>
void SetShapeLocation(Shape &arShape, const NiPoint3 &arLocation) {
    static_cast<T &>(arShape).SetLocation(arLocation);
}

template <class T>
bool CalculateLineIntersection(const Line &arLine, const Shape &arShape, float &arfIntersection1, float &arfIntersection2) {
    return CalculateIntersection(arLine, static_cast<const T &>(arShape), arfIntersection1, arfIntersection2);
}

template <class T>
bool CalculateSegmentIntersection(const LineSegment &arSegment, const Shape &arShape, float &arfIntersection1, float &arfIntersection2) {
    return CalculateIntersection(arSegment, static_cast<const T &>(arShape), arfIntersection1, arfIntersection2);
}

// Which function is right for two shapes: a sphere that moves is a capsule, and of two shapes that move at the same time only the
// relative movement counts.
template <class T, class U>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const T &arShape1, const U &arShape2) { return CombatMathUtilities::CheckIntersection(arShape1, arShape2); }
};

template <class U>
struct CheckIntersectionDispatcher3<SweptShape<Sphere>, U> {
    static bool CheckIntersection(const SweptShape<Sphere> &arShape1, const U &arShape2) {
        return CheckIntersectionDispatcher3<Capsule, U>::CheckIntersection(Capsule(arShape1), arShape2);
    }
};

template <class T>
struct CheckIntersectionDispatcher3<T, SweptShape<Sphere> > {
    static bool CheckIntersection(const T &arShape1, const SweptShape<Sphere> &arShape2) {
        return CheckIntersectionDispatcher3<T, Capsule>::CheckIntersection(arShape1, Capsule(arShape2));
    }
};

template <>
struct CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> > {
    static bool CheckIntersection(const SweptShape<Sphere> &arShape1, const SweptShape<Sphere> &arShape2) {
        return CheckIntersectionDispatcher3<Capsule, Capsule>::CheckIntersection(Capsule(arShape1), Capsule(arShape2));
    }
};

template <class T, class U>
struct CheckIntersectionDispatcher2 {
    static bool CheckIntersection(const T &arShape1, const U &arShape2) { return CheckIntersectionDispatcher3<T, U>::CheckIntersection(arShape1, arShape2); }
};

template <class U>
struct CheckIntersectionDispatcher2<Sphere, SweptShape<U> > {
    static bool CheckIntersection(const Sphere &arShape1, const SweptShape<U> &arShape2) {
        return CheckIntersectionDispatcher2<Capsule, U>::CheckIntersection(Capsule(arShape1, -arShape2.QTranslation()), arShape2.QShape());
    }
};

template <class T>
struct CheckIntersectionDispatcher2<SweptShape<T>, Sphere> {
    static bool CheckIntersection(const SweptShape<T> &arShape1, const Sphere &arShape2) {
        return CheckIntersectionDispatcher2<T, Capsule>::CheckIntersection(arShape1.QShape(), Capsule(arShape2, -arShape1.QTranslation()));
    }
};

template <class T, class U>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape &arShape1, const Shape &arShape2) {
        return CheckIntersectionDispatcher2<T, U>::CheckIntersection(static_cast<const T &>(arShape1), static_cast<const U &>(arShape2));
    }
};

template <class T, class U>
struct CheckIntersectionDispatcher<SweptShape<T>, SweptShape<U> > {
    static bool CheckIntersection(const Shape &arShape1, const Shape &arShape2) {
        const SweptShape<T> &sweptShape1 = static_cast<const SweptShape<T> &>(arShape1);
        const SweptShape<U> &sweptShape2 = static_cast<const SweptShape<U> &>(arShape2);
        if (sweptShape1.QFlag(Shape::MOVING) && sweptShape2.QFlag(Shape::MOVING)) {
            SweptShape<T> relativeShape(sweptShape1.QShape(), sweptShape1.QTranslation() - sweptShape2.QTranslation(), false);
            return CheckIntersectionDispatcher<SweptShape<T>, U>::CheckIntersection(relativeShape, sweptShape2.QShape());
        }
        return CheckIntersectionDispatcher2<SweptShape<T>, SweptShape<U> >::CheckIntersection(sweptShape1, sweptShape2);
    }
};

// The same for the distance.
template <class T, class U>
struct CalculateDistanceDispatcher3 {
    static float CalculateDistance(const T &arShape1, const U &arShape2) { return CombatMathUtilities::CalculateDistance(arShape1, arShape2); }
};

template <class U>
struct CalculateDistanceDispatcher3<SweptShape<Sphere>, U> {
    static float CalculateDistance(const SweptShape<Sphere> &arShape1, const U &arShape2) {
        return CalculateDistanceDispatcher3<Capsule, U>::CalculateDistance(Capsule(arShape1), arShape2);
    }
};

template <class T>
struct CalculateDistanceDispatcher3<T, SweptShape<Sphere> > {
    static float CalculateDistance(const T &arShape1, const SweptShape<Sphere> &arShape2) {
        return CalculateDistanceDispatcher3<T, Capsule>::CalculateDistance(arShape1, Capsule(arShape2));
    }
};

template <>
struct CalculateDistanceDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> > {
    static float CalculateDistance(const SweptShape<Sphere> &arShape1, const SweptShape<Sphere> &arShape2) {
        return CalculateDistanceDispatcher3<Capsule, Capsule>::CalculateDistance(Capsule(arShape1), Capsule(arShape2));
    }
};

template <class T, class U>
struct CalculateDistanceDispatcher2 {
    static float CalculateDistance(const T &arShape1, const U &arShape2) { return CalculateDistanceDispatcher3<T, U>::CalculateDistance(arShape1, arShape2); }
};

template <class U>
struct CalculateDistanceDispatcher2<Sphere, SweptShape<U> > {
    static float CalculateDistance(const Sphere &arShape1, const SweptShape<U> &arShape2) {
        return CalculateDistanceDispatcher2<Capsule, U>::CalculateDistance(Capsule(arShape1, -arShape2.QTranslation()), arShape2.QShape());
    }
};

template <class T>
struct CalculateDistanceDispatcher2<SweptShape<T>, Sphere> {
    static float CalculateDistance(const SweptShape<T> &arShape1, const Sphere &arShape2) {
        return CalculateDistanceDispatcher2<T, Capsule>::CalculateDistance(arShape1.QShape(), Capsule(arShape2, -arShape1.QTranslation()));
    }
};

template <class T, class U>
struct CalculateDistanceDispatcher {
    static float CalculateDistance(const Shape &arShape1, const Shape &arShape2) {
        return CalculateDistanceDispatcher2<T, U>::CalculateDistance(static_cast<const T &>(arShape1), static_cast<const U &>(arShape2));
    }
};

template <class T, class U>
struct CalculateDistanceDispatcher<SweptShape<T>, SweptShape<U> > {
    static float CalculateDistance(const Shape &arShape1, const Shape &arShape2) {
        const SweptShape<T> &sweptShape1 = static_cast<const SweptShape<T> &>(arShape1);
        const SweptShape<U> &sweptShape2 = static_cast<const SweptShape<U> &>(arShape2);
        if (sweptShape1.QFlag(Shape::MOVING) && sweptShape2.QFlag(Shape::MOVING)) {
            SweptShape<T> relativeShape(sweptShape1.QShape(), sweptShape1.QTranslation() - sweptShape2.QTranslation(), false);
            return CalculateDistanceDispatcher<SweptShape<T>, U>::CalculateDistance(relativeShape, sweptShape2.QShape());
        }
        return CalculateDistanceDispatcher2<SweptShape<T>, SweptShape<U> >::CalculateDistance(sweptShape1, sweptShape2);
    }
};

extern unsigned int uiShapeTypeCount;

template <class T>
unsigned int ShapeT<T>::uiShapeType = uiShapeTypeCount++;

template <class T, class U>
void InitDispatchTable() {
    pCheckIntersectionFunctionArray[T::QShapeType()][U::QShapeType()] = CheckIntersectionDispatcher<T, U>::CheckIntersection;
    pCheckIntersectionFunctionArray[T::QShapeType()][SweptShape<U>::QShapeType()] =
        CheckIntersectionDispatcher<T, SweptShape<U> >::CheckIntersection;
    pCheckIntersectionFunctionArray[T::QShapeType()][SweptShape<SweptShape<U> >::QShapeType()] =
        CheckIntersectionDispatcher<T, SweptShape<SweptShape<U> > >::CheckIntersection;
    pCalculateDistanceFunctionArray[T::QShapeType()][U::QShapeType()] = CalculateDistanceDispatcher<T, U>::CalculateDistance;
    pCalculateDistanceFunctionArray[T::QShapeType()][SweptShape<U>::QShapeType()] =
        CalculateDistanceDispatcher<T, SweptShape<U> >::CalculateDistance;
    pCalculateDistanceFunctionArray[T::QShapeType()][SweptShape<SweptShape<U> >::QShapeType()] =
        CalculateDistanceDispatcher<T, SweptShape<SweptShape<U> > >::CalculateDistance;
}

#ifdef BETAVERSION
// Moves a point of a sphere to the surface of the shape.
template <class T>
struct ShapeSupportFunctor {
    ShapeSupportFunctor(const T &arShape) : Shape(arShape) {}
    void operator()(NiPoint3 &arDirection) const { arDirection = CalculateSupport(Shape, arDirection); }
    const T &Shape;
};

template <class T>
void CreateDebugGeometry(BSGeometryConstructor &arConstructor, const Shape &arShape, const NiColorA &arColor, bool abWireframe) {
    ShapeSupportFunctor<T> functor(static_cast<const T &>(arShape));
    BSSupportedShapeConstructor<ShapeSupportFunctor<T> > shapeConstructor(functor);
    if (abWireframe)
        arConstructor.AddWireShape(shapeConstructor, NiPoint3::ZERO, arColor, NiMatrix3::IDENTITY);
    else
        arConstructor.AddShape(shapeConstructor, NiPoint3::ZERO, arColor, NiMatrix3::IDENTITY);
}
#endif

template <class T>
void SaveShape(BGSSaveGameBuffer *apSaveGameBuffer, const Shape &arShape);
template <class T>
void LoadShape(BGSLoadGameBuffer *apLoadGameBuffer, Shape &arShape);

template <class T>
void InitializeShape(const char *apName) {
    InitDispatchTable<T, Point>();
    InitDispatchTable<T, Sphere>();
    InitDispatchTable<T, Capsule>();
    InitDispatchTable<T, Cone>();
    InitDispatchTable<T, AABB>();
    InitDispatchTable<T, Box>();
    InitDispatchTable<T, HalfSpace>();

    ShapeData &shapeData = pShapeDataArray[T::QShapeType()];
    BSCRC32::GenerateCRC(shapeData.uiShapeTypeID, apName);
    shapeData.pGetLocationFunction = GetShapeLocation<T>;
    shapeData.pSetLocationFunction = SetShapeLocation<T>;
    shapeData.pCalculateLineIntersectionFunction = CalculateLineIntersection<T>;
    shapeData.pCalculateSegmentIntersectionFunction = CalculateSegmentIntersection<T>;
    shapeData.pSaveFunction = SaveShape<T>;
    shapeData.pLoadFunction = LoadShape<T>;
#ifdef BETAVERSION
    shapeData.pCreateDebugGeometryFunction = CreateDebugGeometry<T>;
#endif
}

template <class T>
void InitializeShapes(const char *apName) {
    InitializeShape<T>(apName);

    char pSweptName[MAX_PATH] = "Swept ";
    strcat_s(pSweptName, MAX_PATH, apName);
    InitializeShape<SweptShape<T> >(pSweptName);

    char pSweptName2[MAX_PATH] = "Swept2x ";
    strcat_s(pSweptName2, MAX_PATH, apName);
    InitializeShape<SweptShape<SweptShape<T> > >(pSweptName2);
}

template <class T>
void SaveShape(BGSSaveGameBuffer *apSaveGameBuffer, const Shape &arShape) {
    const T &shape = static_cast<const T &>(arShape);
    apSaveGameBuffer->SaveDataEndian(shape.QShapeData(), shape.QShapeDataSize(), sizeof(float), 0);
}

template <class T>
void LoadShape(BGSLoadGameBuffer *apLoadGameBuffer, Shape &arShape) {
    T &shape = static_cast<T &>(arShape);
    apLoadGameBuffer->LoadDataEndian(shape.QShapeData(), shape.QShapeDataSize(), sizeof(float));
}

}  // namespace CombatMathUtilities
