#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsproceduredialogue.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"

unsigned int BGSProcedureDialogue::GetNumParamsExpected() const {
    return 5;
}

BGSProcedureDialogueExecState::~BGSProcedureDialogueExecState() {
}

void BGSProcedureDialogueExecState::RecycleChildren() {
}

void BGSProcedureDialogueExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fEventWaitTimer), 4);
    apLoadGameBuffer->LoadFormID<Actor, BSUntypedPointerHandle<21, 5>>(hInitiatingActor);
    apLoadGameBuffer->LoadFormID<Actor, BSUntypedPointerHandle<21, 5>>(hTargetActor);
    TopicSelection.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&bCompleted, 1);
}

void BGSProcedureDialogueExecState::InitLoadGame(BGSLoadFormBuffer *) {
}
