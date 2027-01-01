#include "scaleform/gfx/text/text_editorkit.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace GFx { namespace Text {

unsigned __int64 EditorKit::TextPos2GlyphOffset(unsigned __int64 aiValue) {
    if (HasCompositionString() && aiValue > pComposStr->GetPosition())
        return pComposStr->GetLength() + aiValue;
    return aiValue;
}

unsigned __int64 EditorKit::TextPos2GlyphPos(unsigned __int64 aiValue) {
    if (HasCompositionString() && aiValue >= pComposStr->GetPosition())
        return pComposStr->GetLength() + aiValue;
    return aiValue;
}

unsigned __int64 EditorKit::GlyphPos2TextPos(unsigned __int64 aiValue) {
    if (HasCompositionString() && aiValue > pComposStr->GetPosition()) {
        if (aiValue >= pComposStr->GetPosition() + pComposStr->GetLength())
            return aiValue - pComposStr->GetLength();
        return pComposStr->GetPosition();
    }
    return aiValue;
}

const String *EditorKit::GetRestrict() const {
    if (pRestrict.GetPtr())
        return &pRestrict.GetPtr()->RestrictString;
    return 0;
}

void CompositionString::UseStyles(const IMEStyle &arIMEStyle) {
    Styles.Unite(arIMEStyle);
}

}}}  // namespace Scaleform::GFx::Text
