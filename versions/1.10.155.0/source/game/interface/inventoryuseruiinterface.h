#pragma once
#include <limits.h>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#ifdef BS_ALT_INVENTORYUSERUIINTERFACE   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\../Interface/InventoryUserUIInterface.h"
#elif defined(BS_ALT2_INVENTORYUSERUIINTERFACE)
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\interface\\InventoryUserUIInterface.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\interface\\menus\\../InventoryUserUIInterface.h"
#endif

class ActorValueInfo;
class BGSDefaultObject;
class BGSInventoryItem;
class BSTArrayHeapAllocator;
class HandleManager;
class InventoryItemDisplayData;
class InventoryUserUIInterface;
class InventoryUserUIInterfaceEntry;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
struct InvInterfaceStateChangeEvent;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> struct BSTTuple;
template <int T, int U> class BSUntypedPointerHandle;
namespace InventoryUserUIUtils { class ItemSorter; struct ItemChangeComparator; struct TheBestFunctor; }
namespace Scaleform { namespace GFx { class Value; }}

struct InvInterfaceStateChangeEvent {
    enum EVENT_TYPE {
        ET_ENTRY_ADDED,
        ET_ENTRY_REMOVED,
    };

    InvInterfaceStateChangeEvent(InvInterfaceStateChangeEvent::EVENT_TYPE aeType, unsigned int auiIndex)
        : eType(aeType), uiItemIndex(auiIndex) {}

    InvInterfaceStateChangeEvent::EVENT_TYPE eType;
    unsigned int uiItemIndex;
};

class InventoryUserUIInterfaceEntry {
public:
    typedef BSTSmallArray<unsigned short, 4> StackIndexArray;

    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry &arData)
        : hInvHandle(arData.hInvHandle) {
        arData.usStackIndexA.CopyTo(usStackIndexA);
    }

    InventoryUserUIInterfaceEntry(BSPointerHandle<TESObjectREFR> ahRef, TESBoundObject *apObj,
                                  unsigned int auiStackID)
        : hInvHandle(ahRef, apObj) { AddStackID(auiStackID); }

    InventoryUserUIInterfaceEntry &operator=(const InventoryUserUIInterfaceEntry &);
    bool operator==(const InventoryUserUIInterfaceEntry &) const;

    void AddStackID(unsigned int auiStackID) {
        BSASSERT(75, auiStackID <= USHRT_MAX, "auiStackID<=USHRT_MAX");
        if (SortedFind(usStackIndexA, static_cast<unsigned short>(auiStackID)) == UINT_MAX)
            SortedInsert(usStackIndexA, static_cast<unsigned short>(auiStackID));
    }

    void RemoveStackID(unsigned int aStackID) {
        unsigned int uiIndex = SortedFind(usStackIndexA, static_cast<unsigned short>(aStackID));
        if (uiIndex < UINT_MAX)
            usStackIndexA.Remove(uiIndex, 1);
    }

    unsigned int QStackID(unsigned int auiIndex) const {
        BSASSERT(90, auiIndex < usStackIndexA.QSize(), "auiIndex<usStackIndexA.QSize()");
        return usStackIndexA[auiIndex];
    }

    unsigned int GetEntryCount() const;

    // Calls aFunctor(stack, its ID) for the stacks of this entry.
    template <class Functor>
    void ForEachEntryStack(const Functor &arForEachFunc) const {
        BSASSERT(96, IsSorted(usStackIndexA), "IsSorted( usStackIndexA )");
        const BGSInventoryItem *pItem = BGSInventoryInterface::QInstance().RequestInventoryItem(hInvHandle);
        if (pItem) {
            unsigned int uiCurrIndex = 0;
            unsigned int uiCurrStackID = 0;
            pItem->ForEachStack([this, &uiCurrIndex, &uiCurrStackID, &arForEachFunc](const BGSInventoryItem::Stack &arStack)
                                    -> BSContainer::ForEachResult {
                BSContainer::ForEachResult eResult = BSContainer::Continue;
                if (usStackIndexA[uiCurrIndex] == uiCurrStackID) {
                    eResult = arForEachFunc(arStack, uiCurrStackID);
                    ++uiCurrIndex;
                    if (eResult == BSContainer::Continue && uiCurrIndex == usStackIndexA.QSize())
                        eResult = BSContainer::Stop;
                }
                ++uiCurrStackID;
                return eResult;
            });
        }
    }

    bool GetIsStolen(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &aspContainerRef,
                     int aiItemValue) const;
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR> &ahInventoryRef,
                             bool aCheckTempUnequippedItems) const;
    int GetFilterFlag() const;
    bool GetIsFavorite() const;
    bool GetIsFeaturedItem() const;
    void DropItem(unsigned int auiDropAmount);
    void SetQuickkeyIndex(char acNewVal);
    const InventoryInterface::Handle &QInvHandle() const { return hInvHandle; }
    const BSTSmallArray<unsigned short, 4> &QStackIndexArray() const { return usStackIndexA; }
