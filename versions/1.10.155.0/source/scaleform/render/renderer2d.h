#pragma once
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace Render { class Color; class GlyphCacheConfig; class HAL; class MeshCacheConfig; class Renderer2D; class Renderer2DImpl; class TreeRoot; class Viewport; struct ToleranceParams; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class RenderNotify; template <class T> class DisplayHandle; }}}

namespace Scaleform {

namespace Render {

enum DisplayPass {
    Display_Prepass = 1,
    Display_Final,
    Display_All,
};

class Renderer2D : public Scaleform::RefCountBase<Scaleform::Render::Renderer2D, 65> {
    void * getThis();
public:
    Renderer2D(Scaleform::Render::HAL *);
    virtual ~Renderer2D();
    Scaleform::Render::Renderer2DImpl * GetImpl() const { return pImpl; }
    Scaleform::Render::ContextImpl::RenderNotify * GetContextNotify() const;
    Scaleform::Render::HAL * GetHAL() const;
    Scaleform::Render::MeshCacheConfig * GetMeshCacheConfig() const;
    Scaleform::Render::GlyphCacheConfig * GetGlyphCacheConfig() const;
    const Scaleform::Render::ToleranceParams & GetToleranceParams() const;
    void SetToleranceParams(const Scaleform::Render::ToleranceParams &);
    bool BeginFrame();
    void EndFrame();
    void FinishFrame();
    bool BeginScene();
    void EndScene();
    void BeginDisplay(Scaleform::Render::Color, const Scaleform::Render::Viewport &);
    void EndDisplay();
    void Display(const Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> & hroot);
    void Display(Scaleform::Render::TreeRoot * hroot);
private:
    Scaleform::Render::Renderer2DImpl * pImpl;  // 0x10
};

}  // namespace Render

}  // namespace Scaleform
