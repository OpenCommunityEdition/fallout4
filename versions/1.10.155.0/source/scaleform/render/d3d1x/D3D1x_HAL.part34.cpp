#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214a4c0
// Scaleform::Render::D3D1x::HAL::CreateTempRenderTarget   d3d1x_hal.cpp:754
namespace f4m_14214a4d0 {
// src: PC_PDB_2019 0x14214a4d0 (function name; parameter names size and needsStencil; local name prtView)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class RefCountVImpl: the same count with virtual AddRef and Release at slots 0x008 and 0x010)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; a pointer or another Ptr is taken with a reference, a reference
    // as it is). Written after the Scaleform GFx 4.3 source.
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        const Ptr<T>& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }
        const Ptr<T>& operator=(T& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }
        T*& GetRawRef() { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Size: only the copy constructor and the setter it calls are used here)
        template <class T>
        class Size
        {
        public:
            Size(const Size<T>& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class Texture: the image size sits at +0x30)
        class Texture
        {
        public:
            virtual ~Texture();

            ImageSize GetSize() const { return ImgSize; }

            unsigned char unknown008[0x28];
            ImageSize ImgSize;                      // +0x30
        };

        class DepthStencilBuffer;

        // src: PDB 1.10.155 (class RenderBuffer: a RefCountVImpl with the render target data pointer)
        class RenderBuffer : public RefCountVImpl
        {
        public:
            // src: PDB 1.10.155 (class RenderBuffer::RenderTargetData: a polymorphic record, the buffer at +0x8, the depth stencil buffer at +0x10)
            class RenderTargetData
            {
            public:
                virtual ~RenderTargetData();

                RenderBuffer* pBuffer;                          // +0x8
                Ptr<DepthStencilBuffer> pDepthStencilBuffer;    // +0x10
                unsigned __int64 CacheID;                       // +0x18
            };

            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }

            unsigned char unknown010[0x10];
            RenderTargetData* pRenderTargetData;    // +0x20
        };

        // src: PDB 1.10.155 (class RenderTarget: GetTexture is virtual slot 3)
        class RenderTarget : public RenderBuffer
        {
        public:
            virtual Texture* GetTexture() const;
        };

        // src: PDB 1.10.155 (class DepthStencilSurface: the surface views of the renderer sit in its derived class)
        class DepthStencilSurface
        {
        public:
            unsigned char unknown000[0x40];
        };

        // src: PDB 1.10.155 (class DepthStencilBuffer: GetSurface is virtual slot 3)
        class DepthStencilBuffer : public RenderBuffer
        {
        public:
            virtual DepthStencilSurface* GetSurface() const;
        };

        // src: PDB 1.10.155 (class RenderBufferManager: the slots 0x08 to 0x30 are not used here)
        class RenderBufferManager : public RefCountBase<RenderBufferManager, 72>
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size) = 0;
            virtual DepthStencilBuffer* CreateDepthStencilBuffer(const ImageSize& size, bool temporary) = 0;
        };

        namespace D3D1x
        {
            class ShaderManager;
            class ShaderInterface;

            // src: PDB 1.10.155 (class Texture of the renderer: the hardware texture descriptors)
            class Texture : public Render::Texture
            {
            public:
                // src: PDB 1.10.155 (struct Texture::HWTextureDesc)
                struct HWTextureDesc
                {
                    ImageSize Size;
                    ID3D11Texture2D* pTexture;              // +0x8
                    ID3D11ShaderResourceView* pView;        // +0x10
                    ID3D11Texture2D* pStagingTexture;       // +0x18
                };

                unsigned char unknown038[0x20];
                HWTextureDesc* pTextures;                   // +0x58
                HWTextureDesc Texture0;                     // +0x60
            };

            // src: PDB 1.10.155 (class DepthStencilSurface of the renderer: the depth stencil view)
            class DepthStencilSurface : public Render::DepthStencilSurface
            {
            public:
                ID3D11DepthStencilView* pDepthStencilSurfaceView;       // +0x40
            };

            // src: PDB 1.10.155 (class RenderTargetData of the renderer: the two views)
            class RenderTargetData : public RenderBuffer::RenderTargetData
            {
            public:
                static void UpdateData(RenderBuffer* prt, ID3D11View* prtView, DepthStencilBuffer* pdsb, ID3D11View* pdsView);

                ID3D11View* pRenderSurface;                 // +0x20
                ID3D11View* pDSSurface;                     // +0x28
            };
        }

        // src: PDB 1.10.155 (class HAL: the render buffer manager sits at +0xa0; the slots are named by their offset except CreateTempRenderTarget)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;

            unsigned char gap010[0x90];
            Ptr<RenderBufferManager> pRenderBufferManager;      // +0xa0
        };

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state fills the space up to the renderer's members)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            unsigned char gap0a8[0x385e0];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class HAL of the renderer: the device sits at +0x38688)
            class HAL : public ShaderHAL<ShaderManager, ShaderInterface>
            {
            public:
                virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil);

                ID3D11Device* pDevice;                      // +0x38688
            };

            // src: PC_PDB_2019 0x14214a4d0
            RenderTarget* HAL::CreateTempRenderTarget(const ImageSize& size, bool needsStencil)
            {
                RenderTarget* renderTarget = pRenderBufferManager->CreateTempRenderTarget(size);
                if (!renderTarget)
                    return 0;

                RenderTargetData* targetData = static_cast<RenderTargetData*>(renderTarget->GetRenderTargetData());
                if (targetData && (!needsStencil || targetData->pDepthStencilBuffer))
                    return renderTarget;

                Texture* texture = static_cast<Texture*>(renderTarget->GetTexture());

                Ptr<ID3D11RenderTargetView> prtView;
                ID3D11DepthStencilView* depthView = 0;
                if (FAILED(pDevice->CreateRenderTargetView(texture->pTextures[0].pTexture, 0, &prtView.GetRawRef())))
                    return 0;

                Ptr<DepthStencilBuffer> depthBuffer = 0;
                if (needsStencil)
                {
                    depthBuffer = *pRenderBufferManager->CreateDepthStencilBuffer(texture->GetSize(), true);
                    if (depthBuffer)
                    {
                        DepthStencilSurface* depthSurface = static_cast<DepthStencilSurface*>(depthBuffer->GetSurface());
                        if (depthSurface)
                            depthView = depthSurface->pDepthStencilSurfaceView;
                    }
                }

                RenderTargetData::UpdateData(renderTarget, prtView, depthBuffer, depthView);
                return renderTarget;
            }
        }
    }
}
}   // namespace f4m_14214a4d0
