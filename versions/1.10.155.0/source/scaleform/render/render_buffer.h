#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { class DepthStencilBuffer; class DepthStencilSurface; class RenderBuffer; class RenderBufferManager; class RenderTarget; class Texture; class TextureManager; template <class T> class Size; }}

namespace Scaleform {

namespace Render {

enum RenderBufferType {
    RBuffer_None,
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_DepthStencil,
    RBuffer_UserDepthStencil,
};

class RenderBuffer : public Scaleform::NewOverrideBase<72>, public Scaleform::RefCountVImpl {
public:
    class RenderTargetData : public Scaleform::NewOverrideBase<72> {
    public:
        virtual ~RenderTargetData();
        RenderTargetData(Scaleform::Render::RenderBuffer * buffer, Scaleform::Render::DepthStencilBuffer * pdsb);
    protected:
        Scaleform::Render::RenderBuffer * pBuffer;  // 0x8
    public:
        Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer> pDepthStencilBuffer;  // 0x10
        unsigned __int64 CacheID;  // 0x18
    };
    RenderBuffer(Scaleform::Render::RenderBufferManager *apRenderBufferManager, Scaleform::Render::RenderBufferType aeRenderBufferType, const Scaleform::Render::Size<unsigned long> &arSize) :
        Type(aeRenderBufferType),
        pManager(apRenderBufferManager),
        pRenderTargetData(0),
        BufferSize(arSize) {
    }
    virtual ~RenderBuffer() {
        if (pRenderTargetData) {
            delete pRenderTargetData;
            pRenderTargetData = 0;
        }
    }
    virtual void AddRef() { InterlockedExchangeAdd((volatile long *)&RefCount, 1); }
    virtual void Release() {
        if (InterlockedDecrement((volatile long *)&RefCount) == 0)
            delete this;
    }
    void SetRenderTargetData(Scaleform::Render::RenderBuffer::RenderTargetData * data) { pRenderTargetData = data; }
    Scaleform::Render::RenderBuffer::RenderTargetData * GetRenderTargetData() const { return pRenderTargetData; }
    Scaleform::Render::RenderBufferType GetType() const { return Type; }
    const Scaleform::Render::Size<unsigned long> & GetBufferSize() const { return BufferSize; }
protected:
    Scaleform::Render::RenderBufferManager * getManager() const;
    void destroyRenderTargetData() {
        if (pRenderTargetData) {
            delete pRenderTargetData;
            pRenderTargetData = 0;
        }
    }
    void operator=(const Scaleform::Render::RenderBuffer &);
    const Scaleform::Render::RenderBufferType Type;  // 0x10
    Scaleform::Render::RenderBufferManager * pManager;  // 0x18
    Scaleform::Render::RenderBuffer::RenderTargetData * pRenderTargetData;  // 0x20
    Scaleform::Render::Size<unsigned long> BufferSize;  // 0x28
};

enum RenderTargetStatus {
    RTS_InUse,
    RTS_Available,
    RTS_Unresolved,
    RTS_Lost,
};

enum RenderTargetUse {
    RTUse_Unused,
    RTUse_InUse,
    RTUse_Unused_Cacheable,
};

class RenderTarget : public Scaleform::Render::RenderBuffer {
public:
    virtual Scaleform::Render::Texture * GetTexture() const { return 0; }
    virtual Scaleform::Render::RenderTargetStatus GetStatus() const { return Scaleform::Render::RTS_Lost; }
    virtual void SetInUse(Scaleform::Render::RenderTargetUse) {}
    RenderTarget(Scaleform::Render::RenderBufferManager *, Scaleform::Render::RenderBufferType, const Scaleform::Render::Size<unsigned long> &);
    const Scaleform::Render::Rect<int> & GetRect() const { return ViewRect; }
    void SetRect(const Scaleform::Render::Rect<int> &);
    const Scaleform::Render::Size<unsigned long> GetSize() const {
        return Scaleform::Render::Size<unsigned long>(ViewRect.x2 - ViewRect.x1, ViewRect.y2 - ViewRect.y1);
    }
protected:
    Scaleform::Render::Rect<int> ViewRect;  // 0x30
};

class DepthStencilBuffer : public Scaleform::Render::RenderBuffer {
public:
    virtual Scaleform::Render::DepthStencilSurface * GetSurface() const { return 0; }
    DepthStencilBuffer(Scaleform::Render::RenderBufferManager *, const Scaleform::Render::Size<unsigned long> &, bool);
    virtual ~DepthStencilBuffer() {}
};

class RenderBufferManager : public Scaleform::RefCountBase<Scaleform::Render::RenderBufferManager, 72> {
public:
    virtual bool Initialize(Scaleform::Render::TextureManager *, Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &) = 0;
    virtual void Destroy() = 0;
    virtual void EndFrame() = 0;
    virtual void Reset() = 0;
    virtual Scaleform::Render::RenderTarget * CreateRenderTarget(const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::RenderBufferType, Scaleform::Render::ImageFormat, Scaleform::Render::Texture *) = 0;
    virtual Scaleform::Render::RenderTarget * CreateTempRenderTarget(const Scaleform::Render::Size<unsigned long> &) = 0;
    virtual Scaleform::Render::DepthStencilBuffer * CreateDepthStencilBuffer(const Scaleform::Render::Size<unsigned long> &, bool) = 0;
    virtual ~RenderBufferManager() {}
};

}  // namespace Render

}  // namespace Scaleform
