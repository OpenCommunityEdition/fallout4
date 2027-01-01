#pragma once
#include <dxgiformat.h>
#include "bsgraphics/bsgraphicsenums.h"

struct _GUID;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11Resource;
struct ID3D11ShaderResourceView;
namespace DirectX { class Blob; class ScratchImage; struct Image; struct TexMetadata; }

namespace DirectX {

enum CP_FLAGS {
    CP_FLAGS_NONE,
    CP_FLAGS_LEGACY_DWORD,
    CP_FLAGS_24BPP = 0x10000,
    CP_FLAGS_16BPP = 0x20000,
    CP_FLAGS_8BPP = 0x40000,
};

enum TEX_MISC_FLAG {
    TEX_MISC_TEXTURECUBE = 4,
};

struct TexMetadata {
    unsigned __int64 ComputeIndex(unsigned __int64 mip, unsigned __int64 item, unsigned __int64 slice) const;
    unsigned __int64 width;  // 0x0
    unsigned __int64 height;  // 0x8
    unsigned __int64 depth;  // 0x10
    unsigned __int64 arraySize;  // 0x18
    unsigned __int64 mipLevels;  // 0x20
    unsigned int miscFlags;  // 0x28
    DXGI_FORMAT format;  // 0x2c
    DirectX::TEX_DIMENSION dimension;  // 0x30
};

enum DDS_FLAGS {
    DDS_FLAGS_NONE,
    DDS_FLAGS_LEGACY_DWORD,
    DDS_FLAGS_NO_LEGACY_EXPANSION,
    DDS_FLAGS_NO_R10B10G10A2_FIXUP = 4,
    DDS_FLAGS_FORCE_RGB = 8,
    DDS_FLAGS_NO_16BPP = 16,
    DDS_FLAGS_FORCE_DX10_EXT = 0x10000,
};

enum WIC_FLAGS {
    WIC_FLAGS_NONE,
    WIC_FLAGS_FORCE_RGB,
    WIC_FLAGS_NO_X2_BIAS,
    WIC_FLAGS_NO_16BPP = 4,
    WIC_FLAGS_ALLOW_MONO = 8,
    WIC_FLAGS_ALL_FRAMES = 16,
    WIC_FLAGS_DITHER = 0x10000,
    WIC_FLAGS_DITHER_DIFFUSION = 0x20000,
    WIC_FLAGS_FILTER_POINT = 0x100000,
    WIC_FLAGS_FILTER_LINEAR = 0x200000,
    WIC_FLAGS_FILTER_CUBIC = 0x300000,
    WIC_FLAGS_FILTER_FANT = 0x400000,
};

struct Image {
    unsigned __int64 width;  // 0x0
    unsigned __int64 height;  // 0x8
    DXGI_FORMAT format;  // 0x10
    unsigned __int64 rowPitch;  // 0x18
    unsigned __int64 slicePitch;  // 0x20
    unsigned char * pixels;  // 0x28
};

class ScratchImage {
    ScratchImage(const DirectX::ScratchImage &);
public:
    ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
    ~ScratchImage() { Release(); }
    long Initialize(const DirectX::TexMetadata & mdata);
    long Initialize1D(DXGI_FORMAT fmt, unsigned __int64 length, unsigned __int64 arraySize, unsigned __int64 mipLevels);
    long Initialize2D(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 arraySize, unsigned __int64 mipLevels);
    long Initialize3D(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64 mipLevels);
    long InitializeCube(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 nCubes, unsigned __int64 mipLevels);
    long InitializeFromImage(const DirectX::Image & srcImage, bool allow1D);
    long InitializeArrayFromImages(const DirectX::Image * images, unsigned __int64 nImages, bool allow1D);
    long InitializeCubeFromImages(const DirectX::Image * images, unsigned __int64 nImages);
    long Initialize3DFromImages(const DirectX::Image * images, unsigned __int64 depth);
    void Release();
    const DirectX::TexMetadata & GetMetadata() const { return _metadata; }
    const DirectX::Image * GetImage(unsigned __int64 mip, unsigned __int64 item, unsigned __int64 slice) const;
    const DirectX::Image * GetImages() const { return _image; }
    unsigned __int64 GetImageCount() const { return _nimages; }
    unsigned char * GetPixels() const { return _memory; }
    unsigned __int64 GetPixelsSize() const { return _size; }
private:
    DirectX::ScratchImage & operator=(const DirectX::ScratchImage &);
    unsigned __int64 _nimages;  // 0x0
    unsigned __int64 _size;  // 0x8
    DirectX::TexMetadata _metadata;  // 0x10
    DirectX::Image * _image;  // 0x48
    unsigned char * _memory;  // 0x50
};

class Blob {
    Blob(const DirectX::Blob &);
public:
    Blob() : _buffer(0), _size(0) {}
    ~Blob() { Release(); }
    long Initialize(unsigned __int64 size);
    void Release();
    void * GetBufferPointer() const { return _buffer; }
    unsigned __int64 GetBufferSize() const { return _size; }
private:
    DirectX::Blob & operator=(const DirectX::Blob &);
    void * _buffer;  // 0x0
    unsigned __int64 _size;  // 0x8
};

enum WICCodecs {
    WIC_CODEC_BMP = 1,
    WIC_CODEC_JPEG,
    WIC_CODEC_PNG,
    WIC_CODEC_TIFF,
    WIC_CODEC_GIF,
    WIC_CODEC_WMP,
    WIC_CODEC_ICO,
};

enum TEX_FILTER_FLAGS {
    TEX_FILTER_DEFAULT,
    TEX_FILTER_SEPARATE_ALPHA = 256,
    TEX_FILTER_DITHER = 0x10000,
    TEX_FILTER_DITHER_DIFFUSION = 0x20000,
    TEX_FILTER_POINT = 0x100000,
    TEX_FILTER_LINEAR = 0x200000,
    TEX_FILTER_CUBIC = 0x300000,
    TEX_FILTER_FANT = 0x400000,
    TEX_FILTER_SRGB_IN = 0x1000000,
    TEX_FILTER_SRGB_OUT = 0x2000000,
    TEX_FILTER_SRGB = 0x3000000,
};

enum TEX_COMPRESS_FLAGS {
    TEX_COMPRESS_DEFAULT,
    TEX_COMPRESS_RGB_DITHER = 0x10000,
    TEX_COMPRESS_A_DITHER = 0x20000,
    TEX_COMPRESS_DITHER = 0x30000,
    TEX_COMPRESS_UNIFORM = 0x40000,
    TEX_COMPRESS_PARALLEL = 0x10000000,
};

struct Rect {
    Rect(unsigned __int64 _x, unsigned __int64 _y, unsigned __int64 _w, unsigned __int64 _h) : x(_x), y(_y), w(_w), h(_h) {}
    Rect();
    unsigned __int64 x;  // 0x0
    unsigned __int64 y;  // 0x8
    unsigned __int64 w;  // 0x10
    unsigned __int64 h;  // 0x18
};

bool IsValid(DXGI_FORMAT fmt);
bool IsCompressed(DXGI_FORMAT fmt);
bool IsPacked(DXGI_FORMAT fmt);
bool IsVideo(DXGI_FORMAT fmt);
bool IsSRGB(DXGI_FORMAT fmt);
bool IsTypeless(DXGI_FORMAT fmt);
DXGI_FORMAT MakeSRGB(DXGI_FORMAT fmt);
unsigned __int64 ComputeScanlines(DXGI_FORMAT fmt, unsigned __int64 height);
long SaveToDDSFile(const Image &image, unsigned long flags, const wchar_t *szFile);
long SaveToDDSFile(const Image *images, unsigned __int64 nimages, const TexMetadata &metadata, unsigned long flags, const wchar_t *szFile);
long SaveToTGAFile(const Image &image, const wchar_t *szFile);
long SaveToWICFile(const Image &image, unsigned long flags, const _GUID &guidContainerFormat, const wchar_t *szFile);
const _GUID &GetWICCodec(WICCodecs codec);

long GetMetadataFromDDSFile(const wchar_t *szFile, unsigned long flags, TexMetadata &metadata);
long GetMetadataFromTGAFile(const wchar_t *szFile, TexMetadata &metadata);
long GetMetadataFromWICFile(const wchar_t *szFile, unsigned long flags, TexMetadata &metadata);
long LoadFromDDSFile(const wchar_t *szFile, unsigned long flags, TexMetadata *metadata, ScratchImage &image);
long LoadFromTGAFile(const wchar_t *szFile, TexMetadata *metadata, ScratchImage &image);
long LoadFromWICFile(const wchar_t *szFile, unsigned long flags, TexMetadata *metadata, ScratchImage &image);

long Convert(const Image &srcImage, DXGI_FORMAT format, unsigned long filter, float threshold, ScratchImage &image);
long CopyRectangle(const Image &srcImage, const Rect &srcRect, const Image &dstImage, unsigned long filter, unsigned __int64 xOffset,
                   unsigned __int64 yOffset);

long CreateTexture(ID3D11Device *pDevice, const Image *srcImages, unsigned __int64 nimages, const TexMetadata &metadata,
                   ID3D11Resource **ppResource);
long CreateShaderResourceView(ID3D11Device *pDevice, const Image *srcImages, unsigned __int64 nimages, const TexMetadata &metadata,
                              ID3D11ShaderResourceView **ppSRV);
long CaptureTexture(ID3D11Device *pDevice, ID3D11DeviceContext *pContext, ID3D11Resource *pSource, ScratchImage &result);

}  // namespace DirectX

#include "bsgraphics/win32/directxtex/directxtex.inl"
