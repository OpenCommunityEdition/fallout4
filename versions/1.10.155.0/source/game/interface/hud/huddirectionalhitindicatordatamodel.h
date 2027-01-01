#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"

class Actor;
class BSTArrayHeapAllocator;
class DirectionalHitIndicatorResultEvent;
class TESHitEvent;
struct HUDModeEvent;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;

class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent> {
public:
    HUDDirectionalHitIndicatorDataModel();
    virtual ~HUDDirectionalHitIndicatorDataModel();
    void UpdateHUDModel();
private:
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent &, BSTEventSource<TESHitEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
    BSTValueEventSource<DirectionalHitIndicatorResultEvent> CurrentDirectionalHitIndicators;  // 0x10
    BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >, BSTArrayHeapAllocator> QueuedHitSourcesA;  // 0x40
    HUDModes ValidHUDModes;  // 0x58
};
