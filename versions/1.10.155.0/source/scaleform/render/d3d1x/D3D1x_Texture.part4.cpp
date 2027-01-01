#include "f4_common.h"
#include <string.h>

// @f4 0x1421429d0
// Scaleform::Render::D3D1x::TextureManager::TextureManager   d3d1x_texture.cpp:620
namespace f4m_1421429e0 {
// Render::D3D1x::TextureManager vftables (RefCountBase part, ImageUpdateSync part)
extern const void* const DAT_142ebb860[];
extern const void* const DAT_142ebb938[];

struct ID3D11SamplerState;
struct ID3D11Resource;
struct ID3D11View;
struct ID3D11DeviceContext;

struct D3D11_SAMPLER_DESC
{
    int Filter;
    int AddressU;
    int AddressV;
    int AddressW;
    float MipLODBias;
    unsigned MaxAnisotropy;
    int ComparisonFunc;
    float BorderColor[4];
    float MinLOD;
    float MaxLOD;
};

// stand-in: only the slot at 0xb8 is reached here
struct ID3D11Device
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual long __stdcall CreateSamplerState(const D3D11_SAMPLER_DESC* pSamplerDesc, ID3D11SamplerState** ppSamplerState);
};

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    template <int A, int B, int C>
    struct ArrayConstPolicy
    {
        ArrayConstPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class TextureCache;
        class Texture;
        class Palette;

        enum ImageFormat
        {
            Image_None
        };

        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        class MappedTextureBase
        {
        public:
            MappedTextureBase() : pTexture(0), StartMipLevel(0), LevelCount(0) {}
            virtual ~MappedTextureBase();

            Texture* pTexture;
            unsigned StartMipLevel;
            unsigned LevelCount;
            ImageData Data;
            ImagePlane Planes[4];
        };

        // stand-in without virtuals: the game's TextureManager vftables have no symbol-map names,
        // so the D3D1x ctor stores them by hand.
        class TextureManager
        {
        public:
            TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* texCache);

            const void* const* vfptr;
            void* unk08;
            const void* const* vfptr10;
            void* unk18[19];
        };

        namespace D3D1x
        {
            class MappedTexture : public MappedTextureBase
            {
            public:
                virtual ~MappedTexture();
            };

            class TextureManager : public Render::TextureManager
            {
            public:
                TextureManager(ID3D11Device* pdevice, ID3D11DeviceContext* pcontext, void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* texCache);

            private:
                void initTextureFormats();

            public:
                ID3D11Device* pDevice;
                ID3D11DeviceContext* pDeviceContext;
                MappedTexture MappedTexture0;
                ArrayLH<ID3D11Resource*, 72, ArrayConstPolicy<8, 8, 0> > D3DTextureKillList;
                ArrayLH<ID3D11View*, 72, ArrayConstPolicy<8, 8, 0> > D3DTexViewKillList;
                ID3D11SamplerState* SamplerStates[4];
                ID3D11SamplerState* CurrentSamplers[4];
                ID3D11View* CurrentTextures[4];
            };

            // src: PC_PDB_2019 0x1421429e0
            TextureManager::TextureManager(ID3D11Device* pdevice, ID3D11DeviceContext* pcontext, void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* texCache)
                : Render::TextureManager(renderThreadId, commandQueue, texCache), pDevice(pdevice), pDeviceContext((vfptr = DAT_142ebb860, vfptr10 = DAT_142ebb938, pcontext))
            {
                initTextureFormats();
                memset(SamplerStates, 0, sizeof(SamplerStates));
                for (unsigned wrapMode = 0; wrapMode < 2; wrapMode++)
                {
                    for (unsigned sampleMode = 0; sampleMode < 2; sampleMode++)
                    {
                        D3D11_SAMPLER_DESC sdesc;
                        memset(&sdesc, 0, sizeof(sdesc));
                        sdesc.Filter = ((sampleMode & 0x7FFFFFFF) != 1) ? 0 : 0x15;
                        if (wrapMode)
                            sdesc.AddressU = sdesc.AddressV = 3;
                        else
                            sdesc.AddressU = sdesc.AddressV = 1;
                        sdesc.AddressW = 3;
                        sdesc.ComparisonFunc = 8;
                        sdesc.MaxLOD = 3.402823466e+38F;
                        sdesc.MipLODBias = -0.75f;
                        sdesc.MaxAnisotropy = 1;
                        pDevice->CreateSamplerState(&sdesc, &SamplerStates[(UByte)(UByte(sampleMode << 1) | UByte(wrapMode))]);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421429e0

// @f4 0x1421436d0
// Scaleform::Render::D3D1x::TextureManager::CreateDepthStencilSurface   d3d1x_texture.cpp:953
namespace f4m_1421436e0 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::DepthStencilSurface, Render::D3D1x::DepthStencilSurface vftables
extern const void* const DAT_142ebb728[];
extern const void* const DAT_142ebb840[];

struct IUnknown
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct DXGI_SAMPLE_DESC
{
    unsigned int Count;
    unsigned int Quality;
};

struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    int Format;
    DXGI_SAMPLE_DESC SampleDesc;
    int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

struct ID3D11DeviceChild : public IUnknown
{
    virtual void __stdcall GetDevice() = 0;
    virtual void __stdcall GetPrivateData() = 0;
    virtual void __stdcall SetPrivateData() = 0;
    virtual void __stdcall SetPrivateDataInterface() = 0;
};

struct ID3D11Resource : public ID3D11DeviceChild
{
    virtual void __stdcall GetType() = 0;
    virtual void __stdcall SetEvictionPriority() = 0;
    virtual void __stdcall GetEvictionPriority() = 0;
};

struct ID3D11Texture2D : public ID3D11Resource
{
    virtual void __stdcall GetDesc(D3D11_TEXTURE2D_DESC* pDesc) = 0;
};

struct ID3D11DepthStencilView;

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        class TextureManagerLocks : public RefCountBase<TextureManagerLocks, 72>
        {
        };

        class Texture
        {
        public:
            enum CreateState
            {
                State_InitPending,
                State_InitFailed,
                State_Valid
            };
        };

        class SF_NOVTABLE DepthStencilSurface : public RefCountBase<DepthStencilSurface, 72>, public ListNode<DepthStencilSurface>
        {
        public:
            DepthStencilSurface(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size)
                : pManagerLocks((*reinterpret_cast<const void* const**>(this) = DAT_142ebb728, pmanagerLocks)), State(Texture::State_InitPending), ISize(size)
            {
            }

            Ptr<TextureManagerLocks> pManagerLocks;
            Texture::CreateState State;
            Size<unsigned long> ISize;
        };

        class TextureCache;
        class ThreadCommandQueue;

        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        class TextureManager : public RefCountBase<TextureManager, 72>, public ImageUpdateSync
        {
        public:
            virtual DepthStencilSurface* CreateDepthStencilSurface(ID3D11Texture2D* psurface);

            void* unk18;
            void* unk20;
            void* unk28;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            TextureCache* pTextureCache;
            TextureManagerLocks* pLocks;
        };

        namespace D3D1x
        {
            class SF_NOVTABLE DepthStencilSurface : public Render::DepthStencilSurface
            {
            public:
                DepthStencilSurface(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size)
                    : Render::DepthStencilSurface(pmanagerLocks, size), pDepthStencilSurface((*reinterpret_cast<const void* const**>(this) = DAT_142ebb840, (ID3D11Texture2D*)0)), pDSView(0)
                {
                }

                static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(72)); }
                static void operator delete(void* p, const void* paddr);

                ID3D11Texture2D* pDepthStencilSurface;
                ID3D11DepthStencilView* pDSView;
            };

            class TextureManager : public Render::TextureManager
            {
            public:
                virtual Render::DepthStencilSurface* CreateDepthStencilSurface(ID3D11Texture2D* psurface);
            };

            // src: PC_PDB_2019 0x1421436e0
            Render::DepthStencilSurface* TextureManager::CreateDepthStencilSurface(ID3D11Texture2D* psurface)
            {
                if (!psurface)
                    return 0;
                psurface->AddRef();
                D3D11_TEXTURE2D_DESC desc;
                psurface->GetDesc(&desc);
                D3D1x::DepthStencilSurface* pdss = new (this) D3D1x::DepthStencilSurface(pLocks, Size<unsigned long>(desc.Width, desc.Height));
                pdss->pDepthStencilSurface = psurface;
                pdss->State = Texture::State_Valid;
                return pdss;
            }
        }
    }
}
}   // namespace f4m_1421436e0

