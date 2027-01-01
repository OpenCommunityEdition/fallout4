#include "scaleform/gfx/text/text_stylesheet.h"
#include "scaleform/gfx/text/text_stylesheet.local.h"

namespace Scaleform { namespace GFx { namespace Text {

TextStyleParserHandlerBase::TextStyleParserHandlerBase(StyleManager *apStyleManager) : pManager(apStyleManager) {}

StyleManager *TextStyleParserHandlerBase::GetTextStyleManager() const {
    return pManager;
}

const HashUncachedLH<StyleKey, Render::Text::Style *, StyleHashFunc<StyleKey>, 325> &StyleManager::GetStyles() const {
    return Styles;
}

}}}  // namespace Scaleform::GFx::Text
