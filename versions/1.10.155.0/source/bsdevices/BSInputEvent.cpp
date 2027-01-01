#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"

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
