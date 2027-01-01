#pragma once
#include "scaleform/kernel/sf_arrayunsafe.h"

namespace Scaleform { namespace Render { class ImageFilterLut; }}

namespace Scaleform {

namespace Render {

class LinearInterpolator {
public:
    LinearInterpolator(int, int, int);
    void operator++();
    int y() const { return m_y; }
private:
    int Cnt;  // 0x0
    int Lft;  // 0x4
    int Rem;  // 0x8
    int Mod;  // 0xc
    int m_y;  // 0x10
};

enum ImageFilterConstants {
    ImgSubpixelShift = 8,
    ImgSubpixelShift2 = 16,
    ImgSubpixelScale = 256,
    ImgSubpixelMask = 255,
    ImgSubpixelOffset = 128,
    ImgSubpixelInitial = 0x8000,
    ImgFilterShift = 14,
    ImgFilterScale = 0x4000,
    ImgFilterMask = 0x3fff,
    ImgMaxFilterRadius = 8,
};

class ImageFilterLut {
    ImageFilterLut(const Scaleform::Render::ImageFilterLut &);
public:
    ImageFilterLut();
    float GetRadius() const;
    unsigned int GetDiameter() const { return Diameter; }
    int GetStart() const { return Start; }
    const short * GetWeightArray() const { return WeightArray.GetDataPtr(); }
    void Normalize();
private:
    void reallocLut(float);
    const Scaleform::Render::ImageFilterLut & operator=(const Scaleform::Render::ImageFilterLut &);
    float Radius;  // 0x0
    unsigned int Diameter;  // 0x4
    int Start;  // 0x8
    Scaleform::ArrayUnsafe<short, 2> WeightArray;  // 0x10
};

struct ImageFilterBilinear {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterHanning {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterHamming {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterHermite {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterQuadric {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterBicubic {
    ImageFilterBicubic(float, float);
    float GetRadius() const;
    float GetWeight(float) const;
    float B;  // 0x0
    float C;  // 0x4
};

class ImageFilterKaiser {
public:
    ImageFilterKaiser(float);
    float GetRadius() const;
    float GetWeight(float) const;
private:
    float bessel_i0(float) const;
    float a;  // 0x0
    float i0a;  // 0x4
    float epsilon;  // 0x8
};

struct ImageFilterCatrom {
    float GetRadius() const;
    float GetWeight(float) const;
};

class ImageFilterMitchell {
public:
    ImageFilterMitchell(float, float);
    float GetRadius() const;
    float GetWeight(float) const;
private:
    float p0;  // 0x0
    float p2;  // 0x4
    float p3;  // 0x8
    float q0;  // 0xc
    float q1;  // 0x10
    float q2;  // 0x14
    float q3;  // 0x18
};

struct ImageFilterSpline16 {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterSpline36 {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterGaussian {
    float GetRadius() const;
    float GetWeight(float) const;
};

struct ImageFilterBessel {
    float GetRadius() const;
    float GetWeight(float) const;
};

class ImageFilterSinc {
public:
    ImageFilterSinc(float);
    float GetRadius() const;
    float GetWeight(float) const;
private:
    float Radius;  // 0x0
};

class ImageFilterLanczos {
public:
    ImageFilterLanczos(float);
    float GetRadius() const;
    float GetWeight(float) const;
private:
    float Radius;  // 0x0
};

class ImageFilterBlackman {
public:
    ImageFilterBlackman(float);
    float GetRadius() const;
    float GetWeight(float) const;
private:
    float Radius;  // 0x0
};

enum ResizeImageType {
    ResizeNone,
    ResizeRgbToRgb,
    ResizeRgbaToRgba,
    ResizeRgbToRgba,
    ResizeGray,
};

}  // namespace Render

}  // namespace Scaleform
