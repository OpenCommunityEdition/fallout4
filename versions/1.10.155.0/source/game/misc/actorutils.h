#pragma once
#include <limits.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.h"

class Actor;
class BGSInventoryItem;
class TESBoundObject;
namespace ActorUtils { class ArmorRatingVisitorBase; }

namespace ActorUtils {

class ArmorRatingVisitorBase {
public:
    virtual bool ShouldProcess(TESBoundObject *) const { return true; }
    virtual void PostProcess(TESBoundObject *) {}
private:
    ArmorRatingVisitorBase(const ActorUtils::ArmorRatingVisitorBase &);
public:
    ArmorRatingVisitorBase(const Actor &arActor, bool abCheckEquipped);
    float QArmorRating() const { return fRating; }
    BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem, unsigned int auiStackID = UINT_MAX);
private:
    ActorUtils::ArmorRatingVisitorBase &operator=(const ActorUtils::ArmorRatingVisitorBase &);
    const Actor &rActor;
    float fRating;
    float fArmorPerks;
    bool bCheckEquipped;
};

class ArmorRatingVisitor : public ActorUtils::ArmorRatingVisitorBase {
public:
    ArmorRatingVisitor(const Actor &arActor, bool abCheckEquipped) : ArmorRatingVisitorBase(arActor, abCheckEquipped), FoundArmorA(44, 0) {}
    unsigned int GetArmorCount() const { return FoundArmorA.QSize(); }
    virtual bool ShouldProcess(TESBoundObject *apContainerObj) const { return Find(FoundArmorA, apContainerObj) == UINT_MAX; }
    virtual void PostProcess(TESBoundObject *apContainerObj) { FoundArmorA.Add(apContainerObj); }
private:
    BSScrapArray<TESBoundObject *> FoundArmorA;
};

// Adds the actor values of an item to those of the actor, or takes them away.
template <class InstanceData>
void ModifyActorValueProperties(Actor &arActor, const InstanceData *apInstanceData, bool abAdd) {
    if (apInstanceData) {
        apInstanceData->ForEachActorValue([&arActor, &abAdd](TESForm *apForm, BGSTypedFormValuePair::SharedVal aValue)
                                              -> BSContainer::ForEachResult {
            const ActorValueInfo *pInfo = GetFormAsTypeChecked<ActorValueInfo>(apForm);
            if (pInfo && aValue.i)
                arActor.ModActorValue(AVM_TEMPORARY, *pInfo, aValue.i * (abAdd ? 1.0f : -1.0f));
            return BSContainer::Continue;
        });
    }
}

}  // namespace ActorUtils
