#include "scaleform/gfx/text/text_editorkit.h"

namespace Scaleform { namespace GFx { namespace Text {

void CompositionString::UseStyles(const IMEStyle &arIMEStyle) {
    Styles.Unite(arIMEStyle);
}

}}}  // namespace Scaleform::GFx::Text
