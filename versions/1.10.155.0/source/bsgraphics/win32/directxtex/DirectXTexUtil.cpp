#include <dxgiformat.h>
#include <string.h>
#include <windows.h>
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bsgraphics/bsgraphicsenums.h"
#include "bsgraphics/win32/directxtex/directxtex.h"
#include "bsgraphics/win32/directxtex/directxtexutil.local.h"

static WICTranslate g_WICFormats[17];

namespace DirectX {

DXGI_FORMAT _WICToDXGI(const _GUID &guid) {
    for (unsigned __int64 i = 0; i < 17; ++i) {
        if (!memcmp(&g_WICFormats[i], &guid, 16))
            return g_WICFormats[i].format;
    }
    return DXGI_FORMAT_UNKNOWN;
}

DXGI_FORMAT MakeSRGB(DXGI_FORMAT fmt) {
    switch (fmt) {
    case DXGI_FORMAT_R8G8B8A8_UNORM:
        return DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    case DXGI_FORMAT_BC1_UNORM:
        return DXGI_FORMAT_BC1_UNORM_SRGB;
    case DXGI_FORMAT_BC2_UNORM:
        return DXGI_FORMAT_BC2_UNORM_SRGB;
    case DXGI_FORMAT_BC3_UNORM:
        return DXGI_FORMAT_BC3_UNORM_SRGB;
    case DXGI_FORMAT_B8G8R8A8_UNORM:
        return DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
    case DXGI_FORMAT_B8G8R8X8_UNORM:
        return DXGI_FORMAT_B8G8R8X8_UNORM_SRGB;
    case DXGI_FORMAT_BC7_UNORM:
        return DXGI_FORMAT_BC7_UNORM_SRGB;
    default:
        return fmt;
    }
}

}  // namespace DirectX

unsigned __int64 DirectX::TexMetadata::ComputeIndex(unsigned __int64 mip, unsigned __int64 item, unsigned __int64 slice) const {
    if (mip >= mipLevels)
        return 0xffffffffffffffff;
    switch (dimension) {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (slice > 0)
            return 0xffffffffffffffff;
        if (item >= arraySize)
            return 0xffffffffffffffff;
        return item * mipLevels + mip;
    case TEX_DIMENSION_TEXTURE3D:
        if (item > 0) {
            return 0xffffffffffffffff;
        } else {
            unsigned __int64 index = 0;
            unsigned __int64 d = depth;
            for (unsigned __int64 level = 0; level < mip; ++level) {
                index += d;
                if (d > 1)
                    d >>= 1;
            }
            if (slice >= d)
                return 0xffffffffffffffff;
            index += slice;
            return index;
        }
        break;
    default:
        return 0xffffffffffffffff;
    }
}

long DirectX::Blob::Initialize(unsigned __int64 size) {
    long invalidArgument = -2147024809;
    long outOfMemory = -2147024882;
    if (!size)
        return invalidArgument;
    Release();
    _buffer = ourMemalign(16, size);
    if (!_buffer) {
        Release();
        return outOfMemory;
    }
    _size = size;
    return 0;
}
