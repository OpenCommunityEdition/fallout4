#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/vats.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboystatusdata.h"

const BSFixedString PipboyStatusData::IsDataUnavailableKeySC("IsDataUnavailable");
const BSFixedString PipboyStatusData::IsLoadingKeySC("IsLoading");
const BSFixedString PipboyStatusData::IsPlayerDeadKeySC("IsPlayerDead");
const BSFixedString PipboyStatusData::IsPlayerInDialogueKeySC("IsPlayerInDialogue");
const BSFixedString PipboyStatusData::IsMenuOpenKeySC("IsMenuOpen");
const BSFixedString PipboyStatusData::IsPipboyNotEquippedKeySC("IsPipboyNotEquipped");
const BSFixedString PipboyStatusData::IsInAnimationKeySC("IsInAnimation");
const BSFixedString PipboyStatusData::IsInVatsKeySC("IsInVats");
const BSFixedString PipboyStatusData::IsInVatsPlaybackKeySC("IsInVatsPlayback");
const BSFixedString PipboyStatusData::IsInAutoVanityKeySC("IsInAutoVanity");
const BSFixedString PipboyStatusData::IsPlayerMovementLockedSC("IsPlayerMovementLocked");
const BSFixedString PipboyStatusData::IsPlayerPipboyLockedSC("IsPlayerPipboyLocked");
const BSFixedString PipboyStatusData::PipboyEffectColorKeySC("EffectColor");
const BSFixedString PipboyStatusData::MinigameFormIdArrayKeySC("MinigameFormIds");

BSEventNotifyControl PipboyStatusData::ProcessEvent(const VATSEvents::ModeChange &arEvent, BSTEventSource<VATSEvents::ModeChange> *apSrc) {
    UpdateInVatsPlayback();
    return Continue;
}

void PipboyStatusData::AddMinigameFormId(PipboyArray &arFormIdArray, unsigned int aMinigameFormId) {
    arFormIdArray.CreateElement(aMinigameFormId);
}
