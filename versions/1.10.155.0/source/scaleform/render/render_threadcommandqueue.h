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
    Interfaces() { Clear(); }
    Interfaces(TextureManager *ptextureManager, HAL *phal, Renderer2D *prenderer2D, void *renderThreadId) :
        pTextureManager(ptextureManager), pHAL(phal), pRenderer2D(prenderer2D), RenderThreadID(renderThreadId) { }
    Interfaces(const Interfaces &other) :
        pTextureManager(other.pTextureManager), pHAL(other.pHAL), pRenderer2D(other.pRenderer2D), RenderThreadID(other.RenderThreadID) { }

    void Clear() {
        pTextureManager = 0;
        pHAL = 0;
        pRenderer2D = 0;
        RenderThreadID = 0;
    }

    TextureManager *pTextureManager;
    HAL *pHAL;
    Renderer2D *pRenderer2D;
    void *RenderThreadID;
};

class ThreadCommandQueue {
public:
    virtual ~ThreadCommandQueue();
    virtual void PushThreadCommand(Scaleform::Render::ThreadCommand *) = 0;
    virtual void GetRenderInterfaces(Scaleform::Render::Interfaces *);
};

}  // namespace Render

}  // namespace Scaleform
