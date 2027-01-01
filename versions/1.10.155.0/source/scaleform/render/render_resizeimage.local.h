#pragma once

namespace Scaleform {

namespace Render {

struct PixelFilterGray8 {
    static void CopySrcPixel(unsigned char *, const unsigned char *);
    static void Filter(unsigned char *, const unsigned char *, const short *, int, int);
};

struct PixelFilterRGB24 {
    static void CopySrcPixel(unsigned char *, const unsigned char *);
    static void Filter(unsigned char *, const unsigned char *, const short *, int, int);
};

struct PixelFilterRGBA32 {
    static void CopySrcPixel(unsigned char *, const unsigned char *);
    static void Filter(unsigned char *, const unsigned char *, const short *, int, int);
};

struct PixelFilterRGB24toRGBA32 {
    static void CopySrcPixel(unsigned char *, const unsigned char *);
    static void Filter(unsigned char *, const unsigned char *, const short *, int, int);
};

}  // namespace Render

}  // namespace Scaleform
