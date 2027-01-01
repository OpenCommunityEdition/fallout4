#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/pc/bsinputdefines_pc.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BSInputEventQueue;
class BSInputEventReceiver;
class ButtonEvent;
class CharacterEvent;
class CursorMoveEvent;
class DeviceConnectEvent;
class InputEvent;
class KinectEvent;
class MouseMoveEvent;
class ThumbstickEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

enum INPUT_EVENT_TYPE {
    IET_BUTTON,
    IET_MOUSE_MOVE,
    IET_CURSOR_MOVE,
    IET_CHAR,
    IET_THUMBSTICK,
    IET_DEVICE_CONNECT,
    IET_KINECT,
    IET_NONE,
};

class InputEvent {
public:
    enum HANDLED_RESULT {
        HR_UNHANDLED,
        HR_HANDLED_CONTINUE,
        HR_HANDLED_STOP,
    };
    virtual ~InputEvent() {}
    virtual bool HasIDCode() const { return false; }
    virtual const BSFixedString & QUserEvent() const;
    InputEvent() : eDevice(ID_NONE), _DeviceID(0), eEventType(IET_NONE), pNext(0), uiTimeCode(0xFFFFFFFF), eHandled(HR_UNHANDLED) {}
    INPUT_DEVICE QDevice() const { return eDevice; }
    int QDeviceID() const { return _DeviceID; }
    INPUT_EVENT_TYPE QEventType() const { return eEventType; }
    InputEvent * QNext() const { return pNext; }
    bool GetHandled() const;
    bool QStopped() const { return eHandled == HR_HANDLED_STOP; }
    void SetHandled_Continue() const { eHandled = HR_HANDLED_CONTINUE; }
    void SetHandled_Stop() const { eHandled = HR_HANDLED_STOP; }
protected:
    INPUT_DEVICE eDevice;  // 0x8
    int _DeviceID;  // 0xc
    INPUT_EVENT_TYPE eEventType;  // 0x10
    InputEvent * pNext;  // 0x18
    unsigned int uiTimeCode;  // 0x20
    mutable InputEvent::HANDLED_RESULT eHandled;  // 0x24
};

class IDEvent : public InputEvent {
public:
    IDEvent();
    virtual const BSFixedString & QUserEvent() const {
        if (bDisabled)
            return DisabledEventSC;
        return strUserEvent;
    }
    const BSFixedString & QRawUserEvent() const { return strUserEvent; }
    void SetUserEvent(const BSFixedString & arstrEventName) { strUserEvent = arstrEventName; }
    bool QDisabled() const { return bDisabled; }
    void SetDisabled(bool abFlag) { bDisabled = abFlag; }
    int QIDCode() const { return iIDCode; }
    virtual bool HasIDCode() const { return true; }
    static const BSFixedString UnmappedEventSC;
    static const BSFixedString DisabledEventSC;
protected:
    BSFixedString strUserEvent;  // 0x28
    int iIDCode;  // 0x30
    bool bDisabled;  // 0x34
};

class ButtonEvent : public IDEvent {
public:
    ButtonEvent(const ButtonEvent & arCopyEvent);
    ButtonEvent() : fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = IET_BUTTON; }
    void Init(INPUT_DEVICE aeDevice, int aDeviceID, int aiButtonID, float afValue, float afHeldDownSecs);
    float QAnalogValue() const { return fValue; }
    float QHeldDownSecs() const { return fHeldDownSecs; }
    bool QJustPressed() const { return 0.0f != fValue && 0.0f == fHeldDownSecs; }
    bool QHeldDown(float afNumHeldSecs) const { return 0.0f != fValue && afNumHeldSecs <= fHeldDownSecs; }
    bool QReleased(float afNumHeldSecs) const { return 0.0f == fValue && afNumHeldSecs <= fHeldDownSecs; }
    BSBUTTON_MAP GetBSButtonCode() const { return static_cast<BSBUTTON_MAP>((eDevice == ID_GAMEPAD ? 0x10000 : 0) | iIDCode); }
protected:
    float fValue;  // 0x38
    float fHeldDownSecs;  // 0x3c
};

