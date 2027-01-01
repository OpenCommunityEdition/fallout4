#pragma once
#include <d3d11.h>
#include "scaleform/render/render_events.h"

namespace Scaleform { class String; }

namespace Scaleform {

namespace Render {

namespace D3D1x {

class RenderEvent : public Scaleform::Render::RenderEvent {
public:
    static void InitializeEvents(ID3D11DeviceContext *);
    static void ShutdownEvents();
    virtual void Begin(Scaleform::String);
    virtual void End();
    static ID3D11DeviceContext * pContext;
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
