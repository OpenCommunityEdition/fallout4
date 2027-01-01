#include "bscore/bscoretypes.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"
#include "shared/tesforms/character/bgssceneactionplayerdialogue.h"
#include "shared/tesforms/character/bgsscenedefs.h"
#include "shared/tesforms/character/testopic.h"

extern NiPointer<PlayerCharacter> pPlayer;

BGSSceneActionPlayerDialogue::BGSSceneActionPlayerDialogue() : iDialogueTarget(0xFFFFFFFF), pTopic(0), ePlayerInput(SAPR_COUNT) {
    pNPCResponseTopicsA[0] = 0;
    pNPCResponseSubtypeKeywordsA[0] = 0;
    pNPCResponseTopicsA[1] = 0;
    pNPCResponseSubtypeKeywordsA[1] = 0;
    pNPCResponseTopicsA[2] = 0;
    pNPCResponseSubtypeKeywordsA[2] = 0;
    pNPCResponseTopicsA[3] = 0;
    pNPCResponseSubtypeKeywordsA[3] = 0;
}

void BGSSceneActionPlayerDialogue::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveFormID(pTopic, 0);
    BGSSceneAction::SaveGame(apSaveGameBuffer);
}

void BGSSceneActionPlayerDialogue::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    iFlags &= ~0x2004000;
    pTopic = 0;
    BGSSceneAction::Revert(apLoadGameBuffer);
    ePlayerInput = SAPR_COUNT;
    pCurrentTopic = 0;
}

void BGSSceneActionPlayerDialogue::SetInput() {
    ePlayerInput = pPlayer->QLastDialogueInput();
}

SCENE_ACTION_TYPE BGSSceneActionPlayerDialogue::GetActionType() const {
    return SAT_PLAYER_DIALOGUE;
}

void BGSSceneActionPlayerDialogue::Copy(BGSSceneAction *apCopy) {
    BGSSceneActionConversationBase::Copy(apCopy);
    iDialogueTarget = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->iDialogueTarget;
    pNPCResponseTopicsA[0] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseTopicsA[0];
    pNPCResponseSubtypeKeywordsA[0] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseSubtypeKeywordsA[0];
    pNPCResponseTopicsA[1] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseTopicsA[1];
    pNPCResponseSubtypeKeywordsA[1] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseSubtypeKeywordsA[1];
    pNPCResponseTopicsA[2] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseTopicsA[2];
    pNPCResponseSubtypeKeywordsA[2] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseSubtypeKeywordsA[2];
    pNPCResponseTopicsA[3] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseTopicsA[3];
    pNPCResponseSubtypeKeywordsA[3] = static_cast<BGSSceneActionPlayerDialogue *>(apCopy)->pNPCResponseSubtypeKeywordsA[3];
}

BSContainer::ForEachResult BGSSceneActionPlayerDialogue::ResetSpeechChallengeTopicInfosFunctor::operator()(TESTopic *apTopic) {
    if (apTopic)
        apTopic->ResetChallengeInfos();
    return BSContainer::Continue;
}
