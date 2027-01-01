#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"

class HUDPerkVaultBoySwfDisplayEvent;
class ShowingDialogueSpeechChallengeAnim;
class ShowingPerkVaultBoyState;
class ShowingVATSCritAnim;
struct BSTObjectArenaHeapAlloc;
struct HUDPerkVaultBoyData;
template <class T> class BSTEventSource;

class HUDPerkVaultBoyModel : private BSTEventSink<HUDPerkVaultBoyData> {
public:
    HUDPerkVaultBoyModel();
    virtual ~HUDPerkVaultBoyModel();
    void UpdateHUDModel();
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDPerkVaultBoyData &, BSTEventSource<HUDPerkVaultBoyData> *);
    BSTObjectArena<HUDPerkVaultBoyData, BSTObjectArenaHeapAlloc, 32> DisplayDataA;
    BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    BSTValueEventSink<ShowingPerkVaultBoyState> HUDShowingVaultBoy;
    BSTValueEventSink<ShowingVATSCritAnim> VATSShowingAnim;
    BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
    CountdownTimer CooldownTimer;
    BSSpinLock DataLock;
};
