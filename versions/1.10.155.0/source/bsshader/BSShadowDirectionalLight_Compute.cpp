#include <math.h>
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsiostream.h"
#include "bsshader/bscomputeshader.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSShadowDirectionalLight_Compute { extern BSComputeShader *pSDSMCS; }
namespace BSShadowDirectionalLight_Compute { extern BSGraphics::StructuredBuffer *pSBBound; }
namespace BSShadowDirectionalLight_Compute { extern BSGraphics::StructuredBuffer *pSBPartition; }
namespace BSShadowDirectionalLight_Compute { extern unsigned int uitechniquebase; }
namespace BSGraphics { extern Renderer gRenderer; }

namespace BSShadowDirectionalLight_Compute {

SettingT<INIPrefSettingCollection> iDirShadowSplits("iDirShadowSplits:Display", 2);

void InitSDM(BSIStream *apStream) {
    pSBPartition = BSGraphics::gRenderer.CreateStructuredBuffer(32, 2, true, true, 0, false, false);
    pSBBound = BSGraphics::gRenderer.CreateStructuredBuffer(32, 2, true, true, 0, false, false);
    pSDSMCS = new BSComputeShader("SDSM");
    pSDSMCS->LoadTechniquesFromStream(apStream);
    unsigned int uiWidth = BSGraphics::gRenderTargetManager.QRenderTargetRenderingWidth(1);
    unsigned int uiHeight = BSGraphics::gRenderTargetManager.QRenderTargetRenderingHeight(1);
    float fAspect = static_cast<float>(uiWidth) / uiHeight;
    if (fabsf(fAspect - 1.7777778f) <= 0.0001f && (uiWidth + 63) / 64 == uiWidth / 64 && uiHeight / 36 == (uiHeight + 35) / 36) {
        uitechniquebase = 3;
    } else if (fabsf(fAspect - 1.6f) <= 0.0001f && (uiWidth + 63) / 64 == uiWidth / 64 && uiHeight / 40 == (uiHeight + 39) / 40)
        uitechniquebase = 7;
}

void CompileShaders() {}

void ReloadShaders() {
    pSDSMCS->FreeComputeShaders();
}

void Free() {
    pSDSMCS->FreeComputeShaders();
    BSGraphics::gRenderer.DecRef(pSBPartition);
    BSGraphics::gRenderer.DecRef(pSBBound);
    pSBPartition = 0;
    pSBBound = 0;
    pSDSMCS = 0;
}

}  // namespace BSShadowDirectionalLight_Compute