// @f4 0x1421443d0
// Scaleform::Render::D3D1x::MappedTexture::Map   d3d1x_texture.cpp:475
namespace f4m_1421443e0 {
// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_Texture.cpp:462 (MappedTexture::Map), Src/Render/D3D1x/D3D1x_Texture.h:65,128,145;
//      Src/Render/Render_Image.h:251 (ImagePlane), :471 (ImageData), :746 (MappedTextureBase), :788 (Texture), :1810;
//      Src/Kernel/SF_RefCount.h (Ptr), Src/Kernel/SF_Alg.h (Max), Src/Kernel/SF_Debug.h:105 (SF_DEBUG_WARNONCE)
// src: PC_PDB_2019 0x1421443e0


// Direct3D 11 interfaces, declared locally with their vtable slot order.
// Q14: methods this function does not call are VirtualSlotNN placeholders; IUnknown's QueryInterface is one of them.
struct ID3D11Resource;
struct ID3D11Texture2D;

struct D3D11_TEXTURE2D_DESC
{
    unsigned Width;
    unsigned Height;
    unsigned MipLevels;
    unsigned ArraySize;
    unsigned Format;
    unsigned SampleCount;
    unsigned SampleQuality;
    unsigned Usage;
    unsigned BindFlags;
    unsigned CPUAccessFlags;
    unsigned MiscFlags;
};

struct D3D11_MAPPED_SUBRESOURCE
{
    void*    pData;
    unsigned RowPitch;
    unsigned DepthPitch;
};

enum D3D11_USAGE      { D3D11_USAGE_STAGING = 3 };
enum D3D11_CPU_ACCESS { D3D11_CPU_ACCESS_WRITE = 0x10000 };
enum D3D11_MAP        { D3D11_MAP_WRITE = 2 };
enum D3D_FEATURE_LEVEL { D3D_FEATURE_LEVEL_10_0 = 0xa000 };

struct IUnknown
{
    virtual long          VirtualSlot00() = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11DeviceChild : public IUnknown
{
    virtual void VirtualSlot03() = 0;
    virtual long VirtualSlot04() = 0;
    virtual long VirtualSlot05() = 0;
    virtual long VirtualSlot06() = 0;
};

struct ID3D11Resource : public ID3D11DeviceChild
{
    virtual void     VirtualSlot07() = 0;
    virtual void     VirtualSlot08() = 0;
    virtual unsigned VirtualSlot09() = 0;
};

struct ID3D11Texture2D : public ID3D11Resource
{
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc) = 0;
};

struct ID3D11Device : public IUnknown
{
    virtual long VirtualSlot03() = 0;
    virtual long VirtualSlot04() = 0;
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const void* pInitialData, ID3D11Texture2D** ppTexture2D) = 0;
    virtual long VirtualSlot06() = 0;
    virtual long VirtualSlot07() = 0;
    virtual long VirtualSlot08() = 0;
    virtual long VirtualSlot09() = 0;
    virtual long VirtualSlot10() = 0;
    virtual long VirtualSlot11() = 0;
    virtual long VirtualSlot12() = 0;
    virtual long VirtualSlot13() = 0;
    virtual long VirtualSlot14() = 0;
    virtual long VirtualSlot15() = 0;
    virtual long VirtualSlot16() = 0;
    virtual long VirtualSlot17() = 0;
    virtual long VirtualSlot18() = 0;
    virtual long VirtualSlot19() = 0;
    virtual long VirtualSlot20() = 0;
    virtual long VirtualSlot21() = 0;
    virtual long VirtualSlot22() = 0;
    virtual long VirtualSlot23() = 0;
    virtual long VirtualSlot24() = 0;
    virtual long VirtualSlot25() = 0;
    virtual long VirtualSlot26() = 0;
    virtual long VirtualSlot27() = 0;
    virtual long VirtualSlot28() = 0;
    virtual long VirtualSlot29() = 0;
    virtual long VirtualSlot30() = 0;
    virtual long VirtualSlot31() = 0;
    virtual long VirtualSlot32() = 0;
    virtual long VirtualSlot33() = 0;
    virtual long VirtualSlot34() = 0;
    virtual long VirtualSlot35() = 0;
    virtual long VirtualSlot36() = 0;
    virtual D3D_FEATURE_LEVEL GetFeatureLevel() = 0;
};

