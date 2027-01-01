#pragma once
#include "scaleform/render/render_threadcommandqueue.h"

namespace Scaleform { namespace Render { class DrawableImage; }}

namespace Scaleform {

namespace Render {

class DestroyDrawableImageThreadCommand : public Scaleform::Render::ThreadCommand {
public:
    DestroyDrawableImageThreadCommand(Scaleform::Render::DrawableImage *);
    virtual void Execute();
private:
    Scaleform::Render::DrawableImage * pDrawableImage;  // 0x10
};

}  // namespace Render

}  // namespace Scaleform
