#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_range.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { namespace Render { namespace Text {

Paragraph::TextBuffer::~TextBuffer() {}

void Paragraph::TextBuffer::Free(Allocator *apAllocator) {
    Memory::pGlobalHeap->Free(pText);
    pText = 0;
    Allocated = 0;
    Size = 0;
}

const wchar_t *Paragraph::TextBuffer::GetCharPtrAt(unsigned __int64 aiValue) const {
    if (pText && aiValue < Size)
        return &pText[aiValue];
    return 0;
}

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

void Paragraph::TextBuffer::AppendTrailingNull(Allocator *apAllocator) {
    if (Size != 0 && Size < Allocated) {
        pText[Size] = 0;
        ++Size;
    } else {
        wchar_t *pCreatePosition = CreatePosition(apAllocator, Size, 1);
        if (pCreatePosition)
            *pCreatePosition = 0;
    }
}

unsigned __int64 Paragraph::TextBuffer::GetLength() const {
    if (static_cast<int>(static_cast<unsigned int>(Size)) > 0 && pText[static_cast<int>(static_cast<unsigned int>(Size)) + -1] == 0)
        return Size - 1;
    return Size;
}

Paragraph::FormatRunIterator Paragraph::GetIteratorAt(unsigned __int64 aiValue) const {
    return Paragraph::FormatRunIterator(FormatInfo, Text, aiValue);
}

wchar_t *Paragraph::CreatePosition(Allocator *apAllocator, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    if (aiValue2 == 0)
        return 0;
    wchar_t *pCreatePosition = Text.CreatePosition(apAllocator, aiValue, aiValue2);
    FormatInfo.ExpandRange(aiValue, aiValue2);
    ++ModCounter;
    return pCreatePosition;
}

void Paragraph::Shrink(unsigned __int64 aiValue) {
    Remove(Text.GetSize() - (aiValue < Text.GetSize() ? aiValue : Text.GetSize()), Text.GetSize());
}

Paragraph::FormatRunIterator::FormatRunIterator(const Paragraph::FormatRunIterator &arFormatRunIterator) :
                                                pFormatInfo(arFormatRunIterator.pFormatInfo),
                                                FormatIterator(arFormatRunIterator.FormatIterator), pText(arFormatRunIterator.pText),
                                                CurTextIndex(arFormatRunIterator.CurTextIndex) {}

Paragraph::FormatRunIterator &Paragraph::FormatRunIterator::operator=(const Paragraph::FormatRunIterator &arFormatRunIterator) {
    FormatIterator = arFormatRunIterator.FormatIterator;
    pFormatInfo = arFormatRunIterator.pFormatInfo;
    pText = arFormatRunIterator.pText;
    CurTextIndex = arFormatRunIterator.CurTextIndex;
    return *this;
}

const wchar_t *Paragraph::CharactersIterator::GetRemainingTextPtr(unsigned __int64 *apValue) const {
    if (pText && CurTextIndex < pText->GetSize()) {
        if (apValue)
            *apValue = pText->GetSize() - CurTextIndex;
        return &pText->ToWStr()[CurTextIndex];
    }
    *apValue = 0;
    return 0;
}

unsigned __int64 StyledText::AppendString(const char *apString, unsigned __int64 aiValue, StyledText::NewLinePolicy aeNewLinePolicy) {
    return AppendString(apString, aiValue, aeNewLinePolicy, pDefaultTextFormat, pDefaultParagraphFormat);
}

unsigned __int64 StyledText::AppendString(const wchar_t *apValue, unsigned __int64 aiValue, StyledText::NewLinePolicy aeNewLinePolicy) {
    return AppendString(apValue, aiValue, aeNewLinePolicy, pDefaultTextFormat, pDefaultParagraphFormat);
}

void StyledText::SetText(const char *apString, unsigned __int64 aiValue) {
    Clear();
    AppendString(apString, aiValue, NLP_ReplaceCRLF, pDefaultTextFormat, pDefaultParagraphFormat);
}

void StyledText::SetText(const wchar_t *apValue, unsigned __int64 aiValue) {
    Clear();
    AppendString(apValue, aiValue, NLP_ReplaceCRLF, pDefaultTextFormat, pDefaultParagraphFormat);
}

String StyledText::GetHtml() const {
    StringBuffer kStringBuffer(Memory::pGlobalHeap);
    return String(GetHtml(&kStringBuffer));
}

wchar_t *StyledText::CreatePosition(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return 0;
}

unsigned __int64 StyledText::InsertString(const wchar_t *apValue, unsigned __int64 aiValue, unsigned __int64 aiValue2,
                                          StyledText::NewLinePolicy aeNewLinePolicy) {
    return InsertString(apValue, aiValue, aiValue2, aeNewLinePolicy, pDefaultTextFormat, pDefaultParagraphFormat);
}

void StyledText::OnTextRemoving(unsigned __int64 aiValue, unsigned __int64 aiValue2) {}

void StyledText::OnParagraphRemoving(const Paragraph &arParagraph) {}

}}}  // namespace Scaleform::Render::Text
