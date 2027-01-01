#pragma once

class NiColor;
class NiColorA;
class NiStream;

class NiColor {
public:
    NiColor(float fR, float fG, float fB);
    bool operator==(const NiColor & c) const;
    bool operator!=(const NiColor & c) const;
    NiColor operator+(const NiColor & c) const;
    NiColor operator-() const;
    NiColor operator-(const NiColor & c) const;
    NiColor operator*(const NiColor & fScalar) const;
    NiColor operator*(float fScalar) const;
    NiColor operator/(const NiColor & fScalar) const;
    NiColor operator/(float fScalar) const;
    NiColor Linearize() const;
    NiColor ApplyGamma() const;
    bool CloseEnough(const NiColor & aOther, float afDelta) const;
    void ExtractRGB(unsigned char auiR, unsigned char auiG, unsigned char auiB);
    void ExtractRGB(unsigned int auiValue);
    void GetRGB(unsigned int * auiOut) const;
    void ExtractFlashRGB(unsigned int);
    unsigned int GetFlashRGB() const;
    NiColor & operator+=(const NiColor & c);
    NiColor & operator-=(const NiColor &);
    NiColor & operator*=(const NiColor & fScalar);
    NiColor & operator*=(float fScalar);
    NiColor & operator/=(const NiColor & fScalar);
    NiColor & operator/=(float fScalar);
    void Clamp();
    void Scale();
    static void LoadBinary(NiStream & stream, NiColor * pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream & stream);
    static void SaveBinary(NiStream & stream, NiColor * pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream & stream);
    float Luminance();
    const float * QFloatPtr() const;
    static const NiColor WHITE;
    static const NiColor BLACK;
    static const NiColor GREY;
    static const NiColor RED;
    static const NiColor GREEN;
    static const NiColor BLUE;
    static const NiColor YELLOW;
    static const NiColor PURPLE;
    static const NiColor CYAN;
    float r;  // 0x0
    float g;  // 0x4
    float b;  // 0x8
};

class NiColorA {
public:
    NiColorA(const NiColorA & arColor, float afAlpha);
    NiColorA(const NiColor & arColor, float afAlpha);
    NiColorA(const NiColor & arColor);
    NiColorA(float fR, float fG, float fB, float fA);
    void Set(float ar, float ag, float ab, float aa);
    bool operator==(const NiColorA & c) const;
    bool operator!=(const NiColorA & c) const;
    NiColorA operator+(const NiColorA & c) const;
    NiColorA operator-() const;
    NiColorA operator-(const NiColorA & c) const;
    NiColorA operator*(const NiColorA & fScalar) const;
    NiColorA operator*(float fScalar) const;
    NiColorA operator/(const NiColorA & fScalar) const;
    NiColorA operator/(float fScalar) const;
    NiColorA Linearize() const;
    NiColorA ApplyGamma() const;
    bool CloseEnough(const NiColorA & aOther, float afDelta) const;
    void ExtractRGB(unsigned char auiR, unsigned char auiG, unsigned char auiB, unsigned char auiA);
    void ExtractRGB(unsigned int auiValue);
    void GetRGBA(unsigned int * auiOut, float afAlpha) const;
    void GetRGBA(unsigned int * auiOut) const;
    NiColorA & operator+=(const NiColorA & c);
    NiColorA & operator-=(const NiColorA &);
    NiColorA & operator*=(const NiColorA & c);
    NiColorA & operator*=(float c);
    NiColorA & operator/=(const NiColorA & fScalar);
    NiColorA & operator/=(float fScalar);
    void Clamp();
    void Scale();
    static void LoadBinary(NiStream & stream, NiColorA * pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream & stream);
    static void SaveBinary(NiStream & stream, NiColorA * pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream & stream);
    float Luminance();
    const float * QFloatPtr() const;
    static const NiColorA WHITE;
    static const NiColorA BLACK;
    static const NiColorA GREY;
    static const NiColorA RED;
    static const NiColorA GREEN;
    static const NiColorA BLUE;
    static const NiColorA YELLOW;
    static const NiColorA PURPLE;
    static const NiColorA CYAN;
    float r;  // 0x0
    float g;  // 0x4
    float b;  // 0x8
    float a;  // 0xc
};
