#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/text/text_linebuffer.h"

namespace Scaleform { namespace Render { namespace Text {

void LineBuffer::TextLineAllocator::FreeLine(LineBuffer::Line *apLine) {
    if (apLine) {
        apLine->Release();
        Memory::pGlobalHeap->Free(apLine);
    }
}

void LineBuffer::GlyphInserter::ResetTo(const LineBuffer::GlyphInserter &arGlyphInserter) {
    if (arGlyphInserter.GlyphIndex < GlyphIndex && GlyphsCount > 0)
        LineBuffer::ReleasePartOfLine(&arGlyphInserter.pGlyphs[arGlyphInserter.GlyphIndex], GlyphIndex - arGlyphInserter.GlyphIndex,
            &arGlyphInserter.pNextFormatData[arGlyphInserter.FormatDataIndex]);
    pGlyphs = arGlyphInserter.pGlyphs;
    pNextFormatData = arGlyphInserter.pNextFormatData;
    GlyphIndex = arGlyphInserter.GlyphIndex;
    GlyphsCount = arGlyphInserter.GlyphsCount;
    FormatDataIndex = arGlyphInserter.FormatDataIndex;
}

LineBuffer::Line *LineBuffer::GetLine(unsigned int auiValue) {
    if (auiValue >= Lines.GetSize())
        return 0;
    LineBuffer::Line *pLine = Lines[auiValue];
    Geom.Flags |= 1;
    return pLine;
}

const LineBuffer::Line *LineBuffer::GetLine(unsigned int auiValue) const {
    if (auiValue >= Lines.GetSize())
        return 0;
    return Lines[auiValue];
}

unsigned int LineBuffer::CalcLineSize(unsigned int auiValue, unsigned int auiValue2, LineBuffer::LineType aeLineType) {
    return (auiValue * 8 + 11 + (aeLineType == Line8 ? 26 : 38) & 0xFFFFFFF8) + static_cast<unsigned __int64>(auiValue2) * 8;
}

void LineBuffer::ResetCache() {}

void LineBuffer::SetHScrollOffset(unsigned int auiValue) {
    Geom.HScrollOffset = auiValue;
}

}}}  // namespace Scaleform::Render::Text
