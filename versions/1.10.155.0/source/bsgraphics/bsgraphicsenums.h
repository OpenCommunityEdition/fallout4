#pragma once

namespace BSGraphics {

enum MultiSampleLevel {
    MULTISAMPLE_NONE,
    MULTISAMPLE_2,
    MULTISAMPLE_4,
    MULTISAMPLE_8,
};

enum TAA_STATE {
    TAA_DISABLED,
    TAA_ENABLED,
};

}  // namespace BSGraphics

namespace DirectX {

enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D,
    TEX_DIMENSION_TEXTURE3D,
};

}  // namespace DirectX
