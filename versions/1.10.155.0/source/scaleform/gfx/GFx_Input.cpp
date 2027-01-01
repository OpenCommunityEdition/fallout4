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

Scaleform::GFx::InputEventsQueueEntry *Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry() {
    if (UsedEntries == 100) {
        ++StartPos;
        unsigned __int64 next = StartPos;
        UsedEntries = 99;
        if (next == 100)
            next = 0;
        StartPos = next;
    }
    unsigned __int64 tail = UsedEntries;
    unsigned __int64 index = StartPos + tail;
    if (index >= 100)
        index -= 100;
    UsedEntries = tail + 1;
    return &Queue[index];
}

namespace Scaleform { namespace GFx {

void InputEventsQueue::AddGamePadAnalogEvent(unsigned long aiValue, float afValue, float afValue2, unsigned int auiValue) {
    InputEventsQueueEntry *pAddEmptyQueueEntry = AddEmptyQueueEntry();
    pAddEmptyQueueEntry->t = InputEventsQueueEntry::QE_AnalogGamePad;
    pAddEmptyQueueEntry->u.keyEntry.WcharCode = aiValue;
    pAddEmptyQueueEntry->u.mouseEntry.MouseIndex = static_cast<unsigned char>(auiValue);
    *reinterpret_cast<float *>(&pAddEmptyQueueEntry->u.keyEntry.Code) = afValue;
    pAddEmptyQueueEntry->u.gamepadAnalogEntry.AnalogY = afValue2;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::InputEventsQueue::AddAccelerometerEvent(int type, double first, double second, double third, double fourth) {
    InputEventsQueueEntry *entry = AddEmptyQueueEntry();
    entry->t = InputEventsQueueEntry::QE_Accelerometer;
    entry->u.keyEntry.WcharCode = type;
    entry->u.accelerometerEntry.Timestamp = first;
    entry->u.accelerometerEntry.AccelerationX = second;
    entry->u.accelerometerEntry.AccelerationY = third;
    entry->u.accelerometerEntry.AccelerationZ = fourth;
}

int Scaleform::GFx::EventId::ConvertToButtonKeyCode() const {
    int res = 0;
    switch (KeyCode) {
    case 37:
        res = 1;
        break;
    case 39:
        res = 2;
        break;
    case 36:
        res = 3;
        break;
    case 35:
        res = 4;
        break;
    case 45:
        res = 5;
        break;
    case 46:
        res = 6;
        break;
    case 8:
        res = 8;
        break;
    case 13:
        res = 13;
        break;
    case 38:
        res = 14;
        break;
    case 40:
        res = 15;
        break;
    case 33:
        res = 16;
        break;
    case 34:
        res = 17;
        break;
    case 9:
        res = 18;
        break;
    case 27:
        res = 19;
        break;
    default:
        if (AsciiCode >= 32)
            res = AsciiCode;
        break;
    }
    return res;
}
