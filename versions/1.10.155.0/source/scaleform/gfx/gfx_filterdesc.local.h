#pragma once

namespace Scaleform {

namespace GFx {

enum FlashFilterType {
    FlashFilter_DropShadow,
    FlashFilter_Blur,
    FlashFilter_Glow,
    FlashFilter_Bevel,
    FlashFilter_GradientGlow,
    FlashFilter_Convolution,
    FlashFilter_ColorMatrix,
    FlashFilter_GradientBevel,
};

enum BlurFilterReaderConstants {
    BFR_Color0 = 1,
    BFR_Color1,
    BFR_AngleDistance = 4,
    BFR_Strength = 8,
};

}  // namespace GFx

}  // namespace Scaleform
