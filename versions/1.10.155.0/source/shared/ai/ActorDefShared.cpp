#include "shared/ai/actordefshared.h"
#include "shared/sharedenums.h"

unsigned int GetStanceKey(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeStanceModifier) {
    return aeStanceModifier << 8 | aeStance;
}

unsigned int GetStanceFireLocationKey(unsigned int auiStanceKey, unsigned int auiAttackType, unsigned int auiEquipIndex) {
    return (auiEquipIndex << 8 | auiAttackType) << 16 | auiStanceKey;
}
