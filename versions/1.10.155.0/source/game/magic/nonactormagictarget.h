#pragma once
#include "game/magic/magictarget.h"
#include "shared/extradata/extradatalist.h"

class TESObjectREFR;

class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget(TESObjectREFR * apTargetObject);
    NonActorMagicTarget();
    virtual TESObjectREFR * GetTargetStatsObject();
    void SetTargetStatsObject(TESObjectREFR * apTarget);
    virtual bool AddTarget(MagicTarget::AddTargetData & arData);
    virtual bool CanAddActiveEffect() const;
    virtual ActiveEffectList * GetActiveEffectList();
private:
    TESObjectREFR * pTargetObject;  // 0x30
    ActiveEffectList lActiveEffectList;  // 0x38
};
