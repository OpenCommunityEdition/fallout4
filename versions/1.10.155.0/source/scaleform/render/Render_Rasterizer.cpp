#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/render/render_rasterizer.h"

namespace Scaleform { namespace Render {

void Rasterizer::setGamma(int aiValue, float afValue) {
    for (int i = 0; i < 256; ++i)
        GammaLut[aiValue][i] = static_cast<unsigned char>(static_cast<__int64>(powf(static_cast<float>(i) / 255.0f,
            afValue) * 255.0f + 0.5f));
}

void Rasterizer::SetGamma1(float afValue) {
    setGamma(0, afValue);
    Gamma1 = afValue;
}

void Rasterizer::SetGamma2(float afValue) {
    setGamma(1, afValue);
    Gamma2 = afValue;
}

void Rasterizer::MoveTo(float afValue, float afValue2) {
    LastXf = afValue;
    LastYf = afValue2;
    LastX = static_cast<int>(afValue * 256.0f);
    StartX = static_cast<int>(afValue * 256.0f);
    LastY = static_cast<int>(afValue2 * 256.0f);
    StartY = static_cast<int>(afValue2 * 256.0f);
}

void Rasterizer::ClosePath() {
    if (LastX != StartX || LastY != StartY) {
        line(LastX, LastY, StartX, StartY);
        LastX = StartX;
        LastY = StartY;
    }
}

}}  // namespace Scaleform::Render
