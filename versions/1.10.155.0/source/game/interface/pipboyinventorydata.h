#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlist.h"
#include "bscore/bstset.h"
#include "game/interface/pipboydatagroup.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"

class BGSComponent;
class BSFixedString;
class BSFixedStringCS;
class BSTArrayHeapAllocator;
class EffectItem;
class PipboyArray;
class PipboyInventoryData;
class PipboyObject;
class PipboyThrottleManager;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class BSTListHeapAllocator;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActorEquipManagerEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryItemEvent { struct Event; }
namespace BGSInventoryListEvent { struct Event; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }
namespace HolotapeStateChanged { struct Event; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; struct PerkValueChangedEvent; }
namespace PlayerDifficultySettingChanged { struct Event; }

enum ITEM_CHANGE_FILTER {
    ICF_NONE,
    ICF_FAVORITES,
    ICF_WEAPONS,
    ICF_APPAREL = 4,
    ICF_AID = 8,
    ICF_SCROLLS = 16,
    ICF_FOOD = 32,
    ICF_INGREDIENTS = 64,
    ICF_BOOKS = 128,
    ICF_KEYS = 256,
    ICF_MISC = 512,
    ICF_JUNK = 0x400,
    ICF_MODS = 0x800,
    ICF_AMMO = 0x1000,
    ICF_HOLOTAPES = 0x2000,
    ICF_COUNT = 14,
    ICF_ALL = 0x3fff,
};

namespace PipboyInventoryUtils {

enum PAPER_DOLL_ARMOR_SLOTS {
    PDAR_UNDERWEAR,
    PDAR_LEFT_LEG,
    PDAR_RIGHT_LEG,
    PDAR_LEFT_ARM,
    PDAR_RIGHT_ARM,
    PDAR_TORSO,
    PDAR_HELMET,
    PDAR_GOGGLES,
    PDAR_GAS_MASK,
    PDAR_COUNT,
};

}  // namespace PipboyInventoryUtils

class PipboyInventoryData : public PipboyDataGroup, public BSTEventSink<BGSInventoryListEvent::Event>,
        public BSTEventSink<ActorEquipManagerEvent::Event>, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
        public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,
        public BSTEventSink<InventoryInterface::FavoriteChangedEvent>, public BSTEventSink<HolotapeStateChanged::Event>,
        public BSTEventSink<BGSInventoryItemEvent::Event>, public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,
        public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    enum SORT_ON_FIELD {
        SOF_ALPHABETICALLY,
        SOF_DAMAGE,
        SOF_ROF,
        SOF_RANGE,
        SOF_ACCURACY,
        SOF_VALUE,
        SOF_WEIGHT,
    };
    enum ENTRY_TYPE : unsigned int {
        ENTRY_INT,
        ENTRY_FIXED_STRING,
        ENTRY_FLOAT,
    };
    enum ITEM_ICON_ID {
        II_NONE = 1,
        II_BASIC_PISTOL,
        II_LASER_PISTOL,
        II_PLASMA_PISTOL,
        II_SHOTGUN,
        II_BASIC_RIFLE,
        II_ASSAULT_RIFLE,
        II_GAUSS_RIFLE,
        II_LASER_MUSKET,
        II_LASER_RIFLE,
        II_PLASMA_RIFLE,
        II_1H_MELEE,
        II_2H_MELEE,
        II_H2H_WEAP,
        II_MISSILE_LAUNCHER,
        II_FATMAN,
        II_MINIGUN,
        II_GATLING_LASER,
        II_CRYOLATOR,
        II_FLAMER,
        II_FLARE_GUN,
        II_GAMMA_GUN,
        II_JUNK_JET,
        II_RAILWAY_RIFLE,
        II_SYRINGER,
        II_BROADSIDER,
        II_ALIEN_BLASTER,
        II_RIPPER,
        II_SHISHKEBAB,
        II_THROWN_WEAP,
        II_EXPLOSIVE_MINE,
        II_BOTTLECAP_MINE,
        II_CRYO_MINE,
        II_CRYO_GRENADE,
        II_PLASMA_MINE,
        II_PLASMA_GRENADE,
        II_PULSE_MINE,
        II_PULSE_GRENADE,
        II_MOLOTOV,
        II_NUKA_GRENADE,
        II_REPAIR_KIT,
        II_SURGERY_KIT,
        II_ARMOR,
        II_GLOVES,
        II_HELMET,
        II_BOOK,
        II_CLOTHES,
        II_AMMO,
        II_ADRENALINE,
        II_DISEASE,
        II_SLEEP,
        II_HUNGER,
        II_THIRST,
        II_CHEMS,
        II_STIMPAK,
        II_FOOD,
        II_ALCOHOL,
        II_STEALTH_BOY,
        II_UNKNOWN,
        II_MAX = 59,
    };
    struct StackEntry {
    private:
        StackEntry(const PipboyInventoryData::StackEntry &);
    public:
        StackEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, TESBoundObject *apObject)
            : pLinkedObject(nullptr), InventoryHandle(ahItemOwner, apObject) {}

    private:
        PipboyInventoryData::StackEntry &operator=(const PipboyInventoryData::StackEntry &);
    public:
        PipboyObject *pLinkedObject;
        const InventoryInterface::Handle InventoryHandle;
    };
    struct ItemEntry {
        ItemEntry() {}
        BSTList<PipboyInventoryData::StackEntry *, BSTListHeapAllocator> StackEntries;
    };
