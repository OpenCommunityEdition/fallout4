#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_drawableimage_sw.local.h"

namespace Scaleform { namespace Render { extern unsigned char ChannelIndexMap[9]; } }

namespace Scaleform { namespace Render {

unsigned char MapChannelIndex(DrawableImage::ChannelBits aeChannelBits) {
    if (aeChannelBits <= DrawableImage::Channel_Alpha)
        return ChannelIndexMap[aeChannelBits];
    return 255;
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
        iValue = (-(iValue &1) & FeedbackPoly[FeedbackIndex]) ^ (iValue >> 1);
    } while (iValue > MaximumOutput);
    return iValue;
}

}}  // namespace Scaleform::Render
