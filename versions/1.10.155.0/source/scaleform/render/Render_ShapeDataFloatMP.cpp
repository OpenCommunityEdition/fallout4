#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapedatafloat.h"
#include "scaleform/render/render_shapedatafloatmp.h"

namespace Scaleform { namespace Render {

void ShapeDataFloatMP::CountLayers() {
    pData->EndShape();
    AttachShape(pData, 0);
}

}}  // namespace Scaleform::Render
