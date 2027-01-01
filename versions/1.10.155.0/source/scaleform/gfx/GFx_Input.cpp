#include "scaleform/gfx/gfx_input.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace GFx {

void MouseState::ResetState() {
    TopmostEntityIsNull = false;
    PrevTopmostEntityWasNull = false;
    MouseInsideEntityLast = false;
    MouseMoved = false;
    Activated = false;
    mPresetCursorType = 0xFFFFFFFF;
    CursorType = 0;
    WheelDelta = 0;
    CurButtonsState = 0;
    PrevButtonsState = 0;
    LastPosition.x = 0.0f;
    LastPosition.y = 0.0f;
}

InputEventsQueue::InputEventsQueue() : StartPos(0), UsedEntries(0), LastMousePosMask(0) {}

}}  // namespace Scaleform::GFx
