#include "scaleform/render/render_textmeshprovider.local.h"

namespace Scaleform { namespace Render {

void ImageGlyphVertex::Set(float afValue, float afValue2, float afValue3, float afValue4) {
    x = afValue;
    y = afValue2;
    v = afValue4;
    u = afValue3;
}

CornerVertex::CornerVertex(float afValue, float afValue2) : x(afValue), y(afValue2) {}

}}  // namespace Scaleform::Render
