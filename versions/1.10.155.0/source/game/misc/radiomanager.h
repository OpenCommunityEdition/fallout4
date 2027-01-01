#pragma once
#ifdef BETAVERSION
#include "bsmain/bspointerhandle.h"

class BGSSoundOutput;
template <class T> class BSScrapArray;
#endif

class TESObjectREFR;
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
template <class T> class BSTEventSink;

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

void TunePlayerRadio(float afFreq, bool abTemporary);
void EnablePlayerRadio(bool abEnable, bool abPlayOnOffSound);
float QCurrentPlayerFreq();
bool IsPlayerInOuterRange(float afTestFreq);
bool IsPlayerListening(float afFreq);
bool QPlayerRadioEnabled();
#ifdef BETAVERSION
struct TransmitterDebugData {
    TransmitterDebugData(BSPointerHandle<TESObjectREFR> aRef, float aDist, float aFreq, bool aPlayerDetect)
        : TransRef(aRef), Dist(aDist), Freq(aFreq), PlayerDetected(aPlayerDetect) {}

    BSPointerHandle<TESObjectREFR> TransRef;
    float Dist;
    float Freq;
    bool PlayerDetected;
};

struct ReceiverDebugData {
    ReceiverDebugData(BSPointerHandle<TESObjectREFR> aRef, const BGSSoundOutput *apOutputModel, float aCurrFreq, float aTunedFreq,
                      float aCurrVol, bool aIsOn, bool aIsPlayer)
        : RcvrRef(aRef), pOutputModel(apOutputModel), CurrFreq(aCurrFreq), TunedFreq(aTunedFreq), CurrVol(aCurrVol), IsOn(aIsOn),
          IsPlayer(aIsPlayer) {}

    BSPointerHandle<TESObjectREFR> RcvrRef;
    const BGSSoundOutput *pOutputModel;
    float CurrFreq;
    float TunedFreq;
    float CurrVol;
    bool IsOn;
    bool IsPlayer;
};

void GetTransmitterDebugData(BSScrapArray<RadioManager::TransmitterDebugData> &arData);
void GetReceiverDebugData(BSScrapArray<RadioManager::ReceiverDebugData> &arData);
#endif
void RegisterPipboyFrequencyDetectionSink(BSTEventSink<PipboyFrequencyDetectionEvent> *aSink);
void RegisterPipboyRadioTuningSink(BSTEventSink<PipboyRadioTuningEvent> *aSink);
void RegisterPipboyTransmitterDetectionSink(BSTEventSink<PipboyTransmitterDetectionEvent> *apSink);
void UnregisterPipboyFrequencyDetectionSink(BSTEventSink<PipboyFrequencyDetectionEvent> *aSink);
void UnregisterPipboyRadioTuningSink(BSTEventSink<PipboyRadioTuningEvent> *aSink);
void UnregisterPipboyTransmitterDetectionSink(BSTEventSink<PipboyTransmitterDetectionEvent> *apSink);

}  // namespace RadioManager
