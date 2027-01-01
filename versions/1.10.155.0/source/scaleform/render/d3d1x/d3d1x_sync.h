#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_sync.h"

namespace Scaleform { namespace Render { class FenceFrame; class FenceWrapper; }}
namespace Scaleform { namespace Render { namespace D3D1x { class FenceWrapper; }}}

namespace Scaleform {

namespace Render {

namespace D3D1x {

class FenceWrapper : public Scaleform::Render::FenceWrapper {
public:
    FenceWrapper(ID3D11Device *, ID3D11DeviceContext *);
    void InsertFence() { pDeviceContext->End(pQuery); }
    bool IsFencePending() { return pDeviceContext->GetData(pQuery, 0, 0, 1) != 0; }
    void WaitFence();
    Scaleform::Ptr<ID3D11DeviceContext> pDeviceContext;  // 0x20
    Scaleform::Ptr<ID3D11Query> pQuery;  // 0x28
};

class FenceWrapperList : public Scaleform::Render::FenceWrapperList {
public:
    virtual void Shutdown() {
        pDevice = 0;
        Scaleform::Render::FenceWrapperList::Shutdown();
    }
    void SetDevice(ID3D11Device *apID3D11Device, ID3D11DeviceContext *apID3D11DeviceContext) {
        pDevice = apID3D11Device;
        pDeviceCtx = apID3D11DeviceContext;
        if (pDevice && apID3D11DeviceContext)
            Initialize();
        else
            Shutdown();
    }
    void SetDeviceContext(ID3D11DeviceContext *);
protected:
    virtual Scaleform::Render::FenceWrapper * allocateWrapper();
    Scaleform::Ptr<ID3D11Device> pDevice;  // 0x20
    Scaleform::Ptr<ID3D11DeviceContext> pDeviceCtx;  // 0x28
};

class RenderSync : public Scaleform::Render::RenderSync {
public:
    RenderSync();
    bool SetDevice(ID3D11Device *, ID3D11DeviceContext *);
    virtual void BeginFrame();
    virtual bool EndFrame() {
        if (pDevice && pDeviceContext) {
            if (!Scaleform::Render::RenderSync::EndFrame())
                return false;
            if (pNextEndFrameFence)
                pNextEndFrameFence->pDeviceContext->End(pNextEndFrameFence->pQuery);
            pNextEndFrameFence = 0;
            return true;
        }
        return true;
    }
    virtual void KickOffFences(Scaleform::Render::FenceType) {}
    void SetDeviceContext(ID3D11DeviceContext *);
protected:
    virtual unsigned __int64 SetFence();
    virtual bool IsPending(Scaleform::Render::FenceType, unsigned __int64, const Scaleform::Render::FenceFrame &);
    virtual void WaitFence(Scaleform::Render::FenceType, unsigned __int64, const Scaleform::Render::FenceFrame &);
    virtual void ReleaseFence(unsigned __int64);
private:
    Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper> pNextEndFrameFence;  // 0xa8
    Scaleform::Ptr<ID3D11Device> pDevice;  // 0xb0
    Scaleform::Ptr<ID3D11DeviceContext> pDeviceContext;  // 0xb8
    Scaleform::Render::D3D1x::FenceWrapperList QueryList;  // 0xc0
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
