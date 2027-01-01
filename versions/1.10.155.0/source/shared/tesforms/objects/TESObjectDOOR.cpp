#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/uimessagedata.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/audio/bgsaudio.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/teleportdata.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/doorlock.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectdoor.local.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;
extern SettingT<GameSettingCollection> fAutoDoorDisplayDistance;
extern SettingT<GameSettingCollection> fAutoDoorActivateDistance;
namespace DoorLockpick { namespace { BSTEventSource<Event> &QEventSource(); } }
extern NiPointer<PlayerCharacter> pPlayer;
namespace { BaseFormComponent *GetComponentsDOOR(TESForm *, unsigned int); }

SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
SettingT<INISettingCollection> fNormalDoorFadeWait("fNormalDoorFadeWait:General", 0.01f);
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);

BGSDefaultObject TransitionCellBoundObject("TransitionCellBoundObject_DO", 27,
    "The reference to this in a transition cell indicates its bound. This is used to make sure the player is inside it before teleporting.");

BGSDefaultObject TransitionCellEnterEffect("TransitionCellEnterEffect_DO", 93,
    "This image space effect is played on entering an transition cell.");

BGSDefaultObject TransitionCellExitEffect("TransitionCellExitEffect_DO", 93,
    "This image space effect is played on exiting an transition cell.");

BGSDefaultObject KeywordNoPackageLockUnlockDO_SC("KeywordNoPackageLockUnlock_DO", 4,
    "Keyword (goes on the door base object) that indicates that the AI Lock/Unlock procedures should not lock or unlock this door.");

namespace {

RegisterComponentAccessFunction DOORregister(32, GetComponentsDOOR);

}  // namespace

namespace DoorLockpick {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DoorLockpick

TESObjectDOOR::TESObjectDOOR() {
    pOpenSound = 0;
    pCloseSound = 0;
    pLoopSound = 0;
    cFlags = 0;
    SetFormType(DOOR_ID);
}

void TESObjectDOOR::InitializeData() {
    pOpenSound = 0;
    pCloseSound = 0;
    pLoopSound = 0;
    cFlags = 0;
}

void TESObjectDOOR::InitItemImpl() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\TESForms\\Objects\\TESObjectDOOR.cpp", 240);
    if (!GetInitialized()) {
        unsigned int uitempint = 0;
        RandomTeleports.ConditionalRemove(
            [this, &uitempint](TESForm *&pform, bool &abRemove) -> BSContainer::ForEachResult {
                if (!InitItemT(pform, uitempint, this)) {
                    BSWARNING(WARN_MASTERFILE, "Could not find random teleport (%08X) for door '%s' (%08X).", uitempint, GetFormEditorID(),
                              GetFormID());
                    abRemove = true;
                }
                return BSContainer::Continue;
            },
            true);

        if (!InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(pOpenSound, uitempint, this))
            BSWARNING(WARN_MASTERFILE, "Could not find open-sound (%08X) for door '%s' (%08X).", uitempint, GetFormEditorID(), GetFormID());
        if (!InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(pCloseSound, uitempint, this))
            BSWARNING(WARN_MASTERFILE, "Could not find close-sound (%08X) for door '%s' (%08X).", uitempint, GetFormEditorID(), GetFormID());
        if (!InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(pLoopSound, uitempint, this))
            BSWARNING(WARN_MASTERFILE, "Could not find looping-sound (%08X) for door '%s' (%08X).", uitempint, GetFormEditorID(),
                      GetFormID());
        SetInitialized(true);
    }
}

namespace {

void DetachTransitionCell(TESObjectREFR &arLinkedDoor) {
    DoorTeleportData *pTeleport = arLinkedDoor.GetTeleport();
    TESObjectCELL *pCELL = pTeleport ? pTeleport->QTransitionCell() : 0;
    if (pCELL) {
        TESObjectREFR *pFirstRefr = pCELL->GetFirstRefr(arLinkedDoor.GetObjectReference(), true);
        if (pFirstRefr) {
            pFirstRefr->AddTeleport()->Copy(pTeleport);
            BGSOpenCloseForm::SetOpenState(pFirstRefr, false, true);
        }
    }
}

}  // namespace

void TESObjectDOOR::RequestTransitionCell(TESObjectCELL &arCell) {
    if (!arCell.QExtra().IncTransCellCount())
        tes->PreloadInterior(&arCell);
}

void TESObjectDOOR::ReleaseTransitionCell(TESObjectCELL &arCell) {
    if (!arCell.QExtra().DecTransCellCount() && !pSaveLoadGame->GetSaveGameLoading())
        tes->RemoveCellFromInteriorBuffer(&arCell);
}

namespace {

NormalDoorFadeCallback::NormalDoorFadeCallback(TESObjectDOOR *apDoor,
                                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arDoorHandle) :
                                               pDoor(apDoor), hDoorHandle(arDoorHandle) {}

void NormalDoorFadeCallback::OnFadeComplete() {
    if (pDoor)
        pDoor->HandlePlayerTeleport(hDoorHandle);
}

}  // namespace

void TESObjectDOOR::HandleCloseStart(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, bool abValue) {
    if (!abValue && pCloseSound && apREFR && !apREFR->GetTeleport() && !pPlayer->IsSleepingorResting())
        apREFR->PlayOneShotSoundAtRef(*pCloseSound);
}

bool TESObjectDOOR::CanActorIgnoreLock(TESObjectREFR *apDoorRef, Actor *apActor, bool abactivate, bool abmovement) {
    DoorLock theLock(apDoorRef);
    return CanActorIgnoreLock(&theLock, apActor, apDoorRef, abactivate, abmovement);
}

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

bool TESObjectDOOR::CanBeRandomTeleport(TESForm *apForm) {
    bool bretval = false;
    if (apForm) {
        switch (apForm->GetFormType()) {
        case CELL_ID:
            if (static_cast<TESObjectCELL *>(apForm)->GetInterior())
                bretval = true;
            break;
        case WRLD_ID:
            bretval = true;
            break;
        }
    }
    return bretval;
}
