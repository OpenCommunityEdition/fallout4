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
    BlurFilterParams() : Mode(0), Passes(1), BlurX(100), BlurY(100), Offset(0), Strength(1.0f) {
        Colors[0].SetColor(0, 0, 0, 255);
        Colors[1].SetColor(0, 0, 0, 0);
    }
    bool operator==(const BlurFilterParams &other) const {
        return Mode == other.Mode && BlurX == other.BlurX && BlurY == other.BlurY && Passes == other.Passes;
    }
    bool EqualsAll(const BlurFilterParams &other) const {
        return *this == other && Offset == other.Offset && Strength == other.Strength && Colors[0] == other.Colors[0] && Colors[1] == other.Colors[1];
    }
    FilterType GetFilterType() const { return (FilterType)(Mode & Mode_FilterMask); }
    Scaleform::Render::BlurFilterParams & Scale(float, float);
    static Point<float> CalcOffsetByAngleDistance(float angle, float distance) {
        return Point<float>(cosf(angle) * distance, sinf(angle) * distance);
    }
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
