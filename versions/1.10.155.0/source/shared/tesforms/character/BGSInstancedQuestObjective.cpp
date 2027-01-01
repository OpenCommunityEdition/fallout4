#include "bscore/bsstring.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesquest.h"

BGSInstancedQuestObjective::BGSInstancedQuestObjective(BGSQuestObjective *apObj, unsigned int auiInstanceID) {
    pObjective = apObj;
    uiInstanceID = auiInstanceID;
    eInstanceState = apObj->GetState();
}

bool BGSInstancedQuestObjective::operator==(const BGSInstancedQuestObjective &arOtherObj) const {
    return pObjective == arOtherObj.pObjective && uiInstanceID == arOtherObj.uiInstanceID;
}

void BGSInstancedQuestObjective::RefreshState() {
    eInstanceState = pObjective->GetState();
}

void BGSInstancedQuestObjective::GetDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol> &arReturnText) const {
    arReturnText.Set(pObjective->GetDisplayText(), 0);
    BGSQuestInstanceText::ParseString(arReturnText, pObjective->GetOwner(), uiInstanceID);
}

bool BGSInstancedQuestObjective::IsValid() const {
    return pObjective != 0;
}
