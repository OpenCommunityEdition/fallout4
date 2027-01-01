#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionradio.h"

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
