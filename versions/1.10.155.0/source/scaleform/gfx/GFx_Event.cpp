#include "scaleform/gfx/gfx_event.h"

namespace Scaleform { namespace GFx {

void KeyboardState::CleanupListener() {
    pListener = 0;
}

}}  // namespace Scaleform::GFx
