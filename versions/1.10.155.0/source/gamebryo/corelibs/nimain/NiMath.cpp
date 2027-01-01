#include <math.h>

extern const float NI_TWO_PI;
extern float s_fCosTableA[512];
extern float s_fSinTableA[512];

void CreateSinTable() {
    float fangle = NI_TWO_PI / 512.0f;
    float angle = 0.0f;
    for (unsigned int sample = 0; sample < 512; ++sample) {
        s_fSinTableA[sample] = sinf(angle);
        s_fCosTableA[sample] = cosf(angle);
        angle += fangle;
    }
}
