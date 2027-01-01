#pragma once
#include <math.h>

class NiStream;

class NiColor {
public:
#ifdef BETAVERSION
    char *GetViewerString(const char *pPrefix) const;
#endif
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    bool operator==(const NiColor &c) const { return r == c.r && g == c.g && b == c.b; }
    bool operator!=(const NiColor &c) const { return !(*this == c); }

    NiColor operator+(const NiColor &c) const {
        NiColor kResult = *this;
        kResult += c;
        return kResult;
    }
    NiColor operator-() const { return NiColor(-r, -g, -b); }
    NiColor operator-(const NiColor &c) const {
        NiColor kResult = *this;
        kResult -= c;
        return kResult;
    }
    NiColor operator*(const NiColor &fScalar) const {
        NiColor kResult = *this;
        kResult *= fScalar;
        return kResult;
    }
    NiColor operator*(float fScalar) const {
        NiColor kResult = *this;
        kResult *= fScalar;
        return kResult;
    }
    NiColor operator/(const NiColor &fScalar) const {
        NiColor kResult = *this;
        kResult /= fScalar;
        return kResult;
    }
    NiColor operator/(float fScalar) const {
        NiColor kResult = *this;
        kResult /= fScalar;
        return kResult;
    }

    NiColor Linearize() const {
        float fPowf = powf(r, 2.2f);
        float fPowf2 = powf(g, 2.2f);
        return NiColor(fPowf, fPowf2, powf(b, 2.2f));
    }
    NiColor ApplyGamma() const;

    bool CloseEnough(const NiColor &aOther, float afDelta) const {
        return fabs(r - aOther.r) < afDelta && fabs(g - aOther.g) < afDelta && fabs(b - aOther.b) < afDelta;
    }

    void ExtractRGB(unsigned char auiR, unsigned char auiG, unsigned char auiB) {
        r = auiR / 255.0f;
        g = auiG / 255.0f;
        b = auiB / 255.0f;
    }

    // From 0xBBGGRR.
    void ExtractRGB(unsigned int auiValue) {
        r = (auiValue & 0xff) / 255.0f;
        g = ((auiValue >> 8) & 0xff) / 255.0f;
        b = ((auiValue >> 16) & 0xff) / 255.0f;
    }

    void GetRGB(unsigned int *auiOut) const {
        *auiOut = (unsigned char)(r * 255.0f) | (((unsigned char)(g * 255.0f) | ((unsigned char)(b * 255.0f) << 8)) << 8);
    }

    void ExtractFlashRGB(unsigned int);
    unsigned int GetFlashRGB() const {
        return ((((unsigned char)(r * 255.0f) << 8) | (unsigned char)(g * 255.0f)) << 8) | (unsigned char)(b * 255.0f);
    }

    NiColor &operator+=(const NiColor &c) {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }

    NiColor &operator-=(const NiColor &c) {
        r -= c.r;
        g -= c.g;
        b -= c.b;
        return *this;
    }

    NiColor &operator*=(const NiColor &fScalar) {
        r *= fScalar.r;
        g *= fScalar.g;
        b *= fScalar.b;
        return *this;
    }

    NiColor &operator*=(float fScalar) {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }

    NiColor &operator/=(const NiColor &fScalar) {
        r /= fScalar.r;
        g /= fScalar.g;
        b /= fScalar.b;
        return *this;
    }

    NiColor &operator/=(float fScalar) { return *this *= 1.0f / fScalar; }

    // Limits each channel to 1.
    void Clamp();
    // Divides the color by its largest channel when that is more than 1.
    void Scale();

    static void LoadBinary(NiStream &stream, NiColor *pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream &stream);
    static void SaveBinary(NiStream &stream, NiColor *pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream &stream);

    float Luminance();
    const float *QFloatPtr() const { return &r; }

    static const NiColor WHITE;
    static const NiColor BLACK;
    static const NiColor GREY;
    static const NiColor RED;
    static const NiColor GREEN;
    static const NiColor BLUE;
    static const NiColor YELLOW;
    static const NiColor PURPLE;
    static const NiColor CYAN;

    float r;
    float g;
    float b;
};

