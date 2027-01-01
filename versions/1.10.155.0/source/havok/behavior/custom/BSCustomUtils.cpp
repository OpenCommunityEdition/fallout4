#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace BSCustomUtils {

void Wrap(float &arValue, float afValue, float afValue2) {
    if (afValue <= afValue2) {
        if (arValue > afValue2)
            arValue = fmodf(arValue - afValue, afValue2 - afValue) + afValue;
        else if (arValue < afValue)
            arValue = fmodf(arValue - afValue, afValue2 - afValue) + afValue2;
    }
}

float Lerp(float afValue, float afValue2, float afValue3) {
    return (afValue2 - afValue) * afValue3 + afValue;
}

}  // namespace BSCustomUtils
