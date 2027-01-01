#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { namespace Render { namespace Text {

__int64 Paragraph::TextBuffer::StrChr(const wchar_t *apValue, unsigned __int64 aiValue, wchar_t aiValue2) {
    for (__int64 i = 0; i < aiValue; ++i) {
        if (apValue[i] == aiValue2)
            return i;
    }
    return -1;
}

unsigned __int64 Paragraph::TextBuffer::StrLen(const wchar_t *apValue) {
    if (*apValue != 0) {
        unsigned __int64 uiValue = 0;
        do {
            ++uiValue;
        } while (apValue[uiValue] != 0);
        return uiValue;
    }
    return 0;
}

void Paragraph::TextBuffer::StripTrailingNull() {
    if (Size != 0 && pText[Size + -1] == 0)
        --Size;
}

wchar_t *StyledText::CreatePosition(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return 0;
}

}}}  // namespace Scaleform::Render::Text
