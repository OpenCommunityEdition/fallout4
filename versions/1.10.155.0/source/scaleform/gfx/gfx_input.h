#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class KeyModifiers; class String; struct ArrayDefaultPolicy; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class EventId; class InputEventsQueueEntry; class InteractiveObject; }}
namespace Scaleform { namespace Render { template <class T> class Point; }}

namespace Scaleform {

namespace GFx {

class InputEventsQueueEntry {
public:
    enum TouchType {
        Touch_Begin,
        Touch_End,
        Touch_Move,
    };
    enum GesturePhase {
        Phase_All,
        Phase_Begin,
        Phase_End,
        Phase_Update,
    };
    enum GestureMask {
        GestureBit_Unknown,
        GestureBit_Pan,
        GestureBit_Zoom,
        GestureBit_Rotate = 4,
        GestureBit_Swipe = 8,
        GestureBit_PressAndTap = 16,
        GestureBit_Last = 32,
        GestureBit_All = 255,
    };
    enum MouseButtonMask {
        MouseButton_Left = 1,
        MouseButton_Right,
        MouseButton_Middle = 4,
        MouseButton_MaxNum = 16,
        MouseButton_LastButton = 0x8000,
        MouseButton_AllMask = 0xffff,
    };
    enum MouseButtonFlags {
        MouseButton_Released = 128,
        MouseButton_Move = 64,
        MouseButton_Wheel = 32,
    };
    enum QueueEntryType {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
        QE_Accelerometer,
        QE_Geolocation,
        QE_Status,
    };
    struct MouseEntry {
        Scaleform::Render::Point<float> GetPosition() const { return Scaleform::Render::Point<float>(PosX, PosY); }
        unsigned int GetMouseIndex() const;
        bool IsButtonsStateChanged() const { return ButtonsState != 0; }
        bool IsAnyButtonPressed() const { return (Flags & 0xC0) == 0 && ButtonsState != 0; }
        bool IsAnyButtonReleased() const { return !(Flags & MouseButton_Move) && (Flags & MouseButton_Released) && ButtonsState != 0; }
        bool IsMoved() const;
        bool IsLeftButton() const { return ButtonsState & 1; }
        bool IsRightButton() const;
        bool IsMiddleButton() const;
        bool IsIndexedButton(unsigned int) const;
        bool AreButtons(unsigned int) const;
        bool IsMouseWheel() const { return (Flags >> 5) & 1; }
        float PosX;  // 0x0
        float PosY;  // 0x4
        unsigned short ButtonsState;  // 0x8
        char WheelScrollDelta;  // 0xa
        unsigned char Flags;  // 0xb
        unsigned char MouseIndex;  // 0xc
    };
    struct KeyEntry {
        unsigned long WcharCode;  // 0x0
        unsigned long Code;  // 0x4
        unsigned char AsciiCode;  // 0x8
        unsigned char KeysState;  // 0x9
        unsigned char KeyboardIndex;  // 0xa
        bool KeyIsDown;  // 0xb
    };
    struct GamePadAnalogEntry {
        unsigned long Code;  // 0x0
        float AnalogX;  // 0x4
        float AnalogY;  // 0x8
        unsigned char ControllerIndex;  // 0xc
    };
    struct TouchEntry {
        Scaleform::Render::Point<float> GetPosition() const;
        Scaleform::GFx::InputEventsQueueEntry::TouchType Type;  // 0x0
        float PosX;  // 0x4
        float PosY;  // 0x8
        float Pressure;  // 0xc
        unsigned int TouchPointID;  // 0x10
        float WContact;  // 0x14
        float HContact;  // 0x18
        bool PrimaryPoint;  // 0x1c
    };
    struct GestureEntry {
        Scaleform::Render::Point<float> GetPosition() const;
        unsigned int Phase;  // 0x0
        float PosX;  // 0x4
        float PosY;  // 0x8
        float OffsetX;  // 0xc
        float OffsetY;  // 0x10
        float ScaleX;  // 0x14
        float ScaleY;  // 0x18
        float Rotation;  // 0x1c
        unsigned int GestureMask;  // 0x20
    };
    struct AccelerometerEntry {
        int IdAcc;  // 0x0
        double Timestamp;  // 0x8
        double AccelerationX;  // 0x10
        double AccelerationY;  // 0x18
        double AccelerationZ;  // 0x20
    };
    struct GeolocationEntry {
        int IdGeo;  // 0x0
        double Latitude;  // 0x8
        double Longitude;  // 0x10
        double Altitude;  // 0x18
        double HAccuracy;  // 0x20
        double VAccuracy;  // 0x28
        double Speed;  // 0x30
        double Heading;  // 0x38
        double Timestamp;  // 0x40
    };
    struct StatusEntry {
        Scaleform::String * Code;  // 0x0
        Scaleform::String * Level;  // 0x8
        Scaleform::String * ExtensionId;  // 0x10
        Scaleform::String * ContextId;  // 0x18
    };
    union Entry {
        union {
            Scaleform::GFx::InputEventsQueueEntry::MouseEntry mouseEntry;  // 0x0
            Scaleform::GFx::InputEventsQueueEntry::KeyEntry keyEntry;  // 0x0
            Scaleform::GFx::InputEventsQueueEntry::TouchEntry touchEntry;  // 0x0
            Scaleform::GFx::InputEventsQueueEntry::GestureEntry gestureEntry;  // 0x0
            Scaleform::GFx::InputEventsQueueEntry::GamePadAnalogEntry gamepadAnalogEntry;  // 0x0
            Scaleform::GFx::InputEventsQueueEntry::AccelerometerEntry accelerometerEntry;  // 0x0
            Scaleform::GFx::InputEventsQueueEntry::GeolocationEntry geolocationEntry;  // 0x0
            Scaleform::GFx::InputEventsQueueEntry::StatusEntry statusEntry;  // 0x0
        };
    };
    typedef unsigned short ButtonsStateType;
    bool IsMouseEntry() const { return t == QE_Mouse; }
    bool IsKeyEntry() const { return t == QE_Key; }
    bool IsTouchEntry() const;
    bool IsGestureEntry() const;
    bool IsAnalogGampadEntry() const { return t == QE_AnalogGamePad; }
    bool IsAccelerometerEntry() const { return t == QE_Accelerometer; }
    bool IsGeolocationEntry() const { return t == QE_Geolocation; }
    bool IsStatusEntry() const { return t == QE_Status; }
    const Scaleform::GFx::InputEventsQueueEntry::MouseEntry & GetMouseEntry() const { return u.mouseEntry; }
    Scaleform::GFx::InputEventsQueueEntry::MouseEntry & GetMouseEntry() { return u.mouseEntry; }
    const Scaleform::GFx::InputEventsQueueEntry::KeyEntry & GetKeyEntry() const { return u.keyEntry; }
    Scaleform::GFx::InputEventsQueueEntry::KeyEntry & GetKeyEntry() { return u.keyEntry; }
    const Scaleform::GFx::InputEventsQueueEntry::TouchEntry & GetTouchEntry() const;
    Scaleform::GFx::InputEventsQueueEntry::TouchEntry & GetTouchEntry();
    const Scaleform::GFx::InputEventsQueueEntry::GestureEntry & GetGestureEntry() const;
    Scaleform::GFx::InputEventsQueueEntry::GestureEntry & GetGestureEntry();
    const Scaleform::GFx::InputEventsQueueEntry::GamePadAnalogEntry & GetGamePadAnalogEntry() const { return u.gamepadAnalogEntry; }
    Scaleform::GFx::InputEventsQueueEntry::GamePadAnalogEntry & GetGamePadAnalogEntry() { return u.gamepadAnalogEntry; }
    const Scaleform::GFx::InputEventsQueueEntry::AccelerometerEntry & GetAccelerometerEntry() const { return u.accelerometerEntry; }
    Scaleform::GFx::InputEventsQueueEntry::AccelerometerEntry & GetAccelerometerEntry() { return u.accelerometerEntry; }
    const Scaleform::GFx::InputEventsQueueEntry::GeolocationEntry & GetGeolocationEntry() const { return u.geolocationEntry; }
    Scaleform::GFx::InputEventsQueueEntry::GeolocationEntry & GetGeolocationEntry() { return u.geolocationEntry; }
    const Scaleform::GFx::InputEventsQueueEntry::StatusEntry & GetStatusEntry() const { return u.statusEntry; }
    Scaleform::GFx::InputEventsQueueEntry::StatusEntry & GetStatusEntry() { return u.statusEntry; }
    Scaleform::GFx::InputEventsQueueEntry::QueueEntryType t;  // 0x0
    Scaleform::GFx::InputEventsQueueEntry::Entry u;  // 0x8
};

class InputEventsQueue {
public:
    typedef Scaleform::GFx::InputEventsQueueEntry QueueEntry;
    typedef unsigned short ButtonsStateType;
protected:
    Scaleform::GFx::InputEventsQueueEntry * PeekLastQueueEntry();
    const Scaleform::GFx::InputEventsQueueEntry * PeekLastQueueEntry() const;
    Scaleform::GFx::InputEventsQueueEntry * AddEmptyQueueEntry();
    bool IsAnyMouseMoved() const;
public:
    InputEventsQueue();
    bool IsQueueEmpty() const { return UsedEntries == 0 && LastMousePosMask == 0; }
    const Scaleform::GFx::InputEventsQueueEntry * GetEntry();
    void ResetQueue();
    void AddMouseMove(unsigned int, const Scaleform::Render::Point<float> &);
    void AddMouseButtonEvent(unsigned int, const Scaleform::Render::Point<float> &, unsigned int, unsigned int);
    void AddMouseWheel(unsigned int, const Scaleform::Render::Point<float> &, int);
    void AddMousePress(unsigned int mouseIndex, const Scaleform::Render::Point<float> & pos, unsigned int buttonsMask) {
        AddMouseButtonEvent(mouseIndex, pos, buttonsMask, 0);
    }

