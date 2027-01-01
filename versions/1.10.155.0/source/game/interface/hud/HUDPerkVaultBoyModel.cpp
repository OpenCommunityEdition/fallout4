#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudperkvaultboymodel.h"

HUDPerkVaultBoyModel::HUDPerkVaultBoyModel() {
    BSTGlobalEvent::RegisterSink<HUDPerkVaultBoyData>(this);
}

HUDPerkVaultBoyModel::~HUDPerkVaultBoyModel() {
    BSTGlobalEvent::EventSource<HUDPerkVaultBoyData> *pSource = &BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>::QInstance();
    if (pSource)
        pSource->UnregisterSink(this);
}
