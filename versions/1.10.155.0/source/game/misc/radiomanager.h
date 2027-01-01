#pragma once

class TESObjectREFR;
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }

namespace RadioManager {

struct PipboyFrequencyDetectionEvent {
    PipboyFrequencyDetectionEvent(float afFrequency, bool abDetected);
    float fFrequency;  // 0x0
    bool bDetected;  // 0x4
};

struct PipboyTransmitterDetectionEvent {
private:
    PipboyTransmitterDetectionEvent(const RadioManager::PipboyTransmitterDetectionEvent &);
public:
    PipboyTransmitterDetectionEvent(const TESObjectREFR & arTransmitter, bool aDetected);
private:
    RadioManager::PipboyTransmitterDetectionEvent & operator=(const RadioManager::PipboyTransmitterDetectionEvent &);
public:
    const TESObjectREFR & rTransmitter;  // 0x0
    bool Detected;  // 0x8
};

struct PipboyRadioTuningEvent {
    PipboyRadioTuningEvent(float afFrequency, bool abTemporary);
    float fFrequency;  // 0x0
    bool bTemporary;  // 0x4
};

}  // namespace RadioManager
