#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"

namespace BSDFCompositeShaderEnvmapAccumulator {

SettingT<INISettingCollection> iMaxNumberOfCubemapsPerFrame("iMaxNumberOfCubemapsPerFrame:Display", 42);

bool TextureHasCorrectSize(BSGraphics::Texture *apTexture) {
    return apTexture->Header.uiWidth == 128;
}

}  // namespace BSDFCompositeShaderEnvmapAccumulator
