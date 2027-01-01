#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "bssystem/bsfixedstring.h"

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

void CharacterEvent::Init(unsigned int auiChar) {
    uiChar = auiChar;
    eDevice = ID_KEYBOARD;
    eHandled = InputEvent::HR_UNHANDLED;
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
