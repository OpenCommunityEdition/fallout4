#pragma once
#include "gamebryo/corelibs/nimain/nipoint2.h"

class OldScreenEffectControl {
public:
    OldScreenEffectControl();
    void TriggerBurst(float afIntensity, float afFadeRate);
    void TriggerShudder(float afIntensity, float afLength);
    void TriggerVerticalHold(float afRate, float afCount);
    void TriggerVerticalScan();
    void TriggerFlicker();
    const NiPoint2 & QUVOffset();
    const float QBurstAmount();
    const float QBrightness();
    const float QVerticalScanPosition();
    void SetVScanRate(float afRate);
    void SetPulseParameters(float afIntensity, float afRate);
    void SetFlickerParameters(float afFrequency, float afBrightness);
    void SetFlickerDelay(float afMinDelay, float afMaxDelay);
    void SetFlickerDuration(float afMinDuration, float afMaxDuration);
    void SetVScanDelay(float afMinDelay, float afMaxDelay);
    void SetScanlinesEnabled(bool abEnable);
    bool QScanlinesEnabled();
    void Update();
private:
    NiPoint2 UVOffset;  // 0x0
    float fBurstAmount;  // 0x8
    float fBrightness;  // 0xc
    float fVScanState;  // 0x10
    float fVScanRate;  // 0x14
    float fPulseIntensity;  // 0x18
    float fPulseRate;  // 0x1c
    float fFlickerMinDelay;  // 0x20
    float fFlickerMaxDelay;  // 0x24
    float fFlickerMinDuration;  // 0x28
    float fFlickerMaxDuration;  // 0x2c
    float fFlickerFrequency;  // 0x30
    float fFlickerBrightness;  // 0x34
    float fVScanDelayMin;  // 0x38
    float fVScanDelayMax;  // 0x3c
    bool bDoScanlines;  // 0x40
    float fBurstState;  // 0x44
    float fBurstFadeRate;  // 0x48
    float fShudderState;  // 0x4c
    float fVScanDelay;  // 0x50
    float fFlickerDelay;  // 0x54
    float fVHoldState;  // 0x58
    float fShudderScale;  // 0x5c
    float fShudderLength;  // 0x60
    float fVHoldRate;  // 0x64
    float fTime;  // 0x68
    bool bFlickering;  // 0x6c
};
