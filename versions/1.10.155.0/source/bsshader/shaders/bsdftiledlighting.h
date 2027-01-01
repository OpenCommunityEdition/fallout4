#pragma once

namespace BSDFTiledLighting {

struct LightData {
    unsigned int flags;  // 0x0
    float pos[3];  // 0x4
    float radius;  // 0x10
    float color[3];  // 0x14
    float attenuation[3];  // 0x20
    unsigned int pad;  // 0x2c
};

enum Techniques {
    BSDFTL_C_DEPTHRANGE,
    BSDFTL_C_LIGHTING,
    BSDFTL_C_LIGHTING_AMB,
    BSDFTL_C_LIGHTCULLING,
    BSDFTL_C_COUNT = 19,
};

}  // namespace BSDFTiledLighting
