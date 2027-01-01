#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_profiler.h"
#include "scaleform/src/render/render_profiler.h"

namespace Scaleform { namespace Render {

bool ProfileModifierOverdraw::IsCxformChanged(DrawModeType aeDrawModeType) const {
    return true;
}

Cxform ProfileModifierOverdraw::GetCxform(DrawModeType aeDrawModeType, const Cxform &arCxform) const {
    return DrawModeCx[aeDrawModeType];
}

bool ProfileModifierBatch::IsCxformChanged(DrawModeType aeDrawModeType) const {
    return true;
}

void ProfileModifierBatch::SetBatch(DrawModeType aeDrawModeType, HAL *apHAL, Primitive *apPrimitive, unsigned int auiValue) {
    setBatchHelper(aeDrawModeType, apPrimitive, auiValue);
}

void ProfileModifierBatch::SetBatch(DrawModeType aeDrawModeType, HAL *apHAL, ComplexMesh *apComplexMesh, unsigned int auiValue) {
    setBatchHelper(aeDrawModeType, apComplexMesh, auiValue);
}

bool ProfileModifierBatch::ShouldDrawMaskVisible() const {
    return HighlightBatch == SceneBatchCount;
}

void ProfileModifierBatch::BeginScene() {
    SceneBatchCount = 0;
}

bool ProfileModifierBlending::IsCxformChanged(DrawModeType aeDrawModeType) const {
    return true;
}

bool ProfileModifierTDensity::IsCxformChanged(DrawModeType aeDrawModeType) const {
    return true;
}

void ProfileModifierTDensity::SetBatch(DrawModeType aeDrawModeType, HAL *apHAL, Primitive *apPrimitive, unsigned int auiValue) {
    if (apPrimitive && apPrimitive->pFill)
        setUniforms(apHAL, apPrimitive->pFill);
}

void ProfileModifierTDensity::SetBatch(DrawModeType aeDrawModeType, HAL *apHAL, ComplexMesh *apComplexMesh, unsigned int auiValue) {
    if (apComplexMesh && apComplexMesh->GetFillRecordCount() >= auiValue)
        setUniforms(apHAL, apComplexMesh->GetFillRecords()[auiValue].pFill);
}

void ProfileViews::SetProfileFlag(unsigned int auiValue, bool abValue) {
    if (abValue)
        NextProfileFlags |= auiValue;
    else
        NextProfileFlags &= ~auiValue;
}

void ProfileViews::BeginScene(HAL *apHAL) {
    ProfileMode = NextProfileMode;
    ProfileFlags = NextProfileFlags;
    PMBatch.SetHighlightedBatch(HighlightBatch);
    GetCurrentProfileModifier().BeginScene();
}

}}  // namespace Scaleform::Render
