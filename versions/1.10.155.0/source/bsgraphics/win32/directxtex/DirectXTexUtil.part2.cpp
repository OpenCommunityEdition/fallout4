#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <windows.h>
#include <dxgiformat.h>
#include <ole2.h>
#include <wincodec.h>

// @f4 0x141d38060
// DirectX::ComputePitch   directxtexutil.cpp:355
namespace f4m_141d38070 {
// src: DirectXTex (MIT License, Microsoft Corporation), ComputePitch in
// DirectXTexUtil.cpp: row and slice pitch in bytes for a format and size.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

size_t DirectX_BitsPerPixel(DXGI_FORMAT fmt); // BitsPerPixel

// same result as std::max (returns a reference to the larger value)
template <class T> static inline const T& MaxOf(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

static inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77:
    case 78: case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;
    default:
        return false;
    }
}

static inline bool IsPacked(DXGI_FORMAT fmt)
{
    return ((fmt == DXGI_FORMAT_R8G8_B8G8_UNORM) || (fmt == DXGI_FORMAT_G8R8_G8B8_UNORM));
}

void DirectX_ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, uint32_t flags)
{
    if (IsCompressed(fmt))
    {
        size_t bpb = (fmt == DXGI_FORMAT_BC1_TYPELESS
                     || fmt == DXGI_FORMAT_BC1_UNORM
                     || fmt == DXGI_FORMAT_BC1_UNORM_SRGB
                     || fmt == DXGI_FORMAT_BC4_TYPELESS
                     || fmt == DXGI_FORMAT_BC4_UNORM
                     || fmt == DXGI_FORMAT_BC4_SNORM) ? 8 : 16;
        size_t nbw = MaxOf<size_t>(1, (width + 3) / 4);
        size_t nbh = MaxOf<size_t>(1, (height + 3) / 4);
        rowPitch = nbw * bpb;

        slicePitch = rowPitch * nbh;
    }
    else if (IsPacked(fmt))
    {
        rowPitch = ((width + 1) >> 1) * 4;

        slicePitch = rowPitch * height;
    }
    else
    {
        size_t bpp;

        if (flags & 0x10000)      // CP_FLAGS_24BPP
            bpp = 24;
        else if (flags & 0x20000) // CP_FLAGS_16BPP
            bpp = 16;
        else if (flags & 0x40000) // CP_FLAGS_8BPP
            bpp = 8;
        else
            bpp = DirectX_BitsPerPixel(fmt);

        if (flags & 1) // CP_FLAGS_LEGACY_DWORD
        {
            // pitch rounded to DWORDs, as some legacy DDS files expect
            rowPitch = ((width * bpp + 31) / 32) * sizeof(uint32_t);
            slicePitch = rowPitch * height;
        }
        else
        {
            rowPitch = (width * bpp + 7) / 8;
            slicePitch = rowPitch * height;
        }
    }
}
}   // namespace f4m_141d38070

// @f4 0x141d383c0
// DirectX::Blob::Release   directxtexutil.cpp:500
namespace f4m_141d383d0 {
// src: DirectXTex (MIT License, Microsoft Corporation), Blob::Release in
// DirectXTexUtil.cpp: frees a memory blob.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

// _aligned_free through the game's memory manager
static inline void AlignedFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, true);
}

struct Blob
{
    void*  buffer;
    size_t size;
};

void DirectX_Blob_Release(Blob* self)
{
    if (self->buffer)
    {
        AlignedFree(self->buffer);
        self->buffer = 0;
    }

    self->size = 0;
}
}   // namespace f4m_141d383d0

