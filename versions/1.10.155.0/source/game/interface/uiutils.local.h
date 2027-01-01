#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "game/interface/uimessagedata.h"

class ActiveEffect;
class Actor;
class BSTArrayHeapAllocator;
class TESObjectREFR;
class UpdateHPGainFunctor;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace MainStatus { struct StageEvent; }

namespace `anonymous-namespace' {

class RobotSelectionCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
    void BuildBotList(BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol> > &);
    BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator> NearbyRobots;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FurnitureHandle;  // 0x28
};

class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
};

}  // namespace `anonymous-namespace'

class UpdateHPGainFunctor {
    UpdateHPGainFunctor(const UpdateHPGainFunctor &);
public:
    UpdateHPGainFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    float QHPGain() const;
private:
    UpdateHPGainFunctor & operator=(const UpdateHPGainFunctor &);
    float fHPGain;  // 0x0
};
