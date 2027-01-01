#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_glyphqueue.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_textmeshprovider.h"
#include "scaleform/render/render_textmeshprovider.local.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render {

void ImageGlyphVertex::Set(float afValue, float afValue2, float afValue3, float afValue4) {
    x = afValue;
    y = afValue2;
    v = afValue4;
    u = afValue3;
}

void VectorGlyphShape::OnEvict(MeshBase *apMeshBase) {}

Rect<float> VectorGlyphShape::GetIdentityBounds() const {
    return Bounds;
}

Rect<float> VectorGlyphShape::GetBounds(const Matrix2x4<float> &arMatrix2x4) const {
    return Bounds;
}

Rect<float> VectorGlyphShape::GetCorrectBounds(const Matrix2x4<float> &arMatrix2x4, float afValue, StrokeGenerator *apStrokeGenerator,
                                               const ToleranceParams *apToleranceParams) const {
    return Bounds;
}

bool VectorGlyphShape::HitTestShape(const Matrix2x4<float> &arMatrix2x4, float afValue, float afValue2, float afValue3,
                                    StrokeGenerator *apStrokeGenerator, const ToleranceParams *apToleranceParams) const {
    return false;
}

unsigned int VectorGlyphShape::GetLayerCount() const {
    return 1;
}

unsigned int VectorGlyphShape::GetFillCount(unsigned int auiValue, unsigned int auiValue2) const {
    return 1;
}

void VectorGlyphShape::GetFillMatrix(MeshBase *apMeshBase, Matrix2x4<float> *apMatrix2x4, unsigned int auiValue, unsigned int auiValue2,
                                     unsigned int auiValue3) {
    apMatrix2x4->M[0][0] = 1.0f;
    apMatrix2x4->M[0][1] = 0.0f;
    apMatrix2x4->M[1][1] = 1.0f;
    apMatrix2x4->M[1][2] = 0.0f;
    apMatrix2x4->M[0][2] = 0.0f;
    apMatrix2x4->M[0][3] = 0.0f;
    apMatrix2x4->M[1][0] = 0.0f;
    apMatrix2x4->M[1][3] = 0.0f;
}

void TextMeshProvider::OnEvictSlots() {
    Clear();
}

void TextMeshProvider::PinSlots() {
    for (unsigned __int64 i = 0; i < Notifiers.GetSize(); ++i)
        GlyphQueue::PinSlot(Notifiers[i]->pSlot);
}

CornerVertex::CornerVertex(float afValue, float afValue2) : x(afValue), y(afValue2) {}

bool TextMeshProvider::CmpEntries::operator()(const TmpTextMeshEntry &arTmpTextMeshEntry,
                                            const TmpTextMeshEntry &arTmpTextMeshEntry2) const {
    if (arTmpTextMeshEntry.LayerType != arTmpTextMeshEntry2.LayerType)
        return arTmpTextMeshEntry.LayerType < arTmpTextMeshEntry2.LayerType;
    if (arTmpTextMeshEntry.pFill != arTmpTextMeshEntry2.pFill)
        return arTmpTextMeshEntry.pFill < arTmpTextMeshEntry2.pFill;
    return arTmpTextMeshEntry.EntryIdx < arTmpTextMeshEntry2.EntryIdx;
}

}}  // namespace Scaleform::Render
