#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/doorlock.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fAutoDoorDisplayDistance;
extern SettingT<GameSettingCollection> fAutoDoorActivateDistance;

SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
SettingT<INISettingCollection> fNormalDoorFadeWait("fNormalDoorFadeWait:General", 0.01f);
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);

bool TESObjectDOOR::CanActorOpenDoor(DoorLock *apDoorLock, TESObjectREFR *apDoorRef, Actor *apActor, bool &abOutMustPick) {
    return apDoorLock->CanActorUnlockDoorLock(apActor, apDoorRef, abOutMustPick);
}

float TESObjectDOOR::GetNotifySphereSize(float afRefScale) {
    return fAutoDoorDisplayDistance.Float() - fAutoDoorActivateDistance.Float() + fAutoDoorActivateDistance.Float() * afRefScale;
}
