#pragma once

class TESObjectREFR;
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }

namespace RadioManager {

struct PipboyFrequencyDetectionEvent {
    PipboyFrequencyDetectionEvent(float afFrequency, bool abDetected) : fFrequency(afFrequency), bDetected(abDetected) {}
    float fFrequency;
    bool bDetected;
};

struct PipboyTransmitterDetectionEvent {
private:
    PipboyTransmitterDetectionEvent(const RadioManager::PipboyTransmitterDetectionEvent &);
public:
    PipboyTransmitterDetectionEvent(const TESObjectREFR &arTransmitter, bool aDetected)
        : rTransmitter(arTransmitter), Detected(aDetected) {}

private:
    RadioManager::PipboyTransmitterDetectionEvent &operator=(const RadioManager::PipboyTransmitterDetectionEvent &);
public:
    const TESObjectREFR &rTransmitter;
    bool Detected;
};

struct PipboyRadioTuningEvent {
    PipboyRadioTuningEvent(float afFrequency, bool abTemporary) : fFrequency(afFrequency), bTemporary(abTemporary) {}
    float fFrequency;
    bool bTemporary;
};

}  // namespace RadioManager