protected:
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(BSPointerHandle<TESObjectREFR> ahInventoryRef,
                             const InventoryUserUIInterfaceEntry &arEntry);
    InventoryItemDisplayData(const char *arRHS);
    InventoryItemDisplayData(const InventoryItemDisplayData &arRHS);
    InventoryItemDisplayData();
    bool operator==(const InventoryItemDisplayData &arRHS) const;
    void PopulateFlashObject(Scaleform::GFx::Value &arFlashObject) const;
private:
    BSFixedStringCS ItemName;
    unsigned int ItemCount;
    unsigned int EquipState;
    unsigned int FilterFlag;
    bool IsLegendary;
    bool IsFavorite;
    bool IsTaggedForSearch;
    bool IsBetterThanEquippedItem;
};

namespace InventoryUserUIUtils {

bool ShouldPerformPartialUpdate(const TESBoundObject *apObject,
                                const BSTArray<const TESBoundObject *> &arUpdateItemsA,
                                bool abShouldUpdateWeaponData, bool abShouldUpdateArmorData);

}  // namespace InventoryUserUIUtils

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    InventoryUserUIInterface() : bEntriesInvalid(true) {}
    void SetInventoryRef(BSPointerHandle<TESObjectREFR> arInventoryRef);
    BSPointerHandle<TESObjectREFR> QInventoryRef() const { return hInventoryRef; }
    void UpdateInventory_Full();

    template <class ValidationFunctor, class SortingFunctor>
    void UpdateInventory_Full(const ValidationFunctor &arValidationFunc, const SortingFunctor &arSortingFunc) {
        ClearEntries();
        AddEntries(arValidationFunc, arSortingFunc);
        bEntriesInvalid = false;
    }

    template <class Functor>
    void ForEachEntry(const Functor &arForEachFunc) {
        for (auto &rEntry : StackedEntriesA) {
            if (bEntriesInvalid || arForEachFunc(rEntry) == BSContainer::Stop)
                break;
        }
    }

    template <class Functor>
    void RemoveEntries(const Functor &arRemovalFunc) {
        unsigned int uiRemoveIndex = 0;
        StackedEntriesA.ConditionalRemove(
            [&arRemovalFunc, &uiRemoveIndex, this](InventoryUserUIInterfaceEntry &arEntry, bool &arbRemove) -> BSContainer::ForEachResult {
                arbRemove = arRemovalFunc(arEntry);
                if (arbRemove) {
                    InvInterfaceStateChangeEvent newRemoveEvent(InvInterfaceStateChangeEvent::ET_ENTRY_REMOVED, uiRemoveIndex);
                    Notify(newRemoveEvent);
                } else {
                    ++uiRemoveIndex;
                }
                return BSContainer::Continue;
            });
    }

    void UpdateInventory_Partial(const BSTArray<const TESBoundObject *> &arUpdateItemsA);

    // Weapons and armor are compared with what is equipped, so when one of them changes, all of its kind do.
    template <class ValidationFunctor, class SortingFunctor>
    void UpdateInventory_Partial(const BSTArray<const TESBoundObject *> &arUpdateItemsA,
                                 const ValidationFunctor &arValidationFunc, const SortingFunctor &arSortingFunc) {
        bool bShouldUpdateWeaponData = false;
        bool bShouldUpdateArmorData = false;
        for (const auto &pObject : arUpdateItemsA) {
            if (pObject) {
                bShouldUpdateWeaponData =
                    bShouldUpdateWeaponData || pObject->GetFormType() == WEAP_ID || pObject->GetFormType() == ARMO_ID;
                bShouldUpdateArmorData = bShouldUpdateArmorData || pObject->GetFormType() == ARMO_ID;
            }
        }
        RemoveEntries([](const InventoryUserUIInterfaceEntry &arEntry) -> bool {
            return BGSInventoryInterface::QInstance().GetObjectA(arEntry.QInvHandle()) == nullptr;
        });
        RemoveEntries([&arUpdateItemsA, &bShouldUpdateWeaponData, &bShouldUpdateArmorData](const InventoryUserUIInterfaceEntry &arEntry)
                          -> bool {
            return InventoryUserUIUtils::ShouldPerformPartialUpdate(BGSInventoryInterface::QInstance().GetObjectA(arEntry.QInvHandle()),
                                                                    arUpdateItemsA, bShouldUpdateWeaponData, bShouldUpdateArmorData);
        });
        AddEntries(
            [&arUpdateItemsA, &bShouldUpdateWeaponData, &bShouldUpdateArmorData, &arValidationFunc](const BGSInventoryItem &arItem,
                                                                                                    unsigned int auiStackID) -> bool {
                return InventoryUserUIUtils::ShouldPerformPartialUpdate(arItem.QObject(), arUpdateItemsA, bShouldUpdateWeaponData,
                                                                        bShouldUpdateArmorData) &&
                       arValidationFunc(arItem, auiStackID);
            },
            arSortingFunc);
        bEntriesInvalid = false;
    }

    unsigned int QNumEntries() const { return StackedEntriesA.QSize(); }

    InventoryUserUIInterfaceEntry &GetEntry(int aEntryIndex) {
        return !bEntriesInvalid && aEntryIndex >= 0 && static_cast<unsigned int>(aEntryIndex) < StackedEntriesA.QSize() ?
                   StackedEntriesA[aEntryIndex] : INVALID_ENTRY;
    }

    InventoryUserUIInterfaceEntry &GetEntryRaw(int aEntryIndex) {
        return aEntryIndex >= 0 && static_cast<unsigned int>(aEntryIndex) < StackedEntriesA.QSize() ? StackedEntriesA[aEntryIndex]
                                                                                                    : INVALID_ENTRY;
    }

    void ClearEntries();
    void Reset();
    void QueueListUpdate();
    bool QNeedsUpdate() const { return bEntriesInvalid; }

