#include <math.h>

bool CloseToFloatDouble(float afA, double adB) {
    return fabsf(afA - static_cast<float>(adB)) <= 0.0001f;
}
