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
    QuickReleaseParameters(MagicItem *apSpell, TESObjectREFR *apTarget)
        : pSpell(apSpell), pTarget(apTarget), pSource(nullptr), pSuccessCallback(nullptr), SuccessCallbackPayload(0), LoadCast(false) {}

private:
    MagicUtilities::QuickReleaseParameters &operator=(const MagicUtilities::QuickReleaseParameters &);
public:
    MagicItem *pSpell;
    TESObjectREFR *pTarget;
    TESBoundObject *pSource;
    void (*pSuccessCallback)(MagicItem &, TESObjectREFR *, unsigned int);
    unsigned int SuccessCallbackPayload;
    bool LoadCast;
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
    MagicItemDataCollector(MagicItem &arSpell);
    virtual ~MagicItemDataCollector() {}
    virtual BSContainer::ForEachResult operator()(EffectItem *apItem);
    EffectItem *QCostliestEffect() const { return pCostliestEffect; }
    int QHighestCost() const;
    EffectItem *QLargestAreaEffect() const { return pLargestAreaEffect; }
    float QHighestArea() const { return fHighestArea; }
    EffectItem *QProjectileEffect(unsigned int auiIndex) const { return ProjectileEffectList[auiIndex]; }
    unsigned int QProjectileEffectListSize() const { return ProjectileEffectList.QSize(); }
    bool QSummonsExtraLargeCreature() const { return bSummonsExtraLargeCreature; }

    void SetFlag(MagicItemDataCollector::Flag aeFlag, bool abSetting) {
        if (abSetting)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }

    bool IsFlagSet(MagicItemDataCollector::Flag aeFlag) const { return (uiFlags & aeFlag) != 0; }
private:
    BSTArray<EffectItem *, BSTArrayHeapAllocator> ProjectileEffectList;
    EffectItem *pCostliestEffect;
    int iHighestCost;
    EffectItem *pLargestAreaEffect;
    float fHighestArea;
    unsigned int uiFlags;
    bool bSummonsExtraLargeCreature;
};
