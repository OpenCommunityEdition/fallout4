#include "game/interface/pipboyquestdata.local.h"
#include "shared/tesforms/character/bgsquestobjective.h"

namespace nsQuestMenuUtils {

GetQuestTargetInfoFunctor::GetQuestTargetInfoFunctor(QuestTargetArray &arActiveTargets) : rActiveTargets(arActiveTargets), bFound(false), iFormId(0) {}

int GetQuestTargetInfoFunctor::GetFormID() {
    return iFormId;
}

}  // namespace nsQuestMenuUtils
