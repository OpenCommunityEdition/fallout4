#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_primitiveprocessor.h"
#include "scaleform/render/render_queue.h"

namespace Scaleform { namespace Render {

RenderQueueItem::QIPrepareResult Primitive::prepare(void *apBuffer, PrimitivePrepareBuffer *apPrimitivePrepareBuffer,
                                                    PrimitiveEmitBuffer *apPrimitiveEmitBuffer, HAL *apHAL, MeshCache *apMeshCache,
                                                    bool abValue) {
    if (apBuffer != apPrimitivePrepareBuffer->GetItem())
        apPrimitivePrepareBuffer->StartPrimitive(apBuffer, this, apPrimitiveEmitBuffer, apHAL, apMeshCache);
    return apPrimitivePrepareBuffer->ProcessPrimitive(abValue);
}

}}  // namespace Scaleform::Render
