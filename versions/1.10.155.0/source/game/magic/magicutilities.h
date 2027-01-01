#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "shared/magic/magicitemtraversalfunctor.h"

class BSTArrayHeapAllocator;
class EffectItem;
class MagicItem;
class TESBoundObject;
class TESObjectREFR;
namespace MagicUtilities { struct QuickReleaseParameters; }

namespace MagicUtilities {

struct QuickReleaseParameters {
private:
    QuickReleaseParameters(const MagicUtilities::QuickReleaseParameters &);
public:
    QuickReleaseParameters(MagicItem * apSpell, TESObjectREFR * apTarget);
private:
    MagicUtilities::QuickReleaseParameters & operator=(const MagicUtilities::QuickReleaseParameters &);
public:
    MagicItem * pSpell;  // 0x0
    TESObjectREFR * pTarget;  // 0x8
    TESBoundObject * pSource;  // 0x10
    void (*pSuccessCallback)(MagicItem &, TESObjectREFR *, unsigned int);  // 0x18
    unsigned int SuccessCallbackPayload;  // 0x20
    bool LoadCast;  // 0x24
};

}  // namespace MagicUtilities

class MagicItemDataCollector : public MagicItemTraversalFunctor {
public:
    enum Flag {
        DC_SKIP_COST_CHECK = 1,
        DC_SKIP_PROJECTILE_CHECK,
        DC_SKIP_AREA_CHECK = 4,
        DC_FIRST_EFFECT_ONLY = 8,
    };
    MagicItemDataCollector(MagicItem & arSpell);
    virtual ~MagicItemDataCollector();
    virtual BSContainer::ForEachResult operator()(EffectItem * apItem);
    EffectItem * QCostliestEffect() const;
    int QHighestCost() const;
    EffectItem * QLargestAreaEffect() const;
    float QHighestArea() const;
    EffectItem * QProjectileEffect(unsigned int auiIndex) const;
    unsigned int QProjectileEffectListSize() const;
    bool QSummonsExtraLargeCreature() const;
    void SetFlag(MagicItemDataCollector::Flag aeFlag, bool abSetting);
    bool IsFlagSet(MagicItemDataCollector::Flag aeFlag) const;
private:
    BSTArray<EffectItem *, BSTArrayHeapAllocator> ProjectileEffectList;  // 0x10
    EffectItem * pCostliestEffect;  // 0x28
    int iHighestCost;  // 0x30
    EffectItem * pLargestAreaEffect;  // 0x38
    float fHighestArea;  // 0x40
    unsigned int uiFlags;  // 0x44
    bool bSummonsExtraLargeCreature;  // 0x48
};
