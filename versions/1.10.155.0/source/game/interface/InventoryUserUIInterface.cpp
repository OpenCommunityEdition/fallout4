#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/extradata/extradatalist.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace InventoryUserUIUtils { bool IsValidItem(const BGSInventoryItem &arItem, const BGSInventoryItem::Stack *apStack); }
namespace SendUIMessage { void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const TESBoundObject *); }
namespace nsInventoryUserUIInterface { float GetInventoryDisplayDamageHelper(const BGSInventoryItem &, unsigned int); }
namespace { extern InventoryUserUIUtils::ResistancePositionMap Resistances[9]; }
namespace nsStatsMenuUtils { void GetEffectDisplayInfo(MagicItem *apItem, EffectItem *apEffect, float &arMagnitude, float &arDuration); }

unsigned int InventoryUserUIInterfaceEntry::GetEntryCount() const {
    unsigned int uicount = 0;
    ForEachEntryStack([&](const BGSInventoryItem::Stack &arStack, unsigned int) -> BSContainer::ForEachResult {
        uicount += arStack.QCount();
        return BSContainer::Continue;
    });
    return uicount;
}

bool InventoryUserUIInterfaceEntry::GetIsStolen(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &aspContainerRef,
                                                int aiItemValue) const {
    bool bstolen = false;
    if (aspContainerRef) {
        ForEachEntryStack([&](const BGSInventoryItem::Stack &arStack, unsigned int) -> BSContainer::ForEachResult {
            TESForm *powner = arStack.QExtra().GetOwner();
            if (!powner && !aspContainerRef->IsActor())
                powner = aspContainerRef->GetOwner();
            bstolen = !pPlayer->IsFriendAnOwner(powner, aiItemValue);
            return bstolen ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bstolen;
}

namespace InventoryUserUIUtils {

bool ShouldPerformPartialUpdate(const TESBoundObject *apObj, const BSTArray<const TESBoundObject *> &arUpdateItemsA, bool aShouldUpdateWeapons,
                                bool aShouldUpdateArmor) {
    bool bupdate = !apObj || (aShouldUpdateWeapons && apObj->GetFormType() == WEAP_ID) || (aShouldUpdateArmor && apObj->GetFormType() == ARMO_ID)
        || Find(arUpdateItemsA, apObj) != 0xFFFFFFFF;
    bupdate = Find(arUpdateItemsA, apObj) != 0xFFFFFFFF;
    return bupdate;
}

}  // namespace InventoryUserUIUtils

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

void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry &arEntry,
    Scaleform::GFx::Value &arMenuObj) {
    if (BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle())) {
        InventoryItemDisplayData displayData(ahInventoryRef, arEntry);
        displayData.PopulateFlashObject(arMenuObj);
    }
}

}  // namespace InventoryUserUIUtils

namespace {

void GetComparisonItems(const TESBoundObject *apObject, BSScrapArray<BSTTuple<const BGSInventoryItem *, unsigned int> > &aComparisonItems) {
    if (apObject) {
        aComparisonItems.Clear(true);
        pPlayer->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QObject()->GetFormType() == apObject->GetFormType() && arItem.IsEquipped(false))
                aComparisonItems.Add(&arItem, arItem.GetEquippedStackID());
            return BSContainer::Continue;
        });
    }
}

}  // namespace

namespace InventoryUserUIUtils {

unsigned int GetNumDamagePositions() {
    return 6;
}

void GetItemHPGain(const InventoryUserUIInterfaceEntry &arEntry, Scaleform::GFx::Value &arDataObj) {
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle());
    float HPGain = 0.0f;
    if (pitem) {
        if (pitem->QObject()->GetFormType() == ALCH_ID) {
            AlchemyItem *palchItem = static_cast<AlchemyItem *>(pitem->QObject());
            auto accumHPLambda = [&](EffectItem *apItem) -> BSContainer::ForEachResult {
                if (!apItem->QEffectSetting()->IsFlagSet(EffectSetting::HIDDEN) && apItem->QEffectSetting()->QEffectArchetype() == EffectArchetypes::STIMPAK) {
                    float magnitude = 0.0f;
                    float duration = 0.0f;
                    nsStatsMenuUtils::GetEffectDisplayInfo(palchItem, apItem, magnitude, duration);
                    HPGain += magnitude * 0.01f;
                }
                return BSContainer::Continue;
            };
            palchItem->ForEachEffectItem(accumHPLambda);
        }
    }
    arDataObj.SetMember("SelectedItemHPGain", static_cast<double>(HPGain));
}

bool IsValidItem(const BGSInventoryItem &arItem, unsigned int auiStackID) {
    if (arItem.QObject() && &arItem.QTopStack() && IsValidItem(arItem, arItem.GetStackAt(auiStackID)))
        return true;
    return false;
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
