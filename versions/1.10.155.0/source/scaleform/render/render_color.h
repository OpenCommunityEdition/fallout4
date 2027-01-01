#pragma once
#include "scaleform/kernel/sf_types.h"

namespace Scaleform { namespace Render { class Color; }}

namespace Scaleform {

namespace Render {

class Color {
public:
    enum StandardColors {
        Black,
        White = 0xffffff,
        VeryLightGray = 0xe0e0e0,
        LightGray = 0xc0c0c0,
        Gray = 0x808080,
        DarkGray = 0x404040,
        VeryDarkGray = 0x202020,
        Red = 0xff0000,
        LightRed = 0xff8080,
        DarkRed = 0x800000,
        VeryDarkRed = 0x400000,
        Green = 0xff00,
        LightGreen = 0x80ff80,
        DarkGreen = 0x8000,
        VeryDarkGreen = 0x4000,
        Blue = 255,
        LightBlue = 0x8080ff,
        DarkBlue = 128,
        VeryDarkBlue = 64,
        Cyan = 0xffff,
        LightCyan = 0x80ffff,
        DarkCyan = 0x8080,
        Magenta = 0xff00ff,
        LightMagenta = 0xff80ff,
        DarkMagenta = 0x800080,
        Yellow = 0xffff00,
        LightYellow = 0xffff80,
        DarkYellow = 0x808000,
        Purple = 0xff00ff,
        DarkPurple = 0x800080,
        Pink = 0xffc0c0,
        DarkPink = 0xc08080,
        Beige = 0xffc080,
        LightBeige = 0xffe0c0,
        DarkBeige = 0xc08040,
        Orange = 0xff8000,
        Brown = 0x804000,
        LightBrown = 0xc06000,
        DarkBrown = 0x402000,
    };
    enum StandardAlphas {
        Alpha0,
        Alpha25 = 0x40000000,
        Alpha50 = 0x7f000000,
        Alpha75 = -1090519040,
        Alpha100 = -16777216,
    };
    struct Rgb32 {
        unsigned char Blue;  // 0x0
        unsigned char Green;  // 0x1
        unsigned char Red;  // 0x2
        unsigned char Alpha;  // 0x3
    };
    Color(UByte red, UByte green, UByte blue, UByte alpha) {
        Channels.Red = red;
        Channels.Green = green;
        Channels.Blue = blue;
        Channels.Alpha = alpha;
    }
    Color(unsigned long, unsigned char);
    Color(unsigned long raw32) : Raw(raw32) {}
    Color(const Scaleform::Render::Color &, Scaleform::Render::Color);
    Color(const Scaleform::Render::Color &, unsigned char);
    Color(const Scaleform::Render::Color & raw32) : Raw(raw32.Raw) {}
    Color() {}
    void SetColor(UByte red, UByte green, UByte blue, UByte alpha) {
        Channels.Red = red;
        Channels.Green = green;
        Channels.Blue = blue;
        Channels.Alpha = alpha;
    }
    void SetColor(unsigned long aiValue, unsigned char aucValue) {
        Raw = aiValue;
        Channels.Alpha = aucValue;
    }
    void SetColor(unsigned long raw) { Raw = raw; }
    void SetColor(const Scaleform::Render::Color &, Scaleform::Render::Color);
    void SetColor(const Scaleform::Render::Color &, unsigned char);
    void SetColor(const Scaleform::Render::Color & raw) { Raw = raw.Raw; }
    void SetColorRGB(const Scaleform::Render::Color & c);
    void SetColorAlpha(const Scaleform::Render::Color &);
    Scaleform::Render::Color GetColorRGB() const { return Scaleform::Render::Color(Raw & 0xFFFFFF); }
    Scaleform::Render::Color GetColorAlpha() const;
    Scaleform::Render::Color GetColorGray() const;
    unsigned long ToColor32() const { return Raw; }
    static Scaleform::Render::Color FromColor32(const unsigned long);
    static Scaleform::Render::Color FromRed(unsigned char);
    static Scaleform::Render::Color FromGreen(unsigned char);
    static Scaleform::Render::Color FromBlue(unsigned char);
    static Scaleform::Render::Color FromAlpha(unsigned char);
    void SetRGB(unsigned char aucValue, unsigned char aucValue2, unsigned char aucValue3) {
        Channels.Red = aucValue;
        Channels.Green = aucValue2;
        Channels.Blue = aucValue3;
    }
    void GetRGB(unsigned char *apValue, unsigned char *apValue2, unsigned char *apValue3) const {
        *apValue = Channels.Red;
        *apValue2 = Channels.Green;
        *apValue3 = Channels.Blue;
    }
    void SetRGBA(UByte red, UByte green, UByte blue, UByte alpha) {
        Channels.Red = red;
        Channels.Green = green;
        Channels.Blue = blue;
        Channels.Alpha = alpha;
    }
    void GetRGBA(unsigned char *apValue, unsigned char *apValue2, unsigned char *apValue3, unsigned char *apValue4) const {
        *apValue = Channels.Red;
        *apValue2 = Channels.Green;
        *apValue3 = Channels.Blue;
        *apValue4 = Channels.Alpha;
    }
    void SetRGBFloat(float r, float g, float b) {
        Channels.Red = static_cast<__int64>(r * 255.0f);
        Channels.Green = static_cast<__int64>(g * 255.0f);
        Channels.Blue = static_cast<__int64>(b * 255.0f);
    }
    void GetRGBFloat(float *) const;
    void GetRGBFloat(float *apValue, float *apValue2, float *apValue3) const {
        *apValue = Channels.Red == 0 ? 0 : static_cast<float>(Channels.Red) / 255.0f;
        *apValue2 = Channels.Green == 0 ? 0 : static_cast<float>(Channels.Green) / 255.0f;
        *apValue3 = Channels.Blue == 0 ? 0.0f : static_cast<float>(Channels.Blue) / 255.0f;
    }
    void SetRGBAFloat(float r, float g, float b, float a) {
        Channels.Red = static_cast<__int64>(r * 255.0f);
        Channels.Green = static_cast<__int64>(g * 255.0f);
        Channels.Blue = static_cast<__int64>(b * 255.0f);
        Channels.Alpha = static_cast<__int64>(a * 255.0f);
    }
    void GetRGBAFloat(float *apValue) const { GetRGBAFloat(apValue, &apValue[1], &apValue[2], &apValue[3]); }
    void GetRGBAFloat(float *apValue, float *apValue2, float *apValue3, float *apValue4) const {
        *apValue = Channels.Red == 0 ? 0 : static_cast<float>(Channels.Red) / 255.0f;
        *apValue2 = Channels.Green == 0 ? 0 : static_cast<float>(Channels.Green) / 255.0f;
        *apValue3 = Channels.Blue == 0 ? 0 : static_cast<float>(Channels.Blue) / 255.0f;
        *apValue4 = Channels.Alpha == 0 ? 0.0f : static_cast<float>(Channels.Alpha) / 255.0f;
    }
    void SetAlphaFloat(float a) { Channels.Alpha = static_cast<__int64>(a * 255.0f); }
    void GetAlphaFloat(float *apValue) const { *apValue = Channels.Alpha == 0 ? 0.0f : static_cast<float>(Channels.Alpha) / 255.0f; }
    unsigned char GetAlpha() const { return Channels.Alpha; }
    unsigned char GetRed() const { return Channels.Red; }
    unsigned char GetGreen() const { return Channels.Green; }
    unsigned char GetBlue() const { return Channels.Blue; }
    void SetAlpha(unsigned char a) { Channels.Alpha = a; }
    void SetRed(unsigned char r) { Channels.Red = r; }
    void SetGreen(unsigned char g) { Channels.Green = g; }
    void SetBlue(unsigned char b) { Channels.Blue = b; }
    unsigned char GetGray() const;
    void SetGray(unsigned char);
    static unsigned char XOrCh(unsigned int, unsigned int);
    Scaleform::Render::Color & XOr(Scaleform::Render::Color);
    static Scaleform::Render::Color XOr(Scaleform::Render::Color, Scaleform::Render::Color);
    Scaleform::Render::Color & XOrRGB(Scaleform::Render::Color);
    static Scaleform::Render::Color XOrRGB(Scaleform::Render::Color, Scaleform::Render::Color);
    static unsigned char OrCh(unsigned int, unsigned int);
    Scaleform::Render::Color & Or(Scaleform::Render::Color);
    static Scaleform::Render::Color Or(Scaleform::Render::Color, Scaleform::Render::Color);
    Scaleform::Render::Color & OrRGB(Scaleform::Render::Color);
    static Scaleform::Render::Color OrRGB(Scaleform::Render::Color, Scaleform::Render::Color);
    static unsigned char AndCh(unsigned int, unsigned int);
    Scaleform::Render::Color & And(Scaleform::Render::Color);
    static Scaleform::Render::Color And(Scaleform::Render::Color, Scaleform::Render::Color);
    Scaleform::Render::Color & AndRGB(Scaleform::Render::Color);
    static Scaleform::Render::Color AndRGB(Scaleform::Render::Color, Scaleform::Render::Color);
    static unsigned char ModulateCh(unsigned int, unsigned int);
    Scaleform::Render::Color & Modulate(Scaleform::Render::Color);
    static Scaleform::Render::Color Modulate(Scaleform::Render::Color, Scaleform::Render::Color);
    Scaleform::Render::Color & ModulateRGB(Scaleform::Render::Color);
    static Scaleform::Render::Color ModulateRGB(Scaleform::Render::Color, Scaleform::Render::Color);
    static unsigned char ModulateFactorCh(unsigned int, unsigned char);
    Scaleform::Render::Color & ModulateFactor(unsigned char);
    static Scaleform::Render::Color ModulateFactor(Scaleform::Render::Color, unsigned char);
    Scaleform::Render::Color & ModulateFactorRGB(unsigned char);
    static Scaleform::Render::Color ModulateFactorRGB(Scaleform::Render::Color, unsigned char);
    static unsigned char AddCh(unsigned int, unsigned int);
    Scaleform::Render::Color & Add(Scaleform::Render::Color);
    static Scaleform::Render::Color Add(Scaleform::Render::Color, Scaleform::Render::Color);
    Scaleform::Render::Color & AddRGB(Scaleform::Render::Color);
    static Scaleform::Render::Color AddRGB(Scaleform::Render::Color, Scaleform::Render::Color);
    static unsigned char SubtractCh(unsigned int, unsigned int);
    Scaleform::Render::Color & Subtract(Scaleform::Render::Color);
    static Scaleform::Render::Color Subtract(Scaleform::Render::Color, Scaleform::Render::Color);
    Scaleform::Render::Color & SubtractRGB(Scaleform::Render::Color);
    static Scaleform::Render::Color SubtractRGB(Scaleform::Render::Color, Scaleform::Render::Color);
    static unsigned char BlendCh(unsigned int, unsigned int, unsigned char);
    static Scaleform::Render::Color Blend(Scaleform::Render::Color, Scaleform::Render::Color, float);
    Scaleform::Render::Color & Blend(Scaleform::Render::Color, unsigned char);
    static Scaleform::Render::Color Blend(Scaleform::Render::Color, Scaleform::Render::Color, unsigned char);
    Scaleform::Render::Color & BlendRGB(Scaleform::Render::Color, unsigned char);
    static Scaleform::Render::Color BlendRGB(Scaleform::Render::Color, Scaleform::Render::Color, unsigned char);
    static unsigned char InverseCh(unsigned int);
    Scaleform::Render::Color & Inverse();
    static Scaleform::Render::Color Inverse(Scaleform::Render::Color);
    Scaleform::Render::Color & InverseRGB();
    static Scaleform::Render::Color InverseRGB(Scaleform::Render::Color);
    bool operator==(Scaleform::Render::Color aColor) const { return Raw == aColor.Raw; }
    bool operator!=(Scaleform::Render::Color aColor) const { return Raw != aColor.Raw; }
    Scaleform::Render::Color operator~() const;
    const Scaleform::Render::Color &operator=(const Scaleform::Render::Color &arColor) {
        Raw = arColor.Raw;
        return *this;
    }
    const Scaleform::Render::Color & operator^=(Scaleform::Render::Color);
    const Scaleform::Render::Color & operator|=(Scaleform::Render::Color);
    const Scaleform::Render::Color & operator&=(Scaleform::Render::Color);
    const Scaleform::Render::Color & operator+=(Scaleform::Render::Color);
    const Scaleform::Render::Color & operator-=(Scaleform::Render::Color);
    const Scaleform::Render::Color & operator*=(unsigned char);
    const Scaleform::Render::Color & operator*=(Scaleform::Render::Color);
    int DistanceSquared(Scaleform::Render::Color) const;
    unsigned int IIntensity() const;
    float FIntensity() const;
    void SetHSV(float, float, float);
    void SetHSV(int, int, int);
    void GetHSV(float *, float *, float *) const;
    void GetHSV(int *, int *, int *) const;
    void SetHSI(float, float, float);
    void SetHSI(int, int, int);
    void GetHSI(float *, float *, float *) const;
    void GetHSI(int *, int *, int *) const;
    static void ConvertHSIToRGB(double, double, double, double *, double *, double *);
    static void ConvertRGBToHSI(double, double, double, double *, double *, double *);
    union {
        Scaleform::Render::Color::Rgb32 Channels;  // 0x0
        unsigned long Raw;  // 0x0
    };
};

}  // namespace Render

}  // namespace Scaleform
