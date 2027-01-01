#pragma once
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputdefines.h"

class BSFixedStringCS;
class BSGamepadDevice;
class BSInputDevice;
class BSInputDeviceManager;
class BSKeyboardDevice;
class BSMouseDevice;
class BSVirtualKeyboardDevice;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSInputDeviceManager : public BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum BS_DEVICES {
        BD_KEYBOARD,
        BD_MOUSE,
        BD_GAMEPAD,
        BD_DEBUG_GAMEPAD,
        BD_VIRTUAL_KEYBOARD,
        BD_COUNT,
    };
    BSInputDeviceManager();
    ~BSInputDeviceManager();
    void PollInputDevices(float afPollDelta);
    bool GetButtonNameFromID(INPUT_DEVICE aeDevice, int aiButtonID, BSFixedStringCS & arOutName) const;
    unsigned int GetButtonIDFromName(INPUT_DEVICE aeDevice, const BSFixedStringCS & arButtonName) const;
    bool GetKeyCodeFromID(INPUT_DEVICE aeDevice, int aiButtonID, unsigned int & arOutCode) const;
    bool QUsingGamepad() const;
    bool IsGamepadConnected() const;
    bool IsDebugGamepadConnected() const;
    BSGamepadDevice * QGamepad();
    BSGamepadDevice * QDebugGamepad();
    BSKeyboardDevice * QKeyboard();
    BSVirtualKeyboardDevice * QVkeyboard();
    BSMouseDevice * QMouse();
    void ClearInputState();
    void QueueGamepadEnabledChange(bool abFlag) {
        bQueuedGamepadEnableValue = abFlag;
        bValueQueued = true;
    }
    void ProcessGamepadEnabledChange();
    void SetPollingEnabled(bool abFlag) { bPollingEnabled = abFlag; }
    void SetInputDeviceLightState(const INPUT_DEVICE_LIGHT_STATE aeLightState, const bool abBeginState);
protected:
    void CreateInputDevices();
    void DestroyInputDevices();
    void ResolveInputDeviceLightStateColor(INPUT_DEVICE_LIGHT_STATE aeLightState, unsigned int (&aiColorA)[3]);
    BSInputDevice * pDevicesA[5];  // 0x8
    bool bDeviceLightStatesA[3];  // 0x30
    bool bQueuedGamepadEnableValue;  // 0x33
    bool bValueQueued;  // 0x34
    bool bPollingEnabled;  // 0x35
};
