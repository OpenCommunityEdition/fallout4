#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactiondialogue.h"

SCENE_ACTION_TYPE BGSSceneActionDialogue::GetActionType() const {
    return SAT_DIALOGUE;
}

bool BGSSceneActionDialogue::QIsLooping() const {
    return (iFlags & 0x10000) != 0;
}
