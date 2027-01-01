#pragma once
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace Render { class RenderEvent; class ScopedRenderEvent; }}

namespace Scaleform {

namespace Render {

enum EventType {
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count,
};

enum EventListenerStatus {
    ELS_Unknown,
    ELS_None,
    ELS_Listening,
    ELS_Capturing,
};

class RenderEvent {
public:
    virtual ~RenderEvent() {}
    virtual bool GetListenerStatus() const { return false; }
    virtual void Begin(String) { }
    virtual void End() {}
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent &eventObj, String eventName, bool begin = true) : EventObj(eventObj) {
        if (begin)
            EventObj.Begin(eventName);
    }
    ~ScopedRenderEvent() { EventObj.End(); }
    Scaleform::Render::ScopedRenderEvent & operator=(const Scaleform::Render::ScopedRenderEvent &);
private:
    Scaleform::Render::RenderEvent & EventObj;  // 0x0
};

}  // namespace Render

}  // namespace Scaleform
