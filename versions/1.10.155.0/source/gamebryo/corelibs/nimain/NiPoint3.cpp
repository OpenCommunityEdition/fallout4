#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "NiPoint3.cpp"
extern const float DEG_90;
extern const float DEG_1;

float NiPoint3::GetZAngleFromVector() const {
    float fzAngle = const_cast<NiPoint3 *>(this)->GetUnclampedZAngleFromVector();
    if (ValidZAngle()) {
        fzAngle = fmodf(fzAngle, DEG_360);
        if (fzAngle < 0.0f)
            fzAngle += DEG_360;
    }
    return fzAngle;
}

float NiPoint3::GetUnclampedZAngleFromVector() const {
    float fY = y;
    if (fY != 0.0f) {
        float fAtanf = atanf(x / fY);
        if (fY < 0.0f)
            return fAtanf + 3.1415927f;
        return fAtanf;
    }
    if (x > 0.0f)
        return DEG_90;
    if (x != 0.0f)
        return DEG_1 * 270.0f;
    BSASSERT(127, fY != 0.0f, "This vector has no zangle!");
    return FLT_MAX;
}

bool NiPoint3::IsOk() const {
    if (x != FLT_MAX && !_isnan(x) && _finite(x) && y != FLT_MAX && !_isnan(y) && _finite(y) && z != FLT_MAX && !_isnan(z) && _finite(z))
        return true;
    return false;
}
