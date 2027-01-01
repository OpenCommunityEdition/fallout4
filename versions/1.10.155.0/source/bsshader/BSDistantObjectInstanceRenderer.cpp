#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "bsshader/bsdistantobjectinstancerenderer.h"

namespace BSGraphics { extern Renderer gRenderer; }

BSGraphics::StructuredBuffer *BSDistantObjectInstanceRenderer::CreateTransformBuffer(BSDistantObjectInstanceDataBlock *apInstanceData) {
    return BSGraphics::gRenderer.CreateStructuredBuffer(32, apInstanceData->QInstanceCount(), true, false, apInstanceData->QInstanceData(),
        false, false);
}
