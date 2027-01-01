#pragma once
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyobject.h"

class ActorValueInfo;
class BGSDefaultObject;
class BSFixedString;
class BSFixedStringCS;
class PipboyArray;
class PipboyObject;
class PipboyThrottleManager;
class PipboyWorkshopData;
class TESObjectREFR;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace Workshop { struct WorkshopModeEvent; }

class PipboyWorkshopData : public PipboyDataGroup, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
        public BSTEventSink<Workshop::WorkshopModeEvent> {
public:
    typedef int (*RatingFunctionType)(const TESObjectREFR &);
    typedef unsigned int (*GetValueFunctionType)(const TESObjectREFR &);
private:
    PipboyWorkshopData(const PipboyWorkshopData &);
public:
    PipboyWorkshopData(PipboyThrottleManager &arThrottleManager, PipboyArray &arWorkshopArray);

    template <class Functor>
    void ForEachWorkshopEntry(const Functor &arFunc) const {
        for (unsigned int i = 0; i < rWorkshopArray.GetSize(); ++i)
            arFunc(rWorkshopArray.GetElement<PipboyObject>(i));
    }

    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
private:
    void operator=(const PipboyWorkshopData &);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent &, BSTEventSource<Workshop::WorkshopModeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
                                              BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
    void UpdateWorkshopRatings(PipboyObject &arWorkshopEntry, TESObjectREFR &arWorkshop);
    static void PopulateEntry(const TESObjectREFR &arWorkshop, const BSFixedStringCS &arTextKey, unsigned int aValue, int aRating,
                              PipboyArray &arWorkshopDataSection);
    void PopulateEntry(const TESObjectREFR &arWorkshop, const ActorValueInfo &arObject,
                       unsigned int (*const &arGetValue)(const TESObjectREFR &), PipboyArray &arData);
    void PopulateEntry(const TESObjectREFR &arWorkshop, const BGSDefaultObject &arObject,
                       unsigned int (*const &arGetValue)(const TESObjectREFR &), PipboyArray &arData);
    void SetRatingAndGetFunctions(const ActorValueInfo &arInfo, int (*const &arRating)(const TESObjectREFR &),
                                  unsigned int (*const &arGet)(const TESObjectREFR &));
public:
    static const BSFixedString TextKeySC;
    static const BSFixedString ValueKeySC;
    static const BSFixedString WorkshopDataListKeySC;
    static const BSFixedString RatingKeySC;
    static const BSFixedString RaiderKeySC;
    static const BSFixedString MapMarkerIDKeySC;
    static const BSFixedString OwnedKeySC;
private:
    PipboyArray &rWorkshopArray;
    BSTHashMap<unsigned int, PipboyObject *, BSTDefaultScatterTable> WorkshopMap;
    BSTHashMap<BSFixedStringCS, int (*)(const TESObjectREFR &), BSTDefaultScatterTable> RatingUpdateFunctions;
    BSTHashMap<BSFixedStringCS, unsigned int (*)(const TESObjectREFR &), BSTDefaultScatterTable> GetValueFunctions;
};
