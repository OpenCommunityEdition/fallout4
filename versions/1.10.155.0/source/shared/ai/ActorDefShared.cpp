#include "shared/ai/actordefshared.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#ifdef BETAVERSION
#include "game/gameenums.h"

extern const char *pStanceNameArray[6];
extern const char *pStanceModifierNameArray[2];
extern const char *pStanceLocationNameArray[3];
#endif

BGSDefaultObject KeywordActorTypeDogDO_SC("KeywordActorTypeDog_DO", KYWD_ID, "This identifies an actor that is a dog.");
BGSDefaultObject NoPathFailureWarpingKeyword_SC("NoPathFailureWarping_DO", KYWD_ID, "This disables path failure warping.");

BGSDefaultObject KeywordPlayerCanStimpak("KeywordPlayerCanStimpak", KYWD_ID,
                                         "This identifies an actor that can get a stimpak from the player when in bleedout.");

BGSDefaultObject ActionSwimStart("ActionSwimStart_DO", AACT_ID, "The action sent when an actor should start swimming.");
BGSDefaultObject ActionSwimStop("ActionSwimStop_DO", AACT_ID, "The action sent when an actor should stop swimming.");
BGSDefaultObject ActionGunChange("ActionGunChange_DO", AACT_ID, "The action sent when the player is switching weapons.");

BGSDefaultObject Chargen3rdPersonCamera("Chargen3rdPersonCamera_DO", KYWD_ID,
                                        "This keyword is used to ignore user input data for the 3rd person camera. (0=normal, any other value=skip user data)");

BGSDefaultObject PerkGrenadeTrajectoryObject_DO("PerkGrenadeTrajectoryObject_DO", STAT_ID,
                                                "The object used for the grenade trajectory perk");

BGSDefaultObject PerkGrenadeTrajectoryShader_DO("PerkGrenadeTrajectoryShader_DO", EFSH_ID,
                                                "The effect shader used for the grenade trajectory perk");

BGSDefaultObject KeywordRoboticsExpertCommandMode("KeywordRoboticsExpertCommandMode_DO", KYWD_ID,
                                                  "This actor is in Robotics Expert Command Mode.");

BGSDefaultObject JumpHeightModifyingActorValueDO("JumpHeighModifyingActorValueDO", AVIF_ID, "Multiplies the actor's jump height");

#ifdef BETAVERSION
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
