#pragma once
#include "bscore/bstevent.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_meshcacheconfig.h"
#include "scaleform/src/render/render_buffergeneric.h"

struct SFRendererInitializedEvent;
namespace Scaleform { namespace Render { class HAL; class RenderTarget; class Renderer2D; class TextureManager; class TreeRoot; }}
namespace Scaleform { namespace Render { namespace ContextImpl { template <class T> class DisplayHandle; }}}

struct SFRendererInitializedEvent {
    SFRendererInitializedEvent() {}
};

struct SFMeshCacheParams : public Scaleform::Render::MeshCacheParams {
    enum SmallMeshCache {
        SmallCache,
    };
    enum LargeMeshCache {
        LargeCache,
    };
    SFMeshCacheParams(SFMeshCacheParams::LargeMeshCache);
    SFMeshCacheParams(SFMeshCacheParams::SmallMeshCache);
};

class SFRenderBufferManager : public Scaleform::Render::RBGenericImpl::RenderBufferManager {
public:
    SFRenderBufferManager();
    virtual ~SFRenderBufferManager();
private:
    virtual void EndFrame();
    bool UseLargeCacheReusePolicy() const;
    static const unsigned __int64 SpecialRenderModeRenderBufferCacheSize;
};

class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent> {
public:
    BSScaleformRenderer();
    ~BSScaleformRenderer();
    void Initialize();
    bool QInitialized() const { return bInitialized; }
    void BeginFrame();
    void EndFrame();
    void BeginScene();
    void EndScene();
    bool DisplayMovie(Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> & arDisplayHandle, bool abRenderMenu);
    void SetCurrentRenderTarget();
    void ClearRenderTargets();
    void SetContext();
    Scaleform::Render::TextureManager * GetTextureManager() const;
    void LostDevice();
    void NewDevice();
protected:
    Scaleform::Ptr<Scaleform::Render::Renderer2D> spRenderer;  // 0x58
    Scaleform::Ptr<Scaleform::Render::HAL> spRenderConfig;  // 0x60
    Scaleform::Ptr<Scaleform::Render::TextureManager> spTextureManager;  // 0x68
    Scaleform::Render::RenderTarget * pRenderTargets[100];  // 0x70
    bool bInitialized;  // 0x390
};
