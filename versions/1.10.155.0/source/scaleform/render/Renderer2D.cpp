#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/renderer2d.h"
#include "scaleform/render/renderer2dimpl.h"

namespace Scaleform { namespace Render {

bool Renderer2D::BeginFrame() {
    return pImpl->BeginFrame();
}

bool Renderer2D::BeginScene() {
    return pImpl->GetHAL()->BeginScene();
}

}}  // namespace Scaleform::Render
