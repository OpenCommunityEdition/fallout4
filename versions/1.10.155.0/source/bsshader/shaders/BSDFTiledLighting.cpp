#include <string.h>
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsiostream.h"
#include "bsmain/setting.h"
#include "bsshader/bscomputeshader.h"
#include "bsshader/shaders/bsdftiledlighting.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting;
namespace BSDFTiledLighting { extern BSComputeShader *pDFTLCS; }
namespace BSDFTiledLighting { extern BSDFTiledLighting::LightData pLightDataList[2][625]; }
namespace BSDFTiledLighting { extern BSGraphics::StructuredBuffer *pSBDepthBound; }
namespace BSDFTiledLighting { extern BSGraphics::StructuredBuffer *pSBLightData[2]; }
namespace BSDFTiledLighting { extern BSGraphics::StructuredBuffer *pSBLightIndices; }
namespace BSDFTiledLighting { extern unsigned int uiBuffer; }
namespace BSDFTiledLighting { extern unsigned int uiNumLights[2]; }
namespace BSDFTiledLighting { extern unsigned int uiThreads[2]; }
namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { extern Renderer gRenderer; }

namespace BSDFTiledLighting {

void AddLight(unsigned int uiType, const NiPoint3 &aPosition, float afRadius, const NiColor &aColor, const NiPoint3 &aAttenuation,
    bool abIgnoreRoughness, bool abIgnoreRim, bool abAttenuationOnly, bool abSpecular) {
    unsigned int lane = uiBuffer;
    unsigned int index = uiNumLights[lane];
    LightData *pdata = &pLightDataList[lane][index];
    pdata->flags = !uiType;
    pdata->pos[0] = aPosition.x;
    pdata->pos[1] = aPosition.y;
    pdata->pos[2] = aPosition.z;
    pdata->radius = afRadius;
    pdata->color[0] = aColor.r;
    pdata->color[1] = aColor.g;
    pdata->color[2] = aColor.b;
    pdata->attenuation[0] = aAttenuation.x;
    pdata->attenuation[1] = aAttenuation.y;
    pdata->attenuation[2] = aAttenuation.z;
    pdata->flags |= (abIgnoreRoughness ? 2 : 0) | (abIgnoreRim ? 4 : 0) | (abAttenuationOnly ? 8 : 0) | (abSpecular ? 16 : 0);
    ++uiNumLights[lane];
}

void InitSDM(BSIStream *apStream) {
    unsigned int uinumtiles = BSGraphics::gRenderTargetManager.QRenderTargetRenderingWidth(1);
    unsigned int uiHeight = BSGraphics::gRenderTargetManager.QRenderTargetRenderingHeight(1);
    if (bComputeShaderDeferredTiledLighting.uValue.b) {
        bComputeShaderDeferredTiledLighting = true;
        uiThreads[0] = uinumtiles + 7 >> 3;
        uiThreads[1] = uiHeight + 7 >> 3;
    }
    pDFTLCS = new BSComputeShader("DFTiledLighting");
    pDFTLCS->LoadTechniquesFromStream(apStream);
    if (bComputeShaderDeferredTiledLighting.uValue.b) {
        unsigned int uiTileCount = uiThreads[0] * uiThreads[1];
        pSBLightData[0] = BSGraphics::gRenderer.CreateStructuredBuffer(48, 625, false, false, 0, false, true);
        pSBLightData[1] = BSGraphics::gRenderer.CreateStructuredBuffer(48, 625, false, false, 0, false, true);
        pSBLightIndices = BSGraphics::gRenderer.CreateStructuredBuffer(512, uiTileCount, true, false, 0, false, false);
        pSBDepthBound = BSGraphics::gRenderer.CreateStructuredBuffer(8, uiTileCount, true, false, 0, false, false);
        uiNumLights[0] = 0;
        uiNumLights[1] = 0;
        BSmemset(pLightDataList, 0, 60000);
        uiBuffer = 0;
    }
}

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