private:
    PipboyInventoryData(const PipboyInventoryData &);
public:
    PipboyInventoryData(PipboyThrottleManager &arThrottleManager, PipboyObject &arInventoryObject);
    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
    PipboyInventoryData::SORT_ON_FIELD QCurrentSort() const;
    void SortItems(PipboyInventoryData::SORT_ON_FIELD aSortType);
    const PipboyObject &QDataObject() const { return rInventoryObject; }

    const PipboyObject *QItemDataEntryByIndex(unsigned int auiWantedIndex) const {
        unsigned int uiIndex = 0;
        for (auto it = SortedItems.begin(); it != SortedItems.end(); ++it) {
            if (uiIndex == auiWantedIndex)
                return *it;
            ++uiIndex;
        }
        return nullptr;
    }

    template <class Functor>
    void ForEachItem(const Functor &arFunc) const {
        ItemEntries.ForEach([&arFunc](const int &, ItemEntry *const &arpEntry) -> BSContainer::ForEachResult { return arFunc(arpEntry); });
    }

    unsigned int GetIndexFromObjectID(unsigned int aValueID) const;
    const unsigned int QInventoryVersion() const;
    void RepopulateItemCards(bool aForceUpdate);
    static PipboyInventoryData::ITEM_ICON_ID GetItemIconID(TESForm *apForm, const BGSInventoryItem::Stack *apStack);
    static void GetAbbrev(const EffectItem *apEffect, BSStringT<char, -1, DynamicMemoryManagementPol> &arOutAbbrev);
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event &,
                                              BSTEventSource<PlayerDifficultySettingChanged::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const FavoriteMgr_Events::ComponentFavoriteEvent &,
                                              BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
                                              BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event &, BSTEventSource<BGSInventoryItemEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const HolotapeStateChanged::Event &, BSTEventSource<HolotapeStateChanged::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const InventoryInterface::FavoriteChangedEvent &,
                                              BSTEventSource<InventoryInterface::FavoriteChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkValueChangedEvent &,
                                              BSTEventSource<PerkValueEvents::PerkValueChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent &,
                                              BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ActorEquipManagerEvent::Event &, BSTEventSource<ActorEquipManagerEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event &, BSTEventSource<BGSInventoryListEvent::Event> *);
private:
    void AddItemToData(const BGSInventoryItem *apInventoryItem, const BGSInventoryItem::Stack *apStack, unsigned int auiStackID);
    void CreateItemInData(const BGSInventoryItem *apInventoryItem, const BGSInventoryItem::Stack *apStack, unsigned int auiStackID);
    void AddComponents(const BGSInventoryItem *apInventoryItem);
    void RemoveComponents(const BGSInventoryItem *apInventoryItem);
    void InitializeItem(const BGSInventoryItem *apInventoryItem, const BGSInventoryItem::Stack *apStack, PipboyObject *apData,
                        const unsigned int &arHandleID, unsigned int auiStackID);
    void UpdateMergeableData(const BGSInventoryItem::Stack *apStack, PipboyObject *apData);
    void PopulateItemCardInfo(const BGSInventoryItem *apInventoryItem, const BGSInventoryItem::Stack *apStack, PipboyObject *apData);
    PipboyObject &AddItemCardInfoEntry(const BSFixedStringCS &apString, int aValue, PipboyArray &arItemCardSection);
    PipboyObject &AddItemCardInfoEntry(const BSFixedStringCS &apString, BSFixedStringCS aValue, PipboyArray &arItemCardSection);
    PipboyObject &AddItemCardInfoEntry(const BSFixedStringCS &apString, float aValue, PipboyArray &arItemCardSection);
    PipboyObject &BaseAddItemCardInfoEntry(const BSFixedStringCS &apString, PipboyArray &arItemCardSection);
    void PopulatePaperDollSection(const BGSInventoryItem *apInventoryItem, PipboyObject *apItemEntry);
    void PopulateComparisonInfoForSection(ENUM_FORM_ID aItemTypeID);
    void PopulateComparisonInfoForItem(ENUM_FORM_ID aItemTypeID, PipboyObject *apItemObj);
    void GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<PipboyInventoryData::StackEntry *> &aComparisonItems);
    void PopulateComparisonInfo(ENUM_FORM_ID aItemTypeID, PipboyObject *apItemObj,
                                BSScrapArray<PipboyInventoryData::StackEntry *> &aComparisonItems);
    PipboyArray *RetrievePipboyArrayFromItem(const BGSInventoryItem *apInventoryItem);
    PipboyInventoryData::StackEntry *GetMergeableStackEntry(const BGSInventoryItem *apInventoryItem, const BGSInventoryItem::Stack *apStack);
    bool IsUIMergeableStack(const BGSInventoryItem::Stack *apStack1, const BGSInventoryItem::Stack *apStack2) const;
    void RepopulateItemCardOnSection(ENUM_FORM_ID aiItemtypeID);
    void RepopulateItem(const BGSInventoryItem *apInventoryItem);
    void QueueItemCardRepopulate(ENUM_FORM_ID aFormType);
    void IncrementVersion();
    void RepopulateSortedIds();
    void RemoveObjectFromSortData(PipboyObject *apObjectToRemove);
    void ReduceItemCount(const BGSInventoryItem *, unsigned int, unsigned int);
    void RemoveItem(const BGSInventoryItem *apInventoryItem);
    void ClearAllItems();
    void ClearAllItemsOnSection(ENUM_FORM_ID aiItemtypeID);
    void operator=(const PipboyInventoryData &);
