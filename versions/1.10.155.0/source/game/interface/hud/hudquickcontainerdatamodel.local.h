#pragma once
#include "bscore/bscoretypes.h"
#include "shared/misc/bgsinventoryitem.h"

class TESBoundObject;

namespace {

class HealthiestBatteryCollector {
public:
    HealthiestBatteryCollector();
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    TESBoundObject *pBestObj;
    unsigned int uiBestStackID;
private:
    const BGSInventoryItem *pCurrItem;
    float fBestHealth;
    unsigned int uiStackID;
};

}  // namespace
