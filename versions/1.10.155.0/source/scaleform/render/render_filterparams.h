#pragma once
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { struct BlurFilterParams; }}

namespace Scaleform {

namespace Render {

enum FilterType {
    Filter_Blur,
    Filter_Shadow,
    Filter_Glow,
    Filter_Bevel,
    Filter_GradientGlow,
    Filter_GradientBevel,
    Filter_Blur_End = 5,
    Filter_ColorMatrix = 8,
    Filter_Convolution,
    Filter_DisplacementMap,
    Filter_CacheAsBitmap,
};

struct BlurFilterParams {
    enum ModeConstants {
        Mode_FilterMask = 7,
        Mode_Knockout = 16,
        Mode_Inner = 32,
        Mode_HideObject = 64,
        Mode_Highlight = 128,
        Mode_FlagsMask = 240,
    };
    BlurFilterParams(unsigned int, float, float, unsigned int, float);
    BlurFilterParams(unsigned int, float, float, unsigned int, Scaleform::Render::Point<float>, Scaleform::Render::Color, float);
    BlurFilterParams();
    bool operator==(const Scaleform::Render::BlurFilterParams &) const;
    bool EqualsAll(const Scaleform::Render::BlurFilterParams &) const;
    Scaleform::Render::FilterType GetFilterType() const;
    Scaleform::Render::BlurFilterParams & Scale(float, float);
    static Scaleform::Render::Point<float> CalcOffsetByAngleDistance(float, float);
    unsigned int Mode;  // 0x0
    unsigned int Passes;  // 0x4
    float BlurX;  // 0x8
    float BlurY;  // 0xc
    Scaleform::Render::Point<float> Offset;  // 0x10
    float Strength;  // 0x18
    Scaleform::Render::Color Colors[2];  // 0x1c
};

}  // namespace Render

}  // namespace Scaleform
