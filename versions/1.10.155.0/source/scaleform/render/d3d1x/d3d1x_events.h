#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "scaleform/render/render_events.h"

namespace Scaleform { class String; }

namespace Scaleform {

namespace Render {

namespace D3D1x {

class RenderEvent : public Scaleform::Render::RenderEvent {
public:
    static void InitializeEvents(ID3D11DeviceContext *apID3D11DeviceContext) {
        pContext = apID3D11DeviceContext;
        apID3D11DeviceContext->AddRef();
    }
    static void ShutdownEvents() {
        pContext->Release();
        pContext = 0;
    }
    virtual void Begin(Scaleform::String);
    virtual void End();
    static ID3D11DeviceContext * pContext;
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
