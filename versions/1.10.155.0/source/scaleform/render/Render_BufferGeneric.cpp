#include "scaleform/src/render/render_buffergeneric.h"

namespace Scaleform { namespace Render { namespace RBGenericImpl {

void DepthStencilBuffer::onEvict() {
    delete this;
}

}}}  // namespace Scaleform::Render::RBGenericImpl
