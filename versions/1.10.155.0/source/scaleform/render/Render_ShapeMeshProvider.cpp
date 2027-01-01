#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_shapemeshprovider.local.h"

namespace Scaleform { namespace Render {

unsigned int MorphInterpolator::GetFillStyleCount() const {
    return pShapeData->GetFillStyleCount();
}

unsigned int MorphInterpolator::GetStrokeStyleCount() const {
    return pShapeData->GetStrokeStyleCount();
}

void ShapeMeshProvider::perceiveImage9GridLayers() {
    for (unsigned __int64 i = 0; i < DrawLayers.GetSize(); ++i) {
        ShapeMeshProvider::DrawLayerType *pDrawLayerType = &DrawLayers[0];
        if (pDrawLayerType[i].StrokeStyle == 0 && checkI9gLayer(pDrawLayerType[i]))
            pDrawLayerType[i].Image9GridType = I9gNormalSlice;
    }
}

unsigned int ShapeMeshProvider::GetFillCount(unsigned int auiValue, unsigned int auiValue2) const {
    return DrawLayers[auiValue].FillCount;
}

}}  // namespace Scaleform::Render
