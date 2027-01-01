#pragma once
#include <dxgiformat.h>

namespace BSGraphics {

struct DDS_PIXELFORMAT {
    unsigned int size;  // 0x0
    unsigned int flags;  // 0x4
    unsigned int fourCC;  // 0x8
    unsigned int RGBBitCount;  // 0xc
    unsigned int RBitMask;  // 0x10
    unsigned int GBitMask;  // 0x14
    unsigned int BBitMask;  // 0x18
    unsigned int ABitMask;  // 0x1c
};

struct DDS_HEADER {
    unsigned int size;  // 0x0
    unsigned int flags;  // 0x4
    unsigned int height;  // 0x8
    unsigned int width;  // 0xc
    unsigned int pitchOrLinearSize;  // 0x10
    unsigned int depth;  // 0x14
    unsigned int mipMapCount;  // 0x18
    unsigned int reserved1[11];  // 0x1c
    BSGraphics::DDS_PIXELFORMAT ddspf;  // 0x48
    unsigned int caps;  // 0x68
    unsigned int caps2;  // 0x6c
    unsigned int caps3;  // 0x70
    unsigned int caps4;  // 0x74
    unsigned int reserved2;  // 0x78
};

struct DDS_HEADER_DXT10 {
    DXGI_FORMAT dxgiFormat;  // 0x0
    unsigned int resourceDimension;  // 0x4
    unsigned int miscFlag;  // 0x8
    unsigned int arraySize;  // 0xc
    unsigned int reserved;  // 0x10
};

}  // namespace BSGraphics
