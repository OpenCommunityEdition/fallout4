#include <math.h>

namespace {

bool CloseTo(float arM1, float arM2, float afEpsilon) {
    return afEpsilon >= fabsf(arM1 - arM2);
}

}  // namespace
