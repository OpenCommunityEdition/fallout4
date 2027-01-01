#include "game/interface/pipboyperksdata.h"
#include "shared/tesforms/character/bgsperk.h"

const char *PipboyPerksData::GetPerkChainName(const BGSPerk *apRootPerk) {
    const char *pFullName = apRootPerk->GetFullName();
    if (pFullName && *pFullName != 0)
        return pFullName;
    return apRootPerk->GetFormEditorID();
}