class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    NiColorA(const NiColorA &arColor, float afAlpha) : r(arColor.r), g(arColor.g), b(arColor.b), a(afAlpha) {}
    NiColorA(const NiColor &arColor, float afAlpha) : r(arColor.r), g(arColor.g), b(arColor.b), a(afAlpha) {}
    NiColorA(const NiColor &arColor) : r(arColor.r), g(arColor.g), b(arColor.b), a(1.0f) {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    void Set(float ar, float ag, float ab, float aa) {
        r = ar;
        g = ag;
        b = ab;
        a = aa;
    }

    NiColorA &operator=(float fValue) {
        r = fValue;
        g = fValue;
        b = fValue;
        a = fValue;
        return *this;
    }

    // The color gets no alpha here, unlike in the constructor.
    NiColorA &operator=(const NiColor &arColor) {
        r = arColor.r;
        g = arColor.g;
        b = arColor.b;
        a = 0.0f;
        return *this;
    }

    bool operator==(const NiColorA &c) const { return r == c.r && g == c.g && b == c.b && a == c.a; }
    bool operator!=(const NiColorA &c) const { return !(*this == c); }

    NiColorA operator+(const NiColorA &c) const {
        NiColorA kResult = *this;
        kResult += c;
        return kResult;
    }
    NiColorA operator-() const { return NiColorA(-r, -g, -b, -a); }
    NiColorA operator-(const NiColorA &c) const {
        NiColorA kResult = *this;
        kResult -= c;
        return kResult;
    }
    NiColorA operator*(const NiColorA &fScalar) const {
        NiColorA kResult = *this;
        kResult *= fScalar;
        return kResult;
    }
    NiColorA operator*(float fScalar) const {
        NiColorA kResult = *this;
        kResult *= fScalar;
        return kResult;
    }
    NiColorA operator/(const NiColorA &fScalar) const {
        NiColorA kResult = *this;
        kResult /= fScalar;
        return kResult;
    }
    NiColorA operator/(float fScalar) const {
        NiColorA kResult = *this;
        kResult /= fScalar;
        return kResult;
    }

    NiColorA Linearize() const {
        float fPowf = powf(r, 2.2f);
        float fPowf2 = powf(g, 2.2f);
        return NiColorA(fPowf, fPowf2, powf(b, 2.2f), a);
    }
    NiColorA ApplyGamma() const;

    bool CloseEnough(const NiColorA &aOther, float afDelta) const {
        return fabs(r - aOther.r) < afDelta && fabs(g - aOther.g) < afDelta && fabs(b - aOther.b) < afDelta &&
               fabs(a - aOther.a) < afDelta;
    }

    void ExtractRGB(unsigned char auiR, unsigned char auiG, unsigned char auiB, unsigned char auiA) {
        r = auiR / 255.0f;
        g = auiG / 255.0f;
        b = auiB / 255.0f;
        a = auiA / 255.0f;
    }

    // From 0xAABBGGRR.
    void ExtractRGB(unsigned int auiValue) {
        r = (auiValue & 0xff) / 255.0f;
        g = ((auiValue >> 8) & 0xff) / 255.0f;
        b = ((auiValue >> 16) & 0xff) / 255.0f;
        a = ((auiValue >> 24) & 0xff) / 255.0f;
    }

    void GetRGBA(unsigned int *auiOut, float afAlpha) const {
        *auiOut = (unsigned char)(r * 255.0f) |
                  (((unsigned char)(g * 255.0f) | (((unsigned char)(b * 255.0f) | ((unsigned int)(afAlpha * 255.0f) << 8)) << 8)) << 8);
    }

    void GetRGBA(unsigned int *auiOut) const {
        *auiOut = (unsigned char)(r * 255.0f) |
                  (((unsigned char)(g * 255.0f) | (((unsigned char)(b * 255.0f) | ((unsigned int)(a * 255.0f) << 8)) << 8)) << 8);
    }

    NiColorA &operator+=(const NiColorA &c) {
        r += c.r;
        g += c.g;
        b += c.b;
        a += c.a;
        return *this;
    }

    NiColorA &operator-=(const NiColorA &c) {
        r -= c.r;
        g -= c.g;
        b -= c.b;
        a -= c.a;
        return *this;
    }

    NiColorA &operator*=(const NiColorA &c) {
        r *= c.r;
        g *= c.g;
        b *= c.b;
        a *= c.a;
        return *this;
    }

    NiColorA &operator*=(float c) {
        r *= c;
        g *= c;
        b *= c;
        a *= c;
        return *this;
    }

    NiColorA &operator/=(const NiColorA &fScalar) {
        r /= fScalar.r;
        g /= fScalar.g;
        b /= fScalar.b;
        a /= fScalar.a;
        return *this;
    }

    NiColorA &operator/=(float fScalar) { return *this *= 1.0f / fScalar; }

    // Limits each channel to 1.
    void Clamp();
    // Divides the color by its largest channel when that is more than 1.
    void Scale();

    static void LoadBinary(NiStream &stream, NiColorA *pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream &stream);
    static void SaveBinary(NiStream &stream, NiColorA *pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream &stream);

    float Luminance();
    const float *QFloatPtr() const { return &r; }

    static const NiColorA WHITE;
    static const NiColorA BLACK;
    static const NiColorA GREY;
    static const NiColorA RED;
    static const NiColorA GREEN;
    static const NiColorA BLUE;
    static const NiColorA YELLOW;
    static const NiColorA PURPLE;
    static const NiColorA CYAN;

    float r;
    float g;
    float b;
    float a;
#ifdef BETAVERSION
public:
    char *GetViewerString(const char *pPrefix) const;
#endif
};

inline NiColor operator*(float fScalar, const NiColor &c) { return c * fScalar; }
inline NiColorA operator*(float fScalar, const NiColorA &c) { return c * fScalar; }
