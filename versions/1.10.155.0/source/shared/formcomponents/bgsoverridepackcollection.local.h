#pragma once
#include "bscore/bscoretypes.h"

class TESForm;
class TESQuest;

namespace {

struct PackListFilterFunc {
protected:
    PackListFilterFunc();
public:
    PackListFilterFunc(const TESQuest *);
    BSContainer::ForEachResult operator()(TESForm *);
    bool QValid() const;
protected:
    const TESQuest *pFilterQuest;
    bool bValid;
};

}
