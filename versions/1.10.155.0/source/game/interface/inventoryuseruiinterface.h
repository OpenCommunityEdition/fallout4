#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "shared/misc/bgsinventoryinterface.h"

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
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> struct BSTTuple;
template <class T> class BSPointerHandleSmartPointer;
template <int T, int U> class BSUntypedPointerHandle;
namespace InventoryUserUIUtils { class ItemSorter; struct ItemChangeComparator; struct TheBestFunctor; }
namespace Scaleform { namespace GFx { class Value; }}

struct InvInterfaceStateChangeEvent {
    enum EVENT_TYPE {
        ET_ENTRY_ADDED,
        ET_ENTRY_REMOVED,
    };
    InvInterfaceStateChangeEvent(InvInterfaceStateChangeEvent::EVENT_TYPE aeType, unsigned int auiIndex);
    InvInterfaceStateChangeEvent::EVENT_TYPE eType;  // 0x0
    unsigned int uiItemIndex;  // 0x4
};

class InventoryUserUIInterfaceEntry {
public:
    typedef BSTSmallArray<unsigned short, 4> StackIndexArray;
    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry & arData);
    InventoryUserUIInterfaceEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, TESBoundObject * apObj, unsigned int auiStackID);
    InventoryUserUIInterfaceEntry & operator=(const InventoryUserUIInterfaceEntry &);
    bool operator==(const InventoryUserUIInterfaceEntry &) const;
    void AddStackID(unsigned int auiStackID);
    void RemoveStackID(unsigned int aStackID);
    unsigned int QStackID(unsigned int auiIndex) const;
    unsigned int GetEntryCount() const;
    bool GetIsStolen(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > & aspContainerRef, int aiItemValue) const;
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahInventoryRef, bool aCheckTempUnequippedItems) const;
    int GetFilterFlag() const;
    bool GetIsFavorite() const;
    bool GetIsFeaturedItem() const;
    void DropItem(unsigned int auiDropAmount);
    void SetQuickkeyIndex(char acNewVal);
    const InventoryInterface::Handle & QInvHandle() const;
    const BSTSmallArray<unsigned short, 4> & QStackIndexArray() const;
protected:
    InventoryInterface::Handle hInvHandle;  // 0x0
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 0x8
};

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef, const InventoryUserUIInterfaceEntry & arEntry);
    InventoryItemDisplayData(const char * arRHS);
    InventoryItemDisplayData(const InventoryItemDisplayData & arRHS);
    InventoryItemDisplayData();
    bool operator==(const InventoryItemDisplayData & arRHS) const;
    void PopulateFlashObject(Scaleform::GFx::Value & arFlashObject) const;
private:
    BSFixedStringCS ItemName;  // 0x0
    unsigned int ItemCount;  // 0x8
    unsigned int EquipState;  // 0xc
    unsigned int FilterFlag;  // 0x10
    bool IsLegendary;  // 0x14
    bool IsFavorite;  // 0x15
    bool IsTaggedForSearch;  // 0x16
    bool IsBetterThanEquippedItem;  // 0x17
};

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    InventoryUserUIInterface();
    void SetInventoryRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arInventoryRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QInventoryRef() const;
    void UpdateInventory_Full();
    void UpdateInventory_Partial(const BSTArray<const TESBoundObject *, BSTArrayHeapAllocator> & arUpdateItemsA);
    unsigned int QNumEntries() const;
    InventoryUserUIInterfaceEntry & GetEntry(int aEntryIndex);
    InventoryUserUIInterfaceEntry & GetEntryRaw(int aEntryIndex);
    void ClearEntries();
    void Reset();
    void QueueListUpdate();
    bool QNeedsUpdate() const;
protected:
    static InventoryUserUIInterfaceEntry INVALID_ENTRY;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventoryRef;  // 0x58
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 0x60
    bool bEntriesInvalid;  // 0x78
};

namespace InventoryUserUIUtils {

struct ResistancePositionMap {
    const ActorValueInfo * pResistance;  // 0x0
    const BGSDefaultObject * pImmunityPerk;  // 0x8
    unsigned int uiPosition;  // 0x10
};

struct ItemChangeComparator {
    ItemChangeComparator();
    void CompareItem(const BGSInventoryItem & arItem, unsigned int auiStackID, float & arfStatDelta, int & ariValueDelta, const bool abReturnDelta, const bool abInContainer) const;
    static void SetLeftHandItemInfo(const BGSInventoryItem &, unsigned int);
    static void SetRightHandItemInfo(const BGSInventoryItem &, unsigned int);
    static void SetAmmoItemInfo(const BGSInventoryItem & arItem);
    static void ClearLeftHandItemInfo();
    static void ClearRightHandItemInfo();
    static void ClearAmmoItemInfo();
protected:
    static void SetItemInfoHelper(const BGSInventoryItem & arItem, unsigned int auiStackID, float & arDamage, int & arValue);
    static float fLeftHandDamage;
    static float fRightHandDamage;
    static float fAmmoDamage;
    static int iLeftHandValue;
    static int iRightHandValue;
    static int iAmmoValue;
    BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator> ArmorRatingsA;  // 0x0
    int ArmorValuesA[32];  // 0x18
};

class ItemSorter {
protected:
    ItemSorter(const InventoryUserUIUtils::ItemSorter & aSortByCategory);
public:
    ItemSorter(bool aSortByCategory);
    int operator()(const InventoryUserUIInterfaceEntry & arEntry1, const InventoryUserUIInterfaceEntry & arEntry2) const;
    static int Sort(const unsigned int aEntry1HandleID, const unsigned int aEntry2HandleID, unsigned int auiEntry1StackID, unsigned int auiEntry2StackID, bool aSortByCategory, InventoryUserUIUtils::ItemChangeComparator aItemChangeComparator);
protected:
    InventoryUserUIUtils::ItemSorter & operator=(const InventoryUserUIUtils::ItemSorter &);
    InventoryUserUIUtils::ItemChangeComparator itemChangeComparator;  // 0x0
    bool SortByCategory;  // 0x98
};

struct TheBestFunctor {
protected:
    TheBestFunctor(const InventoryUserUIUtils::TheBestFunctor &);
public:
    TheBestFunctor();
    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry & arEntry);
    void UpdateItems(InventoryUserUIInterface & arInvInterface, Scaleform::GFx::Value & arListArray);
protected:
    void StoreBest(const InventoryUserUIInterfaceEntry *& arStoredInfo, const InventoryUserUIInterfaceEntry & arNewEntry);
    InventoryUserUIUtils::TheBestFunctor & operator=(const InventoryUserUIUtils::TheBestFunctor &);
    InventoryUserUIUtils::ItemChangeComparator ICCompare;  // 0x0
    const InventoryUserUIInterfaceEntry * pBestOneHanded;  // 0x98
    const InventoryUserUIInterfaceEntry * pBestTwoHanded;  // 0xa0
    const InventoryUserUIInterfaceEntry * pBestBow;  // 0xa8
    const InventoryUserUIInterfaceEntry * pBestArmorItemDataA[32];  // 0xb0
    const InventoryUserUIInterfaceEntry * pBestAmmo;  // 0x1b0
};

}  // namespace InventoryUserUIUtils
