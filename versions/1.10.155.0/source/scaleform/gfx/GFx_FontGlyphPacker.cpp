#include "scaleform/gfx/gfx_loader.h"

namespace Scaleform { namespace GFx {

float FontPackParams::GetDrawGlyphScale(int aiValue) {
    return static_cast<float>(PackTextureConfig.TextureHeight) * 1536.0f / static_cast<float>(aiValue);
}

}}  // namespace Scaleform::GFx
