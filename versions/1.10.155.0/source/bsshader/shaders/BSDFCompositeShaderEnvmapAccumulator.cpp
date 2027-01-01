#include "bscore/bscoremath.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"
#include "bsshader/shaders/bsdfcompositeshaderenvmapaccumulator.local.h"

namespace BSDFCompositeShaderEnvmapAccumulator { extern BSDFCompositeShaderEnvmapAccumulator::BSCubeMapSliceInfo *sliceInfo; }
namespace BSDFCompositeShaderEnvmapAccumulator { extern BSGraphics::Texture *pTextureArray; }
namespace BSDFCompositeShaderEnvmapAccumulator { extern BSTAtomicValue<unsigned int> *claimedSliceInfo; }
namespace BSDFCompositeShaderEnvmapAccumulator { extern unsigned int *textureIdxToAdd; }
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }

namespace BSDFCompositeShaderEnvmapAccumulator {

SettingT<INISettingCollection> iMaxNumberOfCubemapsPerFrame("iMaxNumberOfCubemapsPerFrame:Display", 42);

BSCubeMapSliceInfo::BSCubeMapSliceInfo() : pTexture(0), uiCreationFrame(0), uiLastUsed(0) {}

void Kill() {
    BSGraphics::Texture *pTexture = pTextureArray;
    if (pTexture) {
        BSGraphics::gRenderer.DecRef(pTexture);
        pTextureArray = 0;
    }
    BSCubeMapSliceInfo *pCubeMapSliceInfo = sliceInfo;
    if (pCubeMapSliceInfo) {
        MemoryManager::Instance().Deallocate(pCubeMapSliceInfo);
        sliceInfo = 0;
    }
    BSTAtomicValue<unsigned int> *pTAtomicValue = claimedSliceInfo;
    if (pTAtomicValue) {
        MemoryManager::Instance().Deallocate(pTAtomicValue);
        claimedSliceInfo = 0;
    }
    unsigned int *pData = textureIdxToAdd;
    if (pData) {
        delete[] pData;
        textureIdxToAdd = 0;
    }
}

bool TextureHasCorrectSize(BSGraphics::Texture *apTexture) {
    return apTexture->Header.uiWidth == 128;
}

BSGraphics::Texture *GetTextureArray() {
    return pTextureArray;
}

}  // namespace BSDFCompositeShaderEnvmapAccumulator
