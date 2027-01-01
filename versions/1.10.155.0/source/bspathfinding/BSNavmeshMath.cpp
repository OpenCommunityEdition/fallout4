#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bspathfinding/bsnavmeshmath.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern const float DEG_360;
extern const float TWOPI;

float Cross2D(const NiPoint3 &arV0, const NiPoint3 &arV1) {
    return arV1.y * arV0.x - arV0.y * arV1.x;
}

bool BSNavmeshMath::LineSegment2DIntersection(const NiPoint2 &aSegmentStart, const NiPoint2 &aSegmentEnd, const NiPoint2 &aLineStart,
                                              const NiPoint2 &aLineEnd) {
    return ((aLineStart.x - aSegmentStart.x) * (aLineEnd.y - aSegmentStart.y) - (aLineEnd.x - aSegmentStart.x) * (aLineStart.y - aSegmentStart.y)) * ((aLineStart.x - aSegmentEnd.x) * (aLineEnd.y - aSegmentEnd.y) - (aLineEnd.x - aSegmentEnd.x) * (aLineStart.y - aSegmentEnd.y)) <= 0.0f;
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
