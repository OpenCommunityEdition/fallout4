#include "shared/ai/actordefshared.h"
#include "shared/sharedenums.h"
#ifdef BETAVERSION
#include "game/gameenums.h"

extern const char *pStanceNameArray[6];
extern const char *pStanceModifierNameArray[2];
extern const char *pStanceLocationNameArray[3];

const char *GetActorStanceName(ACTOR_STANCE aeStance) {
    if (aeStance < STANCE_COUNT)
        return pStanceNameArray[aeStance];
    return "Invalid Stance";
}

const char *GetActorStanceModifierName(ACTOR_STANCE_MODIFIER aeStanceModifier) {
    if (aeStanceModifier < STANCE_MODIFIER_COUNT)
        return pStanceModifierNameArray[aeStanceModifier];
    return "Invalid Stance Modifier";
}

const char *GetActorStanceLocationName(ACTOR_STANCE_LOCATION aeStanceLocation) {
    if (aeStanceLocation < STANCE_LOCATION_COUNT)
        return pStanceLocationNameArray[aeStanceLocation];
    return "Invalid Stance Location";
}
#endif

unsigned int GetStanceKey(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeStanceModifier) {
    return aeStanceModifier << 8 | aeStance;
}

unsigned int GetStanceFireLocationKey(unsigned int auiStanceKey, unsigned int auiAttackType, unsigned int auiEquipIndex) {
    return (auiEquipIndex << 8 | auiAttackType) << 16 | auiStanceKey;
}
