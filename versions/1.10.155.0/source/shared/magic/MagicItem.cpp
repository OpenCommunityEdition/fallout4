#include "bsmain/bsqueuedresourcecollection.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitem.local.h"
#include "shared/magic/magicitemfindfunctor.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/objects/tesobject.h"

namespace {

QueuedMagicItem::~QueuedMagicItem() {}

}  // namespace

FindNonExcludedDeliveryFunctor::FindNonExcludedDeliveryFunctor(MagicSystem::Delivery aeDelivery) : eExcludedDelivery(aeDelivery) {}

unsigned int MagicItem::GetMagicItemFormID() {
    return GetFormID();
}

namespace {

PreloadCountVisitor::PreloadCountVisitor() : uiCount(0) {}

PreloadModelsVisitor::PreloadModelsVisitor(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> *apQueued) : pQueued(apQueued) {}

}  // namespace

FindEqualsFunctor::FindEqualsFunctor(EffectItem *apTarget) : pLookFor(apTarget) {}

GetCostliestEffectFunctor::GetCostliestEffectFunctor(MagicSystem::Delivery aeDelivery, bool abAreaOnly) : pCostliestItem(0), iMaxCost(-1), eDelivery(aeDelivery), bAreaOnly(abAreaOnly) {}

GetCostliestEffectFunctor::~GetCostliestEffectFunctor() {}
