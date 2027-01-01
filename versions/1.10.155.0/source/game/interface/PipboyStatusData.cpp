#include "bscore/bstevent.h"
#include "game/ai/combat/vats.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboystatusdata.h"

BSEventNotifyControl PipboyStatusData::ProcessEvent(const VATSEvents::ModeChange &arEvent, BSTEventSource<VATSEvents::ModeChange> *apSrc) {
    UpdateInVatsPlayback();
    return Continue;
}

void PipboyStatusData::AddMinigameFormId(PipboyArray &arFormIdArray, unsigned int aMinigameFormId) {
    arFormIdArray.CreateElement(aMinigameFormId);
}