    void AddMouseRelease(unsigned int mouseIndex, const Scaleform::Render::Point<float> & pos, unsigned int buttonsMask) {
        AddMouseButtonEvent(mouseIndex, pos, buttonsMask, InputEventsQueueEntry::MouseButton_Released);
    }

    void AddKeyEvent(unsigned long, unsigned char, unsigned long, bool, Scaleform::KeyModifiers, unsigned char);
    void AddKeyDown(unsigned long code, unsigned char ascii, Scaleform::KeyModifiers specialKeysState, unsigned char keyboardIndex) {
        AddKeyEvent(code, ascii, 0, true, specialKeysState, keyboardIndex);
    }

    void AddKeyUp(unsigned long code, unsigned char ascii, Scaleform::KeyModifiers specialKeysState, unsigned char keyboardIndex) {
        AddKeyEvent(code, ascii, 0, false, specialKeysState, keyboardIndex);
    }

    void AddCharTyped(unsigned long wcharCode, unsigned char keyboardIndex) {
        AddKeyEvent(0, 0, wcharCode, true, KeyModifiers(0x80), keyboardIndex);
    }

    void AddGamePadAnalogEvent(unsigned long, float, float, unsigned int);
    void AddAccelerometerEvent(int, double, double, double, double);
    void AddGeolocationEvent(int, double, double, double, double, double, double, double, double);
    void AddStatusEvent(Scaleform::String *, Scaleform::String *, Scaleform::String *, Scaleform::String *);
protected:
    Scaleform::GFx::InputEventsQueueEntry Queue[100];  // 0x0
    unsigned __int64 StartPos;  // 0x1f40
    unsigned __int64 UsedEntries;  // 0x1f48
    Scaleform::Render::Point<float> LastMousePos[1];  // 0x1f50
    unsigned long LastMousePosMask;  // 0x1f58
};

class MouseState {
public:
    enum MouseButtonFlags {
        MouseButton_Released = 128,
        MouseButton_Move = 64,
        MouseButton_Wheel = 32,
    };
    enum MouseButtonMask {
        MouseButton_Left = 1,
        MouseButton_Right,
        MouseButton_Middle = 4,
        MouseButton_MaxNum = 16,
        MouseButton_LastButton = 0x8000,
        MouseButton_AllMask = 0xffff,
    };
    typedef unsigned short ButtonsStateType;
    MouseState();
    void ResetState();
    void UpdateState(const Scaleform::GFx::InputEventsQueueEntry &);
    bool IsMouseMoved() const { return MouseMoved; }
    void SetCursorType(unsigned int cursorType) { CursorType = mPresetCursorType == ~0u ? cursorType : mPresetCursorType; }
    unsigned int GetCursorType() const { return CursorType; }
    void PresetCursorType(unsigned int value) {
        mPresetCursorType = value;
        CursorType = value;
    }
    unsigned int GetPresetCursorType() const { return mPresetCursorType; }
    Scaleform::Render::Point<float> GetLastPosition() const { return LastPosition; }
    unsigned int GetButtonsState() const { return CurButtonsState; }
    unsigned int GetPrevButtonsState() const { return PrevButtonsState; }
    Scaleform::Ptr<Scaleform::GFx::InteractiveObject> GetActiveEntity() const;
    Scaleform::Ptr<Scaleform::GFx::InteractiveObject> GetTopmostEntity() const;
    Scaleform::Ptr<Scaleform::GFx::InteractiveObject> GetMouseButtonDownEntity(unsigned int) const;
    void SetActiveEntity(Scaleform::GFx::InteractiveObject * pentity);
    void SetTopmostEntity(Scaleform::GFx::InteractiveObject * pentity);

