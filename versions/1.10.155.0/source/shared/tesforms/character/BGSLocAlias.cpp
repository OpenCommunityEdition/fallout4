#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/tesquest.h"

BGSBaseAlias *BGSLocAlias::GetLinkedAlias() const {
    TESQuest *pExternalQuest2 = QExternalQuest();
    if (pExternalQuest2)
        return pExternalQuest2->GetAlias(uiExternalAlias);
    return 0;
}
