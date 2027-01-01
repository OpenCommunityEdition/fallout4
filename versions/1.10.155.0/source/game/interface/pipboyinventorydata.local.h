#pragma once
#include "game/interface/pipboyinventorydata.h"

class BGSInventoryItem;
class BSFixedStringCS;
class PipboyObject;

namespace `anonymous-namespace' {

struct ItemEntrySorter {
    int ItemCardValueSorter(PipboyObject *, PipboyObject *, const BSFixedStringCS &) const;
    int StackCountSorter(const BGSInventoryItem *, unsigned int, const BGSInventoryItem *, unsigned int) const;
    int BaseObjSorter(const BGSInventoryItem *, const BGSInventoryItem *) const;
    int HealthSorter(const BGSInventoryItem *, unsigned int, const BGSInventoryItem *, unsigned int) const;
    int operator()(PipboyObject *, PipboyObject *) const;
    PipboyInventoryData::SORT_ON_FIELD CurrentSort;  // 0x0
};

}  // namespace `anonymous-namespace'
