#pragma once
#include "bscore/bscoretypes.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitemfindfunctor.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"

class EffectItem;
class EffectSetting;
class MagicItem;
class TESModel;
class TESObjectWEAP;
template <class T> class BSAutoQueuedResourceCollection;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }

namespace `anonymous-namespace' {

class QueuedMagicItem : public AnimationSystemUtils::TESModelAndAnimationHandles {
    QueuedMagicItem(const `anonymous-namespace'::QueuedMagicItem &);
    QueuedMagicItem();
public:
    QueuedMagicItem(MagicItem *, EffectSetting *);
    virtual ~QueuedMagicItem();
private:
    const `anonymous-namespace'::QueuedMagicItem & operator=(const `anonymous-namespace'::QueuedMagicItem &);
    MagicItem * pMagicItem;  // 0xe0
    TESModel * pProjectileModel;  // 0xe8
};

}  // namespace `anonymous-namespace'

class FindNonExcludedDeliveryFunctor : public MagicItemFindFunctor {
public:
    FindNonExcludedDeliveryFunctor(MagicSystem::Delivery aeDelivery);
    virtual bool MatchCondition(EffectItem * apItem);
protected:
    MagicSystem::Delivery eExcludedDelivery;  // 0x18
};

namespace `anonymous-namespace' {

class PreloadCountVisitor : public MagicItem::PreloadableVisitor {
public:
    PreloadCountVisitor();
    unsigned int QCount() const;
    virtual void VisitModel(TESModel *);
    virtual void VisitWeapon(TESObjectWEAP *);
private:
    unsigned int uiCount;  // 0x8
};

class PreloadModelsVisitor : public MagicItem::PreloadableVisitor {
public:
    PreloadModelsVisitor(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> *);
    virtual void VisitModel(TESModel *);
    virtual void VisitWeapon(TESObjectWEAP *);
private:
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> * pQueued;  // 0x8
};

}  // namespace `anonymous-namespace'

class FindEqualsFunctor : public MagicItemFindFunctor {
public:
    FindEqualsFunctor(EffectItem * apTarget);
    virtual bool MatchCondition(EffectItem * apItem);
protected:
    EffectItem * pLookFor;  // 0x18
};

class GetCostliestEffectFunctor : public MagicItemTraversalFunctor {
public:
    GetCostliestEffectFunctor(MagicSystem::Delivery aeDelivery, bool abAreaOnly);
    virtual ~GetCostliestEffectFunctor();
    virtual BSContainer::ForEachResult operator()(EffectItem * apItem);
    EffectItem * QCostliestItem() const;
private:
    EffectItem * pCostliestItem;  // 0x10
    int iMaxCost;  // 0x18
    MagicSystem::Delivery eDelivery;  // 0x1c
    bool bAreaOnly;  // 0x20
};

class LongestDurationFunctor : public MagicItemTraversalFunctor {
public:
    virtual BSContainer::ForEachResult operator()(EffectItem * apItem);
    int QDuration() const;
};

class LargestAreaFunctor : public MagicItemTraversalFunctor {
public:
    virtual BSContainer::ForEachResult operator()(EffectItem * apItem);
    int QArea() const;
};
