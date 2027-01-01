#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscraphashmap.h"

class Actor;
class ActorValueInfo;
class BGSDamageType;
class BGSInventoryItem;
class TESForm;

namespace {

struct ResistanceCollection {
private:
    ResistanceCollection(const ResistanceCollection &);
public:
    ResistanceCollection(const Actor *);
    BSContainer::ForEachResult operator()(const TESForm *, unsigned int) const;
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
private:
    ResistanceCollection & operator=(const ResistanceCollection &);
    BSTScrapHashMap<const BGSDamageType *, int> ResistancesM;  // 0x0
};

struct DamageResistanceCollector {
private:
    DamageResistanceCollector(const DamageResistanceCollector &);
public:
    DamageResistanceCollector(const Actor &, const ActorValueInfo &);
    float QTotalResistance() const;
    BSContainer::ForEachResult operator()(const TESForm *, unsigned int) const;
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
private:
    DamageResistanceCollector & operator=(const DamageResistanceCollector &);
    const ActorValueInfo * pCondition;  // 0x0
    float fTotalResistance;  // 0x8
};

}  // namespace
