#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacemanager.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }

const NiPointer<BSTriShape> &ImageSpaceManager::SelectScreenShape(ImageSpaceEffect *apEffect) const {
    if (bEnablePartialRender)
        return spPartialScreenTriShape;
    if (apEffect->UseDynamicResolution() && BSGraphics::gRenderTargetManager.GetUseDynamicResolutionViewportAsDefaultViewport())
        return spDynamicScreenTriShape;
    return spScreenTriShape;
}
