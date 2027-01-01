#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_filterparams.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_filterdesc.h"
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

void LoadTextFieldParamFromTextFilter(TextFieldParam &arTextFieldParam, const TextFilter &arTextFilter) {
    arTextFieldParam.TextParam.BlurX = static_cast<unsigned short>(static_cast<__int64>(arTextFilter.BlurX * 16.0f + 0.5f));
    arTextFieldParam.TextParam.BlurY = static_cast<unsigned short>(static_cast<__int64>(arTextFilter.BlurY * 16.0f + 0.5f));
    arTextFieldParam.TextParam.Flags = 128;
    arTextFieldParam.TextParam.BlurStrength = static_cast<unsigned short>(static_cast<__int64>(arTextFilter.BlurStrength * 16.0f + 0.5f));
    if ((arTextFilter.ShadowFlags & 1) == 0) {
        arTextFieldParam.ShadowParam.Flags = arTextFilter.ShadowFlags & 0xFFFE;
        arTextFieldParam.ShadowParam.BlurX =
            static_cast<unsigned short>(static_cast<__int64>(arTextFilter.ShadowParams.BlurX * 16.0f + 0.5f));
        arTextFieldParam.ShadowParam.BlurY =
            static_cast<unsigned short>(static_cast<__int64>(arTextFilter.ShadowParams.BlurX * 16.0f + 0.5f));
        arTextFieldParam.ShadowParam.BlurStrength =
            static_cast<unsigned short>(static_cast<__int64>(arTextFilter.ShadowParams.Strength * 16.0f + 0.5f));
        arTextFieldParam.ShadowColor = arTextFilter.ShadowParams.Colors[0].Raw;
        arTextFieldParam.ShadowOffsetX = arTextFilter.ShadowParams.Offset.x;
        arTextFieldParam.ShadowOffsetY = arTextFilter.ShadowParams.Offset.y;
    }
}

}}}  // namespace Scaleform::Render::Text
