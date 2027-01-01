#include "scaleform/render/render_sync.h"

namespace Scaleform { namespace Render {

const FenceFrame *FenceImpl::GetFrame() const {
    return Parent;
}

}}  // namespace Scaleform::Render