    void SetMouseButtonDownEntity(unsigned int, Scaleform::GFx::InteractiveObject *);
    bool IsTopmostEntityChanged() const;

    void SetMouseInsideEntityLast(bool abValue) { MouseInsideEntityLast = abValue; }
    bool IsMouseInsideEntityLast() const { return MouseInsideEntityLast; }
    bool IsActivated() const { return Activated; }
    void ResetPrevButtonsState() { PrevButtonsState = CurButtonsState; }
    void ResetMouseMovedState() {
        MouseMoved = false;
        WheelDelta = 0;
    }
    int GetWheelDelta() const { return WheelDelta; }
protected:
    Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> TopmostEntity;  // 0x0
    Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> PrevTopmostEntity;  // 0x8
    Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> ActiveEntity;  // 0x10
    Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2, Scaleform::ArrayDefaultPolicy> MouseButtonDownEntities;  // 0x18
    unsigned int CurButtonsState;  // 0x30
    unsigned int PrevButtonsState;  // 0x34
    Scaleform::Render::Point<float> LastPosition;  // 0x38
    unsigned int mPresetCursorType;  // 0x40
    unsigned int CursorType;  // 0x44
    int WheelDelta;  // 0x48
    bool TopmostEntityIsNull : 1;  // 0x4c
    bool PrevTopmostEntityWasNull : 1;  // 0x4c
    bool MouseInsideEntityLast : 1;  // 0x4c
    bool MouseMoved : 1;  // 0x4c
    bool Activated : 1;  // 0x4c
};

class EventId {
public:
    enum IdCode {
        Event_Invalid,
        Event_Load,
        Event_EnterFrame,
        Event_Unload = 4,
        Event_MouseMove = 8,
        Event_MouseDown = 16,
        Event_MouseUp = 32,
        Event_KeyDown = 64,
        Event_KeyUp = 128,
        Event_Data = 256,
        Event_Initialize = 512,
        Event_Press = 0x400,
        Event_Release = 0x800,
        Event_ReleaseOutside = 0x1000,
        Event_RollOver = 0x2000,
        Event_RollOut = 0x4000,
        Event_DragOver = 0x8000,
        Event_DragOut = 0x10000,
        Event_KeyPress = 0x20000,
        Event_Construct = 0x40000,
        Event_PressAux = 0x80000,
        Event_ReleaseAux = 0x100000,
        Event_ReleaseOutsideAux = 0x200000,
        Event_DragOverAux = 0x400000,
        Event_DragOutAux = 0x800000,
        Event_AuxEventMask = 0xf80000,
        Event_ButtonEventsMask = 0xfbfc00,
        Event_LastCombined = 0x800000,
        Event_NextAfterCombined = 0x1000000,
        Event_LoadStart = 0x1000000,
        Event_LoadError,
        Event_LoadProgress,
        Event_LoadInit,
        Event_SockClose,
        Event_SockConnect,
        Event_SockData,
        Event_SockXML,
        Event_XMLLoad,
        Event_XMLData,
        Event_MouseOver,
        Event_MouseOut,
        Event_Click,
        Event_DoubleClick,
        Event_MouseWheel,
        Event_Added,
        Event_Removed,
        Event_Activate,
        Event_Deactivate,
        Event_Render,
        Event_Resize,
        Event_FrameConstructed,
        Event_ExitFrame,
        Event_TouchBegin,
        Event_TouchEnd,
        Event_TouchMove,
        Event_TouchTap,
        Event_TouchOver,
        Event_TouchOut,
        Event_TouchRollOver,
        Event_TouchRollOut,
        Event_GestureBegin,
        Event_GestureEnd,
        Event_GestureUpdate,
        Event_GestureAll,
        Event_GamePadAnalogChange,
        Event_AccelerometerUpdate,
        Event_GeolocationUpdate,
        Event_Status,
        Event_End,
        Event_COUNT = 64,
    };
    EventId(unsigned long id, unsigned long key, unsigned char ascii, unsigned long wcharCode, unsigned char keyboardIndex) : Id(id), WcharCode(wcharCode), KeyCode(key), AsciiCode(ascii), RollOverCnt(0), MouseWheelDelta(0) {
        KeyboardIndex = static_cast<char>(keyboardIndex);
    }

