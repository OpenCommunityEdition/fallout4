#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bspathfinding/bsnavmeshmath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern const float DEG_360;

float Cross2D(const NiPoint3 &arV0, const NiPoint3 &arV1) {
    return arV1.y * arV0.x - arV0.y * arV1.x;
}

float BSNavmeshMath::ClampAngle(float afAngle) {
    if (afAngle < 0.0f)
        return fmodf(DEG_360 + afAngle, DEG_360);
    if (afAngle >= DEG_360)
        return fmodf(afAngle, DEG_360);
    return afAngle;
}
