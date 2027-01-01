#pragma once

namespace Scaleform { namespace Render { class Color; class GradientRecord; }}

namespace Scaleform {

namespace Render {

class GradientRamp {
public:
    struct ColorType {
        ColorType(unsigned short, unsigned short, unsigned short, unsigned short);
        ColorType();
        unsigned short r;  // 0x0
        unsigned short g;  // 0x2
        unsigned short b;  // 0x4
        unsigned short a;  // 0x6
    };
    GradientRamp(const Scaleform::Render::GradientRecord *, unsigned int, float);
    GradientRamp();
    void WriteRGBA(unsigned int, unsigned char *) const;
    const unsigned char * GetRampBytes() const;
private:
    static unsigned short applyGammaDir(unsigned char, float);
    static Scaleform::Render::GradientRamp::ColorType applyGammaDir(const Scaleform::Render::Color &, float);
    static unsigned char applyGammaInv(unsigned short, float);
    static void blendColors(unsigned char *, const Scaleform::Render::GradientRamp::ColorType &, const Scaleform::Render::GradientRamp::ColorType &, int, int);
    static void blendColors(unsigned char *, const Scaleform::Render::GradientRamp::ColorType &, const Scaleform::Render::GradientRamp::ColorType &, int, int, float);
    unsigned char Ramp[1024];  // 0x0
};

class FocalRadialGradient {
public:
    void Init(float, float, float);
    float Calculate(float, float) const;
private:
    float Radius;  // 0x0
    float FocusX;  // 0x4
    float FocusY;  // 0x8
    float Radius2;  // 0xc
    float Multiplier;  // 0x10
};

}  // namespace Render

}  // namespace Scaleform
