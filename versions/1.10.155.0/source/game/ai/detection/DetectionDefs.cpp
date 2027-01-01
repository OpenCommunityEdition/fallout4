#include "game/ai/aitimer.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/gameenums.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

void DetectionLevels::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&sVisualLevel, sizeof(sVisualLevel), 0);
    apSaveGameBuffer->SaveData(&sSoundLevel, sizeof(sSoundLevel), 0);
}

void DetectionLevels::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 2, 2);
    apLoadGameBuffer->LoadDataEndian(&sSoundLevel, 2, 2);
}

DetectionFormulaData::DetectionFormulaData() : eLOSLocation(ACTOR_LOS_LOCATION_NONE), iAmbush(0), iTargetRaceSize(0),
                                           iTargetActionSound(0), fLightLevel(0.0f), fModifiedLightLevel(0.0f),
                                           fVisualDetectionDistance(0.0f), fSoundDetectionDistance(0.0f), fPerception(0.0f),
                                           fBasePerception(0.0f), fBlindness(0.0f), fDeafness(0.0f), fTargetDistance(0.0f),
                                           fTargetAngle(0.0f), fTargetVerticalAngle(0.0f), fTargetAgility(0.0f), fTargetSneakSkill(0.0f),
                                           fTargetBaseStealth(0.0f), fTargetEquippedWeight(0.0f), fTargetMovementNoiseMult(0.0f),
                                           fTargetStealth(0.0f), fTargetVisibility(1.0f), fVisualDetectionLevel(0.0f),
                                           fSoundDetectionLevel(0.0f), bLOS(false), b360LOS(false), bExterior(false), bAlert(false),
                                           bSleeping(false), bNightEye(false), bTargetMoving(false), bTargetRunning(false),
                                           bTargetSneaking(false), bTargetInvisible(false), bTargetInCover(false), bTargetObserved(false),
                                           bCombatTarget(false), bFlying(false) {}
