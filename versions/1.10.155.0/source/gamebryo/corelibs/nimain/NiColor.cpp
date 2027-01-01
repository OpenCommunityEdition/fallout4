#include "gamebryo/corelibs/nimain/nicolor.h"

void NiColor::Clamp() {
    if (r > 1.0f)
        r = 1.0f;
    if (g > 1.0f)
        g = 1.0f;
    if (b > 1.0f)
        b = 1.0f;
}

void NiColor::Scale() {
    float fMax = r;
    if (g > fMax)
        fMax = g;
    if (b > fMax)
        fMax = b;
    if (fMax > 1.0f) {
        float fInvMax = 1.0f / fMax;
        r *= fInvMax;
        g *= fInvMax;
        b *= fInvMax;
    }
}

void NiColorA::Clamp() {
    if (1.0f < r)
        r = 1.0f;
    if (1.0f < g)
        g = 1.0f;
    if (1.0f < b)
        b = 1.0f;
    if (1.0f < a)
        a = 1.0f;
}
