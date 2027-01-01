#include "gamebryo/corelibs/nicollision/nitriintersect.h"

void NiTriIntersect::Sort(float fR0, float fR1, float &rfMin, float &rfMax) {
    if (fR1 >= fR0) {
        rfMin = fR0;
        rfMax = fR1;
    } else {
        rfMin = fR1;
        rfMax = fR0;
    }
}
