#include "bsdevices/bsinputenablemanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactiondialogue.h"

void BGSSceneActionDialogue::LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&fCurrentLoopTimer, 4, 4);
    int iValue = -1;
    apLoadGameBuffer->LoadDataEndian(&iValue, 4, 4);
    if (iValue != -1)
        BSInputEnableManager::QInstance().GetLayerFromIDAlways(iValue, pInputLayer);
    BGSSceneAction::LoadGame(apParentScene, apLoadGameBuffer);
}

SCENE_ACTION_TYPE BGSSceneActionDialogue::GetActionType() const {
    return SAT_DIALOGUE;
}

bool BGSSceneActionDialogue::QIsLooping() const {
    return (iFlags & 0x10000) != 0;
}