// @f4 0x141d38430
// DirectX::GetWICCodec   directxtexutil.cpp:177
namespace f4m_141d38440 {
// src: DirectXTex (MIT License, Microsoft Corporation), _GetWICCodec in
// DirectXTexWIC.cpp: the WIC container GUID for a codec number.

struct GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

extern "C" const GUID GUID_ContainerFormatBmp_f; // GUID_ContainerFormatBmp
extern "C" const GUID GUID_ContainerFormatJpeg_f; // GUID_ContainerFormatJpeg
extern "C" const GUID GUID_ContainerFormatPng_f; // GUID_ContainerFormatPng
extern "C" const GUID GUID_ContainerFormatTiff_f; // GUID_ContainerFormatTiff
extern "C" const GUID GUID_ContainerFormatGif_f; // GUID_ContainerFormatGif
extern "C" const GUID GUID_ContainerFormatWmp_f; // GUID_ContainerFormatWmp
extern "C" const GUID GUID_ContainerFormatIco_f; // GUID_ContainerFormatIco
extern "C" const GUID GUID_NULL_f; // GUID_NULL

enum WICCodecs
{
    WIC_CODEC_BMP = 1,
    WIC_CODEC_JPEG,
    WIC_CODEC_PNG,
    WIC_CODEC_TIFF,
    WIC_CODEC_GIF,
    WIC_CODEC_WMP,
    WIC_CODEC_ICO
};

const GUID& DirectX_GetWICCodec(WICCodecs codec)
{
    switch (codec)
    {
    case WIC_CODEC_BMP:  return GUID_ContainerFormatBmp_f;
    case WIC_CODEC_JPEG: return GUID_ContainerFormatJpeg_f;
    case WIC_CODEC_PNG:  return GUID_ContainerFormatPng_f;
    case WIC_CODEC_TIFF: return GUID_ContainerFormatTiff_f;
    case WIC_CODEC_GIF:  return GUID_ContainerFormatGif_f;
    case WIC_CODEC_WMP:  return GUID_ContainerFormatWmp_f;
    case WIC_CODEC_ICO:  return GUID_ContainerFormatIco_f;
    default:             return GUID_NULL_f;
    }
}
}   // namespace f4m_141d38440

// @f4 0x141d38510
// DirectX::_DXGIToWIC   directxtexutil.cpp:82
#pragma push_macro("NDEBUG")
namespace f4m_141d38520 {
#define NDEBUG 1

struct WICTranslate
{
    GUID        wic;
    DXGI_FORMAT format;
};

extern "C" WICTranslate g_WICFormats_f[17];
extern "C" const uint64_t GUID_WICPixelFormat32bppRGBA[2];
extern "C" const uint64_t GUID_WICPixelFormat32bppGrayFloat[2];
extern "C" const uint64_t GUID_WICPixelFormat16bppGray[2];
extern "C" const uint64_t GUID_WICPixelFormat32bppBGRA[2];
extern "C" const uint64_t GUID_WICPixelFormat32bppBGR[2];
extern "C" const uint64_t GUID_NULL_f[2];

namespace DirectX
{
    // src: PC_PDB_2019 0x141d38520
    bool _DXGIToWIC( DXGI_FORMAT format, GUID& guid )
    {
        for( size_t i=0; i < 17; ++i )
        {
            if ( g_WICFormats_f[i].format == format )
            {
                uint64_t* dst = (uint64_t*)&guid;
                const uint64_t* src = (const uint64_t*)&g_WICFormats_f[i].wic;
                dst[0] = src[0];
                dst[1] = src[1];
                return true;
            }
        }

        switch( format )
        {
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppRGBA[0];
                dst[1] = GUID_WICPixelFormat32bppRGBA[1];
            }
            return true;

        case DXGI_FORMAT_D32_FLOAT:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppGrayFloat[0];
                dst[1] = GUID_WICPixelFormat32bppGrayFloat[1];
            }
            return true;

        case DXGI_FORMAT_D16_UNORM:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat16bppGray[0];
                dst[1] = GUID_WICPixelFormat16bppGray[1];
            }
            return true;

        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppBGRA[0];
                dst[1] = GUID_WICPixelFormat32bppBGRA[1];
            }
            return true;

        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppBGR[0];
                dst[1] = GUID_WICPixelFormat32bppBGR[1];
            }
            return true;

        default:
            break;
        }

        {
            uint64_t* dst = (uint64_t*)&guid;
            dst[0] = GUID_NULL_f[0];
            dst[1] = GUID_NULL_f[1];
        }
        return false;
    }
}
}   // namespace f4m_141d38520
#pragma pop_macro("NDEBUG")

