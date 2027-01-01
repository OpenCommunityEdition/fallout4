#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"
#include "bsshader/shaders/bsdfcompositeshaderenvmapaccumulator.local.h"

namespace BSDFCompositeShaderEnvmapAccumulator { extern BSGraphics::Texture *pTextureArray; }

namespace BSDFCompositeShaderEnvmapAccumulator {

SettingT<INISettingCollection> iMaxNumberOfCubemapsPerFrame("iMaxNumberOfCubemapsPerFrame:Display", 42);

BSCubeMapSliceInfo::BSCubeMapSliceInfo() : pTexture(0), uiCreationFrame(0), uiLastUsed(0) {}

bool TextureHasCorrectSize(BSGraphics::Texture *apTexture) {
    return apTexture->Header.uiWidth == 128;
}

BSGraphics::Texture *GetTextureArray() {
    return pTextureArray;
}

}  // namespace BSDFCompositeShaderEnvmapAccumulator
