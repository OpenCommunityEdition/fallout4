#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <type_traits>

// @f4 0x1421531f0
// Scaleform::Render::D3D1x::HAL::createDefaultRenderBuffer   d3d1x_hal.cpp:929
namespace f4m_142153200 {
namespace Scaleform
{
template <class T>
class Ptr
{
public:
    Ptr() : pObject(nullptr) {}
    explicit Ptr(T* object) : pObject(object) {}
    void Release()
    {
        if (pObject)
            pObject->Release();
    }

    void Pick(T* object)
    {
        Release();
        pObject = object;
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    T*& GetRawRef() { return pObject; }

private:
    T* pObject;
};

struct AllocInfo
{
    unsigned StatId;
};

// src: reasoned name for the allocation category shared by both buffers.
enum { StatRender_RenderBuffer_Mem = 72 };

struct MemoryHeap;
struct MemoryHeapVTable
{
    typedef void (*Slot)(MemoryHeap*);
    Slot precedingMethods[14];
    void* (*AllocAutoHeap)(MemoryHeap*, const void*, size_t, const AllocInfo*);
};

struct MemoryHeap
{
    const MemoryHeapVTable* Methods;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
    RefCountImplCore() : RefCount(1) {}

private:
    volatile int RefCount;
};

namespace Render
{
template <class T>
struct Size
{
    T Width;
    T Height;

    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}

    Size& operator=(const Size& other)
    {
        Width = other.Width;
        Height = other.Height;
        return *this;
    }
};

struct RenderBufferManager;
class TextureManager;

enum RenderBufferType
{
    RBuffer_Default = 1,
    RBuffer_DepthStencil = 5
};

class RenderBuffer;
struct RenderBufferVTable
{
    void* (*DeletingDestructor)(RenderBuffer*, unsigned);
    void (*AddRef)(RenderBuffer*);
    void (*Release)(RenderBuffer*);
};

// src: reasoned identification of the RenderBuffer, RenderTarget, and DepthStencilBuffer tables.
extern "C" const RenderBufferVTable DAT_142ebb990;
extern "C" const RenderBufferVTable DAT_142ebb9a8;
extern "C" const RenderBufferVTable DAT_142ebb9d8;

class RenderBuffer : public RefCountImplCore
{
public:
    virtual ~RenderBuffer();
    virtual void AddRef();

    virtual void Release();

protected:
    RenderBuffer(const RenderBufferVTable& methods, RenderBufferType type, RenderBufferManager* manager,
                 const Size<unsigned long>& size)
    {
        SetMethods(methods);
        Type = type;
        pManager = manager;
        pData = nullptr;
        BufferSize = Size<unsigned long>(size.Width, size.Height);
    }

    RenderBuffer(RenderBufferType type, unsigned long width, unsigned long height)
        : Type(type), pManager(nullptr), pData(nullptr), BufferSize(width, height)
    {
    }

    void SetMethods(const RenderBufferVTable& methods)
    {
        // These constructors install the external class tables on the refcount base.
        const RenderBufferVTable* table = &methods;
        memcpy(static_cast<RefCountImplCore*>(this), &table, sizeof(table));
    }

    void* operator new(size_t size, const void* owner) throw()
    {
        const AllocInfo info = {StatRender_RenderBuffer_Mem};
        MemoryHeap* heap = Scaleform_Memory_pGlobalHeap;
        return heap->Methods->AllocAutoHeap(heap, owner, size, &info);
    }

    void operator delete(void* object);
    void operator delete(void* object, const void* owner);

    RenderBufferType Type;
    RenderBufferManager* pManager;
    class RenderTargetData* pData;
    Size<unsigned long> BufferSize;
};

struct ViewRect
{
    int x1;
    int y1;
    int x2;
    int y2;

    void SetSize(unsigned long width, unsigned long height)
    {
        x2 = width;
        y2 = height;
        x1 = y1 = 0;
    }

    int Width() const { return x2 - x1; }
    int Height() const { return y2 - y1; }
};

class RenderTarget : public RenderBuffer
{
public:
    RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& size)
        : RenderBuffer(DAT_142ebb990, type, manager, size)
    {
        SetMethods(DAT_142ebb9a8);
        Rect.SetSize(size.Width, size.Height);
    }

    const Size<unsigned long> GetSize() const
    {
        Size<unsigned long> size;
        size.Height = Rect.Height();
        size.Width = Rect.Width();
        return size;
    }

    using RenderBuffer::operator new;
    using RenderBuffer::operator delete;
    ViewRect Rect;
};

class DepthStencilBuffer : public RenderBuffer
{
public:
    DepthStencilBuffer(unsigned long width, unsigned long height)
        : RenderBuffer(RBuffer_DepthStencil, width, height)
    {
        SetMethods(DAT_142ebb9d8);
    }

