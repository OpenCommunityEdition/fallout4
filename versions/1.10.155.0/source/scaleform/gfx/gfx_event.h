#pragma once
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/src/kernel/sf_keycodes.h"

namespace Scaleform { class KeyModifiers; class String; }
namespace Scaleform { namespace GFx { class EventId; class InteractiveObject; class KeyboardState; }}

namespace Scaleform {

namespace GFx {

class Event : public Scaleform::NewOverrideBase<2> {
public:
    enum EventType {
        Unknown,
        MouseMove,
        MouseDown,
        MouseUp,
        MouseWheel,
        KeyDown,
        KeyUp,
        SceneResize,
        SetFocus,
        KillFocus,
        TouchBegin,
        TouchEnd,
        TouchMove,
        TouchTap,
        GestureBegin,
        Gesture,
        GestureEnd,
        GestureSimple,
        GamePadAnalog,
        OrientationChanged,
        AppLifecycle,
        DoShowMouse,
        DoHideMouse,
        DoSetMouseCursor,
        EnableClipping,
        DisableClipping,
        Accelerometer,
        Geolocation,
        Status,
        Char,
        IME,
    };
    Event(Scaleform::GFx::Event::EventType, Scaleform::KeyModifiers);
    Event(Scaleform::GFx::Event::EventType eventType) {
        Modifiers.States = 0;
        Type = eventType;
    }
    Scaleform::GFx::Event::EventType Type;  // 0x0
    Scaleform::KeyModifiers Modifiers;  // 0x4
};

class MouseEvent : public Scaleform::GFx::Event {
public:
    MouseEvent(Scaleform::GFx::Event::EventType, unsigned int);
    MouseEvent(Scaleform::GFx::Event::EventType, unsigned int, float, float, float, unsigned int);
    MouseEvent();
    float x;  // 0x8
    float y;  // 0xc
    float ScrollDelta;  // 0x10
    unsigned int Button;  // 0x14
    unsigned int MouseIndex;  // 0x18
};

class TouchEvent : public Scaleform::GFx::Event {
public:
    TouchEvent(Scaleform::GFx::Event::EventType, unsigned int, float, float, float, float, bool, float);
    TouchEvent();
    float x;  // 0x8
    float y;  // 0xc
    unsigned int TouchPointID;  // 0x10
    float Pressure;  // 0x14
    float WContact;  // 0x18
    float HContact;  // 0x1c
    unsigned long TimeStamp;  // 0x20
    bool PrimaryPoint;  // 0x24
};

class AccelerometerEvent : public Scaleform::GFx::Event {
public:
    AccelerometerEvent(Scaleform::GFx::Event::EventType, int, double, double, double, double);
    AccelerometerEvent();
    int idAcc;  // 0x8
    double timestamp;  // 0x10
    double accelerationX;  // 0x18
    double accelerationY;  // 0x20
    double accelerationZ;  // 0x28
};

class GeolocationEvent : public Scaleform::GFx::Event {
public:
    GeolocationEvent(Scaleform::GFx::Event::EventType, int, double, double, double, double, double, double, double, double);
    GeolocationEvent();
    int idGeo;  // 0x8
    double latitude;  // 0x10
    double longitude;  // 0x18
    double altitude;  // 0x20
    double hAccuracy;  // 0x28
    double vAccuracy;  // 0x30
    double speed;  // 0x38
    double heading;  // 0x40
    double timestamp;  // 0x48
};

class StatusEvent : public Scaleform::GFx::Event {
public:
    StatusEvent(Scaleform::GFx::Event::EventType, Scaleform::String *, Scaleform::String *, Scaleform::String *, Scaleform::String *);
    Scaleform::String * code;  // 0x8
    Scaleform::String * level;  // 0x10
    Scaleform::String * extensionId;  // 0x18
    Scaleform::String * contextId;  // 0x20
};

class GestureEvent : public Scaleform::GFx::Event {
public:
    enum GestureMaskBits {
        GestureBit_Unknown,
        GestureBit_Pan,
        GestureBit_Zoom,
        GestureBit_Rotate = 4,
        GestureBit_Swipe = 8,
        GestureBit_PressAndTap = 16,
        GestureBit_TwoFingerTap = 32,
        GestureBit_Last = 32,
        GestureBit_All = 255,
    };
    GestureEvent(Scaleform::GFx::Event::EventType, unsigned long, float, float, float, float, float, float, float);
    GestureEvent(Scaleform::GFx::Event::EventType);
    GestureEvent();
    unsigned long GestureMask;  // 0x8
    float x;  // 0xc
    float y;  // 0x10
    float OffsetX;  // 0x14
    float OffsetY;  // 0x18
    float ScaleX;  // 0x1c
    float ScaleY;  // 0x20
    float Rotation;  // 0x24
};

class OrientationEvent : public Scaleform::GFx::Event {
public:
    enum OrientationType {
        Default,
        RotatedLeft,
        RotatedRight,
        UpsideDown,
        Unknown,
    };
    OrientationEvent(Scaleform::GFx::OrientationEvent::OrientationType);
    Scaleform::GFx::OrientationEvent::OrientationType Orientation;  // 0x8
};

class AppLifecycleEvent : public Scaleform::GFx::Event {
public:
    enum LifecycleEventType {
        OnPause,
        OnResume,
    };
    AppLifecycleEvent(Scaleform::GFx::AppLifecycleEvent::LifecycleEventType);
    Scaleform::GFx::AppLifecycleEvent::LifecycleEventType Status;  // 0x8
};

class ClippingEvent : public Scaleform::GFx::Event {
public:
    ClippingEvent(Scaleform::GFx::Event::EventType type) : Event(type) { }
    ClippingEvent();
};

class MouseCursorEvent : public Scaleform::GFx::Event {
public:
    enum CursorShapeType {
        ARROW,
        HAND,
        IBEAM,
        BUTTON,
    };
    MouseCursorEvent(Scaleform::GFx::Event::EventType type, unsigned int mouseIndex) :
        Event(type), mCursorShape(0), MouseIndex(mouseIndex) {
    }

