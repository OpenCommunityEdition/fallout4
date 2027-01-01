#include "scaleform/render/render_glyphcache.local.h"

namespace Scaleform { namespace Render {

ImgBlurWrapperX::ImgBlurWrapperX(unsigned char *apValue, unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4, unsigned int auiValue5) : Img(apValue), Pitch(auiValue), Sx(auiValue2), Sy(auiValue3), W(auiValue4), H(auiValue5) {}

ImgBlurWrapperY::ImgBlurWrapperY(unsigned char *apValue, unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4, unsigned int auiValue5) : Img(apValue), Pitch(auiValue), Sx(auiValue2), Sy(auiValue3), W(auiValue4), H(auiValue5) {}

}}  // namespace Scaleform::Render