    using RenderBuffer::operator new;
    using RenderBuffer::operator delete;
};

static_assert(sizeof(RenderTarget) == 0x40, "RenderTarget layout");
static_assert(sizeof(DepthStencilBuffer) == 0x30, "DepthStencilBuffer layout");

// src: reasoned name for the default RGBA texture format.
enum ImageFormat { Image_R8G8B8A8 = 1 };

struct RenderBufferManager
{
    virtual ~RenderBufferManager();
    virtual bool Initialize(TextureManager*, ImageFormat, const Size<unsigned long>&);
};

namespace D3D1x
{
class TextureManager;

class RenderTargetData
{
public:
    static void UpdateData(RenderBuffer*, ID3D11View*, DepthStencilBuffer*, ID3D11View*);
};

class HAL;
struct HALVTable
{
    typedef void (*Slot)(HAL*);
    Slot precedingMethods[20];
    RenderTarget* (*GetRenderTarget)(HAL*);
    Slot renderTargetMethods[2];
    bool (*SetRenderTarget)(HAL*, RenderTarget*, bool);
};

class HAL
{
public:
    virtual bool createDefaultRenderBuffer();

private:
    std::aligned_storage<0x98, 8>::type RenderHALState;
    Ptr<RenderBufferManager> pRenderBufferManager;
    std::aligned_storage<0x385e0, 8>::type ShaderHALState;
    ID3D11Device* pDevice;
    ID3D11DeviceContext* pDeviceContext;
    Ptr<ID3D11RenderTargetView> pRenderTargetView;
    Ptr<ID3D11DepthStencilView> pDepthStencilView;
    std::aligned_storage<544, 8>::type Cache;
    std::aligned_storage<240, 8>::type RSync;
    Ptr<D3D1x::TextureManager> pTextureManager;

    const HALVTable* GetMethods() const { return *reinterpret_cast<const HALVTable* const*>(this); }
};

// src: PC_PDB_2019 0x142153200
bool HAL::createDefaultRenderBuffer()
{
    Size<unsigned long> rtSize;
    if (GetMethods()->GetRenderTarget(this))
    {
        rtSize = GetMethods()->GetRenderTarget(this)->GetSize();
    }
    else
    {
        Ptr<ID3D11RenderTargetView> prtView;
        Ptr<ID3D11DepthStencilView> pdsView;
        Ptr<ID3D11Resource> prenderTarget;
        Ptr<ID3D11Resource> pdepthStencilTarget;

        pDeviceContext->OMGetRenderTargets(1, &prtView.GetRawRef(), &pdsView.GetRawRef());
        prtView->GetResource(&prenderTarget.GetRawRef());
        D3D11_TEXTURE2D_DESC rtDesc;
        static_cast<ID3D11Texture2D*>(prenderTarget.GetPtr())->GetDesc(&rtDesc);
        rtSize = Size<unsigned long>(rtDesc.Width, rtDesc.Height);
        Ptr<DepthStencilBuffer> depthStencil;
        Ptr<RenderTarget> renderTarget(new (this) RenderTarget(nullptr, RBuffer_Default, rtSize));

        if (pdsView.GetPtr())
        {
            prtView->GetResource(&pdepthStencilTarget.GetRawRef());
            D3D11_TEXTURE2D_DESC dsDesc;
            static_cast<ID3D11Texture2D*>(pdepthStencilTarget.GetPtr())->GetDesc(&dsDesc);
            const unsigned long width = dsDesc.Width;
            const unsigned long height = dsDesc.Height;
            depthStencil.Pick(new (this) DepthStencilBuffer(width, height));
        }

        RenderTargetData::UpdateData(renderTarget.GetPtr(), prtView.GetPtr(), depthStencil.GetPtr(),
                                     pdsView.GetPtr());
        if (!GetMethods()->SetRenderTarget(this, renderTarget.GetPtr(), true))
        {
            depthStencil.Release();
            renderTarget.Release();
            pdepthStencilTarget.Release();
            prenderTarget.Release();
            pdsView.Release();
            prtView.Release();
            return false;
        }
        depthStencil.Release();
        renderTarget.Release();
        pdepthStencilTarget.Release();
        prenderTarget.Release();
        pdsView.Release();
        prtView.Release();
    }
    return pRenderBufferManager->Initialize(reinterpret_cast<Render::TextureManager*>(pTextureManager.GetPtr()),
                                            Image_R8G8B8A8, rtSize);
}
}
}
}
}   // namespace f4m_142153200
