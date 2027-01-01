#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "bssystem/bsfixedstring.h"

const BSFixedString IDEvent::UnmappedEventSC("Unmapped");
const BSFixedString IDEvent::DisabledEventSC("DISABLED");

ButtonEvent::ButtonEvent(const ButtonEvent &arCopyEvent) {
    eEventType = IET_BUTTON;
    eDevice = arCopyEvent.eDevice;
    eHandled = arCopyEvent.eHandled;
    iIDCode = arCopyEvent.iIDCode;
    fValue = arCopyEvent.fValue;
    fHeldDownSecs = arCopyEvent.fHeldDownSecs;
    strUserEvent = arCopyEvent.strUserEvent;
    bDisabled = arCopyEvent.bDisabled;
}

void ButtonEvent::Init(INPUT_DEVICE aeDevice, int aDeviceID, int aiButtonID, float afValue, float afHeldDownSecs) {
    eDevice = aeDevice;
    eHandled = HR_UNHANDLED;
    _DeviceID = aDeviceID;
    iIDCode = aiButtonID;
    fValue = afValue;
    fHeldDownSecs = afHeldDownSecs;
    strUserEvent = BSFixedString::QEmptyString();
    bDisabled = false;
}

void MouseMoveEvent::Init(int aDeviceID, int aiInputX, int aiInputY) {
    eDevice = ID_MOUSE;
    _DeviceID = aDeviceID;
    eHandled = HR_UNHANDLED;
    iMouseInputX = aiInputX;
    iMouseInputY = aiInputY;
    strUserEvent = BSFixedString::QEmptyString();
    bDisabled = false;
}

void CursorMoveEvent::Init(int aDeviceID, int aiPosX, int aiPosY) {
    eDevice = ID_MOUSE;
    _DeviceID = aDeviceID;
    eHandled = HR_UNHANDLED;
    iCursorPosX = aiPosX;
    iCursorPosY = aiPosY;
    strUserEvent = BSFixedString::QEmptyString();
    bDisabled = false;
}

void CharacterEvent::Init(unsigned int auiChar) {
    uiChar = auiChar;
    eDevice = ID_KEYBOARD;
    eHandled = InputEvent::HR_UNHANDLED;
}

void ThumbstickEvent::Init(int aDeviceID, ThumbstickEvent::THUMBSTICK_ID aeID, float afXValue, float afYValue,
    DIRECTION_VAL aePrevDirection, DIRECTION_VAL aeCurrentDir) {
    eDevice = ID_GAMEPAD;
    _DeviceID = aDeviceID;
    eHandled = HR_UNHANDLED;
    iIDCode = aeID;
    fXValue = afXValue;
    fYValue = afYValue;
    ePrevDir = aePrevDirection;
    eCurrDir = aeCurrentDir;
    strUserEvent = BSFixedString::QEmptyString();
    bDisabled = false;
}

void DeviceConnectEvent::Init(INPUT_DEVICE aeDevice, int aDeviceID, bool abConnected) {
    eDevice = aeDevice;
    _DeviceID = aDeviceID;
    bConnected = abConnected;
    eHandled = InputEvent::HR_UNHANDLED;
}

void KinectEvent::Init(const BSFixedString &astrEventName, const BSFixedString &astrHeard) {
    eHandled = InputEvent::HR_UNHANDLED;
    strUserEvent = astrEventName;
    strHeard = astrHeard;
    bDisabled = false;
}