class MouseMoveEvent : public IDEvent {
public:
    MouseMoveEvent() {
        eDevice = ID_MOUSE;
        iMouseInputX = 0;
        iMouseInputY = 0;
        eEventType = IET_MOUSE_MOVE;
        iIDCode = 2560;
    }
    void Init(int aDeviceID, int aiInputX, int aiInputY);
    int QMouseInputX() const { return iMouseInputX; }
    int QMouseInputY() const { return iMouseInputY; }
    static const int c_iMouseMoveIDS;
protected:
    int iMouseInputX;  // 0x38
    int iMouseInputY;  // 0x3c
};

class CursorMoveEvent : public IDEvent {
public:
    CursorMoveEvent() {
        eDevice = ID_MOUSE;
        iCursorPosX = 0;
        iCursorPosY = 0;
        eEventType = IET_CURSOR_MOVE;
        iIDCode = 2560;
    }
    void Init(int aDeviceID, int aiPosX, int aiPosY);
    int QCursorPosX() const { return iCursorPosX; }
    int QCursorPosY() const { return iCursorPosY; }
protected:
    int iCursorPosX;  // 0x38
    int iCursorPosY;  // 0x3c
};

class ThumbstickEvent : public IDEvent {
public:
    enum THUMBSTICK_ID {
        TI_LEFT = 11,
        TI_RIGHT,
    };
    ThumbstickEvent() {
        eDevice = ID_GAMEPAD;
        fXValue = 0.0f;
        fYValue = 0.0f;
        ePrevDir = DV_NONE;
        eCurrDir = DV_NONE;
        eEventType = IET_THUMBSTICK;
    }
    void Init(int aDeviceID, ThumbstickEvent::THUMBSTICK_ID aeID, float afXValue, float afYValue, DIRECTION_VAL aePrevDirection, DIRECTION_VAL aeCurrentDir);
    float QXValue() const { return fXValue; }
    float QYValue() const { return fYValue; }
    DIRECTION_VAL GetDirectionalPress() const {
        if (ePrevDir == DV_NONE && eCurrDir != DV_NONE)
            return eCurrDir;
        return DV_NONE;
    }
    DIRECTION_VAL GetDirectionalRelease() const {
        if (ePrevDir != DV_NONE && eCurrDir == DV_NONE)
            return ePrevDir;
        return DV_NONE;
    }
protected:
    float fXValue;  // 0x38
    float fYValue;  // 0x3c
    DIRECTION_VAL ePrevDir;  // 0x40
    DIRECTION_VAL eCurrDir;  // 0x44
};

class CharacterEvent : public InputEvent {
public:
    CharacterEvent() : uiChar(0) { eEventType = IET_CHAR; }
    void Init(unsigned int auiChar);
    unsigned int QChar() const { return uiChar; }
protected:
    unsigned int uiChar;  // 0x28
};

class DeviceConnectEvent : public InputEvent {
public:
    DeviceConnectEvent() : bConnected(true) { eEventType = IET_DEVICE_CONNECT; }
    void Init(INPUT_DEVICE aeDevice, int aDeviceID, bool abConnected);
    bool QConnected() const { return bConnected; }
protected:
    bool bConnected;  // 0x28
};

class KinectEvent : public IDEvent {
public:
    KinectEvent() {
        eDevice = ID_KINECT;
        eEventType = IET_KINECT;
    }
    void Init(const BSFixedString & astrEventName, const BSFixedString & astrHeard);
    const BSFixedString & QHeard() const;
protected:
    BSFixedString strHeard;  // 0x38
};

