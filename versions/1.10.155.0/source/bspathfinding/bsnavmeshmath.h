#pragma once
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class NiPoint2;
class NiPoint3A;
struct AngleSinCosArc;
struct Segment;
struct Sphere;

class BSNavmeshMath {
public:
    enum CIRCLE_SEGMENT_INTERSECTION {
        CSI_NONE,
        CSI_ONEPOINT_LOWER,
        CSI_ONEPOINT_UPPER,
        CSI_TANGENT,
        CSI_TWOPOINTS,
        CSI_CONTAINED,
        CSI_COUNT,
    };
    enum CIRCLE_SEGMENT_INTERSECTION_TYPE {
        CSIT_NONE,
        CSIT_EDGE,
        CSIT_ENDPOINT,
    };
    enum CIRCLE_CIRCLE_TANGENT {
        CCT_NONE,
        CCT_ONEPOINT,
        CCT_TWOPOINTS,
        CCT_COUNT,
    };
    class OrientedBoundingBox {
    public:
        bool Contains(const NiPoint3 & arPoint) const;
        bool Contains2D(const NiPoint3 & arPoint) const;
        NiTransform Transform;  // 0x0
        NiPoint3 MinLocalPos;  // 0x40
        NiPoint3 MaxLocalPos;  // 0x4c
    };
    class AxisAlignedBoundingBox {
    public:
        AxisAlignedBoundingBox(const BSNavmeshMath::OrientedBoundingBox & arOBB);
        AxisAlignedBoundingBox(const NiPoint3 & arMin, const NiPoint3 & arMax) : Min(arMin), Max(arMax) {}
        AxisAlignedBoundingBox() {}
        bool IsOverlapping(const BSNavmeshMath::AxisAlignedBoundingBox & arOtherAABB) const {
            bool bResult = false;
            if (Max.x >= arOtherAABB.Min.x && Min.x <= arOtherAABB.Max.x && Max.y >= arOtherAABB.Min.y && Min.y <= arOtherAABB.Max.y &&
                Max.z >= arOtherAABB.Min.z && Min.z <= arOtherAABB.Max.z)
                bResult = true;
            return bResult;
        }
        bool IsOverlapping2D(const BSNavmeshMath::AxisAlignedBoundingBox & arOtherAABB) const {
            bool bResult = false;
            if (Max.x >= arOtherAABB.Min.x && Min.x <= arOtherAABB.Max.x && Max.y >= arOtherAABB.Min.y && Min.y <= arOtherAABB.Max.y)
                bResult = true;
            return bResult;
        }
        bool Contains(const NiPoint3 & arPoint) const {
            bool bResult = false;
            if (arPoint.x <= Max.x && arPoint.x >= Min.x && arPoint.y <= Max.y && arPoint.y >= Min.y && arPoint.z <= Max.z &&
                arPoint.z >= Min.z)
                bResult = true;
            return bResult;
        }
        NiPoint3 Min;  // 0x0
        NiPoint3 Max;  // 0xc
    };
    struct CSIResult {
        BSNavmeshMath::CIRCLE_SEGMENT_INTERSECTION_TYPE eType;  // 0x0
        AngleSinCos CircleParam;  // 0x4
        float fSegmentParam;  // 0xc
    };
    struct CSIResults {
        BSNavmeshMath::CIRCLE_SEGMENT_INTERSECTION eType;  // 0x0
        BSNavmeshMath::CSIResult Results[2];  // 0x4
    };
    struct CCTResult {
        ANGLE_DIRECTION Direction;  // 0x0
        AngleSinCos Circle1Param;  // 0x4
        AngleSinCos Circle2Param;  // 0xc
    };
    struct CCTResults {
        BSNavmeshMath::CIRCLE_CIRCLE_TANGENT eType;  // 0x0
        BSNavmeshMath::CCTResult Results[2];  // 0x4
    };
    static float DistanceFromLine(const NiPoint3A & arPointC, const NiPoint3A & arLineStartC, const NiPoint3A & arLineEndC);
    static float SqrDistanceFromLine(const NiPoint3A & arPointC, const NiPoint3A & arLineStartC, const NiPoint3A & arSlopeC);
    static float DistanceFromSegment(const NiPoint3 & aPoint, const NiPoint3 & aSegmentStart, const NiPoint3 & aSegmentEnd, bool * apRetInSegment, NiPoint3 * apPointOnSegment);
    static float DistanceFromSegment2D(const NiPoint3 & arPoint, const NiPoint3 & arSegmentStart, const NiPoint3 & arSegmentEnd);
    static float GetTriangleSmallestAngle(const NiPoint3 & aV0, const NiPoint3 & aV1, const NiPoint3 & aV2);
    static float GetInnerAngle(const NiPoint3 & aVCenter, const NiPoint3 & aV1, const NiPoint3 & aV2);
    static float GetFullXYAngle(const NiPoint3 & aVCenter, const NiPoint3 & aV1, const NiPoint3 & aV2, bool abLeft);
    static bool IsPointLeft(const NiPoint2 & aPointA, const NiPoint2 & aPointB, const NiPoint2 & aCheckPoint);
    static bool IsPointLeft(const NiPoint3 & aPointA, const NiPoint3 & aPointB, const NiPoint3 & aCheckPoint);
    static bool Get2DBaryCentricCoord(const NiPoint2 & aV0, const NiPoint2 & aV1, const NiPoint2 & aV2, const NiPoint2 & aLoc, NiPoint3 & aCoord);
    static bool Get2DBaryCentricCoord(const NiPoint3 & aV0, const NiPoint3 & aV1, const NiPoint3 & aV2, const NiPoint3 & aLoc, NiPoint3 & aCoord);
    static void ProjectPointOntoSegment(const NiPoint3 & arPoint, const NiPoint3 & arSegmentStart, const NiPoint3 & arSegmentEnd, float & arfRetPercent, NiPoint3 & arRetPoint);
    static void ProjectPointOntoSegment(const NiPoint3 & aPoint, const NiPoint3 & aSegmentStart, const NiPoint3 & aSegmentEnd, NiPoint3 & arRetPoint);
    static float ProjectPointOntoSegment(const NiPoint3 & arPoint, const NiPoint3 & arSegmentStart, const NiPoint3 & arSegmentEnd);
    static void ProjectPointOntoSegment2D(const NiPoint2 & aPoint, const NiPoint2 & aSegmentStart, const NiPoint2 & aSegmentEnd, NiPoint2 & arRetPoint);
    static void ProjectPointOntoLine(const NiPoint3 & aPoint, const NiPoint3 & aLineStart, const NiPoint3 & aLineEnd, NiPoint3 & arRetPoint, bool * apRetInSegment);
    static void ProjectVectorOntoPlane(const NiPoint3 & aVec, const NiPoint3 & aPlaneNormal, NiPoint3 & arRetVector);
    static bool GetIntersectionOfPlaneAndSegment(const NiPoint3A & arPlaneNormal, const float afPlaneDistance, const NiPoint3A & arSegmentPos0, const NiPoint3A & arSegmentPos1, NiPoint3A & arOutIntersection);
    static bool TriTriIntersectionLine(const NiPoint3 & aV0, const NiPoint3 & aV1, const NiPoint3 & aV2, const NiPoint3 & aU0, const NiPoint3 & aU1, const NiPoint3 & aU2, NiPoint3 & aIsect0a, NiPoint3 & aIsect0b);
    static bool ComputeIntervalIntersectionLine(const float * aV0, const float * aV1, const float * aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float afD0D1, float afD0D2, float * apIsect0, float * apIsect1, float * aIntersection0, float * aIntersection1);
    static void Intersect2(const float * aV0, const float * aV1, const float * aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float * apIsect0, float * apIsect1, float * aIntersection0, float * aIntersection1);
    static bool IsPointInsideTriangle(const NiPoint3A & aTriVert1Loc, const NiPoint3A & aTriVert2Loc, const NiPoint3A & aTriVert3Loc, const NiPoint3A & aLocation, float & afZDiff, const float afMaxZdistAbove, const float afMaxZdistBelow);
    static bool IsPointInsideTriangle(const NiPoint3 & aTriVert1Loc, const NiPoint3 & aTriVert2Loc, const NiPoint3 & aTriVert3Loc, const NiPoint3 & aLocation, float & afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);
    static int SegmentPlaneIntersection(const NiPoint3 & aLineStart, const NiPoint3 & aLineEnd, const NiPoint3 & aPlaneV0, const NiPoint3 & aPlaneNormal, NiPoint3 * apRet);
    static void ClosestPointsBetweenLines(const NiPoint3 & aLine1Start, const NiPoint3 & aLine1End, const NiPoint3 & aLine2Start, const NiPoint3 & aLine2End, NiPoint3 * apRet1, NiPoint3 * apRet2);
    static bool Find2DIntersection(const NiPoint3 & aSegment1Start, const NiPoint3 & aSegment1End, const NiPoint3 & aSegment2Start, const NiPoint3 & aSegment2End);
    static bool Find2DIntersection(const NiPoint3 & aSegment1Start, const NiPoint3 & aSegment1End, const NiPoint3 & aSegment2Start, const NiPoint3 & aSegment2End, NiPoint3 * apReturnIntersection);
    static bool Find2DIntersection(const NiPoint3A & aSegment1Start, const NiPoint3A & aSegment1End, const NiPoint3A & aSegment2Start, const NiPoint3A & aSegment2End, NiPoint3A & apReturnIntersection);
    static bool Find2DIntersection(const NiPoint2 & aSegment1Start, const NiPoint2 & aSegment1End, const NiPoint2 & aSegment2Start, const NiPoint2 & aSegment2End);
    static bool Find2DIntersection(const NiPoint2 & aSegment1Start, const NiPoint2 & aSegment1End, const NiPoint2 & aSegment2Start, const NiPoint2 & aSegment2End, NiPoint2 * apReturnIntersection);
    static bool LineSegment2DIntersection(const NiPoint3 & aSegmentStart, const NiPoint3 & aSegmentEnd, const NiPoint3 & aLineStart, const NiPoint3 & aLineEnd);
    static bool LineSegment2DIntersection(const NiPoint2 & aSegmentStart, const NiPoint2 & aSegmentEnd, const NiPoint2 & aLineStart, const NiPoint2 & aLineEnd);
    static void ClosestPointOnSegmentToLine(const NiPoint3 & aSegmentStart, const NiPoint3 & aSegmentEnd, const NiPoint3 & aLineStart, const NiPoint3 & aLineEnd, NiPoint3 & arRetPoint);
    static void ClosestPointOnSegmentToLine(const NiPoint2 & aSegmentStart, const NiPoint2 & aSegmentEnd, const NiPoint2 & aLineStart, const NiPoint2 & aLineEnd, NiPoint2 & arRetPoint);
    static bool LineToLineSegment2DIntersection(const NiPoint3 & arLine1, const NiPoint3 & arLine2, const NiPoint3 & arSegment1, const NiPoint3 & arSegment2, NiPoint3 * apReturnIntersection);
    static bool LineSegmentToLine2DIntersection(const NiPoint3 & arSegment1, const NiPoint3 & arSegment2, const NiPoint3 & arLine1, const NiPoint3 & arLine2, float & apReturnIntersection);
    static bool LineSegmentToLine2DIntersection(const NiPoint3 & arSegment1, const NiPoint3 & arSegment2, const NiPoint3 & arLine1, const NiPoint3 & arLine2, NiPoint3 * apReturnIntersection);
    static bool Find2DIntersectionStable(const NiPoint3 & aSegment1Start, const NiPoint3 & aSegment1End, const NiPoint3 & aSegment2Start, const NiPoint3 & aSegment2End, NiPoint3 * apReturnIntersection);
    static bool IsTriangleInsideOBB(const BSNavmeshMath::OrientedBoundingBox &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool IsTriangleInsideAABB(const BSNavmeshMath::AxisAlignedBoundingBox &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static void ClosestPointBetweenSegments(const NiPoint3 & arSegment1Start, const NiPoint3 & arSegment1End, const NiPoint3 & arSegment2Start, const NiPoint3 & arSegment2End, float & arfOutPointOnSegment1Param, NiPoint3 & arRetPointOnSegment1, float & arfOutPointOnSegment2Param, NiPoint3 & arRetPointOnSegment2);
    static bool IsIn2DSegment(const NiPoint2 & aPoint, const NiPoint2 & aSegmentStart, const NiPoint2 & aSegmentEnd);
    static bool CheckSegmentsOverlap(const NiPoint3 & arSegment1Start, const NiPoint3 & arSegment1End, const NiPoint3 & arSegment2Start, const NiPoint3 & arSegment2End, float & arfOverlapStart, float & arfOverlapEnd);
    static bool CheckSegmentsOverlap(const NiPoint3 & arSegment1Start, const NiPoint3 & arSegment1End, const NiPoint3 & arSegment2Start, const NiPoint3 & arSegment2End);
    static bool ComputeTangentPointsToCircleFromPoint(const NiPoint3 & aCircleCenter, float afCircleRadius, const NiPoint3 & aPoint, NiPoint3 & aRetPoint1, NiPoint3 & aRetPoint2);
    static bool ComputeNormalAngleToTangentsFromPoint(const Sphere & arSphere, const NiPoint3 & arPoint, AngleSinCos & arOutRightTangentNormAngle, AngleSinCos & arOutLeftTangentNormAngle);
    static bool SegmentCircleIntersection(const NiPoint3 & aSegmentStart, const NiPoint3 & aSegmentEnd, const NiPoint3 & aCircleCenter, float afCircleRadius);
    static float ComputeTriangleXYArea(const NiPoint3 & aVert1, const NiPoint3 & aVert2, const NiPoint3 & aVert3);
    static void ComputeTriangleNormalAndXYArea(const NiPoint3 & aVert1, const NiPoint3 & aVert2, const NiPoint3 & aVert3, NiPoint3 * apRetNormal, float * apRetArea);
    static bool IsSphereContained(const NiPoint3 & arSphereACenter, const float aSphereARadius, const NiPoint3 & arSphereBCenter, const float aSphereBRadius);
    static bool DoCircleAndSegmentIntersect(const NiPoint3 & aCircleCenter, float afCircleRadius, const NiPoint3 & aSegmentStart, const NiPoint3 & aSegmentEnd);
    static bool CircleLineIntersection(const Sphere & arCircle, const Segment & arLineSegment, BSNavmeshMath::CSIResults & arResults);
    static bool CircleSegmentIntersection(const Sphere & arCircle, const Segment & arSegment, BSNavmeshMath::CSIResults & arResults);
    static int ComputeTangentPoints(const Sphere & aCircle1, const Sphere & aCircle2, ANGLE_DIRECTION aDirection, BSNavmeshMath::CCTResults & aResults);
    static bool ComputeCircleCircleIntersection(const NiPoint3 &, float, const NiPoint3 &, float, NiPoint3 &, NiPoint3 &);
    static bool ComputeCircleCircleIntersectionAngles(const NiPoint3 &, float, const NiPoint3 &, float, float &, float &);
    static bool CheckArcAgainstCircle(const Sphere & aCircle1, const AngleSinCosArc & aArc, const Sphere & aCircle2);
    static float ArcLength(float afRadius, float afStartAngle, float afGoalAngle, bool abCCW);
    static bool AngleWithinRange(float afAngle, float afRangeStart, float afRangeEnd, bool abCCW);
    static void RandomPointOnTriangle(const NiPoint3 & aVert0, const NiPoint3 & aVert1, const NiPoint3 & aVert2, NiPoint3 & arRetPoint);
    static float ClampAngle(float afAngle);
    static unsigned int RaySphereIntersection(const NiPoint3 & arRayStart, const NiPoint3 & arRayDelta, const NiPoint3 & arSphereCenter, float afSphereRadius, float & arfRetTOI, float & arfRetTOE);
    static bool FindPointOnCircleAtGivenOffsetFromLine(const NiPoint3 & arPointOnLine, const NiPoint3 & arLineTangent, const NiPoint3 & arLineOffset, const NiPoint3 & arCircleCenter, float afCircleRadius, NiPoint3 & arOutPointOnCircle);
    static bool SnapPointToPlane(const NiPoint3 & arPoint, const NiPoint3 & arPointOnPlane, const NiPoint3 & arPlaneNormal, float & arfOutPlaneZ);
    static float SqrLengthFromVerticalSegment(const NiPoint3 & arPoint, const NiPoint3 & arSegmentMidPoint, float afSegmentHalfHeight);
    static bool DoNavmeshTrianglesIntersect(const NiPoint3 & arTriAP0, const NiPoint3 & arTriAP1, const NiPoint3 & arTriAP2, const NiPoint3 & arTriBP0, const NiPoint3 & arTriBP1, const NiPoint3 & arTriBP2, const float afMinHeight, const float afDistanceEpsilon);
    static bool DoTrianglesOverlap2D(const NiPoint3 & arTriAPoint0, const NiPoint3 & arTriAPoint1, const NiPoint3 & arTriAPoint2, const NiPoint3 & arTriBPoint0, const NiPoint3 & arTriBPoint1, const NiPoint3 & arTriBPoint2);
    static float CalculateTriangleNormalAndArea(const NiPoint3 & arP0, const NiPoint3 & arP1, const NiPoint3 & arP2, NiPoint3 & arOUTNormal);
};
