#include <string.h>
#include "scaleform/gfx/text/text_stylesheet.h"
#include "scaleform/gfx/text/text_stylesheet.local.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { namespace GFx { namespace Text {

TextStyleParserHandlerBase::TextStyleParserHandlerBase(StyleManager *apStyleManager) : pManager(apStyleManager) {}

StyleManager *TextStyleParserHandlerBase::GetTextStyleManager() const {
    return pManager;
}

const HashUncachedLH<StyleKey, Render::Text::Style *, StyleHashFunc<StyleKey>, 325> &StyleManager::GetStyles() const {
    return Styles;
}

}}}  // namespace Scaleform::GFx::Text

void Scaleform::GFx::Text::StyleManager::ClearStyle(Scaleform::Render::Text::StyleManagerBase::KeyType type, const char *name,
    unsigned __int64 len) {
    String str(name, len == 0xffffffffffffffff ? strlen(name) : len);
    ClearStyle(type, str);
}
