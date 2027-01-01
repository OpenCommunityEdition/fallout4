#pragma once
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace Render { class HAL; class Renderer2D; class TextureManager; class ThreadCommand; struct Interfaces; }}

namespace Scaleform {

namespace Render {

class ThreadCommand : public Scaleform::RefCountBase<Scaleform::Render::ThreadCommand, 2> {
public:
    virtual void Execute() = 0;
};

struct Interfaces {
    Interfaces(const Scaleform::Render::Interfaces &);
    Interfaces(Scaleform::Render::TextureManager *, Scaleform::Render::HAL *, Scaleform::Render::Renderer2D *, void *);
    void Clear();
    Scaleform::Render::TextureManager * pTextureManager;  // 0x0
    Scaleform::Render::HAL * pHAL;  // 0x8
    Scaleform::Render::Renderer2D * pRenderer2D;  // 0x10
    void * RenderThreadID;  // 0x18
};

class ThreadCommandQueue {
public:
    virtual ~ThreadCommandQueue();
    virtual void PushThreadCommand(Scaleform::Render::ThreadCommand *) = 0;
    virtual void GetRenderInterfaces(Scaleform::Render::Interfaces *);
};

}  // namespace Render

}  // namespace Scaleform
