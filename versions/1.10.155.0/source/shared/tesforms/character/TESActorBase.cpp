#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesactorbase.local.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;

void TESActorBase::SetAutoCalc(bool abAC) {
    if (GetFormTypeAsChar() == 45)
        SetFlagBit(16, abAC, true);
}

bool TESActorBase::AddChange(int aiChangeFlags) {
    if (TESDataHandler::QInstance().IsFormIDCreated(GetFormID())) {
        if (pSaveLoadGame->ShouldAddChanges(this, false)) {
            AddChangeFlags(aiChangeFlags);
            return true;
        }
        return false;
    }
    return TESForm::AddChange(aiChangeFlags);
}

void TESActorBase::RemoveChange(int aiChangeFlags) {
    if (TESDataHandler::QInstance().IsFormIDCreated(GetFormID()) && pSaveLoadGame->ShouldRemoveChanges(this))
        RemoveChangeFlags(aiChangeFlags);
    else
        TESForm::RemoveChange(aiChangeFlags);
}

void TESActorBase::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
}

void Reset3DMobIterator::Operate(Actor *apMob) {
    if (apMob->GetObjectReference() == pActorBase && apMob->GetCurrentAIProcess())
        apMob->GetCurrentAIProcess()->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(cFlags));
}

bool TESActorBase::GetIsPlayerOwner() const {
    return GetFormID() == 7;
}
