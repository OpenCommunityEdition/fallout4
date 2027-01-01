#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"

class Actor;
class BGSInventoryItem;
class TESBoundObject;
namespace ActorUtils { class ArmorRatingVisitorBase; }

namespace ActorUtils {

class ArmorRatingVisitorBase {
public:
    virtual bool ShouldProcess(TESBoundObject *) const;
    virtual void PostProcess(TESBoundObject *);
private:
    ArmorRatingVisitorBase(const ActorUtils::ArmorRatingVisitorBase &);
public:
    ArmorRatingVisitorBase(const Actor & arActor, bool abCheckEquipped);
    float QArmorRating() const;
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem, unsigned int auiStackID);
private:
    ActorUtils::ArmorRatingVisitorBase & operator=(const ActorUtils::ArmorRatingVisitorBase &);
    const Actor & rActor;  // 0x8
    float fRating;  // 0x10
    float fArmorPerks;  // 0x14
    bool bCheckEquipped;  // 0x18
};

class ArmorRatingVisitor : public ActorUtils::ArmorRatingVisitorBase {
public:
    ArmorRatingVisitor(const Actor & arActor, bool abCheckEquipped);
    unsigned int GetArmorCount() const;
    virtual bool ShouldProcess(TESBoundObject * apContainerObj) const;
    virtual void PostProcess(TESBoundObject * apContainerObj);
private:
    BSScrapArray<TESBoundObject *> FoundArmorA;  // 0x20
};

}  // namespace ActorUtils
