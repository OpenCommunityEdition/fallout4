#pragma once
#include "gamebryo/corelibs/nimain/nipoint2.h"

class OldScreenEffectControl {
public:
    OldScreenEffectControl();
    void TriggerBurst(float afIntensity, float afFadeRate) {
        fBurstState = afIntensity;
        fBurstFadeRate = afFadeRate;
    }
    void TriggerShudder(float afIntensity, float afLength) {
        fShudderScale = afIntensity;
        fShudderLength = afLength;
        fShudderState = 0;
    }
    void TriggerVerticalHold(float afRate, float afCount) {
        fVHoldState = afCount;
        fVHoldRate = afRate;
    }
    void TriggerVerticalScan() { fVScanDelay = 0; }
    void TriggerFlicker() { fFlickerDelay = 0; }
    const NiPoint2 & QUVOffset() { return UVOffset; }
    const float QBurstAmount() { return fBurstAmount; }
    const float QBrightness() { return fBrightness; }
    const float QVerticalScanPosition() { return fVScanState; }
    void SetVScanRate(float afRate) { fVScanRate = afRate; }
    void SetPulseParameters(float afIntensity, float afRate) {
        fPulseIntensity = afIntensity;
        fPulseRate = afRate;
    }
    void SetFlickerParameters(float afFrequency, float afBrightness) {
        fFlickerFrequency = afFrequency;
        fFlickerBrightness = afBrightness;
    }
    void SetFlickerDelay(float afMinDelay, float afMaxDelay) {
        fFlickerMinDelay = afMinDelay;
        fFlickerMaxDelay = afMaxDelay;
    }
    void SetFlickerDuration(float afMinDuration, float afMaxDuration) {
        fFlickerMinDuration = afMinDuration;
        fFlickerMaxDuration = afMaxDuration;
    }
    void SetVScanDelay(float afMinDelay, float afMaxDelay) {
        fVScanDelayMin = afMinDelay;
        fVScanDelayMax = afMaxDelay;
    }
    void SetScanlinesEnabled(bool abEnable) { bDoScanlines = abEnable; }
    bool QScanlinesEnabled() { return bDoScanlines; }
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
