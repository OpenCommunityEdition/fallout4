#include "shared/tesforms/character/bgsinstancedquestobjective.h"

bool BGSInstancedQuestObjective::operator==(const BGSInstancedQuestObjective &arOtherObj) const {
    return pObjective == arOtherObj.pObjective && uiInstanceID == arOtherObj.uiInstanceID;
}

bool BGSInstancedQuestObjective::IsValid() const {
    return pObjective != 0;
}
