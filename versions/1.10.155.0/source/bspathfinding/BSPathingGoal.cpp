#include <math.h>
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

float BSPathingGoal::GetZAngle(const NiPoint3 &arLocation, float afOnFailureValue) const {
    float fangle = afOnFailureValue;
    int mode = Location.QClientByteMasked(0xC);
    if (mode != 4) {
        if (mode == 8 || mode == 12) {
            NiPoint3 vec = TargetPoint - arLocation;
            if (vec.ValidZAngle()) {
                fangle = vec.GetZAngleFromVector();
                if (fangle > 3.1415927f) {
                    fangle = fmodf(fangle - -3.1415927f, 6.2831855f) - 3.1415927f;
                } else if (fangle < -3.1415927f)
                    fangle = fmodf(fangle - -3.1415927f, 6.2831855f) + 3.1415927f;
            }
        }
    } else {
        fangle = TargetPoint.x;
    }
    return fangle;
}
