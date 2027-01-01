#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bscomputeshader.h"

namespace BSDFTiledLighting { extern BSComputeShader *pDFTLCS; }
namespace BSDFTiledLighting { extern BSGraphics::StructuredBuffer *pSBLightData[2]; }
namespace BSGraphics { extern Renderer gRenderer; }
namespace BSDFTiledLighting { extern BSGraphics::StructuredBuffer *pSBLightIndices; }
namespace BSDFTiledLighting { extern BSGraphics::StructuredBuffer *pSBDepthBound; }

namespace BSDFTiledLighting {

void CompileShaders() {}

void ReloadShaders() {
    pDFTLCS->FreeComputeShaders();
}

void Free() {
    pDFTLCS->FreeComputeShaders();
    BSGraphics::gRenderer.DecRef(pSBLightData[0]);
    BSGraphics::gRenderer.DecRef(pSBLightData[1]);
    BSGraphics::gRenderer.DecRef(pSBLightIndices);
    BSGraphics::gRenderer.DecRef(pSBDepthBound);
    pDFTLCS = 0;
}

}  // namespace BSDFTiledLighting
