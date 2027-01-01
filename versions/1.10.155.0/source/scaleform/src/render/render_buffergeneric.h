#pragma once
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { namespace Render { class DepthStencilBuffer; class DepthStencilSurface; class RenderBuffer; class RenderTarget; class Texture; class TextureManager; template <class T> class Rect; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace RBGenericImpl { class CacheData; class DepthStencilBuffer; class RenderBufferManager; class RenderTarget; }}}

namespace Scaleform {

namespace Render {

namespace RBGenericImpl {

enum RBCacheListType {
    RBCL_Uncached,
    RBCL_InUse,
    RBCL_ThisFrame,
    RBCL_PrevFrame,
    RBCL_LRU,
    RBCL_Reuse_ThisFrame,
    RBCL_Reuse_LRU,
    RBCL_ItemCount,
};

enum DSSizeMode {
    DSSM_None,
    DSSM_Exact,
    DSSM_EqualOrBigger,
};

class CacheData : public Scaleform::ListNode<Scaleform::Render::RBGenericImpl::CacheData> {
public:
    CacheData(Scaleform::Render::RenderBuffer *);
    Scaleform::Render::RBGenericImpl::RenderTarget * GetRenderTarget() const;
    Scaleform::Render::RBGenericImpl::DepthStencilBuffer * GetDepthStencilBuffer() const;
    bool Match(const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::RBGenericImpl::DSSizeMode, Scaleform::Render::RenderBufferType, Scaleform::Render::ImageFormat) const;
    Scaleform::Render::RenderBuffer * pBuffer;  // 0x10
    Scaleform::Render::RBGenericImpl::RBCacheListType ListType;  // 0x18
    Scaleform::Render::ImageFormat Format;  // 0x1c
    unsigned __int64 DataSize;  // 0x20
};

class RenderBufferManager : public Scaleform::Render::RenderBufferManager {
public:
    enum ReserveSpaceResult {
        RS_Match,
        RS_Alloc,
        RS_Fail,
    };
    RenderBufferManager(Scaleform::Render::RBGenericImpl::DSSizeMode, unsigned __int64, unsigned __int64);
    virtual ~RenderBufferManager();
    virtual bool Initialize(Scaleform::Render::TextureManager *, Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &);
    virtual void Destroy();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void Reset();
    virtual Scaleform::Render::RenderTarget * CreateRenderTarget(const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::RenderBufferType, Scaleform::Render::ImageFormat, Scaleform::Render::Texture *);
    virtual Scaleform::Render::RenderTarget * CreateTempRenderTarget(const Scaleform::Render::Size<unsigned long> &);
    virtual Scaleform::Render::DepthStencilBuffer * CreateDepthStencilBuffer(const Scaleform::Render::Size<unsigned long> &, bool);
protected:
    Scaleform::Render::RBGenericImpl::RenderTarget * createRenderTarget(const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::RenderBufferType, Scaleform::Render::ImageFormat, Scaleform::Render::Texture *);
    Scaleform::Render::Size<unsigned long> RoundUpImageSize(const Scaleform::Render::Size<unsigned long> &) const;
    Scaleform::Render::RBGenericImpl::RenderBufferManager::ReserveSpaceResult reserveSpace(Scaleform::Render::RBGenericImpl::CacheData **, const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::RenderBufferType, Scaleform::Render::ImageFormat, unsigned __int64);
    Scaleform::Render::RBGenericImpl::CacheData * findMatch(Scaleform::Render::RBGenericImpl::RBCacheListType, const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::RenderBufferType, Scaleform::Render::ImageFormat);
    void pushFront(Scaleform::Render::RBGenericImpl::RBCacheListType, Scaleform::Render::RBGenericImpl::CacheData *);
    void moveToFront(Scaleform::Render::RBGenericImpl::RBCacheListType, Scaleform::Render::RBGenericImpl::CacheData *);
    void moveListToFront(Scaleform::Render::RBGenericImpl::RBCacheListType, Scaleform::Render::RBGenericImpl::RBCacheListType);
    void evict(Scaleform::Render::RBGenericImpl::CacheData *);
    void evictAll(Scaleform::Render::RBGenericImpl::RBCacheListType);
    void evictOverReuseLimit(Scaleform::Render::RBGenericImpl::RBCacheListType);
    bool evictUntilAvailable(Scaleform::Render::RBGenericImpl::RBCacheListType, unsigned __int64);
    Scaleform::Ptr<Scaleform::Render::TextureManager> pTextureManager;  // 0x10
    unsigned __int64 CtorReuseLimit;  // 0x18
    unsigned __int64 ReuseLimit;  // 0x20
    unsigned __int64 AbsoluteLimit;  // 0x28
    unsigned __int64 AllocSize;  // 0x30
    Scaleform::Render::ImageFormat DefImageFormat;  // 0x38
    bool RequirePow2;  // 0x3c
    Scaleform::Render::RBGenericImpl::DSSizeMode DepthStencilSizeMode;  // 0x40
    Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData> BufferCache[7];  // 0x48
};

class RenderTarget : public Scaleform::Render::RenderTarget, public Scaleform::Render::RBGenericImpl::CacheData {
public:
    RenderTarget(Scaleform::Render::RBGenericImpl::RenderBufferManager *, Scaleform::Render::RenderBufferType, const Scaleform::Render::Size<unsigned long> &);
    Scaleform::Render::RBGenericImpl::RenderTarget * getThis() { return this; }
    virtual Scaleform::Render::Texture * GetTexture() const { return pTexture; }
    virtual Scaleform::Render::RenderTargetStatus GetStatus() const { return RTStatus; }
    virtual void SetInUse(Scaleform::Render::RenderTargetUse);
    void SetInUse(bool);
    virtual void AddRef();
    virtual void Release();
    void onEvict();
protected:
    Scaleform::Render::RBGenericImpl::RenderBufferManager * getManager() const {
        return static_cast<Scaleform::Render::RBGenericImpl::RenderBufferManager *>(pManager);
    }
    void initTexture(Scaleform::Render::Texture *apTexture) { pTexture = apTexture; }
    void initViewRect(const Scaleform::Render::Rect<int> &);
    Scaleform::Ptr<Scaleform::Render::Texture> pTexture;  // 0x68
    Scaleform::Render::RenderTargetStatus RTStatus;  // 0x70
};

class DepthStencilBuffer : public Scaleform::Render::DepthStencilBuffer, public Scaleform::Render::RBGenericImpl::CacheData {
public:
    DepthStencilBuffer(Scaleform::Render::RBGenericImpl::RenderBufferManager *, const Scaleform::Render::Size<unsigned long> &, bool);
    Scaleform::Render::RBGenericImpl::DepthStencilBuffer * getThis() { return this; }
    virtual Scaleform::Render::DepthStencilSurface * GetSurface() const { return pSurface; }
    virtual void AddRef();
    virtual void Release();
    void onEvict();
protected:
    void initSurface(Scaleform::Render::DepthStencilSurface *apDepthStencilSurface) { pSurface = apDepthStencilSurface; }
    Scaleform::Render::RBGenericImpl::RenderBufferManager * getManager() const {
        return static_cast<Scaleform::Render::RBGenericImpl::RenderBufferManager *>(pManager);
    }
    Scaleform::Ptr<Scaleform::Render::DepthStencilSurface> pSurface;  // 0x58
};

}  // namespace RBGenericImpl

}  // namespace Render

}  // namespace Scaleform
