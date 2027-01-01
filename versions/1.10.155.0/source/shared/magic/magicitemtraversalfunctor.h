#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/setting.h"

class EffectItem;

class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem *) = 0;
    MagicItemTraversalFunctor();
    int QIntResult() const { return result.i; }
    unsigned int QUIntResult() const { return result.i; }
    float QFloatResult() const;
    void SetResult(float afResult);
    void SetResult(unsigned int afResult) { result.i = afResult; }
    void SetResult(int afResult) { result.i = afResult; }
private:
    SETTING_VALUE result;  // 0x8
};