public:
    static const BSFixedString TextKeySC;
    static const BSFixedString FormIDKeySC;
    static const BSFixedString CountKeySC;
    static const BSFixedString EquipStateKeySC;
    static const BSFixedString FavoriteKeySC;
    static const BSFixedString TaggedForSearchKeySC;
    static const BSFixedString CanFavoriteKeySC;
    static const BSFixedString ComponentFormIDKeySC;
    static const BSFixedString HandleIDKeySC;
    static const BSFixedString StackIDKeySC;
    static const BSFixedString ItemCardInfoKeySC;
    static const BSFixedString DifferenceKeySC;
    static const BSFixedString DiffRatingKeySC;
    static const BSFixedString DurationKeySC;
    static const BSFixedString ValueKeySC;
    static const BSFixedString PrecisionKeySC;
    static const BSFixedString HPGainKeySC;
    static const BSFixedString DamageTypeKeySC;
    static const BSFixedString FilterFlagKeySC;
    static const BSFixedString ComponentsKeySC;
    static const BSFixedString ComponentOwnersKeySC;
    static const unsigned short MaxItemKeyLenghtSC;
    static const BSFixedStringCS ItemCardWeightKeySC;
    static const BSFixedStringCS ItemCardValueKeySC;
    static const BSFixedStringCS ItemCardAccuracyKeySC;
    static const BSFixedStringCS ItemCardRangeKeySC;
    static const BSFixedStringCS ItemCardAttackSpeedKeySC;
    static const BSFixedStringCS ItemCardRoFKeySC;
    static const BSFixedStringCS ItemCardDamageKeySC;
    static const BSFixedStringCS ItemCardRatioFormatSC;
    static const BSFixedStringCS ItemCardHealthKeySC;
    static const BSFixedStringCS ItemCardHPKeySC;
    static const BSFixedStringCS ItemCardDefenseRatingKeySC;
    static const BSFixedStringCS ItemCardChargeKeySC;
    static const BSFixedString PaperdollKeySC;
    static const BSFixedString UnderwearTypeKeySC;
    static const BSFixedString InventoryComponentsKeySC;
    static const BSFixedString HolotapeKeySC;
    static const BSFixedString ValueTypeKeySC;
    static const BSFixedString SortedIDSKeySC;
    static const BSFixedString ShowAsPercentKeySC;
    static const BSFixedString ScaleWithDurationKeySC;
    static const BSFixedString FavoriteIconTypeKeySC;
    static const BSFixedString IsLegendaryKeySC;
    static const BSFixedString IsPowerArmorItemKeySC;
    static const BSFixedString ShowAsDescriptionKeySC;
    static const BSFixedString VersionKeySC;
    static const BSFixedString StimpakIDKeySC;
    static const BSFixedString RadawayIDKeySC;
    static const BSFixedString StimpakIDIsValidKeySC;
    static const BSFixedString RadawayIDIsValidKeySC;
    static const BSFixedString SortModeKeySC;
private:
    PipboyObject &rInventoryObject;
    BSTHashMap<int, PipboyInventoryData::ItemEntry *, BSTDefaultScatterTable> ItemEntries;
    BSTHashMap<const BGSComponent *, PipboyObject *, BSTDefaultScatterTable> InvComponents;
    BSTArray<PipboyObject *, BSTArrayHeapAllocator> SortedItems;
    BSTSet<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy> QueuedRepopulateCategories;
};