    EventId(unsigned long aiValue) :
        Id(aiValue),
        RollOverCnt(0),
        ControllerIndex(-1) {
        KeysState.States = 0;
        MouseWheelDelta = 0;
        WcharCode = 0;
        KeyCode = 0;
        AsciiCode = 0;
    }
    EventId() :
        RollOverCnt(0),
        ControllerIndex(-1) {
        KeysState.States = 0;
        MouseWheelDelta = 0;
        Id = 0;
        WcharCode = 0;
        KeyCode = 0;
        AsciiCode = 0;
    }
    bool IsButtonEvent() const;
    bool IsKeyEvent() const;
    bool operator==(const Scaleform::GFx::EventId &) const;
    Scaleform::GFx::EventId & operator=(const Scaleform::GFx::EventId & eventId) {
        Id = eventId.Id;
        WcharCode = eventId.WcharCode;
        KeyCode = eventId.KeyCode;
        AsciiCode = eventId.AsciiCode;
        RollOverCnt = eventId.RollOverCnt;
        ControllerIndex = eventId.ControllerIndex;
        KeysState.States = eventId.KeysState.States;
        MouseWheelDelta = eventId.MouseWheelDelta;
        return *this;
    }
    int ConvertToButtonKeyCode() const;
    unsigned char ConvertKeyCodeToAscii() const;
    unsigned __int64 HashCode() const;
    unsigned int GetEventsCount() const;
    unsigned long Id;  // 0x0
    unsigned long WcharCode;  // 0x4
    unsigned long KeyCode;  // 0x8
    union {
        unsigned char AsciiCode;  // 0xc
        unsigned char ButtonId;  // 0xc
        unsigned int TouchID;  // 0xc
    };
    unsigned char RollOverCnt;  // 0x10
    union {
        char ControllerIndex;  // 0x11
        char MouseIndex;  // 0x11
        char KeyboardIndex;  // 0x11
    };
    Scaleform::KeyModifiers KeysState;  // 0x12
    char MouseWheelDelta;  // 0x13
};

class ButtonEventId : public Scaleform::GFx::EventId {
public:
    ButtonEventId(unsigned long id, int controllerIdx, unsigned int rollOverCnt, unsigned char buttonId) : EventId(id) {
        
            RollOverCnt = static_cast<UByte>(rollOverCnt);
            ControllerIndex = static_cast<char>(controllerIdx);
            ButtonId = buttonId;
        
    }
};

class GamePadAnalogEventId : public Scaleform::GFx::EventId {
public:
    GamePadAnalogEventId(unsigned long key, int controllerIdx, float x, float y) : EventId(Event_GamePadAnalogChange, key, 0, 0, static_cast<UByte>(controllerIdx)), AnalogX(x), AnalogY(y) {
    }

