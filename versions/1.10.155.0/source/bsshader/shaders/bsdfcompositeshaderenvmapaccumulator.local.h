#pragma once

namespace BSGraphics { class Texture; }

namespace BSDFCompositeShaderEnvmapAccumulator {

struct BSCubeMapSliceInfo {
    BSCubeMapSliceInfo();
    BSGraphics::Texture * pTexture;  // 0x0
    unsigned int uiCreationFrame;  // 0x8
    unsigned int uiLastUsed;  // 0xc
};

}  // namespace BSDFCompositeShaderEnvmapAccumulator
