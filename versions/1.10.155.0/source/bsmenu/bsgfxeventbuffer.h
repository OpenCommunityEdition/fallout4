#pragma once
#include "bscore/bstsingleton.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/src/kernel/sf_keycodes.h"

class BSGFxEventBuffer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSGFxEventBuffer : public BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer> {
public:
    BSGFxEventBuffer();
    Scaleform::GFx::KeyEvent * GetKeyEvent(Scaleform::GFx::Event::EventType aeEventType, Scaleform::Key::Code aeCode, unsigned char aubyAsciiCode, unsigned long auiWCharCode, unsigned char auiKeyboardIndex);
    Scaleform::GFx::CharEvent * GetCharEvent(unsigned long auiWCharCode, unsigned char auiKeyboardIndex);
    Scaleform::GFx::MouseEvent * GetMouseEvent(Scaleform::GFx::Event::EventType aeEventType, unsigned int auiButton, int aiXPos, int aiYPos, float afScrollVal, unsigned int auiMouseIdx);
    Scaleform::GFx::GamePadAnalogEvent * GetGamePadAnalogEvent(Scaleform::PadKeyCode aeCode, float afXValue, float afYValue);
    void ClearEventBuffers();
protected:
    static const unsigned int c_uiMaxKeyEvents;
    static const unsigned int c_uiMaxCharEvents;
    static const unsigned int c_uiMaxMouseEvents;
    static const unsigned int c_uiMaxGamePadAnalogEvents;
    unsigned int uiTopKeyEventIndex;  // 0x4
    unsigned int uiTopCharEventIndex;  // 0x8
    unsigned int uiTopMouseEventIndex;  // 0xc
    unsigned int uiTopGamePadAnalogEventIndex;  // 0x10
    Scaleform::GFx::KeyEvent KeyEventsA[32];  // 0x14
    Scaleform::GFx::CharEvent CharEventsA[32];  // 0x314
    Scaleform::GFx::MouseEvent MouseEventsA[16];  // 0x514
    Scaleform::GFx::GamePadAnalogEvent GamePadAnalogEventsA[4];  // 0x6d4
};
