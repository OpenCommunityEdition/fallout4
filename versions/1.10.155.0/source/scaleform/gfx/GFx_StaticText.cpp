#include "scaleform/gfx/gfx_statictext.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_highlight.h"

float Scaleform::GFx::StaticTextRecord::GetCumulativeAdvance() const {
    unsigned __int64 count = Glyphs.GetSize();
    float sum = 0.0f;
    if (count) {
        const GlyphEntry *ptr = Glyphs.GetDataPtr();
        do {
            sum += ptr->GlyphAdvance;
            ++ptr;
        } while (--count);
    }
    return sum;
}

namespace Scaleform { namespace GFx {

bool StaticTextDef::DefPointTestLocal(const Render::Point<float> &arPoint, bool abValue,
                                      const DisplayObjectBase *apDisplayObjectBase) const {
    return TextRect.x2 >= arPoint.x && arPoint.x >= TextRect.x1 && TextRect.y2 >= arPoint.y && arPoint.y >= TextRect.y1;
}

const Render::Matrix2x4<float> &StaticTextCharacter::GetMatrix() const {
    return OrigMatrix;
}

}}  // namespace Scaleform::GFx

unsigned __int64 Scaleform::GFx::StaticTextSnapshotData::GetCharCount() const {
    unsigned __int64 total = 0;
    for (unsigned __int64 i = 0; i < StaticTextCharRefs.GetSize(); ++i)
        total += StaticTextCharRefs.GetDataPtr()[i].CharCount;
    return total;
}

bool Scaleform::GFx::StaticTextSnapshotData::IsSelected(unsigned __int64 start, unsigned __int64 end) const {
    String text;
    unsigned __int64 index = 0;
    for (unsigned __int64 i = 0; i < StaticTextCharRefs.GetSize(); ++i) {
        StaticTextCharacter::HighlightDesc *phighlighter = (*StaticTextCharRefs.GetDataPtr()[i].pChar).pHighlight;
        if (phighlighter) {
            if ((start >= index && start < index + StaticTextCharRefs.GetDataPtr()[i].CharCount) || (index >= start && index < end)) {
                if (phighlighter->GetManager().IsAnyCharSelected(start - index, end - index))
                    return true;
            }
            index += StaticTextCharRefs.GetDataPtr()[i].CharCount;
        }
    }
    return false;
}

namespace Scaleform { namespace GFx {

void StaticTextSnapshotData::SetSelectColor(const Render::Color &arColor) {
    SelectColor.Raw = arColor.Raw;
    for (unsigned __int64 i = 0; i < StaticTextCharRefs.GetSize(); ++i) {
        if (StaticTextCharRefs[i].pChar->pHighlight)
            StaticTextCharRefs[i].pChar->pHighlight->GetManager().SetSelectColor(SelectColor);
    }
}

}}  // namespace Scaleform::GFx
