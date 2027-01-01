#pragma once
#include "sdk/directx/include/d3d9types.h"

enum _D3DXIMAGE_FILEFORMAT {
    D3DXIFF_BMP,
    D3DXIFF_JPG,
    D3DXIFF_TGA,
    D3DXIFF_PNG,
    D3DXIFF_DDS,
    D3DXIFF_PPM,
    D3DXIFF_DIB,
    D3DXIFF_HDR,
    D3DXIFF_PFM,
    D3DXIFF_FORCE_DWORD = 0x7fffffff,
};

struct _D3DXIMAGE_INFO {
    unsigned int Width;  // 0x0
    unsigned int Height;  // 0x4
    unsigned int Depth;  // 0x8
    unsigned int MipLevels;  // 0xc
    _D3DFORMAT Format;  // 0x10
    _D3DRESOURCETYPE ResourceType;  // 0x14
    _D3DXIMAGE_FILEFORMAT ImageFileFormat;  // 0x18
};
