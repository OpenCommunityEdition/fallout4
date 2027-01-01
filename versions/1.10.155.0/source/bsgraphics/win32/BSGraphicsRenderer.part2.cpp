#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <dxgiformat.h>

// @f4 0x141d204d0
// BSGraphics::TextureStreamData::QChunkA   bsgraphicstypes.h:707
namespace f4m_141d204e0 {
struct C {
    long long unk00;
    char unk08;
};

void* BSGraphics_TextureStreamData_QChunkA(C* self)
{
    return &self->unk08;
}
}   // namespace f4m_141d204e0

// @f4 0x141d20b40
// DirectX::SaveToDDSFile   directxtex.inl:214
namespace f4m_141d20b50 {
namespace DirectX {
enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4,
};
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};
struct Image {
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};
HRESULT SaveToDDSFile(const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, LPCWSTR szFile);
// src: PC_PDB_2019 0x141d20b50
HRESULT SaveToDDSFile(const Image& image, DWORD flags, LPCWSTR szFile)
{
    TexMetadata mdata;
    memset( &mdata, 0, sizeof(mdata) );
    mdata.width = image.width;
    mdata.height = image.height;
    mdata.depth = 1;
    mdata.arraySize = 1;
    mdata.mipLevels = 1;
    mdata.format = image.format;
    mdata.dimension = TEX_DIMENSION_TEXTURE2D;

    return SaveToDDSFile( &image, 1, mdata, flags, szFile );
}
}
}   // namespace f4m_141d20b50
