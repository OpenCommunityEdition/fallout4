#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/setting.h"

class EffectItem;

class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem *) = 0;
    MagicItemTraversalFunctor() { memset(&result, 0, sizeof(result)); }
    int QIntResult() const { return result.i; }
    unsigned int QUIntResult() const { return result.i; }
    float QFloatResult() const { return result.f; }
    void SetResult(float afResult) { result.f = afResult; }
    void SetResult(unsigned int afResult) { result.i = afResult; }
    void SetResult(int afResult) { result.i = afResult; }
private:
    SETTING_VALUE result;  // 0x8
};
