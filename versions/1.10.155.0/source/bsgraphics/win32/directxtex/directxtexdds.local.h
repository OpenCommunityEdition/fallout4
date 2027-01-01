#pragma once
#include <dxgiformat.h>
#include "bsgraphics/win32/directxtex/dds.h"

namespace DirectX {

enum CONVERSION_FLAGS {
    CONV_FLAGS_NONE,
    CONV_FLAGS_EXPAND,
    CONV_FLAGS_NOALPHA,
    CONV_FLAGS_SWIZZLE = 4,
    CONV_FLAGS_PAL8 = 8,
    CONV_FLAGS_888 = 16,
    CONV_FLAGS_565 = 32,
    CONV_FLAGS_5551 = 64,
    CONV_FLAGS_4444 = 128,
    CONV_FLAGS_44 = 256,
    CONV_FLAGS_332 = 512,
    CONV_FLAGS_8332 = 0x400,
    CONV_FLAGS_A8P8 = 0x800,
    CONV_FLAGS_DX10 = 0x10000,
};

struct LegacyDDS {
    DXGI_FORMAT format;  // 0x0
    unsigned long convFlags;  // 0x4
    DirectX::DDS_PIXELFORMAT ddpf;  // 0x8
};

}  // namespace DirectX
