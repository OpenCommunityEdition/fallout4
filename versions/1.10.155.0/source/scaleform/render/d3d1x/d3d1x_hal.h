#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/d3d1x/d3d1x_meshcache.h"
#include "scaleform/render/d3d1x/d3d1x_sync.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_events.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_profiler.h"
#include "scaleform/render/render_shaderhal.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { namespace Render { class Color; class DepthStencilBuffer; class FilterPrimitive; class MeshCacheItem; class RenderEvent; class RenderSync; class RenderTarget; class Texture; class TextureManager; class ThreadCommandQueue; struct MeshCacheParams; struct VertexFormat; template <class T> class Rect; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace D3D1x { class HAL; class ShaderInterface; class ShaderManager; class TextureManager; struct HALInitParams; }}}

namespace Scaleform {

namespace Render {

namespace D3D1x {

struct HALInitParams : public Scaleform::Render::HALInitParams {
    HALInitParams(ID3D11Device * device, ID3D11DeviceContext * pD3DContext, unsigned long halConfigFlags, void * renderThreadId);
    void SetTextureManager(Scaleform::Render::D3D1x::TextureManager * manager);
    Scaleform::Render::D3D1x::TextureManager * GetTextureManager() const;
    ID3D11Device * pD3DDevice;  // 0x30
    ID3D11DeviceContext * pD3DContext;  // 0x38
};

class HAL : public Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface> {
public:
    enum ColorWriteMode {
        Write_All,
        Write_None,
        Write_Count,
    };
    typedef Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface> BaseHAL;
    virtual bool InitHAL(const Scaleform::Render::D3D1x::HALInitParams &);
    virtual bool ShutdownHAL();
    virtual Scaleform::Render::RenderTarget * CreateRenderTarget(ID3D11View *, ID3D11View *);
    Scaleform::Render::D3D1x::HAL * getThis();
    HAL(Scaleform::Render::ThreadCommandQueue *, const Scaleform::Render::MeshCacheParams &);
    virtual ~HAL();
    void PrepareForReset();
    bool RestoreAfterReset();
    virtual bool BeginScene();
    virtual bool EndScene();
    virtual void updateViewport();
    virtual unsigned __int64 setVertexArray(const Scaleform::Render::ComplexMesh::FillRecord &, unsigned int, Scaleform::Render::MeshCacheItem *);
    virtual unsigned __int64 setVertexArray(Scaleform::Render::PrimitiveBatch *, Scaleform::Render::MeshCacheItem *);
    virtual void applyDepthStencilMode(Scaleform::Render::HAL::DepthStencilMode, unsigned int);
    virtual bool checkDepthStencilBufferCaps();
    virtual bool IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType) const;
    virtual void applyRasterModeImpl(Scaleform::Render::HAL::RasterModeType);
    virtual void applyBlendModeImpl(Scaleform::Render::BlendMode, bool, bool);
    static unsigned int GetBlendType(Scaleform::Render::BlendMode, Scaleform::Render::D3D1x::HAL::ColorWriteMode, bool);
    bool createBlendStates();
    void destroyBlendStates();
    bool createDepthStencilStates();
    void destroyDepthStencilStates();
    bool createRasterStates();
    void destroyRasterStates();
    ID3D11Device * GetDevice() const;
    bool createConstantBuffers();
    void destroyConstantBuffers();
    ID3D11Buffer * getNextConstantBuffer();
    virtual Scaleform::Render::TextureManager * GetTextureManager() const;
    virtual Scaleform::Render::RenderTarget * CreateRenderTarget(Scaleform::Render::Texture *, bool);
    virtual Scaleform::Render::RenderTarget * CreateTempRenderTarget(const Scaleform::Render::Size<unsigned long> &, bool);
    virtual bool SetRenderTarget(Scaleform::Render::RenderTarget *, bool);
    virtual void PushRenderTarget(const Scaleform::Render::Rect<float> &, Scaleform::Render::RenderTarget *, unsigned int, Scaleform::Render::Color);
    virtual void PopRenderTarget(unsigned int);
    virtual bool createDefaultRenderBuffer();
    virtual Scaleform::Render::D3D1x::MeshCache & GetMeshCache();
    virtual Scaleform::Render::RenderSync * GetRenderSync();
    virtual void MapVertexFormat(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, unsigned int);
protected:
    virtual void setBatchUnitSquareVertexStream();
    virtual void drawPrimitive(unsigned int, unsigned int);
    virtual void drawIndexedPrimitive(unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned __int64);
    virtual void drawIndexedInstanced(unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned __int64);
    virtual bool shouldRenderFilters(const Scaleform::Render::FilterPrimitive *) const;
    virtual Scaleform::Render::RenderEvent & GetEvent(Scaleform::Render::EventType);
    virtual void drawScreenQuad();
public:
    static const unsigned int BlendTypeCount;
    static const unsigned int ConstantBufferCount;
    ID3D11Device * pDevice;  // 0x38688
    ID3D11DeviceContext * pDeviceContext;  // 0x38690
    Scaleform::Ptr<ID3D11RenderTargetView> pRenderTargetView;  // 0x38698
    Scaleform::Ptr<ID3D11DepthStencilView> pDepthStencilView;  // 0x386a0
    Scaleform::Render::D3D1x::MeshCache Cache;  // 0x386a8
    Scaleform::Render::D3D1x::RenderSync RSync;  // 0x388c8
    Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager> pTextureManager;  // 0x389b8
    Scaleform::Render::PrimitiveBatch::BatchType PrevBatchType;  // 0x389c0
    ID3D11BlendState * BlendStates[41];  // 0x389c8
    ID3D11DepthStencilState * DepthStencilStates[8];  // 0x38b10
    ID3D11RasterizerState * RasterStates[3];  // 0x38b50
    ID3D11Buffer * ConstantBuffers[8];  // 0x38b68
    unsigned int CurrentConstantBuffer;  // 0x38ba8
};

class ProfilerHAL : public Scaleform::Render::ProfilerHAL<Scaleform::Render::D3D1x::HAL> {
public:
    ProfilerHAL(Scaleform::Render::ThreadCommandQueue *);
};

class RenderTargetData : public Scaleform::Render::RenderBuffer::RenderTargetData {
public:
    static void UpdateData(Scaleform::Render::RenderBuffer * buffer, ID3D11View * prt, Scaleform::Render::DepthStencilBuffer * pdsb, ID3D11View * pdss);
    virtual ~RenderTargetData();
private:
    RenderTargetData(Scaleform::Render::RenderBuffer * buffer, ID3D11View * prt, Scaleform::Render::DepthStencilBuffer * pdsb, ID3D11View * pdss);
public:
    ID3D11View * pRenderSurface;  // 0x20
    ID3D11View * pDSSurface;  // 0x28
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
