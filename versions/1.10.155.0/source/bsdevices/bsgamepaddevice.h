#pragma once
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputdevice.h"

struct ThumbstickDirectionHandler {
    ThumbstickDirectionHandler();
    void HandleThumbstickEvent(float afPollDelta, float afX, float afY, DIRECTION_VAL & arPrevDir, DIRECTION_VAL & arCurrDir);
    bool QRepeat() const;
    void SetRepeatFlag(bool);
    void StartDebounce();
    float QShortRepeatRate() const;
    float QLongRepeatRate() const;
    void SetRepeatRates(float afShortRepeatRate, float afLongRepeatRate) {
        fShortRepeatRate = afShortRepeatRate;
        fLongRepeatRate = afLongRepeatRate;
    }
protected:
    bool ShouldSendRepeatEvent(float afHeldDownSecs);
    void ResetRepeat();
    float fRepeatTimer;  // 0x0
    float fLongRepeatRate;  // 0x4
    float fShortRepeatRate;  // 0x8
    DIRECTION_VAL eLastPressedDir;  // 0xc
    unsigned int uiNumRepeats;  // 0x10
    float fHeldTime;  // 0x14
    bool bRepeat;  // 0x18
    bool bDebounce;  // 0x19
};

class BSGamepadDevice : public BSInputDevice {
public:
    template <class T>
    struct GamepadState {
        T HWState;
        float fLTriggerNormVal;
        float fRTriggerNormVal;
        float fLXAxisNormVal;
        float fLYAxisNormVal;
        float fRXAxisNormVal;
        float fRYAxisNormVal;
    };
    virtual void SetVibration(float, float) = 0;
    virtual void SetDirectionRepeatRates(float afRepeatShort, float afRepeatLong, bool abLeft);
    virtual void RestoreDirectionRepeatRates(bool abLeft);
    virtual void SetDeviceLight(const unsigned int (&aiColorA)[3]);
    virtual void ResetDeviceLight() {}
    virtual bool IsRemoteController() { return false; }
protected:
    virtual void NormalizeThumbstickValue(int aiXHardware, int aiYHardware, float & arfXOut, float & arfYOut) const;
private:
    virtual void DoEnableListeningMode() {}
public:
    BSGamepadDevice();
    virtual void Initialize() = 0;
    virtual void Poll(float) = 0;
    virtual void Shutdown() = 0;
    virtual void ClearInputState() = 0;
    virtual bool IsConnected() const { return bConnected && _DeviceID != -1; }
    void SetForceGamepadID(int aiValue) { iForceGamepadID = aiValue; }
    void EnableListeningMode();
protected:
    void ProcessThumbstickValue(int aiXHardware, int aiYHardware, float afMinDeadzone, float afMaxDeadzone, float & arfXOut, float & arfYOut);
    void ProcessThumbstickValueNormalized(float afXNormalized, float afYNormalized, float afMinDeadzone, float afMaxDeadzone, float & arfXOut, float & arfYOut);
    float NormalizeTriggerValue(const int aiValue, const float afDeadZoneThreshold) const;
    static float FLerp(float x1, float x2, float y1, float y2, float value);
    static float FLerp01(float y1, float y2, float value);
    ThumbstickDirectionHandler LTDirectionHandler;  // 0x70
    ThumbstickDirectionHandler RTDirectionHandler;  // 0x8c
    int iForceGamepadID;  // 0xa8
    bool bConnected;  // 0xac
    bool bListeningForInput;  // 0xad
};
