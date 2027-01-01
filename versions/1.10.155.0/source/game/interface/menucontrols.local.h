#pragma once
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/hud/hudevents.h"

class BSFixedString;
class BSInputEnableLayer;
class BlockPipboyOpeningEvent;
class ButtonEvent;
class CharacterEvent;
class DeviceConnectEvent;
class InputEvent;
class ThumbstickEvent;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace Scaleform { namespace GFx { class Event; }}

struct GFxConvertHandler : public BSInputEventUser {
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const CharacterEvent * apEvent);
    void HandleDirectionalEvent(DIRECTION_VAL aeDir, bool abPressed);
    Scaleform::GFx::Event * GetGFxKeyboardEvent(unsigned int aKeyCode, const ButtonEvent * apEvent);
};

struct DisconnectHandler : public BSInputEventUser {
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const DeviceConnectEvent * apEvent);
};

struct ClickHandler : public BSInputEventUser {
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
};

struct CameraZoomHandler : public BSInputEventUser {
    CameraZoomHandler();
    void UpdateTimer();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
protected:
    float fDisablePipboyOnZoomTimer;  // 0x10
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0x18
};

struct PipboyHandler : public BSInputEventUser {
    PipboyHandler();
    bool IsValidPipboyOpenEvent(const BSFixedString & arEventName);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
protected:
    bool GetPipboyBlocked() const;
    bool bButtonHoldDebounce;  // 0x10
    bool bPressRegistered;  // 0x11
    BSTValueEventSink<BlockPipboyOpeningEvent> BlockPipboyOpening;  // 0x18
};

struct MenuOpenHandler : public BSInputEventUser {
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    static bool bMenuOpenedThisFrame;
};

struct ScreenshotHandler : public BSInputEventUser {
    ScreenshotHandler();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    bool bScreenshotQueued;  // 0x10
    bool bMultiScreenshotQueued;  // 0x11
};

struct QuickSaveLoadHandler : public BSInputEventUser {
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
};
