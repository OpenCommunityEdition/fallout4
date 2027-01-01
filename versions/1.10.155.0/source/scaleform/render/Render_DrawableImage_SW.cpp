#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_drawableimage_sw.local.h"

namespace Scaleform { namespace Render { extern unsigned char ChannelIndexMap[9]; } }

namespace Scaleform { namespace Render {

unsigned char MapChannelIndex(DrawableImage::ChannelBits aeChannelBits) {
    if (aeChannelBits <= DrawableImage::Channel_Alpha)
        return ChannelIndexMap[aeChannelBits];
    return 255;
}

float PerlinGenerator::CosInterpolate(float afValue, float afValue2, float afValue3) {
    float fCosf = cosf(afValue3 * 3.1415927f);
    return (1.0f - (1.0f - fCosf) * 0.5f) * afValue + (1.0f - fCosf) * 0.5f * afValue2;
}

LFSR::LFSR(unsigned int auiValue) : MaximumOutput(auiValue), FeedbackIndex(0) {
    if (auiValue > 1) {
        unsigned int uiValue = 0;
        do {
            ++uiValue;
        } while (auiValue > 1 << uiValue);
        FeedbackIndex = uiValue;
    }
}

unsigned int LFSR::Next(int aiValue) {
    int iValue = aiValue;
    do {
        iValue = (-(iValue & 1) & FeedbackPoly[FeedbackIndex]) ^ (iValue >> 1);
    } while (iValue > MaximumOutput);
    return iValue;
}

}}  // namespace Scaleform::Render
