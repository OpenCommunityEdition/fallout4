#pragma once
#include "bscore/bstevent.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyobject.h"

class ActorValueInfo;
class BSFixedString;
class PipboyArray;
class PipboyObject;
class PipboySpecialData;
class PipboyThrottleManager;
template <class T> class BSTEventSource;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class PipboySpecialData : public PipboyDataGroup, private BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
    PipboySpecialData(const PipboySpecialData &);
public:
    PipboySpecialData(PipboyThrottleManager &arThrottleManager, PipboyArray &arSpecialsArray);

    template <class Functor>
    void ForEachSpecial(const Functor &arFunc) const {
        for (unsigned int i = 0; i < rSpecialsArray.GetSize(); ++i)
            arFunc(rSpecialsArray.GetElement<PipboyObject>(i));
    }

    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
protected:
    virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
                                              BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
private:
    void UpdateSpecial(PipboyObject &arSpecial, const ActorValueInfo &arValueinfo);
    PipboySpecialData & operator=(const PipboySpecialData &);
public:
    static const BSFixedString SpecialNameKeySC;
    static const BSFixedString SpecialValueKeySC;
    static const BSFixedString SpecialModifierKeySC;
    static const BSFixedString SpecialDescriptionKeySC;
    static const unsigned int SpecialStatCountSC;
    static const ActorValueInfo *SpecialStatTypesSC[7];
private:
    PipboyArray &rSpecialsArray;
};
