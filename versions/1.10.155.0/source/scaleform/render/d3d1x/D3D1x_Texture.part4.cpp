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

