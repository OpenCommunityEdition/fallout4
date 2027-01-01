#include "scaleform/gfx/gfx_loaderimpl.local.h"

namespace Scaleform { namespace GFx {

bool MovieImageLoadTask::LoadingSucceeded() const {
    return pImageRes != 0;
}

}}  // namespace Scaleform::GFx