    float AnalogX;  // 0x14
    float AnalogY;  // 0x18
};

class TouchEventId : public Scaleform::GFx::EventId {
public:
    TouchEventId(unsigned long, int, unsigned int, float, Scaleform::Render::Size<float>, bool);
    float Pressure;  // 0x14
    Scaleform::Render::Size<float> Contact;  // 0x18
    bool PrimaryPoint;  // 0x20
};

class GestureEventId : public Scaleform::GFx::EventId {
public:
    enum GestureType {
        Gesture_Unknown,
        Gesture_Pan,
        Gesture_Zoom,
        Gesture_Rotate,
        Gesture_Swipe,
        Gesture_PressAndTap,
        Gesture_TwoFingerTap,
    };
    GestureEventId(unsigned long, Scaleform::GFx::GestureEventId::GestureType, float, float, float, float, float, float, float);
    Scaleform::GFx::GestureEventId::GestureType Gesture;  // 0x14
    float x;  // 0x18
    float y;  // 0x1c
    float OffsetX;  // 0x20
    float OffsetY;  // 0x24
    float ScaleX;  // 0x28
    float ScaleY;  // 0x2c
    float Rotation;  // 0x30
    float TapX;  // 0x34
    float TapY;  // 0x38
    bool TapXYUse;  // 0x3c
};

class AccelerometerEventId : public Scaleform::GFx::EventId {
public:
    AccelerometerEventId(int idAcc, double timestamp, double accelerationX, double accelerationY, double accelerationZ) : EventId(Event_AccelerometerUpdate), IdAcc(idAcc), Timestamp(timestamp), AccelerationX(accelerationX), AccelerationY(accelerationY), AccelerationZ(accelerationZ) {
    }

