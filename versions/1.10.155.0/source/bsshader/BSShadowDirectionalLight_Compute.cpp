#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bscomputeshader.h"

namespace BSShadowDirectionalLight_Compute { extern BSComputeShader *pSDSMCS; }
namespace BSShadowDirectionalLight_Compute { extern BSGraphics::StructuredBuffer *pSBPartition; }
namespace BSGraphics { extern Renderer gRenderer; }
namespace BSShadowDirectionalLight_Compute { extern BSGraphics::StructuredBuffer *pSBBound; }

namespace BSShadowDirectionalLight_Compute {

SettingT<INIPrefSettingCollection> iDirShadowSplits("iDirShadowSplits:Display", 2);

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
