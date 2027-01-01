#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/ai/bgsplayerevents.h"
#include "game/misc/deferreddeleter.local.h"
#include "game/savegame/bgssaveloadgame.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;

SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);

namespace {

const char *AnimationQueuePolicy::QName() {
    return "DeferredDeleter:Anim";
}

const char *BaseObjectQueuePolicy::QName() {
    return "DeferredDeleter:BaseObject";
}

const char *ReferenceQueuePolicy::QName() {
    return "DeferredDeleter:Object";
}

const char *Actor3DQueuePolicy::QName() {
    return "DeferredDeleter:Actor3D";
}

const char *BipedAnimQueuePolicy::QName() {
    return "DeferredDeleter:Biped";
}

const char *TempEffectQueuePolicy::QName() {
    return "DeferredDeleter:TempEffect";
}

const char *QueuedFileQueuePolicy::QName() {
    return "DeferredDeleter:QueuedFile";
}

const char *CloneReserverQueuePolicy::QName() {
    return "DeferredDeleter:CloneReserver";
}

const char *MuzzleFlashQueuePolicy::QName() {
    return "DeferredDeleter:MuzzleFlash";
}

const char *MovieResourceQueuePolicy::QName() {
    return "DeferredDeleter:MovieResource";
}

bool ReferenceIsPersistent(const TESObjectREFR &aRef) {
    return aRef.GetRefPersists() && &TESDataHandler::QInstance() && !TESDataHandler::QInstance().GetClearingData();
}

void DDQueueCollection::EnableDeferredDelete(bool abEnable) {
    bDefferedDeleteEnabled = abEnable;
}

bool DDQueueCollection::IsDeletingDefferred() const {
    return bDefferedDeleteEnabled && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading());
}

BSEventNotifyControl DDQueueCollection::ProcessEvent(const PositionPlayerEvent &arPositionPlayerEvent,
                                                     BSTEventSource<PositionPlayerEvent> *apTEventSource) {
    if (arPositionPlayerEvent.QType() == PositionPlayerEvent::POST_POSITION_PLAYER)
        DeleteAll();
    return Continue;
}

}  // namespace
