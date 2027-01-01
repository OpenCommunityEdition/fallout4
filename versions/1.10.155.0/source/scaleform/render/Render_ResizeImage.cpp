#include "scaleform/render/render_resizeimage.local.h"

namespace Scaleform { namespace Render {

void PixelFilterGray8::CopySrcPixel(unsigned char *apValue, const unsigned char *apValue2) {
    *apValue = *apValue2;
}

void PixelFilterRGB24::CopySrcPixel(unsigned char *apValue, const unsigned char *apValue2) {
    *apValue = *apValue2;
    apValue[1] = apValue2[1];
    apValue[2] = apValue2[2];
}

void PixelFilterRGBA32::CopySrcPixel(unsigned char *apValue, const unsigned char *apValue2) {
    *apValue = *apValue2;
    apValue[1] = apValue2[1];
    apValue[2] = apValue2[2];
    apValue[3] = apValue2[3];
}

void PixelFilterRGB24toRGBA32::CopySrcPixel(unsigned char *apValue, const unsigned char *apValue2) {
    *apValue = *apValue2;
    apValue[1] = apValue2[1];
    apValue[2] = apValue2[2];
}

}}  // namespace Scaleform::Render