// @f4 0x141d38610
// DirectX::_WICBitsPerPixel   directxtexutil.cpp:121
#pragma push_macro("NDEBUG")
#pragma push_macro("NOMINMAX")
namespace f4m_141d38620 {
#define NDEBUG 1
#define NOMINMAX

template<class T> class ScopedObject
{
public:
    explicit ScopedObject( T *p = 0 ) : _pointer(p) {}
    ~ScopedObject()
    {
        if ( _pointer )
        {
            _pointer->Release();
            _pointer = nullptr;
        }
    }

    bool IsNull() const { return (!_pointer); }

    T& operator*() { return *_pointer; }
    T* operator->() { return _pointer; }
    T** operator&() { return &_pointer; }

    T* Get() const { return _pointer; }

private:
    ScopedObject(const ScopedObject&);
    ScopedObject& operator=(const ScopedObject&);

    T* _pointer;
};

extern "C" IWICImagingFactory* s_Factory;
extern "C" const GUID CLSID_WICImagingFactory_f;
extern "C" const GUID GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70;
extern "C" const GUID GUID_e8eda601_3d48_431a_ab44_69059be88bbe;

namespace DirectX
{
    inline IWICImagingFactory* _GetWIC()
    {
        if ( s_Factory )
            return s_Factory;

        HRESULT hr = CoCreateInstance( CLSID_WICImagingFactory_f, nullptr, CLSCTX_INPROC_SERVER, GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70, (LPVOID*)&s_Factory );

        if ( FAILED(hr) )
        {
            s_Factory = nullptr;
            return nullptr;
        }

        return s_Factory;
    }

    // src: PC_PDB_2019 0x141d38620
    size_t _WICBitsPerPixel( REFGUID targetGuid )
    {
        IWICImagingFactory* pWIC = _GetWIC();
        if ( !pWIC )
            return 0;

        ScopedObject<IWICComponentInfo> cinfo;
        if ( FAILED( pWIC->CreateComponentInfo( targetGuid, &cinfo ) ) )
            return 0;

        WICComponentType type;
        if ( FAILED( cinfo->GetComponentType( &type ) ) )
            return 0;

        if ( type != WICPixelFormat )
            return 0;

        ScopedObject<IWICPixelFormatInfo> pfinfo;
        if ( FAILED( cinfo->QueryInterface( GUID_e8eda601_3d48_431a_ab44_69059be88bbe, reinterpret_cast<void**>( &pfinfo ) ) ) )
            return 0;

        UINT bpp;
        if ( FAILED( pfinfo->GetBitsPerPixel( &bpp ) ) )
            return 0;

        return bpp;
    }
}
}   // namespace f4m_141d38620
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NOMINMAX")

// @f4 0x141d38730
// DirectX::_GetWIC   directxtexutil.cpp:149
namespace f4m_141d38740 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetWIC in
// DirectXTexUtil.cpp: returns the shared WIC imaging factory, creating it on first use.

struct GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& rclsid, void* outer,
    unsigned long context, const GUID& riid, void** object);

struct IWICImagingFactory;

extern const GUID CLSID_WICImagingFactory_f; // CLSID_WICImagingFactory
extern const GUID GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70; // IID_IWICImagingFactory
extern IWICImagingFactory* s_Factory;

IWICImagingFactory* DirectX_GetWIC()
{
    if (s_Factory)
        return s_Factory;

    long hr = CoCreateInstance(CLSID_WICImagingFactory_f, 0, 1 /* CLSCTX_INPROC_SERVER */, GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70,
        (void**)&s_Factory);
    if (hr < 0)
    {
        s_Factory = 0;
        return 0;
    }

    return s_Factory;
}
}   // namespace f4m_141d38740

// @f4 0x141d387c0
// ScopedObject<IWICComponentInfo>::~ScopedObject<IWICComponentInfo>   scoped.h:48
namespace f4m_141d387d0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectHolder
{
    VirtualObject* object;
};

void ScopedObject_dtor(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown010();
        holder->object = NULL;
    }
}
}   // namespace f4m_141d387d0

// @f4 0x141d387f0
// ScopedObject<IWICPixelFormatInfo>::~ScopedObject<IWICPixelFormatInfo>   scoped.h:48
namespace f4m_141d38800 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_dtor_2(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d38800
