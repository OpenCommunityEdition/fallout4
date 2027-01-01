#include "bscore/bstarray.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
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

void BGSSceneActionDialogue::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&fCurrentLoopTimer, 4, 0);
    unsigned int uilayerID;
    if (!pInputLayer.GetPtr())
        uilayerID = 0xFFFFFFFF;
    else
        uilayerID = pInputLayer->QLayerID();
    if (4 == 4)
        apSaveGameBuffer->SaveData(&uilayerID, 4, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&uilayerID, 4, 1, 0);
    BGSSceneAction::SaveGame(apSaveGameBuffer);
}

SCENE_ACTION_TYPE BGSSceneActionDialogue::GetActionType() const {
    return SAT_DIALOGUE;
}

bool BGSSceneActionDialogue::QIsLooping() const {
    return (iFlags & 0x10000) != 0;
}

void BGSSceneActionDialogue::CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator> &aiCopyTo) {
    for (unsigned int i = 0; i < iHeadTrackTargetA.QSize(); ++i)
        aiCopyTo.Add(iHeadTrackTargetA[i]);
}