class BSInputEventQueue : public BSTSingletonSDM<BSInputEventQueue, BSTSingletonSDMOpStaticBuffer> {
public:
    BSInputEventQueue();
    void StartInputProcessing(BSInputEventReceiver & arReceiver);
    void RestartTimeCount(BSInputEventReceiver & arReceiver);
    void AddButtonEvent(INPUT_DEVICE aeDevice, int aDeviceID, int aiButtonID, float afValue, float afHeldDownSecs);
    void AddCharEvent(unsigned int auiChar);
    void AddMouseMoveEvent(int aDeviceID, int aiInputX, int aiInputY);
    void AddCursorMoveEvent(int aDeviceID, int aiPosX, int aiPosY);
    void AddThumbstickEvent(int aDeviceID, ThumbstickEvent::THUMBSTICK_ID aeID, float afXValue, float afYValue, DIRECTION_VAL aePrevDir, DIRECTION_VAL aeCurrDir);
    void AddConnectEvent(INPUT_DEVICE aeDevice, int aDeviceID, bool abConnected);
    void AddKinectEvent(const BSFixedString & astrEventName, const BSFixedString & astrHeard);
protected:
    InputEvent * RemoveOldestEventInQueue(INPUT_EVENT_TYPE);
    InputEvent * GetQueueHead(unsigned int & arTimeCount);
    void PushOntoInputQueue(InputEvent * apEvent);
    static const unsigned char c_byMaxButtonEvents;
    static const unsigned char c_byMaxCharEvents;
    static const unsigned char c_byMaxMouseEvents;
    static const unsigned char c_byMaxCursorEvents;
    static const unsigned char c_byMaxThumbstickEvents;
    static const unsigned char c_byMaxConnectEvents;
    static const unsigned char c_byMaxKinectEvents;
    ButtonEvent ButtonEventsA[30];  // 0x8
    CharacterEvent CharEventsA[15];  // 0x788
    MouseMoveEvent MouseEventsA[3];  // 0xa58
    CursorMoveEvent CursorEventsA[3];  // 0xb18
    ThumbstickEvent ThumbstickEventsA[6];  // 0xbd8
    DeviceConnectEvent ConnectEventsA[3];  // 0xd88
    KinectEvent KinectEventsA[3];  // 0xe18
    BSReadWriteLock InputLock;  // 0xed8
    InputEvent * pQueueHead;  // 0xee0
    InputEvent * pQueueTail;  // 0xee8
    unsigned int uiEventTimeCounter;  // 0xef0
};

class BSInputEventReceiver {
protected:
    virtual void PerformInputProcessing(const InputEvent *) = 0;
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xFFFFFFFF) {}
protected:
    unsigned int uiCurrInputTimeCount;  // 0x8
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
    virtual bool ShouldHandleEvent(const InputEvent *) { return false; }
    virtual void HandleEvent(const ButtonEvent *) {}
    virtual void HandleEvent(const CharacterEvent *) {}
    virtual void HandleEvent(const MouseMoveEvent *) {}
    virtual void HandleEvent(const CursorMoveEvent *) {}
    virtual void HandleEvent(const ThumbstickEvent *) {}
    virtual void HandleEvent(const DeviceConnectEvent *) {}
    virtual void HandleEvent(const KinectEvent *) {}
    BSInputEventUser() : InputEventHandlingEnabled(true) {}
    void HandleInputEvent(const InputEvent * apEvent);
    bool QInputEventHandlingEnabled() const { return InputEventHandlingEnabled; }
    void SetInputEventHandlingEnabled(bool abEnabled) { InputEventHandlingEnabled = abEnabled; }
protected:
    bool InputEventHandlingEnabled;  // 0x8
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
protected:
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
};

inline void BSInputEventUser::HandleInputEvent(const InputEvent *apEvent) {
    if (InputEventHandlingEnabled && apEvent && !apEvent->QStopped() && ShouldHandleEvent(apEvent)) {
        switch (apEvent->QEventType()) {
        case IET_BUTTON:
            HandleEvent(static_cast<const ButtonEvent *>(apEvent));
            break;
        case IET_CHAR:
            HandleEvent(static_cast<const CharacterEvent *>(apEvent));
            break;
        case IET_MOUSE_MOVE:
            HandleEvent(static_cast<const MouseMoveEvent *>(apEvent));
            break;
        case IET_CURSOR_MOVE:
            HandleEvent(static_cast<const CursorMoveEvent *>(apEvent));
            break;
        case IET_THUMBSTICK:
            HandleEvent(static_cast<const ThumbstickEvent *>(apEvent));
            break;
        case IET_DEVICE_CONNECT:
            HandleEvent(static_cast<const DeviceConnectEvent *>(apEvent));
            break;
        case IET_KINECT:
            HandleEvent(static_cast<const KinectEvent *>(apEvent));
            break;
        }
    }
}
