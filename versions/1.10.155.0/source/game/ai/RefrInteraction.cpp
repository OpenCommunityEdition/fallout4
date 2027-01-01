#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/refrinteraction.h"
#include "game/ai/tesactiondata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SyncQueueObj::~SyncQueueObj() {}

RefrInteraction::~RefrInteraction() {
}

bool RefrInteraction::BeginInteractionHelper(TESActionData &arActionData, bool abInstant) {
    SyncQueueObj::SYNC_STATUS estatus = BeginInteractionImpl(arActionData, abInstant);
    if (estatus != SYNC_FAIL) {
        AssignHelper(true);
        if (abInstant && !estatus)
            BeginInteractionFinalizeImpl();
    }
    return estatus != SYNC_FAIL;
}

bool RefrInteraction::EndInteractionHelper(TESActionData &arActionData, bool abInstant) {
    return EndInteractionImpl(arActionData, abInstant);
}

void RefrInteraction::Assign(const BSTSmartPointer<RefrInteraction> &arspInteraction) {
    if (arspInteraction.GetPtr())
        arspInteraction->AssignHelper(false);
}

bool RefrInteraction::operator==(const BSTSmartPointer<RefrInteraction> &arspInteraction) const {
    RefrInteraction *other = arspInteraction.GetPtr();
    return hActor == other->hActor && hTargetRefr == other->hTargetRefr
        && const_cast<RefrInteraction *>(this)->QInteractMethod() == other->QInteractMethod();
}

bool RefrInteraction::IsInteractionTarget(const TESObjectREFR *apTargetRefr) const {
    return apTargetRefr && apTargetRefr == BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,
        HandleManager> >(hTargetRefr);
}

bool RefrInteraction::IsInteractionTarget(const BSPointerHandle<TESObjectREFR> &arhTargetRefr) const {
    if (arhTargetRefr != BSUntypedPointerHandle<21, 5>::hNull) {
        if (arhTargetRefr == hTargetRefr)
            return true;
    }
    return false;
}

void RefrInteraction::SetInteractionPair(BSPointerHandle<Actor> ahActor, BSPointerHandle<TESObjectREFR> ahTargetRefr) {
    hActor = ahActor;
    hTargetRefr = ahTargetRefr;
}

void RefrInteraction::Revert() {
    ClearHelper(false);
}

unsigned int RefrInteraction::GetFurnMarkerIndex() const {
    return -1;
}

BSPointerHandle<Actor> RefrInteraction::GetTargetActorHandle() const {
    return BSPointerHandle<Actor>(BSUntypedPointerHandle<21, 5>::hNull);
}

bool RefrInteraction::CanBeginInteractionImpl(Actor *) const {
    return true;
}

void RefrInteraction::AssignInteractionImpl(const BSTSmartPointer<RefrInteraction> &) const {
}

SyncQueueObj::SYNC_STATUS RefrInteraction::SyncImpl() {
    bSynced = true;
    return SYNC_OK;
}

bool RefrInteraction::DesyncImpl(bool, bool) {
    bSynced = false;
    return true;
}

void RefrInteraction::SaveGameImpl(BGSSaveFormBuffer *) const {
}

bool RefrInteraction::LoadGameImpl(BGSLoadFormBuffer *) {
    return true;
}

void RefrInteraction::FinishLoadGameImpl() {
}

void RefrInteraction::BeginInteractionFinalizeImpl() {
    SyncImpl();
}

void RefrInteraction::EndInteractionFinalizeImpl() {
}

void RefrInteraction::InitHavok() {
}

bool RefrInteraction::EndInteractionImpl(TESActionData &arActionData, bool abValue) {
    DesyncImpl(true, true);
    return true;
}
