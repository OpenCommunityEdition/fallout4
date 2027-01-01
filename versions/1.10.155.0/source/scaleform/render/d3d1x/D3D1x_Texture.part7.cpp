#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>

// @f4 0x142145510
// Scaleform::Render::D3D1x::Texture::computeUpdateConvertRescaleFlags   d3d1x_texture.cpp:340
namespace f4m_142145520 {
// src: PC_PDB_2019 0x142145520
// Scaleform/Render/D3D1x/D3D1x_Texture.cpp: picks the rescale filter and buffer format for the texture's DXGI
// format, and asks for a conversion when the format can't be rescaled or mip-mapped in software directly.

// Whether software mip generation handles this DXGI format.
bool Render_D3D1x_IsD3DFormatMipGenCompatible(unsigned int d3dFormat);

namespace Scaleform
{
namespace Render
{
    enum ImageFormat
    {
        Image_None = 0,
        Image_R8G8B8A8 = 1,
        Image_A8 = 9
    };

    enum ResizeImageType
    {
        ResizeNone = 0,
        ResizeRgbToRgb = 1,
        ResizeRgbaToRgba = 2,
        ResizeRgbToRgba = 3,
        ResizeGray = 4
    };

    // src: Scaleform (TextureFormat, reduced)
    struct TextureFormat
    {
        virtual ~TextureFormat();
    };

    // src: Scaleform (Render::Texture, reduced)
    class Texture
    {
    public:
        virtual ~Texture();

        char m_pad[0x48];
        const TextureFormat* pFormat;   // 50
    };

namespace D3D1x
{
    enum DXGI_FORMAT
    {
        DXGI_FORMAT_R8G8B8A8_UNORM = 28,
        DXGI_FORMAT_A8_UNORM = 65,
        DXGI_FORMAT_B8G8R8A8_UNORM = 87
    };

    // src: Scaleform (D3D1x::TextureFormat::Mapping, reduced)
    struct TextureFormatMapping
    {
        ImageFormat Format;             // 00
        DXGI_FORMAT D3DFormat;          // 04
    };

    // src: Scaleform (D3D1x::TextureFormat, reduced)
    struct TextureFormat : public Render::TextureFormat
    {
        const TextureFormatMapping* pMapping;   // 08
    };

    // src: PC_PDB_2019 (Scaleform::Render::D3D1x::Texture, reduced)
    class Texture : public Render::Texture
    {
    public:
        const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

        virtual void computeUpdateConvertRescaleFlags(bool rescale, bool swMipGen, ImageFormat inputFormat,
                                                      ResizeImageType& rescaleType, ImageFormat& rescaleBuffFromat,
                                                      bool& convert);
    };

    void Texture::computeUpdateConvertRescaleFlags(bool rescale, bool swMipGen, ImageFormat inputFormat,
                                                   ResizeImageType& rescaleType, ImageFormat& rescaleBuffFromat,
                                                   bool& convert)
    {
        if (rescale)
        {
            switch (GetTextureFormat()->pMapping->D3DFormat)
            {
            case DXGI_FORMAT_R8G8B8A8_UNORM:
            case DXGI_FORMAT_B8G8R8A8_UNORM:
                rescaleBuffFromat = Image_R8G8B8A8;
                rescaleType = ResizeRgbaToRgba;
                break;
            case DXGI_FORMAT_A8_UNORM:
                rescaleBuffFromat = Image_A8;
                rescaleType = ResizeGray;
                break;
            default:
                convert = true;
                break;
            }
        }
        if (swMipGen && !Render_D3D1x_IsD3DFormatMipGenCompatible(GetTextureFormat()->pMapping->D3DFormat))
        {
            convert = true;
        }
    }
}
}
}
}   // namespace f4m_142145520

// @f4 0x142145590
// Scaleform::Render::D3D1x::TextureManager::initTextureFormats   d3d1x_texture.cpp:813
namespace f4m_1421455a0 {
extern const void* DAT_142ebb768[];
namespace Scaleform {
class MemoryHeap {
public:
    void* AllocAutoHeap(const void* owner, size_t bytes, const unsigned int* stat) {
        typedef void* (*Allocate)(MemoryHeap*, const void*, size_t, const unsigned int*);
        return reinterpret_cast<Allocate>((*reinterpret_cast<void***>(this))[14])(this, owner, bytes, stat);
    }
};
template<class T, int Stat> struct AllocatorLH {};
struct ArrayDefaultPolicy {};
template<class T, class Allocator, class Policy> struct ArrayDataBase {
    T* Data;
    size_t Size, Capacity;
    void Reserve(const void* heapAddress, size_t capacity);
    void PushBack(T value) {
        size_t size = Size + 1;
        if (size < Size) {
            if (size < Capacity / 2) Reserve(this, size);
        } else if (size > Capacity) {
            Reserve(this, size + size / 4);
        }
        Size = size;
        new (Data + size - 1) T(value);
    }
};
namespace Render {
struct TextureFormat;
namespace D3D1x {
struct FormatMapping {
    unsigned int Format;
    DXGI_FORMAT D3DFormat;
    unsigned int BytesPerPixel;
    D3D_FEATURE_LEVEL FeatureLevel;
    void* CopyFunction;
    void* UncopyFunction;
};
struct NativeTextureFormat {
    const void* VTable;
    const FormatMapping* pMapping;
    unsigned int Flags;
    NativeTextureFormat(const FormatMapping* mapping) : VTable(DAT_142ebb768), pMapping(mapping), Flags(0) {}
};
class TextureManager {
    void initTextureFormats();
    ID3D11Device* Device() const { return *reinterpret_cast<ID3D11Device* const*>(reinterpret_cast<const char*>(this) + 0xb0); }
    ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>& Formats() { return *reinterpret_cast<ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>*>(reinterpret_cast<char*>(this) + 0x68); }
};
}}}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern Scaleform::Render::D3D1x::FormatMapping Render_D3D1x_TextureFormatMapping[];
extern const void* DAT_142ebb768[];
// src: PC_PDB_2019 0x1421455a0
void Scaleform::Render::D3D1x::TextureManager::initTextureFormats()
{
    D3D_FEATURE_LEVEL level = Device()->GetFeatureLevel();
    for (FormatMapping* mapping = Render_D3D1x_TextureFormatMapping; mapping->Format; ++mapping) {
        if (level < mapping->FeatureLevel) continue;
        unsigned int support;
        if (FAILED(Device()->CheckFormatSupport(mapping->D3DFormat, &support))) continue;
        if (!(support & D3D11_FORMAT_SUPPORT_TEXTURE2D)) continue;
        unsigned int stat = 72;
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(NativeTextureFormat), &stat);
        NativeTextureFormat* format = new (memory) NativeTextureFormat(mapping);
        ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>& formats = Formats();
        size_t size = formats.Size + 1;
        if (size < formats.Size) {
            if (size < formats.Capacity / 2) formats.Reserve(&formats, size);
        } else if (size > formats.Capacity) {
            formats.Reserve(&formats, size + size / 4);
        }
        formats.Size = size;
        new (formats.Data + size - 1) TextureFormat*(reinterpret_cast<TextureFormat*>(format));
        while ((mapping + 1)->Format == mapping->Format) ++mapping;
    }
}
}   // namespace f4m_1421455a0
