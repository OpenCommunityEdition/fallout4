#pragma once
#include "sdk/nvidia/include/gfsdk_godrayslib.h"

namespace NVGodrays {

struct QualityDesc {
    GFSDK_GodraysLib_BufferSize buffer_size;  // 0x0
    int msaa_samples;  // 0x4
    float tessellation_target;  // 0x8
    GFSDK_GodraysLib_UpsampleQuality upsample_quality;  // 0xc
};

}  // namespace NVGodrays