struct ID3D11DeviceContext : public ID3D11DeviceChild
{
    virtual void VirtualSlot07() = 0;
    virtual void VirtualSlot08() = 0;
    virtual void VirtualSlot09() = 0;
    virtual void VirtualSlot10() = 0;
    virtual void VirtualSlot11() = 0;
    virtual void VirtualSlot12() = 0;
    virtual void VirtualSlot13() = 0;
    virtual long Map(ID3D11Resource* pResource, unsigned Subresource, D3D11_MAP MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE* pMappedResource) = 0;
    virtual void VirtualSlot15() = 0;
    virtual void VirtualSlot16() = 0;
    virtual void VirtualSlot17() = 0;
    virtual void VirtualSlot18() = 0;
    virtual void VirtualSlot19() = 0;
    virtual void VirtualSlot20() = 0;
    virtual void VirtualSlot21() = 0;
    virtual void VirtualSlot22() = 0;
    virtual void VirtualSlot23() = 0;
    virtual void VirtualSlot24() = 0;
    virtual void VirtualSlot25() = 0;
    virtual void VirtualSlot26() = 0;
    virtual void VirtualSlot27() = 0;
    virtual void VirtualSlot28() = 0;
    virtual void VirtualSlot29() = 0;
    virtual void VirtualSlot30() = 0;
    virtual void VirtualSlot31() = 0;
    virtual void VirtualSlot32() = 0;
    virtual void VirtualSlot33() = 0;
    virtual void VirtualSlot34() = 0;
    virtual void VirtualSlot35() = 0;
    virtual void VirtualSlot36() = 0;
    virtual void VirtualSlot37() = 0;
    virtual void VirtualSlot38() = 0;
    virtual void VirtualSlot39() = 0;
    virtual void VirtualSlot40() = 0;
    virtual void VirtualSlot41() = 0;
    virtual void VirtualSlot42() = 0;
    virtual void VirtualSlot43() = 0;
    virtual void VirtualSlot44() = 0;
    virtual void VirtualSlot45() = 0;
    virtual void VirtualSlot46() = 0;
    virtual void CopyResource(ID3D11Resource* pDstResource, ID3D11Resource* pSrcResource) = 0;
};

