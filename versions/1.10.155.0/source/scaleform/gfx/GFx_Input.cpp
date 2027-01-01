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

void InputEventsQueue::AddGamePadAnalogEvent(unsigned long aiValue, float afValue, float afValue2, unsigned int auiValue) {
    InputEventsQueueEntry *pAddEmptyQueueEntry = AddEmptyQueueEntry();
    pAddEmptyQueueEntry->t = InputEventsQueueEntry::QE_AnalogGamePad;
    pAddEmptyQueueEntry->u.keyEntry.WcharCode = aiValue;
    pAddEmptyQueueEntry->u.mouseEntry.MouseIndex = static_cast<unsigned char>(auiValue);
    *reinterpret_cast<float *>(&pAddEmptyQueueEntry->u.keyEntry.Code) = afValue;
    pAddEmptyQueueEntry->u.gamepadAnalogEntry.AnalogY = afValue2;
}

}}  // namespace Scaleform::GFx
