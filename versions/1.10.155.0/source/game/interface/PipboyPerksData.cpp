#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyperksdata.h"
#include "game/interface/pipboythrottlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsperk.h"

const BSFixedString PipboyPerksData::PerkChainNameKeySC("Name");
const BSFixedString PipboyPerksData::PerkChainRankKeySC("Rank");
const BSFixedString PipboyPerksData::PerkChainMaxRankKeySC("MaxRank");
const BSFixedString PipboyPerksData::PerkChainClipKeySC("Clip");
const BSFixedString PipboyPerksData::PerkChainSWFFileKeySC("SWFFile");
const BSFixedString PipboyPerksData::PerkChainPerksKeySC("Perks");
const BSFixedString PipboyPerksData::PerkChainListVisibilityKeySC("ListVisible");
const BSFixedString PipboyPerksData::PerkDescriptionKeySC("Description");

PipboyPerksData::PipboyPerksData(PipboyThrottleManager &arThrottleManager, PipboyArray &arPerkChains) : PipboyDataGroup(arThrottleManager,
                                 arPerkChains), rPerkChains(arPerkChains) {}

void PipboyPerksData::DoClearData() {
    rPerkChains.Clear();
    PerkChainRoots.Clear(true);
    PerksArray.Clear(true);
}

void PipboyPerksData::DoClearSink() {
    if (pPlayer)
        pPlayer->BSTEventSource<PerkValueEvents::PerkValueChangedEvent>::UnregisterSink(this);
}

const char *PipboyPerksData::GetPerkChainName(const BGSPerk *apRootPerk) {
    const char *pFullName = apRootPerk->GetFullName();
    if (pFullName && *pFullName != 0)
        return pFullName;
    return apRootPerk->GetFormEditorID();
}
