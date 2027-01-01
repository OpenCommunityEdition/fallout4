#include <dxgiformat.h>
#include "bsgraphics/bsgraphicsenums.h"
#include "bsgraphics/win32/directxtex/directxtex.h"

namespace DirectX { void _CopyScanline(void *pDestination, unsigned __int64 outSize, const void *pSource, unsigned __int64 inSize, DXGI_FORMAT format, unsigned long flags); }
namespace DirectX { void ComputePitch(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 &rowPitch, unsigned __int64 &slicePitch, unsigned long flags); }

namespace DirectX {

void _DetermineImageArray(const TexMetadata &metadata, unsigned long cpFlags, unsigned __int64 &nImages,
    unsigned __int64 &pixelSize) {
    unsigned __int64 _pixelSize = 0;
    unsigned __int64 _nimages = 0;
    switch (metadata.dimension) {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        for (unsigned __int64 item = 0; item < metadata.arraySize; ++item) {
            unsigned __int64 w = metadata.width;
            unsigned __int64 h = metadata.height;
            for (unsigned __int64 level = 0; level < metadata.mipLevels; ++level) {
                unsigned __int64 rowPitch;
                unsigned __int64 slicePitch;
                ComputePitch(metadata.format, w, h, rowPitch, slicePitch, cpFlags);
                _pixelSize += slicePitch;
                ++_nimages;
                if (h > 1)
                    h >>= 1;
                if (w > 1)
                    w >>= 1;
            }
        }
        break;
    case TEX_DIMENSION_TEXTURE3D: {
        unsigned __int64 d = metadata.width;
        unsigned __int64 uiValue = metadata.height;
        unsigned __int64 otherD = metadata.depth;
        for (unsigned __int64 otherLevel = 0; otherLevel < metadata.mipLevels; ++otherLevel) {
            unsigned __int64 otherRowPitch;
            unsigned __int64 otherSlicePitch;
            ComputePitch(metadata.format, d, uiValue, otherRowPitch, otherSlicePitch, cpFlags);
            for (unsigned __int64 slice = 0; slice < otherD; ++slice) {
                _pixelSize += otherSlicePitch;
                ++_nimages;
            }
            if (uiValue > 1)
                uiValue >>= 1;
            if (d > 1)
                d >>= 1;
            if (otherD > 1)
                otherD >>= 1;
        }
        break;
    }
    default:
        break;
    }
    nImages = _nimages;
    pixelSize = _pixelSize;
}

bool _SetupImageArray(unsigned char *pMemory, unsigned __int64 pixelSize, const TexMetadata &metadata, unsigned long cpFlags,
    Image *images, unsigned __int64 nImages) {
    if (!images)
        return false;
    unsigned __int64 index = 0;
    unsigned char *pixels = pMemory;
    unsigned char *pEndBits = &pMemory[pixelSize];
    switch (metadata.dimension) {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (!metadata.arraySize || !metadata.mipLevels)
            return false;
        for (unsigned __int64 item = 0; item < metadata.arraySize; ++item) {
            unsigned __int64 w = metadata.width;
            unsigned __int64 h = metadata.height;
            for (unsigned __int64 level = 0; level < metadata.mipLevels; ++level) {
                if (index >= nImages)
                    return false;
                unsigned __int64 rowPitch;
                unsigned __int64 slicePitch;
                ComputePitch(metadata.format, w, h, rowPitch, slicePitch, cpFlags);
                images[index].width = w;
                images[index].height = h;
                images[index].format = metadata.format;
                images[index].rowPitch = rowPitch;
                images[index].slicePitch = slicePitch;
                images[index].pixels = pixels;
                ++index;
                pixels += slicePitch;
                if (pixels > pEndBits)
                    return false;
                if (h > 1)
                    h >>= 1;
                if (w > 1)
                    w >>= 1;
            }
        }
        return true;
    case TEX_DIMENSION_TEXTURE3D: {
        if (!metadata.mipLevels || !metadata.depth)
            return false;
        unsigned __int64 d = metadata.width;
        unsigned __int64 slice = metadata.height;
        unsigned __int64 uiValue = metadata.depth;
        for (unsigned __int64 otherLevel = 0; otherLevel < metadata.mipLevels; ++otherLevel) {
            unsigned __int64 otherRowPitch;
            unsigned __int64 otherSlicePitch;
            ComputePitch(metadata.format, d, slice, otherRowPitch, otherSlicePitch, cpFlags);
            for (unsigned __int64 otherSlice = 0; otherSlice < uiValue; ++otherSlice) {
                if (index >= nImages)
                    return false;
                images[index].width = d;
                images[index].height = slice;
                images[index].format = metadata.format;
                images[index].rowPitch = otherRowPitch;
                images[index].slicePitch = otherSlicePitch;
                images[index].pixels = pixels;
                ++index;
                pixels += otherSlicePitch;
                if (pixels > pEndBits)
                    return false;
            }
            if (slice > 1)
                slice >>= 1;
            if (d > 1)
                d >>= 1;
            if (uiValue > 1)
                uiValue >>= 1;
        }
        return true;
    }
    default:
        return false;
    }
}

}  // namespace DirectX

