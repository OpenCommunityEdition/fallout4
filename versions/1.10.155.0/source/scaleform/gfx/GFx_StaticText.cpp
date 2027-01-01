#include "scaleform/gfx/gfx_statictext.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace GFx {

bool StaticTextDef::DefPointTestLocal(const Render::Point<float> &arPoint, bool abValue,
                                      const DisplayObjectBase *apDisplayObjectBase) const {
    return TextRect.x2 >= arPoint.x && arPoint.x >= TextRect.x1 && TextRect.y2 >= arPoint.y && arPoint.y >= TextRect.y1;
}

const Render::Matrix2x4<float> &StaticTextCharacter::GetMatrix() const {
    return OrigMatrix;
}

void StaticTextSnapshotData::SetSelectColor(const Render::Color &arColor) {
    SelectColor.Raw = arColor.Raw;
    for (unsigned __int64 i = 0; i < StaticTextCharRefs.GetSize(); ++i) {
        if (StaticTextCharRefs[i].pChar->pHighlight)
            StaticTextCharRefs[i].pChar->pHighlight->GetManager().SetSelectColor(SelectColor);
    }
}

}}  // namespace Scaleform::GFx
