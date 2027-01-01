#include <math.h>
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern const float DEG_360;

float NiPoint3::GetZAngleFromVector() const {
    float fzAngle = const_cast<NiPoint3 *>(this)->GetUnclampedZAngleFromVector();
    if (x != 0.0f || y != 0.0f) {
        fzAngle = fmodf(fzAngle, DEG_360);
        if (fzAngle < 0.0f)
            fzAngle += DEG_360;
    }
    return fzAngle;
}