long DirectX::ScratchImage::Initialize1D(DXGI_FORMAT fmt, unsigned __int64 length, unsigned __int64 arraySize, unsigned __int64 mipLevels) {
    if (!(static_cast<unsigned __int64>(fmt) >= 1 && static_cast<unsigned __int64>(fmt) <= 99) || !length || !arraySize)
        return -2147024809;
    long hr = Initialize2D(fmt, length, 1, arraySize, mipLevels);
    if (hr < 0)
        return hr;
    _metadata.dimension = TEX_DIMENSION_TEXTURE1D;
    return 0;
}

long DirectX::ScratchImage::InitializeCube(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 nCubes,
    unsigned __int64 mipLevels) {
    if (!(static_cast<unsigned __int64>(fmt) >= 1 && static_cast<unsigned __int64>(fmt) <= 99) || !width || !height || !nCubes)
        return -2147024809;
    long hr = Initialize2D(fmt, width, height, nCubes * 6, mipLevels);
    if (hr < 0)
        return hr;
    _metadata.miscFlags |= 4;
    return 0;
}

long DirectX::ScratchImage::InitializeCubeFromImages(const DirectX::Image *images, unsigned __int64 nImages) {
    if (!images || !nImages)
        return -2147024809;
    if (nImages % 6)
        return -2147024809;
    long hr = InitializeArrayFromImages(images, nImages, false);
    if (hr < 0)
        return hr;
    _metadata.miscFlags |= 4;
    return 0;
}

long DirectX::ScratchImage::Initialize3DFromImages(const DirectX::Image *images, unsigned __int64 depth) {
    if (!images || !depth)
        return -2147024809;
    DXGI_FORMAT format = images->format;
    unsigned __int64 width = images->width;
    unsigned __int64 height = images->height;
    for (unsigned __int64 slice = 0; slice < depth; ++slice) {
        if (!images[slice].pixels)
            return -2147467261;
        if (images[slice].format != format || images[slice].width != width || images[slice].height != height)
            return -2147467259;
    }
    long hr = Initialize3D(format, width, height, depth, 1);
    if (hr < 0)
        return hr;
    for (unsigned __int64 uiValue = 0; uiValue < depth; ++uiValue) {
        unsigned char *dptr = images[uiValue].pixels;
        if (!dptr)
            return -2147467261;
        unsigned char *sptr = _image[uiValue].pixels;
        if (!sptr)
            return -2147467261;
        for (unsigned __int64 y = 0; y < height; ++y) {
            DirectX::_CopyScanline(sptr, _image[uiValue].rowPitch, dptr, images[uiValue].rowPitch, format, 0);
            dptr += images[uiValue].rowPitch;
            sptr += _image[uiValue].rowPitch;
        }
    }
    return 0;
}

const DirectX::Image *DirectX::ScratchImage::GetImage(unsigned __int64 mip, unsigned __int64 item, unsigned __int64 slice) const {
    if (mip >= _metadata.mipLevels)
        return 0;
    unsigned __int64 index = 0;
    switch (_metadata.dimension) {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (slice > 0)
            return 0;
        if (item >= _metadata.arraySize)
            return 0;
        index = item * _metadata.mipLevels + mip;
        break;
    case TEX_DIMENSION_TEXTURE3D:
        if (item > 0) {
            return 0;
        } else {
            unsigned __int64 d = _metadata.depth;
            for (unsigned __int64 level = 0; level < mip; ++level) {
                index += d;
                if (d > 1)
                    d >>= 1;
            }
            if (slice >= d)
                return 0;
            index += slice;
        }
        break;
    default:
        return 0;
    }
    return &_image[index];
}
