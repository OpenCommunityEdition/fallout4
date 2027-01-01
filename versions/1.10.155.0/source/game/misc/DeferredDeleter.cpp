#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/ai/bgsplayerevents.h"
#include "game/misc/deferreddeleter.local.h"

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

void DDQueueCollection::EnableDeferredDelete(bool abEnable) {
    bDefferedDeleteEnabled = abEnable;
}

BSEventNotifyControl DDQueueCollection::ProcessEvent(const PositionPlayerEvent &arPositionPlayerEvent,
                                                     BSTEventSource<PositionPlayerEvent> *apTEventSource) {
    if (arPositionPlayerEvent.QType() == PositionPlayerEvent::POST_POSITION_PLAYER)
        DeleteAll();
    return Continue;
}

}  // namespace
