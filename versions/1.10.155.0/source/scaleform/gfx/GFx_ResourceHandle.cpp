#include "scaleform/gfx/gfx_resourcehandle.h"

namespace Scaleform { namespace GFx {

ResourceBinding::~ResourceBinding() {
    Destroy();
}

}}  // namespace Scaleform::GFx
