#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_atomic.h"

namespace Scaleform { namespace GFx {

long Resource::GetRefCount() const {
    return RefCount.Value;
}

}}  // namespace Scaleform::GFx