    MouseCursorEvent(Scaleform::GFx::MouseCursorEvent::CursorShapeType cursorShape, unsigned int mouseIndex) :
        Event(Event::DoSetMouseCursor), mCursorShape(cursorShape), MouseIndex(mouseIndex) {
    }

    MouseCursorEvent();
    Scaleform::GFx::MouseCursorEvent::CursorShapeType GetCursorShape() const;
    unsigned int mCursorShape;  // 0x8
    unsigned int MouseIndex;  // 0xc
};

class GamePadAnalogEvent : public Scaleform::GFx::Event {
public:
    GamePadAnalogEvent(unsigned long code, float analogX, float analogY, unsigned char controllerIdx);
    unsigned long Code;  // 0x8
    unsigned char ControllerIndex;  // 0xc
    float AnalogX;  // 0x10
    float AnalogY;  // 0x14
};

class KeyEvent : public Scaleform::GFx::Event {
public:
    KeyEvent(Scaleform::GFx::Event::EventType, Scaleform::Key::Code, unsigned char, unsigned long, Scaleform::KeyModifiers, unsigned char);
    KeyEvent(Scaleform::GFx::Event::EventType eventType, Scaleform::Key::Code code, unsigned char asciiCode, unsigned long wcharCode, unsigned char keyboardIndex);
    Scaleform::Key::Code KeyCode;  // 0x8
    unsigned char AsciiCode;  // 0xc
    unsigned int WcharCode;  // 0x10
    unsigned char KeyboardIndex;  // 0x14
};

class CharEvent : public Scaleform::GFx::Event {
public:
    CharEvent(unsigned long wcharCode, unsigned char keyboardIndex);
    unsigned long WcharCode;  // 0x8
    unsigned char KeyboardIndex;  // 0xc
};

class KeyboardState : public Scaleform::RefCountBase<Scaleform::GFx::KeyboardState, 2> {
public:
    class IListener {
    public:
        virtual ~IListener() { }
        virtual void OnKeyDown(Scaleform::GFx::InteractiveObject *, const Scaleform::GFx::EventId &, int) = 0;
        virtual void OnKeyUp(Scaleform::GFx::InteractiveObject *, const Scaleform::GFx::EventId &, int) = 0;
        virtual void Update(const Scaleform::GFx::EventId &) = 0;
    };
    class KeyQueue {
    public:
        struct KeyRecord {
            unsigned long wcharCode;  // 0x0
            short code;  // 0x4
            Scaleform::GFx::Event::EventType event;  // 0x8
            unsigned char ascii;  // 0xc
            Scaleform::KeyModifiers keyMods;  // 0xd
        };
        KeyQueue();
        void Put(short, unsigned char, unsigned long, Scaleform::GFx::Event::EventType, Scaleform::KeyModifiers);
        bool Get(short *, unsigned char *, unsigned long *, Scaleform::GFx::Event::EventType *, Scaleform::KeyModifiers *);
        bool IsEmpty() const;
        void ResetState();
    private:
        Scaleform::GFx::KeyboardState::KeyQueue::KeyRecord Buffer[100];  // 0x0
        unsigned int PutIdx;  // 0x640
        unsigned int GetIdx;  // 0x644
        unsigned int Count;  // 0x648
    };
    KeyboardState();
    void SetKeyboardIndex(unsigned char keyboardIndex) { KeyboardIndex = keyboardIndex; }
    unsigned char GetKeyboardIndex() const;
    bool IsKeyDown(int) const;
    bool IsKeyToggled(int) const;
    void SetKeyToggled(int, bool);
    void SetKeyDown(int, unsigned char, Scaleform::KeyModifiers, bool);
    void SetKeyUp(int, unsigned char, Scaleform::KeyModifiers, bool);
    void SetChar(unsigned long);
    bool IsQueueEmpty() const;
    bool GetQueueEntry(short *, unsigned char *, unsigned long *, Scaleform::GFx::Event::EventType *, Scaleform::KeyModifiers *);
    void CleanupListener();
    void SetListener(Scaleform::GFx::KeyboardState::IListener *);
    void NotifyListeners(Scaleform::GFx::InteractiveObject *, const Scaleform::GFx::EventId &, int) const;
    void UpdateListeners(const Scaleform::GFx::EventId &);
    void ResetState();
    Scaleform::KeyModifiers GetKeyModifiers() const;
protected:
    Scaleform::GFx::KeyboardState::IListener * pListener;  // 0x10
    Scaleform::GFx::KeyboardState::KeyQueue KeyQueue;  // 0x18
    unsigned char KeyboardIndex;  // 0x664
    unsigned char Keymap[29];  // 0x665
    bool Toggled[3];  // 0x682
};

class IMEEvent : public Scaleform::GFx::Event {
public:
    enum IMEEventType {
        IME_Default,
        IME_PreProcessKeyboard,
    };
    IMEEvent(Scaleform::GFx::IMEEvent::IMEEventType);
    Scaleform::GFx::IMEEvent::IMEEventType IMEEvtType;  // 0x8
};

class IMEWin32Event : public Scaleform::GFx::IMEEvent {
public:
    IMEWin32Event(Scaleform::GFx::IMEEvent::IMEEventType, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, int);
    IMEWin32Event(Scaleform::GFx::IMEEvent::IMEEventType);
    unsigned int Message;  // 0xc
    unsigned __int64 WParam;  // 0x10
    unsigned __int64 LParam;  // 0x18
    unsigned __int64 hWND;  // 0x20
    int Options;  // 0x28
};

class IMEXBox360Event : public Scaleform::GFx::IMEEvent {
public:
    IMEXBox360Event(unsigned short, wchar_t, unsigned short, unsigned char, unsigned char, void *, unsigned int);
    unsigned short VirtualKey;  // 0xc
    wchar_t Unicode;  // 0xe
    unsigned short Flags;  // 0x10
    unsigned char UserIndex;  // 0x12
    unsigned char HidCode;  // 0x13
    void * pLastKey;  // 0x18
    unsigned int eType;  // 0x20
};

class IMEPS3Event : public Scaleform::GFx::IMEEvent {
public:
    IMEPS3Event(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    IMEPS3Event();
    unsigned int KeyCode;  // 0xc
    unsigned int CharCode;  // 0x10
    unsigned int Modifiers;  // 0x14
    unsigned int LastKeyCode;  // 0x18
    unsigned int LastCharCode;  // 0x1c
    unsigned int LastModifiers;  // 0x20
};

class IMEMacEvent : public Scaleform::GFx::IMEEvent {
public:
    IMEMacEvent(char *, char *, unsigned int);
    IMEMacEvent();
    char * compositionString;  // 0x10
    char * attributes;  // 0x18
    unsigned int eType;  // 0x20
};

class SetFocusEvent : public Scaleform::GFx::Event {
public:
    SetFocusEvent(unsigned int, Scaleform::KeyModifiers *);
    SetFocusEvent(Scaleform::KeyModifiers);
    SetFocusEvent();
    Scaleform::KeyModifiers KeysStates[1];  // 0x8
};

}  // namespace GFx

}  // namespace Scaleform
