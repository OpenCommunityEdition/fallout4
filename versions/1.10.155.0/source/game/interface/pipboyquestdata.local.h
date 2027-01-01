#pragma once
#include "bscore/bscoretypes.h"

class QuestTargetArray;
class TESQuestTarget;
namespace nsQuestMenuUtils { class GetQuestTargetInfoFunctor; }

namespace nsQuestMenuUtils {

class GetQuestTargetInfoFunctor {
    GetQuestTargetInfoFunctor(const nsQuestMenuUtils::GetQuestTargetInfoFunctor &arActiveTargets);
public:
    GetQuestTargetInfoFunctor(QuestTargetArray &arActiveTargets);
    BSContainer::ForEachResult operator()(TESQuestTarget *apTarget);
    bool HasFoundFormId();
    int GetFormID();
private:
    nsQuestMenuUtils::GetQuestTargetInfoFunctor & operator=(const nsQuestMenuUtils::GetQuestTargetInfoFunctor &);
    QuestTargetArray &rActiveTargets;
    bool bFound;
    int iFormId;
};

}  // namespace nsQuestMenuUtils
