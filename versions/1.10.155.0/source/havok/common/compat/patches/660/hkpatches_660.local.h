#pragma once

namespace hkxVertexBuffer_0_to_1_Util {

enum DataUsage {
    HKX_DU_NONE,
    HKX_DU_POSITION,
    HKX_DU_COLOR,
    HKX_DU_NORMAL = 4,
    HKX_DU_TANGENT = 8,
    HKX_DU_BINORMAL = 16,
    HKX_DU_TEXCOORD = 32,
    HKX_DU_BLENDWEIGHTS = 64,
    HKX_DU_BLENDINDICES = 128,
    HKX_DU_USERDATA = 256,
};

}  // namespace hkxVertexBuffer_0_to_1_Util
