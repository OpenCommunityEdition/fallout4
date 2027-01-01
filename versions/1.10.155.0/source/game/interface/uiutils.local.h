#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/uimessagedata.h"

class ActiveEffect;
class Actor;
class BSTArrayHeapAllocator;
class TESObjectREFR;
class UpdateHPGainFunctor;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace MainStatus { struct StageEvent; }

namespace {

class RobotSelectionCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
    void BuildBotList(BSScrapArray<BSString > &);
    BSTArray<NiPointer<Actor> > NearbyRobots;
    BSPointerHandle<TESObjectREFR> FurnitureHandle;
};

class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
};

}  // namespace

class UpdateHPGainFunctor {
    UpdateHPGainFunctor(const UpdateHPGainFunctor &);
public:
    UpdateHPGainFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspEffect);
    float QHPGain() const;
private:
    UpdateHPGainFunctor & operator=(const UpdateHPGainFunctor &);
    float fHPGain;
};
