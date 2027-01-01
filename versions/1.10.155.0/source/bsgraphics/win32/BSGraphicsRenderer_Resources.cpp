#include <d3d11.h>
#include <dxgiformat.h>
#include "bscore/bsassert.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturestreamertypes.h"

namespace BSGraphics { unsigned int BitsPerPixel(DXGI_FORMAT aeFormat); }
namespace BSGraphics { extern __declspec(thread) unsigned int uiLODLevel; }
namespace BSGraphics { extern bool bEnableDegrades; }
#undef BS_FILE
#define BS_FILE "Win32\\BSGraphicsRenderer_Resources.cpp"
namespace BSGraphics { extern RendererData *pData; }

namespace BSGraphics {

void Renderer::SetTextureLoadLevel(unsigned int auiLevel) {
    uiLODLevel = auiLevel;
}

void Renderer::SetDegradesEnabled(bool abEnable) {
    bEnableDegrades = abEnable;
}

void GetMipSizes(unsigned int *apOutSizes, const TextureHeader &aHeader) {
    unsigned char compressed = 0;
    unsigned int uiw = 0;
    switch (aHeader.uiFormat) {
    case 70:
    case 71:
    case 72:
    case 79:
    case 80:
    case 81:
        uiw = 8;
        compressed = 1;
        break;
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 82:
    case 83:
    case 84:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
        uiw = 16;
        compressed = 1;
        break;
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
        break;
    }
    unsigned int uinumRows = aHeader.uiWidth;
    unsigned int bcnumBytesPerBlock = aHeader.uiHeight;
    unsigned int i = 0;
    unsigned int uih = i + 1;
    while (i < aHeader.uiMipCount) {
        unsigned int uirowBytes;
        unsigned int numBlocksWide;
        if (compressed) {
            unsigned int numBlocksHigh = 0;
            if (uinumRows) {
                numBlocksHigh = uinumRows + 3 >> 2;
                if (numBlocksHigh < uih)
                    numBlocksHigh = uih;
            }
            unsigned int bpp = 0;
            if (bcnumBytesPerBlock) {
                bpp = bcnumBytesPerBlock + 3 >> 2;
                if (bpp < uih)
                    bpp = uih;
            }
            uirowBytes = numBlocksHigh * uiw;
            numBlocksWide = bpp;
        } else {
            uirowBytes = BitsPerPixel(static_cast<DXGI_FORMAT>(aHeader.uiFormat)) * uinumRows + 7 >> 3;
            numBlocksWide = bcnumBytesPerBlock;
        }
        unsigned int size = numBlocksWide * uirowBytes;
        uinumRows >>= 1;
        if (uinumRows < uih)
            uinumRows = uih;
        bcnumBytesPerBlock >>= 1;
        apOutSizes[i] = size;
        if (bcnumBytesPerBlock < uih)
            bcnumBytesPerBlock = uih;
        ++i;
    }
}

void GetChunkSizes(unsigned int *apuiOutSizes, const BSTextureStreamer::ChunkDesc *apSrcA, unsigned int auiChunkCount) {
    for (unsigned int i = 0; i < auiChunkCount; ++i)
        apuiOutSizes[i] = apSrcA[i].uiUncompressedSize;
}

void GetSurfaceInfo(unsigned int auiWidth, unsigned int auiHeight, DXGI_FORMAT aeFormat, unsigned int *apNumBytesOut,
    unsigned int *apRowBytesOut) {
    unsigned int uirowbytes = 0;
    unsigned int uinumrows = 0;
    unsigned int uibcnumBytesPerBlock = 0;
    bool bc = false;
    bool packed = false;
    unsigned int uinumBlocksWide;
    switch (aeFormat) {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
        bc = true;
        uinumBlocksWide = 8;
        break;
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        bc = true;
        uinumBlocksWide = 16;
        break;
    case DXGI_FORMAT_R8G8_B8G8_UNORM:
    case DXGI_FORMAT_G8R8_G8B8_UNORM:
        packed = true;
        break;
    }
    if (bc) {
        unsigned int uibpp = 0;
        if (auiWidth > 0) {
            uibpp = (auiWidth + 3) / 4;
            if (uibpp < 1)
                uibpp = 1;
        }
        unsigned int numBlocksHigh = 0;
        if (auiHeight > 0) {
            numBlocksHigh = (auiHeight + 3) / 4;
            if (numBlocksHigh < 1)
                numBlocksHigh = 1;
        }
        uinumrows = uibpp * uinumBlocksWide;
        uibcnumBytesPerBlock = numBlocksHigh;
    } else if (packed) {
        uinumrows = (auiWidth + 1 >> 1) * 4;
        uibcnumBytesPerBlock = auiHeight;
    } else {
        unsigned int bpp = BitsPerPixel(aeFormat);
        uinumrows = (auiWidth * bpp + 7) / 8;
        uibcnumBytesPerBlock = auiHeight;
    }
    uirowbytes = uinumrows * uibcnumBytesPerBlock;
    *apNumBytesOut = uirowbytes;
    *apRowBytesOut = uinumrows;
}

void FillInitData(const TextureHeader &aHeader, unsigned int auiSkippedMips, const char *apBuffer,
    unsigned int auiBufferSize, D3D11_SUBRESOURCE_DATA *apInitData) {
    int width = aHeader.uiWidth >> auiSkippedMips;
    int height = aHeader.uiHeight >> auiSkippedMips;
    int arraySize = aHeader.uiFlags & 1 ? 6 : 1;
    unsigned int uiindex = aHeader.uiMipCount - auiSkippedMips;
    const char *pend = &apBuffer[auiBufferSize];
    const char *psrc = apBuffer;
    unsigned int uinumbytes = 0;
    for (int i = 0; static_cast<unsigned int>(i) < arraySize; ++i) {
        unsigned int w = width;
        unsigned int h = height;
        for (unsigned int uiheight = 0; uiheight < uiindex; ++uiheight) {
            unsigned int uiarraysize = 0;
            bool packed = false;
            switch (aHeader.uiFormat) {
            case 70:
            case 71:
            case 72:
            case 79:
            case 80:
            case 81:
                uiarraysize = 8;
                break;
            case 73:
            case 74:
            case 75:
            case 76:
            case 77:
            case 78:
            case 82:
            case 83:
            case 84:
            case 94:
            case 95:
            case 96:
            case 97:
            case 98:
            case 99:
                uiarraysize = 16;
                break;
            case 68:
            case 69:
                packed = true;
                break;
            }
            unsigned int uiwidth;
            unsigned int uimipcount;
            if (uiarraysize) {
                unsigned int uirowbytes = 0;
                if (w > 0)
                    uirowbytes = (w + 3) / 4 < 1 ? 1 : (w + 3) / 4;
                unsigned int uinumrows = 0;
                if (h > 0)
                    uinumrows = (h + 3) / 4 < 1 ? 1 : (h + 3) / 4;
                uiwidth = uirowbytes * uiarraysize;
                uimipcount = uinumrows;
            } else if (packed) {
                uiwidth = (w + 1 >> 1) * 4;
                uimipcount = h;
            } else {
                uiwidth = (w * BitsPerPixel(static_cast<DXGI_FORMAT>(aHeader.uiFormat)) + 7) / 8;
                uimipcount = h;
            }
            unsigned int uibcnumBytesPerBlock = uiwidth * uimipcount;
            apInitData[uinumbytes].pSysMem = psrc;
            apInitData[uinumbytes].SysMemPitch = uiwidth;
            apInitData[uinumbytes].SysMemSlicePitch = uibcnumBytesPerBlock;
            ++uinumbytes;
            psrc = &psrc[uibcnumBytesPerBlock] <= pend ? &psrc[uibcnumBytesPerBlock] : apBuffer;
            w >>= 1;
            if (!w)
                w = 1;
            h >>= 1;
            if (!h)
                h = 1;
        }
    }
}

Texture *Renderer::TextureDegrade(Texture *apTexture, unsigned int auiValue, bool abValue) {
    if (apTexture->uiDegradeLevel < auiValue && (apTexture->usFlags & 1) != 0 && (apTexture->usFlags & 2) == 0) {
        BSASSERT(1221, (~apTexture->Header.uiFlags & 1) != 0, "Cannot degrade cubemap (They are assumed to all be a single chunk)");
        pData->D3DResourceCreator->AddDeferredTextureCopy(apTexture, auiValue, 0);
        apTexture->usFlags &= ~0xFD;
    }
    return apTexture;
}

void Renderer::FinishStreamingTextureUpgrade(Texture *apTexture) {}

bool Renderer::TextureUpgrade(Texture *apTexture, unsigned int auiDegradeLevel, bool abForce, Texture *&apNewTexture) {
    apNewTexture = apTexture;
    apTexture->usDesiredDegradeLevel = static_cast<unsigned char>(auiDegradeLevel);
    return true;
}

}  // namespace BSGraphics
