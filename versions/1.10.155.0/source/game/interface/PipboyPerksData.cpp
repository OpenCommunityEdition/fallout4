#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyperksdata.h"
#include "game/interface/pipboythrottlemanager.h"
#include "shared/tesforms/character/bgsperk.h"

PipboyPerksData::PipboyPerksData(PipboyThrottleManager &arThrottleManager, PipboyArray &arPerkChains) : PipboyDataGroup(arThrottleManager,
                                 arPerkChains), rPerkChains(arPerkChains) {}

const char *PipboyPerksData::GetPerkChainName(const BGSPerk *apRootPerk) {
    const char *pFullName = apRootPerk->GetFullName();
    if (pFullName && *pFullName != 0)
        return pFullName;
    return apRootPerk->GetFormEditorID();
}
