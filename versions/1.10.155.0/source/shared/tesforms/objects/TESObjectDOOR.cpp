#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/interface/uimessagedata.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/doorlock.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectdoor.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fAutoDoorDisplayDistance;
extern SettingT<GameSettingCollection> fAutoDoorActivateDistance;
namespace DoorLockpick { namespace { BSTEventSource<Event> &QEventSource(); } }

SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
SettingT<INISettingCollection> fNormalDoorFadeWait("fNormalDoorFadeWait:General", 0.01f);
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);

namespace DoorLockpick {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DoorLockpick

namespace {

NormalDoorFadeCallback::NormalDoorFadeCallback(TESObjectDOOR *apDoor,
                                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arDoorHandle) :
                                               pDoor(apDoor), hDoorHandle(arDoorHandle) {}

}  // namespace

bool TESObjectDOOR::CanActorOpenDoor(DoorLock *apDoorLock, TESObjectREFR *apDoorRef, Actor *apActor, bool &abOutMustPick) {
    return apDoorLock->CanActorUnlockDoorLock(apActor, apDoorRef, abOutMustPick);
}

namespace {

AutoDoorFadeCallback::AutoDoorFadeCallback(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arAutoDoorHandle) :
                                           hAutoDoorHandle(arAutoDoorHandle) {}

}  // namespace

float TESObjectDOOR::GetNotifySphereSize(float afRefScale) {
    return fAutoDoorDisplayDistance.Float() - fAutoDoorActivateDistance.Float() + fAutoDoorActivateDistance.Float() * afRefScale;
}
