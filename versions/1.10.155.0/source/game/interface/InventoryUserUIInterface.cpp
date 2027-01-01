#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace SendUIMessage { void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const TESBoundObject *); }
namespace nsInventoryUserUIInterface { float GetInventoryDisplayDamageHelper(const BGSInventoryItem &, unsigned int); }
namespace { extern InventoryUserUIUtils::ResistancePositionMap Resistances[9]; }

void InventoryUserUIInterface::ClearEntries() {
    StackedEntriesA.Clear(true);
}

void InventoryUserUIInterface::Reset() {
    hInventoryRef = BSUntypedPointerHandle<21, 5>::hNull;
    StackedEntriesA.Clear(true);
    bEntriesInvalid = true;
}

void InventoryUserUIInterface::QueueListUpdate() {
    bEntriesInvalid = true;
    SendUIMessage::SendInventoryUpdateMessage(hInventoryRef, 0);
}

bool InventoryItemDisplayData::operator==(const InventoryItemDisplayData &arRHS) const {
    return ItemName == arRHS.ItemName && ItemCount == arRHS.ItemCount && EquipState == arRHS.EquipState &&
        FilterFlag == arRHS.FilterFlag && IsLegendary == arRHS.IsLegendary && IsFavorite == arRHS.IsFavorite &&
        IsTaggedForSearch == arRHS.IsTaggedForSearch && IsBetterThanEquippedItem == arRHS.IsBetterThanEquippedItem;
}

InventoryItemDisplayData::InventoryItemDisplayData() : ItemCount(0), EquipState(0), FilterFlag(0), IsLegendary(false), IsFavorite(false),
                                                   IsTaggedForSearch(false), IsBetterThanEquippedItem(false) {}

InventoryItemDisplayData::InventoryItemDisplayData(const InventoryItemDisplayData &arRHS) : ItemName(arRHS.ItemName),
                                                   ItemCount(arRHS.ItemCount), EquipState(arRHS.EquipState), FilterFlag(arRHS.FilterFlag),
                                                   IsLegendary(arRHS.IsLegendary), IsFavorite(arRHS.IsFavorite),
                                                   IsTaggedForSearch(arRHS.IsTaggedForSearch),
                                                   IsBetterThanEquippedItem(arRHS.IsBetterThanEquippedItem) {}

InventoryItemDisplayData::InventoryItemDisplayData(const char *arRHS) : ItemName(arRHS), ItemCount(0), EquipState(0), FilterFlag(0),
                                                   IsLegendary(false), IsFavorite(false), IsTaggedForSearch(false),
                                                   IsBetterThanEquippedItem(false) {}

namespace InventoryUserUIUtils {

unsigned int GetNumDamagePositions() {
    return 6;
}

void ItemChangeComparator::SetItemInfoHelper(const BGSInventoryItem &arItem, unsigned int auiStackID, float &arDamage, int &arValue) {
    arDamage = nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(arItem, auiStackID);
    arValue = arItem.GetInventoryValue(auiStackID, false);
}

TheBestFunctor::TheBestFunctor() : pBestOneHanded(0), pBestTwoHanded(0), pBestBow(0), pBestAmmo(0) {
    memset(pBestArmorItemDataA, 0, 256);
}

const ResistancePositionMap *GetResistance(unsigned int auiIndex) {
    if (auiIndex < 9)
        return &Resistances[auiIndex];
    return 0;
}

unsigned int GetNumResistances() {
    return 9;
}

}  // namespace InventoryUserUIUtils
