#include <math.h>
#include "facegen/trifileio.local.h"

bool ShortVert::NotZero(short asV, float afMult) {
    return fabsf(static_cast<float>(asV) * afMult) >= 0.01f;
}
