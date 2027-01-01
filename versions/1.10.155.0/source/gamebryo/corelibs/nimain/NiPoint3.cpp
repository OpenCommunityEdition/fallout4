#include <float.h>
#include <math.h>
#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

float NiPoint3::GetZAngleFromVector() const {
    float fzAngle = const_cast<NiPoint3 *>(this)->GetUnclampedZAngleFromVector();
    if (ValidZAngle()) {
        fzAngle = fmodf(fzAngle, DEG_360);
        if (fzAngle < 0.0f)
            fzAngle += DEG_360;
    }
    return fzAngle;
}

bool NiPoint3::IsOk() const {
    if (x != FLT_MAX && !_isnan(x) && _finite(x) && y != FLT_MAX && !_isnan(y) && _finite(y) && z != FLT_MAX && !_isnan(z) && _finite(z))
        return true;
    return false;
}
