#include "scaleform/gfx/text/text_stylesheet.local.h"

namespace Scaleform { namespace GFx { namespace Text {

TextStyleParserHandlerBase::TextStyleParserHandlerBase(StyleManager *apStyleManager) : pManager(apStyleManager) {}

StyleManager *TextStyleParserHandlerBase::GetTextStyleManager() const {
    return pManager;
}

}}}  // namespace Scaleform::GFx::Text