    int IdAcc;  // 0x14
    double Timestamp;  // 0x18
    double AccelerationX;  // 0x20
    double AccelerationY;  // 0x28
    double AccelerationZ;  // 0x30
};

class GeolocationEventId : public Scaleform::GFx::EventId {
public:
    GeolocationEventId(int idGeo, double latitude, double longitude, double altitude, double hAccuracy, double vAccuracy, double speed, double heading, double timestamp) : EventId(Event_GeolocationUpdate), IdGeo(idGeo), Latitude(latitude), Longitude(longitude), Altitude(altitude), HAccuracy(hAccuracy), VAccuracy(vAccuracy), Speed(speed), Heading(heading), Timestamp(timestamp) {
    }

    int IdGeo;  // 0x14
    double Latitude;  // 0x18
    double Longitude;  // 0x20
    double Altitude;  // 0x28
    double HAccuracy;  // 0x30
    double VAccuracy;  // 0x38
    double Speed;  // 0x40
    double Heading;  // 0x48
    double Timestamp;  // 0x50
};

class StatusEventId : public Scaleform::GFx::EventId {
public:
    StatusEventId(Scaleform::String * code, Scaleform::String * level, Scaleform::String * extensionId, Scaleform::String * contextId) : EventId(Event_Status), Code(code), Level(level), ExtensionId(extensionId), ContextId(contextId) {
    }

    Scaleform::String * Code;  // 0x18
    Scaleform::String * Level;  // 0x20
    Scaleform::String * ExtensionId;  // 0x28
    Scaleform::String * ContextId;  // 0x30
};

struct EventIdHashFunctor {
    unsigned __int64 operator()(const Scaleform::GFx::EventId &) const;
};

}  // namespace GFx

}  // namespace Scaleform

#include "scaleform/gfx/gfx_interactiveobject.h"

namespace Scaleform {

namespace GFx {

inline Scaleform::Ptr<Scaleform::GFx::InteractiveObject> MouseState::GetActiveEntity() const {
    return ActiveEntity;
}

inline Scaleform::Ptr<Scaleform::GFx::InteractiveObject> MouseState::GetTopmostEntity() const {
    return TopmostEntity;
}

inline void MouseState::SetActiveEntity(Scaleform::GFx::InteractiveObject * pentity) {
    ActiveEntity = pentity;
}

inline void MouseState::SetTopmostEntity(Scaleform::GFx::InteractiveObject * pentity) {
    PrevTopmostEntity = TopmostEntity;
    PrevTopmostEntityWasNull = TopmostEntityIsNull;
    TopmostEntity = pentity;
    TopmostEntityIsNull = pentity == NULL;
}

inline bool MouseState::IsTopmostEntityChanged() const {
    const Ptr<InteractiveObject> topmost = TopmostEntity;
    const Ptr<InteractiveObject> prev = PrevTopmostEntity;
    return topmost != prev || (!topmost && !TopmostEntityIsNull) || (!prev && !PrevTopmostEntityWasNull);
}

}  // namespace GFx

}  // namespace Scaleform