protected:
    // An entry for each group of stacks that look the same.
    template <class ValidationFunctor, class SortingFunctor>
    void AddEntries(const ValidationFunctor &arValidationFunc, const SortingFunctor &arSortingFunc) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spContainerRef(hInventoryRef);
        if (spContainerRef != nullptr && spContainerRef->HasInventoryChanges()) {
            spContainerRef->ForEachInventoryItem([&arValidationFunc, this, &arSortingFunc](const BGSInventoryItem &arItem)
                                                     -> BSContainer::ForEachResult {
                typedef BSTTuple<const BGSInventoryItem::Stack *, InventoryUserUIInterfaceEntry::StackIndexArray> StackGroup;
                BSScrapArray<StackGroup> ProcessedStacksA;
                unsigned short usStackID = 0;
                arItem.ForEachStack([&ProcessedStacksA, &usStackID, &arValidationFunc, &arItem](const BGSInventoryItem::Stack &arStack)
                                        -> BSContainer::ForEachResult {
                    bool bHandled = false;
                    for (auto &rGroup : ProcessedStacksA) {
                        if (!arStack.QExtra().CompareListForUI(rGroup.First->QExtra())) {
                            rGroup.Second.Add(usStackID);
                            bHandled = true;
                        }
                    }
                    if (!bHandled && arValidationFunc(arItem, usStackID)) {
                        StackGroup newGroup;
                        newGroup.First = &arStack;
                        newGroup.Second.Add(usStackID);
                        ProcessedStacksA.Add(newGroup);
                    }
                    ++usStackID;
                    return BSContainer::Continue;
                });
                for (auto &rGroup : ProcessedStacksA) {
                    InventoryUserUIInterfaceEntry newEntry(hInventoryRef, arItem.QObject(), rGroup.Second[0]);
                    for (unsigned int i = 1; i < rGroup.Second.QSize(); ++i)
                        newEntry.AddStackID(rGroup.Second[i]);
                    unsigned int uiIndex = SortedInsert(StackedEntriesA, newEntry, arSortingFunc);
                    InvInterfaceStateChangeEvent newAddEvent(InvInterfaceStateChangeEvent::ET_ENTRY_ADDED, uiIndex);
                    Notify(newAddEvent);
                }
                return BSContainer::Continue;
            });
        }
    }

    static InventoryUserUIInterfaceEntry INVALID_ENTRY;
    BSPointerHandle<TESObjectREFR> hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;
    bool bEntriesInvalid;
};

