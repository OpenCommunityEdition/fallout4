#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "bsshader/shaders/bsimagespaceshader.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace { extern ImageSpaceShaderParam *pCurrentParam; }
int BSsprintf(char *, unsigned __int64, const char *, ...);

ImageSpaceShaderParam BSImagespaceShader::DefaultParam;

BSImagespaceShader::BSImagespaceShader(const char *apFXPFilename) : BSShader(apFXPFilename) {
    iShaderType = 12;
    pFXFilename = 0;
    VertexConstantNamesA.Add("GeometryOffset");
    pTechniqueName = "ImagespaceShader";
    uiVersion = 0;
    ucMinTempRegisters = 0;
}

void BSImagespaceShader::Initialize() {
    Load(pLoadStream);
}

void BSImagespaceShader::Shutdown() {
    DeleteShaders();
}

namespace {

#ifdef BETAVERSION
unsigned int GetImagespaceVertexConstantSize(unsigned int auiValue) {
    return 1;
}

unsigned int GetImagespacePixelConstantSize(unsigned int auiValue, unsigned int auiValue2) {
    return 1;
}

unsigned int GetImagespaceComputeConstantSize(unsigned int auiValue) {
    return 1;
}
#endif

}  // namespace

void BSImagespaceShader::ReloadShaders(bool abClear) {
    BSShader::ReloadShaders(abClear);
}

void BSImagespaceShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "Imagespace");
}

void BSImagespaceShader::RestoreGeometry(BSRenderPass *apRenderPass) {
    for (unsigned int i = 0; i < TextureNamesA.QSize(); ++i) {
        if (pTextures.QBase()[i + 1])
            pTextures.QBase()[i + 1]->ClearFromDevice(i);
    }
}

BSGraphics::ShaderMacro *BSImagespaceShader::GetImagespaceFXMacros(BSGraphics::ShaderMacro *apMacros) {
    apMacros->Name = 0;
    apMacros->Definition = 0;
    return apMacros;
}

void BSImagespaceShader::Dispatch(ImageSpaceEffectParam *apParam, bool aUseAsyncPipe, unsigned int aEffect,
    ImageSpaceEffect::EffectDesc *apEffectDesc) {
    pCurrentParam = static_cast<ImageSpaceShaderParam *>(apParam ? apParam : &DefaultParam);
    int uiMainRenderTarget = (*pTextures.QBase())->GetRenderTarget();
    bool bclear = pCurrentParam->bClear;
    bool bdrawingToFB = !uiMainRenderTarget && BSGraphics::gState.bLetterbox;
    if (bdrawingToFB) {
        bclear = true;
        BSGraphics::gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    } else if (pCurrentParam->bClear) {
        ImageSpaceShaderParam *current = pCurrentParam;
        BSGraphics::gRenderer.SetClearColor(current->fClearColor.r, current->fClearColor.g, current->fClearColor.b, current->fClearColor.a);
    }
    if (bclear) {
        BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(0, uiMainRenderTarget, BSGraphics::SRTM_CLEAR);
        BSGraphics::gRenderer.ClearColor();
    }
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(0, -1, BSGraphics::SRTM_NO_CLEAR);
    PreRender();
    ImageSpaceEffect *pparent = apEffectDesc ? apEffectDesc->pParentEffect : 0;
    SetupComputeShaderResources(!pparent);
    if (!pCurrentComputeShader)
        return;
    for (unsigned int i = 0; i < iNbOutput; ++i)
        BSGraphics::gRenderTargetManager.SetCSUnorderedAccessTarget(i, pTextures.GetAt(i)->GetRenderTarget());
    if (pparent)
        pparent->UpdateComputeShaderParam(aEffect);
    BSGraphics::gRenderer.RunComputeShader(pCurrentComputeShader, pCurrentParam->uiDispatchX, pCurrentParam->uiDispatchY, 1);
    PostRender();
    for (unsigned int j = 0; j < iNbOutput; ++j)
        BSGraphics::gRenderTargetManager.SetCSUnorderedAccessTarget(j, -1);
    if (bclear || pCurrentParam->bClear != bclear)
        BSGraphics::gRenderer.RestorePreviousClearColor();
    pCurrentParam = 0;
    BSBatchRenderer::EndPass();
}
