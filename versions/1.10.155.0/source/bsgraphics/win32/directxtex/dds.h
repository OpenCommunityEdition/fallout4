#pragma once
#include <dxgiformat.h>

namespace DirectX {

struct DDS_PIXELFORMAT {
    unsigned int dwSize;  // 0x0
    unsigned int dwFlags;  // 0x4
    unsigned int dwFourCC;  // 0x8
    unsigned int dwRGBBitCount;  // 0xc
    unsigned int dwRBitMask;  // 0x10
    unsigned int dwGBitMask;  // 0x14
    unsigned int dwBBitMask;  // 0x18
    unsigned int dwABitMask;  // 0x1c
};

enum DDS_RESOURCE_DIMENSION {
    DDS_DIMENSION_TEXTURE1D = 2,
    DDS_DIMENSION_TEXTURE2D,
    DDS_DIMENSION_TEXTURE3D,
};

enum DDS_RESOURCE_MISC_FLAG {
    DDS_RESOURCE_MISC_TEXTURECUBE = 4,
};

struct DDS_HEADER {
    unsigned int dwSize;  // 0x0
    unsigned int dwFlags;  // 0x4
    unsigned int dwHeight;  // 0x8
    unsigned int dwWidth;  // 0xc
    unsigned int dwPitchOrLinearSize;  // 0x10
    unsigned int dwDepth;  // 0x14
    unsigned int dwMipMapCount;  // 0x18
    unsigned int dwReserved1[11];  // 0x1c
    DirectX::DDS_PIXELFORMAT ddspf;  // 0x48
    unsigned int dwCaps;  // 0x68
    unsigned int dwCaps2;  // 0x6c
    unsigned int dwCaps3;  // 0x70
    unsigned int dwCaps4;  // 0x74
    unsigned int dwReserved2;  // 0x78
};

struct DDS_HEADER_DXT10 {
    DXGI_FORMAT dxgiFormat;  // 0x0
    unsigned int resourceDimension;  // 0x4
    unsigned int miscFlag;  // 0x8
    unsigned int arraySize;  // 0xc
    unsigned int reserved;  // 0x10
};

}  // namespace DirectX
