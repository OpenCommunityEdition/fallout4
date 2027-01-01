#pragma once
#include "bscore/bscoretypes.h"

class QuestTargetArray;
class TESQuestTarget;
namespace nsQuestMenuUtils { class GetQuestTargetInfoFunctor; }

namespace nsQuestMenuUtils {

class GetQuestTargetInfoFunctor {
    GetQuestTargetInfoFunctor(const nsQuestMenuUtils::GetQuestTargetInfoFunctor & arActiveTargets);
public:
    GetQuestTargetInfoFunctor(QuestTargetArray & arActiveTargets);
    BSContainer::ForEachResult operator()(TESQuestTarget * apTarget);
    bool HasFoundFormId();
    int GetFormID();
private:
    nsQuestMenuUtils::GetQuestTargetInfoFunctor & operator=(const nsQuestMenuUtils::GetQuestTargetInfoFunctor &);
    QuestTargetArray & rActiveTargets;  // 0x0
    bool bFound;  // 0x8
    int iFormId;  // 0xc
};

}  // namespace nsQuestMenuUtils