// MappedTexture::Map's function-local statics (constant-initialised, no guard in the game):
// Q14: written as file-scope placeholders; the PDB names them checkHandleCopyResource, canHandleCopyResource
//      and SF_DEBUG_WARNONCE's warned.
extern bool checkHandleCopyResource_f;  // checkHandleCopyResource = false
extern bool canHandleCopyResource_f;  // canHandleCopyResource = true
extern bool warned_f;  // warned = false

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;
typedef unsigned short   UInt16;
typedef unsigned long    UInt32;

namespace Alg {
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

class RefCountImplCore
{
protected:
    int RefCount;
public:
    virtual ~RefCountImplCore();
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* operator -> () const { return pObject; }
};

namespace Render {

enum ImageFormat { Image_None = 0 };

enum ImageUse
{
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_RenderTarget    = 0x0400
};

template <class T>
class Size
{
public:
    T Width;
    T Height;
    Size(T width, T height) : Width(width), Height(height) { }
};
typedef Size<UInt32> ImageSize;

struct ImagePlane
{
    UInt32  Width, Height;
    UPInt   Pitch;
    UPInt   DataSize;
    UByte*  pData;

    ImagePlane(const ImageSize& sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
        : Width(sz.Width), Height(sz.Height), Pitch(pitch), DataSize(dataSize), pData(pdata) { }

    ImageSize GetSize() const
    {
        return ImageSize(Width, Height);
    }
    void SetNextMipSize()
    {
        Width  = Alg::Max<UInt32>(1, Width/2);
        Height = Alg::Max<UInt32>(1, Height/2);
    }
    void operator = (const ImagePlane& src)
    {
        Width   = src.Width;
        Height  = src.Height;
        Pitch   = src.Pitch;
        DataSize= src.DataSize;
        pData   = src.pData;
    }
};

class Palette;

class ImageData
{
public:
    ImageFormat   Format;
    unsigned      Use;
    UByte         Flags;
    UByte         LevelCount;
    UInt16        RawPlaneCount;
    ImagePlane*   pPlanes;
    Palette*      pPalette;     // Q14: Ptr<Palette> in the library; a plain pointer here, this function never touches it

