#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/win32/bscoremath_win32.inl"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern const float DEG_360;
extern const float TWOPI;

bool BSNavmeshMath::Get2DBaryCentricCoord(const NiPoint3 &aV0, const NiPoint3 &aV1, const NiPoint3 &aV2, const NiPoint3 &aLoc,
    NiPoint3 &aCoord) {
    return Get2DBaryCentricCoord(NiPoint2(aV0.x, aV0.y), NiPoint2(aV1.x, aV1.y), NiPoint2(aV2.x, aV2.y), NiPoint2(aLoc.x, aLoc.y), aCoord);
}

int BSNavmeshMath::SegmentPlaneIntersection(const NiPoint3 &aLineStart, const NiPoint3 &aLineEnd, const NiPoint3 &aPlaneV0,
    const NiPoint3 &aPlaneNormal, NiPoint3 *apRet) {
    NiPoint3 u = aLineEnd - aLineStart;
    NiPoint3 w = aLineStart - aPlaneV0;
    float D = u.Dot(aPlaneNormal);
    float numerator = -w.Dot(aPlaneNormal);
    if (fabsf(D) < 1e-07f) {
        if (numerator == 0.0f)
            return -1;
        return 0;
    }
    float t = numerator / D;
    if (t >= 0.0f && t <= 1.0f) {
        u *= t;
        u += aLineStart;
        *apRet = u;
        return 1;
    }
    return 0;
}

float BSNavmeshMath::DistanceFromSegment2D(const NiPoint3 &arPoint, const NiPoint3 &arSegmentStart, const NiPoint3 &arSegmentEnd) {
    NiPoint3 deltaClosest(arSegmentEnd.x - arSegmentStart.x, arSegmentEnd.y - arSegmentStart.y, 0.0f);
    float factor = BSSqrt(deltaClosest.y * deltaClosest.y + deltaClosest.x * deltaClosest.x);
    if (factor > 1e-06f) {
        float dot = 1.0f / factor;
        deltaClosest.x *= dot;
        deltaClosest.y *= dot;
    } else {
        deltaClosest.x = 0.0f;
        deltaClosest.y = 0.0f;
        factor = 0.0f;
    }
    NiPoint3 closestPointOnSegment(arPoint.x, arPoint.y, 0.0f);
    closestPointOnSegment.x -= arSegmentStart.x;
    closestPointOnSegment.y -= arSegmentStart.y;
    float fLength = deltaClosest.y * closestPointOnSegment.y + deltaClosest.x * closestPointOnSegment.x;
    if (fLength <= factor) {
        if (fLength < 0.0f)
            factor = 0.0f;
        else
            factor = fLength;
    }
    float fRecip = factor;
    NiPoint3 deltaPointStart(deltaClosest.x * fRecip + arSegmentStart.x - arPoint.x,
        deltaClosest.y * fRecip + arSegmentStart.y - arPoint.y, 0.0f);
    return deltaPointStart.XYLength();
}

float Cross2D(const NiPoint3 &arV0, const NiPoint3 &arV1) {
    return arV1.y * arV0.x - arV0.y * arV1.x;
}

bool BSNavmeshMath::LineSegment2DIntersection(const NiPoint2 &aSegmentStart, const NiPoint2 &aSegmentEnd, const NiPoint2 &aLineStart,
                                              const NiPoint2 &aLineEnd) {
    return ((aLineStart.x - aSegmentStart.x) * (aLineEnd.y - aSegmentStart.y) - (aLineEnd.x - aSegmentStart.x) * (aLineStart.y - aSegmentStart.y)) * ((aLineStart.x - aSegmentEnd.x) * (aLineEnd.y - aSegmentEnd.y) - (aLineEnd.x - aSegmentEnd.x) * (aLineStart.y - aSegmentEnd.y)) <= 0.0f;
}

bool BSNavmeshMath::ComputeNormalAngleToTangentsFromPoint(const Sphere &arSphere, const NiPoint3 &arPoint,
    AngleSinCos &arOutRightTangentNormAngle, AngleSinCos &arOutLeftTangentNormAngle) {
    NiPoint2 kDelta(arPoint.x - arSphere.Center.x, arPoint.y - arSphere.Center.y);
    float fsqrRadius = arSphere.fRadius;
    fsqrRadius *= fsqrRadius;
    float fsqrLength = kDelta.SqrLength();
    if (fsqrLength < fsqrRadius || fsqrRadius <= 0.0f)
        return false;
    float finvSqrLength = arSphere.fRadius / fsqrLength;
    float fsphereRadiusOverSqrLength = BSSqrt(fsqrLength - fsqrRadius) / fsqrLength;
    arOutRightTangentNormAngle.fCos = kDelta.x * finvSqrLength - kDelta.y * fsphereRadiusOverSqrLength;
    arOutRightTangentNormAngle.fSin = kDelta.y * finvSqrLength + kDelta.x * fsphereRadiusOverSqrLength;
    arOutLeftTangentNormAngle.fCos = kDelta.y * fsphereRadiusOverSqrLength + kDelta.x * finvSqrLength;
    arOutLeftTangentNormAngle.fSin = kDelta.y * finvSqrLength - kDelta.x * fsphereRadiusOverSqrLength;
    return true;
}

bool BSNavmeshMath::AngleWithinRange(float afAngle, float afRangeStart, float afRangeEnd, bool abCCW) {
    float fValue = TWOPI >= 0.0f ? afAngle > TWOPI ? fmodf(afAngle, TWOPI) : afAngle < 0.0f ? fmodf(afAngle, TWOPI) + TWOPI : afAngle :
        afAngle;
    if (abCCW) {
        if (afRangeStart > afRangeEnd)
            return fValue >= afRangeStart || fValue <= afRangeEnd;
        return fValue >= afRangeStart && fValue <= afRangeEnd;
    }
    if (afRangeStart < afRangeEnd)
        return fValue <= afRangeStart || fValue >= afRangeEnd;
    return fValue >= afRangeEnd && fValue <= afRangeStart;
}

float BSNavmeshMath::ClampAngle(float afAngle) {
    if (afAngle < 0.0f)
        return fmodf(DEG_360 + afAngle, DEG_360);
    if (afAngle >= DEG_360)
        return fmodf(afAngle, DEG_360);
    return afAngle;
}
