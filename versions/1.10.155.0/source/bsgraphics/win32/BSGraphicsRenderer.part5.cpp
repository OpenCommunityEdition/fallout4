#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include <stdint.h>
#include <atomic>
#include <d3d11.h>

// @f4 0x141d0f200
// BSGraphics::Renderer::GetTextureInfoFromFile   bsgraphicsrenderer.cpp:5614
namespace f4m_141d0f210 {
// BSGraphics::Renderer::GetTextureInfoFromFile  // src: PDB 1.10.155
// Reads a texture file's metadata (DDS, TGA or WIC) into arInfo_out.

namespace DirectX {
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    uint32_t miscFlags2;
    uint32_t format;
    uint32_t dimension;
};
}

struct TextureInfo {  // src: PDB 1.10.155
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiMipmapLevels;
};

extern "C" int DirectX_GetMetadataFromDDSFile(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromDDSFile
extern "C" int DirectX_GetMetadataFromTGAFile(const wchar_t* filename, DirectX::TexMetadata* metadata);               // DirectX::GetMetadataFromTGAFile
extern "C" int DirectX_GetMetadataFromWICFile(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromWICFile

extern "C" char BSGraphics_Renderer_GetTextureInfoFromFile(void* renderer, const char* filename, int format, TextureInfo* info)
{
    wchar_t filenameW[264];
    mbstowcs(filenameW, filename, 0x104);

    DirectX::TexMetadata data = { 0 };

    size_t width = 0;
    size_t height = 0;
    size_t mipLevels = 0;

    int result = 0;
    switch (format) {
    case 0:
    case 1:
    case 3:
        result = DirectX_GetMetadataFromWICFile(filenameW, 0, &data);
        break;
    case 2:
        result = DirectX_GetMetadataFromTGAFile(filenameW, &data);
        break;
    case 4:
        result = DirectX_GetMetadataFromDDSFile(filenameW, 0, &data);
        break;
    }
    if (result >= 0) {
        mipLevels = data.mipLevels;
        height = data.height;
        width = data.width;
    } else {
        return 0;
    }

    info->uiHeight = (uint32_t)height;
    info->uiWidth = (uint32_t)width;
    info->uiMipmapLevels = (uint32_t)mipLevels;
    return 1;
}
}   // namespace f4m_141d0f210