    enum { Flag_SeparateMipmaps = 0x01 };

private:
    ImagePlane    Plane0;

    bool allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps = false);

public:
    void Clear();

    bool Initialize(ImageFormat format, unsigned mipLevels, bool separateMipmaps = false)
    {
        Clear();
        return allocPlanes(format, mipLevels, separateMipmaps);
    }
    void Initialize(ImageFormat format, unsigned mipLevels,
                    ImagePlane* pplanes, unsigned planeCount, bool separateMipmaps = false)
    {
        Clear();
        Format        = format;
        LevelCount    = (UByte)mipLevels;
        pPlanes       = pplanes;
        RawPlaneCount = (UInt16)planeCount;
        if (separateMipmaps)
            Flags |= Flag_SeparateMipmaps;
        if (pplanes && planeCount == 1)
            Plane0 = pplanes[0];
    }
    void SetPlane(unsigned plane, const ImagePlane& src)
    {
        pPlanes[plane] = src;
    }
    ImageFormat GetFormat() const { return Format; }

    static unsigned GetFormatPlaneCount(ImageFormat fmt);
    static UPInt    GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane = 0);
};

class Texture;
class TextureManager;

class TextureManagerLocks : public RefCountImplCore
{
public:
    TextureManager* pManager;
};

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase();
    virtual bool Map(Texture* ptexture, unsigned mipLevel, unsigned levelCount) = 0;

    Texture*    pTexture;
    unsigned    StartMipLevel;
    int         LevelCount;
    ImageData   Data;

    enum { PlaneReserveSize = 4 };
    ImagePlane  Planes[PlaneReserveSize];
};

class Texture : public RefCountImplCore, public ListNode<Texture>
{
public:
    virtual bool        Initialize() = 0;
    virtual bool        IsValid() const = 0;
    virtual void*       GetImage() const = 0;   // Q14: returns Image* in the library; not called here
    virtual ImageFormat GetFormat() const = 0;
    virtual ImageFormat GetImageFormat() const;

    unsigned GetMipmapCount() const { return (Use & ImageUse_GenMipmaps) ? 1 : MipLevels; }
    unsigned GetPlaneCount() const
    {
        return ImageData::GetFormatPlaneCount(GetFormat()) * GetMipmapCount();
    }

    TextureManagerLocks*  pManagerLocks;   // Q14: Ptr<TextureManagerLocks> in the library; only read through here
    void*                 pImage;
    ImageSize             ImgSize;
    int                   State;
    UByte                 MipLevels;
    UByte                 TextureCount;
    UInt16                Use;
    UByte                 TextureFlags;
    MappedTextureBase*    pMap;
    const void*           pFormat;
};

class TextureManager : public RefCountImplCore
{
    UByte  BaseFields[0xa0];   // ImageUpdateSync base, service command, queues and lists: not used here
};

namespace D3D1x {

class TextureManager;

class Texture : public Render::Texture
{
public:
    struct HWTextureDesc
    {
        ImageSize           Size;
        ID3D11Texture2D*    pTexture;
        void*               pView;
        ID3D11Texture2D*    pStagingTexture;
    };

    HWTextureDesc*  pTextures;

