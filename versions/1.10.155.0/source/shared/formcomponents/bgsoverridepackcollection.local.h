#pragma once
#include "bscore/bscoretypes.h"

class TESForm;
class TESQuest;

namespace `anonymous-namespace' {

struct PackListFilterFunc {
protected:
    PackListFilterFunc();
public:
    PackListFilterFunc(const TESQuest *);
    BSContainer::ForEachResult operator()(TESForm *);
    bool QValid() const;
protected:
    const TESQuest * pFilterQuest;  // 0x0
    bool bValid;  // 0x8
};

}  // namespace `anonymous-namespace'