namespace InventoryUserUIUtils {

struct ResistancePositionMap {
    const ActorValueInfo *pResistance;
    const BGSDefaultObject *pImmunityPerk;
    unsigned int uiPosition;
};

unsigned int GetNumResistances();
const ResistancePositionMap *GetResistance(unsigned int auiIndex);

template <class Functor>
void ForEachResistance(const Functor &arFunctor) {
    for (unsigned int i = 0; i < GetNumResistances(); ++i) {
        const ResistancePositionMap *pResistance = GetResistance(i);
        if (pResistance && pResistance->pResistance)
            arFunctor(*pResistance);
    }
}

struct ItemChangeComparator {
    ItemChangeComparator();
    void CompareItem(const BGSInventoryItem &arItem, unsigned int auiStackID, float &arfStatDelta, int &ariValueDelta,
                     const bool abReturnDelta, const bool abInContainer) const;
    static void SetLeftHandItemInfo(const BGSInventoryItem &, unsigned int);
    static void SetRightHandItemInfo(const BGSInventoryItem &, unsigned int);
    static void SetAmmoItemInfo(const BGSInventoryItem &arItem) { SetItemInfoHelper(arItem, 0, fAmmoDamage, iAmmoValue); }

    static void ClearLeftHandItemInfo() {
        fLeftHandDamage = 0.0f;
        iLeftHandValue = 0;
    }

    static void ClearRightHandItemInfo() {
        fRightHandDamage = 0.0f;
        iRightHandValue = 0;
    }

    static void ClearAmmoItemInfo();
protected:
    static void SetItemInfoHelper(const BGSInventoryItem &arItem, unsigned int auiStackID, float &arDamage, int &arValue);
    static float fLeftHandDamage;
    static float fRightHandDamage;
    static float fAmmoDamage;
    static int iLeftHandValue;
    static int iRightHandValue;
    static int iAmmoValue;
    BSTArray<BSTTuple<float, TESForm *> > ArmorRatingsA;
    int ArmorValuesA[32];
};

class ItemSorter {
protected:
    ItemSorter(const InventoryUserUIUtils::ItemSorter &aSortByCategory);
public:
    ItemSorter(bool aSortByCategory) : SortByCategory(aSortByCategory) {}
    int operator()(const InventoryUserUIInterfaceEntry &arEntry1, const InventoryUserUIInterfaceEntry &arEntry2) const;
    static int Sort(const unsigned int aEntry1HandleID, const unsigned int aEntry2HandleID, unsigned int auiEntry1StackID,
                    unsigned int auiEntry2StackID, bool aSortByCategory, InventoryUserUIUtils::ItemChangeComparator aItemChangeComparator);
protected:
    InventoryUserUIUtils::ItemSorter &operator=(const InventoryUserUIUtils::ItemSorter &);
    InventoryUserUIUtils::ItemChangeComparator itemChangeComparator;
    bool SortByCategory;
};

struct TheBestFunctor {
protected:
    TheBestFunctor(const InventoryUserUIUtils::TheBestFunctor &);
public:
    TheBestFunctor();
    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry &arEntry);
    void UpdateItems(InventoryUserUIInterface &arInvInterface, Scaleform::GFx::Value &arListArray);
protected:
    void StoreBest(const InventoryUserUIInterfaceEntry *&arStoredInfo, const InventoryUserUIInterfaceEntry &arNewEntry);
    InventoryUserUIUtils::TheBestFunctor &operator=(const InventoryUserUIUtils::TheBestFunctor &);
    InventoryUserUIUtils::ItemChangeComparator ICCompare;
    const InventoryUserUIInterfaceEntry *pBestOneHanded;
    const InventoryUserUIInterfaceEntry *pBestTwoHanded;
    const InventoryUserUIInterfaceEntry *pBestBow;
    const InventoryUserUIInterfaceEntry *pBestArmorItemDataA[32];
    const InventoryUserUIInterfaceEntry *pBestAmmo;
};

}  // namespace InventoryUserUIUtils