    TextureManager* GetManager() const { return (TextureManager*)pManagerLocks->pManager; }
};

class TextureManager : public Render::TextureManager
{
    ID3D11Device*         pDevice;
    ID3D11DeviceContext*  pDeviceContext;
public:
    ID3D11Device*         GetDevice() const        { return pDevice; }
    ID3D11DeviceContext*  GetDeviceContext() const { return pDeviceContext; }
};

class MappedTexture : public MappedTextureBase
{
public:
    virtual bool Map(Render::Texture* ptexture, unsigned mipLevel, unsigned levelCount);
};

// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_Texture.cpp:462
bool MappedTexture::Map(Render::Texture* ptexture, unsigned mipLevel, unsigned levelCount)
{
    if (levelCount <= PlaneReserveSize)
        Data.Initialize(ptexture->GetImageFormat(), levelCount, Planes, ptexture->GetPlaneCount(), true);
    else if (!Data.Initialize(ptexture->GetImageFormat(), levelCount, true))
        return false;

    // Q14: the library writes reinterpret_cast; D3D1x::Texture derives from Render::Texture at offset 0, so static_cast is the same conversion.
    D3D1x::Texture* d3dTexture                = static_cast<Texture*>(ptexture);
    TextureManager* pmgr                      = d3dTexture->GetManager();
    Ptr<ID3D11Device> pdevice                 = pmgr->GetDevice();
    Ptr<ID3D11DeviceContext> pdeviceContext   = pmgr->GetDeviceContext();
    pTexture                                  = ptexture;
    StartMipLevel                             = mipLevel;
    LevelCount                                = levelCount;

    unsigned textureCount = ptexture->TextureCount;

    for (unsigned itex = 0; itex < textureCount; itex++)
    {
        Texture::HWTextureDesc& tdesc = d3dTexture->pTextures[itex];
        ImagePlane              plane(tdesc.Size, 0);

        for (unsigned i = 0; i < StartMipLevel; i++)
            plane.SetNextMipSize();

        D3D11_TEXTURE2D_DESC inputDesc;
        tdesc.pTexture->GetDesc(&inputDesc);
        D3D11_TEXTURE2D_DESC stagingDesc;
        memcpy(&stagingDesc, &inputDesc, sizeof inputDesc);
        stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        stagingDesc.Usage          = D3D11_USAGE_STAGING;
        stagingDesc.BindFlags      = 0;

        if (!tdesc.pStagingTexture)
        {
            if (pdevice->CreateTexture2D(&stagingDesc, 0, &tdesc.pStagingTexture) < 0)
                return false;
        }

        // Render targets are updated by the GPU, so their contents are copied back to the staging texture
        // when the device's feature level supports it.
        if ((ptexture->Use & (ImageUse_MapRenderThread|ImageUse_RenderTarget)) == (ImageUse_MapRenderThread|ImageUse_RenderTarget))
        {
            if (!checkHandleCopyResource_f)
            {
                canHandleCopyResource_f = pdevice->GetFeatureLevel() >= D3D_FEATURE_LEVEL_10_0;
                checkHandleCopyResource_f = true;
            }

            // SF_DEBUG_WARNONCE(!canHandleCopyResource, ...): the shipping build keeps only the flag.
            if (!warned_f)
                warned_f = !canHandleCopyResource_f;

            if (canHandleCopyResource_f)
                pdeviceContext->CopyResource(tdesc.pStagingTexture, tdesc.pTexture);
        }

        for (unsigned level = 0; level < levelCount; level++)
        {
            D3D11_MAPPED_SUBRESOURCE mappedResource;
            if (pdeviceContext->Map(tdesc.pStagingTexture, level, D3D11_MAP_WRITE, 0, &mappedResource) >= 0)
            {
                plane.Pitch    = mappedResource.RowPitch;
                plane.pData    = (UByte*)mappedResource.pData;
                plane.DataSize = ImageData::GetMipLevelSize(Data.GetFormat(), plane.GetSize(), itex);
            }
            else
            {
                plane.Pitch    = 0;
                plane.pData    = 0;
                plane.DataSize = 0;
                return false;
            }

            Data.SetPlane(level * textureCount + itex, plane);
            plane.SetNextMipSize();
        }
    }

    pTexture->pMap = this;
    return true;
}

}}}
}   // namespace f4m_1421443e0
