#include "bsmenu/bsgfxeventbuffer.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/src/kernel/sf_keycodes.h"

Scaleform::GFx::KeyEvent *BSGFxEventBuffer::GetKeyEvent(Scaleform::GFx::Event::EventType aeEventType, Scaleform::Key::Code aeCode,
    unsigned char aubyAsciiCode, unsigned long auiWCharCode, unsigned char auiKeyboardIndex) {
    Scaleform::GFx::KeyEvent *preturn = 0;
    if (uiTopKeyEventIndex < 32) {
        KeyEventsA[uiTopKeyEventIndex].Type = aeEventType;
        KeyEventsA[uiTopKeyEventIndex].KeyCode = aeCode;
        KeyEventsA[uiTopKeyEventIndex].AsciiCode = aubyAsciiCode;
        KeyEventsA[uiTopKeyEventIndex].WcharCode = auiWCharCode;
        KeyEventsA[uiTopKeyEventIndex].KeyboardIndex = auiKeyboardIndex;
        preturn = &KeyEventsA[uiTopKeyEventIndex++];
    }
    return preturn;
}

Scaleform::GFx::CharEvent *BSGFxEventBuffer::GetCharEvent(unsigned long auiWCharCode, unsigned char auiKeyboardIndex) {
    Scaleform::GFx::CharEvent *pCharEvent = 0;
    if (uiTopCharEventIndex < 32) {
        CharEventsA[uiTopCharEventIndex].WcharCode = auiWCharCode;
        CharEventsA[uiTopCharEventIndex].KeyboardIndex = auiKeyboardIndex;
        pCharEvent = &CharEventsA[uiTopCharEventIndex++];
    }
    return pCharEvent;
}

Scaleform::GFx::MouseEvent *BSGFxEventBuffer::GetMouseEvent(Scaleform::GFx::Event::EventType aeEventType, unsigned int auiButton,
    int aiXPos, int aiYPos, float afScrollVal, unsigned int auiMouseIdx) {
    Scaleform::GFx::MouseEvent *pMouseEvent = 0;
    if (uiTopMouseEventIndex < 16) {
        MouseEventsA[uiTopMouseEventIndex].Type = aeEventType;
        MouseEventsA[uiTopMouseEventIndex].Button = auiButton;
        MouseEventsA[uiTopMouseEventIndex].x = aiXPos;
        MouseEventsA[uiTopMouseEventIndex].y = aiYPos;
        MouseEventsA[uiTopMouseEventIndex].ScrollDelta = afScrollVal;
        MouseEventsA[uiTopMouseEventIndex].MouseIndex = auiMouseIdx;
        pMouseEvent = &MouseEventsA[uiTopMouseEventIndex++];
    }
    return pMouseEvent;
}

Scaleform::GFx::GamePadAnalogEvent *BSGFxEventBuffer::GetGamePadAnalogEvent(Scaleform::PadKeyCode aeCode, float afXValue, float afYValue) {
    Scaleform::GFx::GamePadAnalogEvent *preturn = 0;
    if (uiTopGamePadAnalogEventIndex < 4) {
        GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex].Code = aeCode;
        GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex].AnalogX = afXValue;
        GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex].AnalogY = afYValue;
        preturn = &GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex++];
    }
    return preturn;
}

void BSGFxEventBuffer::ClearEventBuffers() {
    uiTopMouseEventIndex = 0;
    uiTopGamePadAnalogEventIndex = 0;
    uiTopKeyEventIndex = 0;
    uiTopCharEventIndex = 0;
}
