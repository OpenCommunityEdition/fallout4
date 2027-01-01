#include "bssystem/bsfixedstring.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/bgslocation.h"

BSFixedString BGSLocAlias::Type("Loc");

BGSBaseAlias *BGSLocAlias::GetLinkedAlias() const {
    TESQuest *pExternalQuest2 = QExternalQuest();
    if (pExternalQuest2)
        return pExternalQuest2->GetAlias(uiExternalAlias);
    return 0;
}

void BGSLocAlias::UpdateFromExternalAlias() const {
    TESQuest *ptargetquest = pOwningQuest;
    if (!ptargetquest)
        return;
    if (!ptargetquest->QEnabled())
        return;
    TESQuest *pQuest = const_cast<BGSLocAlias *>(this)->QExternalQuest();
    if (!pQuest)
        return;
    BGSLocation *pcurrloc = 0;
    if (pQuest->QEnabled())
        pcurrloc = pQuest->GetAliasedLoc(uiExternalAlias);
    BGSLocation *pnewloc = pOwningQuest->GetAliasedLoc(uiAliasID);
    if (pnewloc == pcurrloc)
        return;
    if (pcurrloc) {
        pOwningQuest->ForceLocIntoAlias(uiAliasID, pcurrloc);
        return;
    }
    if (pnewloc)
        pOwningQuest->ClearLocAlias(this);
}
