#pragma once
#include "bscore/bscoretypes.h"
#include "shared/misc/bgsinventoryitem.h"

class TESBoundObject;

namespace `anonymous-namespace' {

class HealthiestBatteryCollector {
public:
    HealthiestBatteryCollector();
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    TESBoundObject * pBestObj;  // 0x0
    unsigned int uiBestStackID;  // 0x8
private:
    const BGSInventoryItem * pCurrItem;  // 0x10
    float fBestHealth;  // 0x18
    unsigned int uiStackID;  // 0x1c
};

}  // namespace `anonymous-namespace'
