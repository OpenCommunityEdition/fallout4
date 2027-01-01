#pragma once

namespace Scaleform { namespace Render { class ImgBlurWrapperX; class ImgBlurWrapperY; }}

namespace Scaleform {

namespace Render {

class ImgBlurWrapperX {
    ImgBlurWrapperX(const Scaleform::Render::ImgBlurWrapperX &);
public:
    ImgBlurWrapperX(unsigned char *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int GetWidth() const;
    unsigned int GetHeight() const;
    unsigned char GetPixel(unsigned int, unsigned int) const;
    void CopySpanTo(unsigned int, unsigned int, unsigned int, const unsigned char *);
private:
    const Scaleform::Render::ImgBlurWrapperX & operator=(const Scaleform::Render::ImgBlurWrapperX &);
    unsigned char * Img;  // 0x0
    unsigned int Pitch;  // 0x8
    unsigned int Sx;  // 0xc
    unsigned int Sy;  // 0x10
    unsigned int W;  // 0x14
    unsigned int H;  // 0x18
};

class ImgBlurWrapperY {
    ImgBlurWrapperY(const Scaleform::Render::ImgBlurWrapperY &);
public:
    ImgBlurWrapperY(unsigned char *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int GetWidth() const;
    unsigned int GetHeight() const;
    unsigned char GetPixel(unsigned int, unsigned int) const;
    void CopySpanTo(unsigned int, unsigned int, unsigned int, const unsigned char *);
private:
    const Scaleform::Render::ImgBlurWrapperY & operator=(const Scaleform::Render::ImgBlurWrapperY &);
    unsigned char * Img;  // 0x0
    unsigned int Pitch;  // 0x8
    unsigned int Sx;  // 0xc
    unsigned int Sy;  // 0x10
    unsigned int W;  // 0x14
    unsigned int H;  // 0x18
};

}  // namespace Render

}  // namespace Scaleform
