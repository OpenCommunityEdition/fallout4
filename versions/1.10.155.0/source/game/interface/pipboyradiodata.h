#pragma once
#include "bscore/bstevent.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyobject.h"

class BSFixedString;
class PipboyArray;
class PipboyObject;
class PipboyRadioData;
class PipboyThrottleManager;
template <class T> class BSTEventSource;
namespace RadioManager { struct PipboyFrequencyDetectionEvent; struct PipboyRadioTuningEvent; }

class PipboyRadioData : public PipboyDataGroup, public BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>,
        public BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
    PipboyRadioData(const PipboyRadioData &);
public:
    PipboyRadioData(PipboyThrottleManager &arThrottleManager, PipboyArray &arRadioStationArray);

    template <class Functor>
    void ForEachRadioStation(const Functor &arFunc) const {
        for (unsigned int i = 0; i < rRadioStations.GetSize(); ++i)
            arFunc(rRadioStations.GetElement<PipboyObject>(i));
    }

    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
    const PipboyObject *GetRadioStation(unsigned int auiId) const;
protected:
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyRadioTuningEvent &,
                                              BSTEventSource<RadioManager::PipboyRadioTuningEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyFrequencyDetectionEvent &,
                                              BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent> *);
private:
    void AddStation(float afFrequency);
    void operator=(const PipboyRadioData &);
public:
    static const BSFixedString StationNameKeySC;
    static const BSFixedString StationFrequencyKeySC;
    static const BSFixedString StationActiveKeySC;
    static const BSFixedString StationInRangeKeySC;
private:
    PipboyArray &rRadioStations;
};
