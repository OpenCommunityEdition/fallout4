#include "scaleform/render/render_cacheeffect.h"

namespace Scaleform { namespace Render {

bool MaskEffect::UpdateMatrix(MaskEffectState aeMaskEffectState, const Matrix2x4<float> &arMatrix2x4) {
    BoundsMatrix.SetMatrix2D(arMatrix2x4);
    return aeMaskEffectState != MES;
}

bool BlendModeEffect::UpdateMatrix(const Matrix2x4<float> &arMatrix2x4) {
    BoundsMatrix.SetMatrix2D(arMatrix2x4);
    return true;
}

void BlendModeEffect::UpdateCxform(const Cxform &arCxform) {
    BoundsMatrix.SetCxform(arCxform);
}

void FilterEffect::UpdateCxform(const Cxform &arCxform) {
    BoundsMatrix.SetCxform(arCxform);
}

}}  // namespace Scaleform::Render
