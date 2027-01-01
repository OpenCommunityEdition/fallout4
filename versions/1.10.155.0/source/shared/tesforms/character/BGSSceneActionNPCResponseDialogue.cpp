#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/fileio/tesfile.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"
#include "shared/tesforms/character/bgssceneactionnpcresponsedialogue.h"

bool BGSSceneActionNPCResponseDialogue::Load(TESFile *apFile) {
    bool bsuccess = BGSSceneAction::Load(apFile);
    bool bResult = false;
    while (!bResult && bsuccess) {
        apFile->NextChunk();
        if (!LoadChunk(apFile) && apFile->GetTESChunk() == ANAM_ID)
            bResult = true;
    }
    return bsuccess;
}

void BGSSceneActionNPCResponseDialogue::LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer) {
    BGSSceneAction::LoadGame(apParentScene, apLoadGameBuffer);
}

void BGSSceneActionNPCResponseDialogue::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    BGSSceneAction::SaveGame(apSaveGameBuffer);
}

void BGSSceneActionNPCResponseDialogue::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    iFlags &= ~0x4000;
    pCurrentTopic = 0;
    BGSSceneAction::Revert(apLoadGameBuffer);
}

SCENE_ACTION_TYPE BGSSceneActionNPCResponseDialogue::GetActionType() const {
    return SAT_NPC_RESPONSE_DIALOGUE;
}
