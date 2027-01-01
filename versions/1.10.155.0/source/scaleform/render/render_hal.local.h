#pragma once
#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render { class HALBeginDisplayItem; class HALEndDisplayItem; class RenderQueueProcessor; }}

namespace Scaleform {

namespace Render {

class HALBeginDisplayItem : public Scaleform::Render::RenderQueueItem::Interface {
public:
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    static Scaleform::Render::HALBeginDisplayItem Instance;
};

class HALEndDisplayItem : public Scaleform::Render::RenderQueueItem::Interface {
public:
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    static Scaleform::Render::HALEndDisplayItem Instance;
};

}  // namespace Render

}  // namespace Scaleform
