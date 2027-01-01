#include <math.h>

extern const float NI_HALF_PI;
extern const float NI_TWO_PI;
extern float s_fCosTableA[512];
extern float s_fSinTableA[512];

float NiFastATan2(float fY, float fX) {
    if (fX == 0.0f && fY == 0.0f)
        return 0.0f;
    float fResult = 0.0f;
    float fZ2;
    if (fabsf(fY) > fabsf(fX)) {
        fZ2 = fX / fY;
        if (fZ2 > 0.0f) {
            fResult = NI_HALF_PI;
        } else if (fZ2 < 0.0f)
            fResult = -NI_HALF_PI;
        else
            return fY > 0.0f ? NI_HALF_PI : -NI_HALF_PI;
    } else {
        fZ2 = fY / fX;
        if (fZ2 == 0.0f)
            return fX > 0.0f ? 0.0f : 3.1415927f;
    }
    float fOffset = fZ2 * fZ2;
    float fValue = ((((fOffset * 0.0208351f - 0.085133f) * fOffset + 0.180141f) * fOffset - 0.3302995f) * fOffset + 0.999866f) * fZ2;
    if (fResult != 0.0f)
        fValue = fResult - fValue;
    if (fY < 0.0f && fX < 0.0f)
        fValue += -3.1415927f;
    if (fY > 0.0f && fX < 0.0f)
        fValue += 3.1415927f;
    return fValue;
}

void CreateSinTable() {
    float fangle = NI_TWO_PI / 512.0f;
    float angle = 0.0f;
    for (unsigned int sample = 0; sample < 512; ++sample) {
        s_fSinTableA[sample] = sinf(angle);
        s_fCosTableA[sample] = cosf(angle);
        angle += fangle;
    }
}
