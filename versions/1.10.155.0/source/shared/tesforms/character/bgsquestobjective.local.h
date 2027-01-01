#pragma once
#include "bscore/bscoretypes.h"

class TESQuest;
class TESQuestTarget;
struct ConditionCheckParams;
template <class T, class U> class BSTArray;

namespace {

template <class T, class U>
struct TargetListUpdater {
    TargetListUpdater(BSTArray<TESQuestTarget *, U> &, TESQuest *, ConditionCheckParams &, bool);
    BSContainer::ForEachResult operator()(TESQuestTarget *);
private:
    TargetListUpdater<TESQuestTarget *, U> &operator=(const TargetListUpdater<TESQuestTarget *, U> &);
public:
    BSTArray<TESQuestTarget *, U> &ArrayToFill;
    TESQuest *pOwnerQuest;
    ConditionCheckParams &ParamData;
    bool bPath;
};

}
