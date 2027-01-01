#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionradio.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

void BGSSceneActionRadio::LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(pTopicSound);
    apLoadGameBuffer->LoadData(&fSoundDuration, 4);
    apLoadGameBuffer->LoadData(&bSoundDone, 1);
    apLoadGameBuffer->LoadData(&uiSoundID, 4);
    apLoadGameBuffer->LoadFormID(pCurrentTopic);
    BGSSceneAction::LoadGame(apParentScene, apLoadGameBuffer);
}

void BGSSceneActionRadio::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveFormID(pTopicSound, 0);
    apSaveGameBuffer->SaveData(&fSoundDuration, 4, 0);
    apSaveGameBuffer->SaveData(&bSoundDone, 1, 0);
    apSaveGameBuffer->SaveData(&uiSoundID, 4, 0);
    apSaveGameBuffer->SaveFormID(pCurrentTopic, 0);
    BGSSceneAction::SaveGame(apSaveGameBuffer);
}

void BGSSceneActionRadio::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    iFlags &= ~0x4000;
    bSoundDone = false;
    pTopicSound = 0;
    pCurrentTopic = 0;
    fFailTimer = 0.0f;
    fSoundDuration = -1.0f;
    uiSoundID = 0xFFFFFFFF;
    BGSSceneAction::Revert(apLoadGameBuffer);
}

SCENE_ACTION_TYPE BGSSceneActionRadio::GetActionType() const {
    return SAT_RADIO;
}

void BGSSceneActionRadio::Copy(BGSSceneAction *apCopy) {
    BGSSceneAction::Copy(apCopy);
    pTopic = static_cast<BGSSceneActionRadio *>(apCopy)->pTopic;
    pSound = static_cast<BGSSceneActionRadio *>(apCopy)->pSound;
    pOutputModel = static_cast<BGSSceneActionRadio *>(apCopy)->pOutputModel;
    pSubtypeKeyword = static_cast<BGSSceneActionRadio *>(apCopy)->pSubtypeKeyword;
}
