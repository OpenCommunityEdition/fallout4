#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class PickRefUpdateEvent;
class Actor;
class BGSConstructibleObject;
class BGSKeyword;
class BGSListForm;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
namespace PowerUtils { class PowerGrid; }
namespace Workshop { class ExtraData; class WorkshopMenuNode; struct BuildableAreaEvent; struct ContextData; struct DeletedItemInfo; struct ItemDestroyedEvent; struct ItemGrabbedEvent; struct ItemMovedEvent; struct ItemPlacedEvent; struct ItemRepairedEvent; struct ItemScrappedEvent; struct PlacementStatusEvent; struct PowerOffEvent; struct PowerOnEvent; struct WorkshopModeEvent; }
template <class T> class BSTEventSink;

namespace Workshop {

enum StartWorkshopStatus : char {
    OK,
    NO_NEARBY_WORKSHOP,
    ALREADY_IN_WORKSHOP_MODE,
    ACTIVATION_BLOCKED,
    SWS_COUNT,
};

enum AssignmentCategory : char {
    UNASSIGNED,
    FOOD,
    SAFETY,
    PROVISIONER,
    SCAVENGER,
    VENDOR_GENERAL,
    VENDOR_CLINIC,
    VENDOR_CLOTHING,
    VENDOR_ARMOR,
    VENDOR_WEAPONS,
    VENDOR_BAR,
    MISCELLANEOUS,
    COUNT,
};

struct AutoItemRecipeMaps {
    AutoItemRecipeMaps();
    ~AutoItemRecipeMaps();
};

struct DeletedItemInfo {
    DeletedItemInfo(unsigned int auiFormID, unsigned int auiCount) : uiFormID(auiFormID), uiCount(auiCount) {}
    DeletedItemInfo(unsigned int);
    DeletedItemInfo();
    unsigned int uiFormID;  // 0x0
    unsigned int uiCount;  // 0x4
};

class ExtraData : public BSExtraData {
    ExtraData(const Workshop::ExtraData &);
public:
    ExtraData() : BSExtraData(191), pCurrentPowerGrid(0), PowerRating(0), OffGridItems(false) {}
    virtual ~ExtraData();
    void AddItem(TESObjectREFR & arRefr);
    void RemoveItem(TESObjectREFR & arRefr);
    void AddConnection(TESObjectREFR & arRefr0, TESObjectREFR & arRefr1, TESObjectREFR * apConnectionRefr);
    void RemoveConnection(TESObjectREFR & arRefr0, TESObjectREFR & arRefr1, TESObjectREFR * apConnectionRefr, bool abUpdatePowerOnRemoval);
    bool AreDirectlyConnected(TESObjectREFR & arRefr0, TESObjectREFR & arRefr1);
    bool IsPowered(TESObjectREFR & arRefr);
    const PowerUtils::PowerGrid * const GetPowerGrid(TESObjectREFR & arRefr) const;
    PowerUtils::PowerGrid * GetPowerGrid(TESObjectREFR & arRefr);
    bool UpdateWirelessConnection(TESObjectREFR & arRefr);
    void AddDeletedItem(const TESObjectREFR & arRefr);
    void AddDeletedItem(const unsigned int aFormID, unsigned int aCount);
    unsigned int FindDeletedItem(const TESObjectREFR & auiFormID) const;
    unsigned int FindDeletedItem(unsigned int auiFormID) const;
    bool UseDeletedItem(const TESObjectREFR & arRefr);
    int QPowerRating() const { return PowerRating; }
    void SetPowerRating(int aPowerRating) { PowerRating = aPowerRating; }
    void SetOffGridItems(bool aValue) { OffGridItems = aValue; }

    template <class Functor>
    void ForEachDeletedItem(const Functor &arVisitor) {
        for (Workshop::DeletedItemInfo *pinfo : DeletedItemA) {
            if (arVisitor(pinfo) == BSContainer::Stop)
                break;
        }
    }

    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR &);
    void Revert();
    void Load(TESFile * apFile);
    void InitItem(TESForm * apOwner);
    unsigned int QNumPowerGrids() const { return PowerGridA.QSize(); }

    template <class Functor>
    void ForEachPowerGrid(const Functor &arVisitor) const {
        for (PowerUtils::PowerGrid *pgrid : PowerGridA) {
            if (arVisitor(pgrid) == BSContainer::Stop)
                break;
        }
    }

private:
    Workshop::ExtraData & operator=(const Workshop::ExtraData &);
    void CleanUpEmptyPowerGrids();
    PowerUtils::PowerGrid * pCurrentPowerGrid;  // 0x18
    BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator> PowerGridA;  // 0x20
    BSTArray<Workshop::DeletedItemInfo *, BSTArrayHeapAllocator> DeletedItemA;  // 0x38
    int PowerRating;  // 0x50
    bool OffGridItems;  // 0x54
};

struct ItemPlacedEvent {
private:
    ItemPlacedEvent(const Workshop::ItemPlacedEvent &);
public:
    ItemPlacedEvent(TESObjectREFR * apWorkshop, TESObjectREFR * apRefr);
private:
    Workshop::ItemPlacedEvent & operator=(const Workshop::ItemPlacedEvent &);
public:
    NiPointer<TESObjectREFR> spWorkshop;  // 0x0
    NiPointer<TESObjectREFR> spPlacedItem;  // 0x8
};

struct ItemRepairedEvent {
private:
    ItemRepairedEvent(const Workshop::ItemRepairedEvent &);
public:
    ItemRepairedEvent(TESObjectREFR * apWorkshop, TESObjectREFR * apRefr);
private:
    Workshop::ItemRepairedEvent & operator=(const Workshop::ItemRepairedEvent &);
public:
    NiPointer<TESObjectREFR> spWorkshop;  // 0x0
    NiPointer<TESObjectREFR> spRepairedItem;  // 0x8
};

struct ItemMovedEvent {
private:
    ItemMovedEvent(const Workshop::ItemMovedEvent &);
public:
    ItemMovedEvent(TESObjectREFR * apWorkshop, TESObjectREFR * apRefr);
private:
    Workshop::ItemMovedEvent & operator=(const Workshop::ItemMovedEvent &);
public:
    NiPointer<TESObjectREFR> spWorkshop;  // 0x0
    NiPointer<TESObjectREFR> spMovedItem;  // 0x8
};

struct ItemDestroyedEvent {
private:
    ItemDestroyedEvent(const Workshop::ItemDestroyedEvent &);
public:
    ItemDestroyedEvent(TESObjectREFR * apWorkshop, TESObjectREFR * apObjDestroyed);
private:
    Workshop::ItemDestroyedEvent & operator=(const Workshop::ItemDestroyedEvent &);
public:
    NiPointer<TESObjectREFR> spWorkshop;  // 0x0
    NiPointer<TESObjectREFR> spObjectDestroyed;  // 0x8
};

struct ItemGrabbedEvent {
private:
    ItemGrabbedEvent(const Workshop::ItemGrabbedEvent &);
public:
    ItemGrabbedEvent(TESObjectREFR * apWorkshop, TESObjectREFR * apObjGrabbed);
private:
    Workshop::ItemGrabbedEvent & operator=(const Workshop::ItemGrabbedEvent &);
public:
    NiPointer<TESObjectREFR> spWorkshop;  // 0x0
    NiPointer<TESObjectREFR> spGrabbedItem;  // 0x8
};

struct PowerOnEvent {
private:
    PowerOnEvent(const Workshop::PowerOnEvent &);
public:
    PowerOnEvent(TESObjectREFR * apItem, TESObjectREFR * apPowerSource);
private:
    Workshop::PowerOnEvent & operator=(const Workshop::PowerOnEvent &);
public:
    NiPointer<TESObjectREFR> spItem;  // 0x0
    NiPointer<TESObjectREFR> spPowerSource;  // 0x8
};

struct PowerOffEvent {
private:
    PowerOffEvent(const Workshop::PowerOffEvent & apItem);
public:
    PowerOffEvent(TESObjectREFR * apItem);
private:
    Workshop::PowerOffEvent & operator=(const Workshop::PowerOffEvent &);
public:
    NiPointer<TESObjectREFR> spItem;  // 0x0
};

struct BuildableAreaEvent {
private:
    BuildableAreaEvent(const Workshop::BuildableAreaEvent & abExit);
public:
    BuildableAreaEvent(bool abExit) : bExit(abExit) {}
private:
    Workshop::BuildableAreaEvent & operator=(const Workshop::BuildableAreaEvent &);
public:
    bool bExit;  // 0x0
};

struct ItemScrappedEvent {
private:
    ItemScrappedEvent(const Workshop::ItemScrappedEvent &);
public:
    ItemScrappedEvent() {}
private:
    Workshop::ItemScrappedEvent & operator=(const Workshop::ItemScrappedEvent &);
};

struct WorkshopModeEvent {
private:
    WorkshopModeEvent(const Workshop::WorkshopModeEvent &);
public:
    WorkshopModeEvent(TESObjectREFR *apWorkshop, bool aStart) : spWorkshop(apWorkshop), Start(aStart) {}
private:
    Workshop::WorkshopModeEvent & operator=(const Workshop::WorkshopModeEvent &);
public:
    NiPointer<TESObjectREFR> spWorkshop;  // 0x0
    bool Start;  // 0x8
};

struct PlacementStatusEvent {
private:
    PlacementStatusEvent(const Workshop::PlacementStatusEvent & aValue);
public:
    PlacementStatusEvent(Workshop::PlacementStatusValue aValue) : Value(aValue) {}
private:
    Workshop::PlacementStatusEvent & operator=(const Workshop::PlacementStatusEvent &);
public:
    Workshop::PlacementStatusValue Value;  // 0x0
};

struct ContextData {
    ContextData(const Workshop::ContextData & arActor);
    ContextData(const Actor & arActor);
    ContextData(const NiPoint3 & arLookPos, const NiPoint3 & arLookDir, float afZAngle, TESObjectCELL * apParentCell, TESWorldSpace * apWorldSpace);
    NiPoint3 LookPos;  // 0x0
    NiPoint3 LookDir;  // 0xc
    float fZAngle;  // 0x18
    TESObjectCELL * pParentCell;  // 0x20
    TESWorldSpace * pWorldSpace;  // 0x28
};

class WorkshopMenuNode {
public:
    WorkshopMenuNode() :
        pFilterKeyword(0),
        pParent(0),
        pRecipe(0),
        pSourceFormListRecipe(0),
        pForm(0),
        uiUniqueID(0xFFFFFFFF),
        uiRow(0),
        uiColumn(0),
        bSelected(false) {
    }
    ~WorkshopMenuNode();
    void Clear();
    void AddFormList(BGSListForm & arList, unsigned short auiRow);
    void RenumberWorkshopNodes(unsigned short auiRow);
    bool CheckForValidChildren(BGSListForm * apList);
    bool FindAndSetSelectedNode(unsigned short auiRow, unsigned int auiCRC, unsigned short & auiOUTRow);
    bool FindLocation(unsigned int aUniqueID, unsigned short & aOUTRow, unsigned short & aOUTColumn);
    BGSKeyword * pFilterKeyword;  // 0x0
    Workshop::WorkshopMenuNode * pParent;  // 0x8
    BSTArray<Workshop::WorkshopMenuNode *, BSTArrayHeapAllocator> ChildA;  // 0x10
    BGSConstructibleObject * pRecipe;  // 0x28
    BGSConstructibleObject * pSourceFormListRecipe;  // 0x30
    TESForm * pForm;  // 0x38
    unsigned int uiUniqueID;  // 0x40
    unsigned short uiRow;  // 0x44
    unsigned short uiColumn;  // 0x46
    bool bSelected;  // 0x48
};
unsigned int AdjustComponentCount(bool abRepair, unsigned int auiCount);
void RegisterForBuildableAreaEvent(BSTEventSink<BuildableAreaEvent> *apSink);
void RegisterForItemDestroyed(BSTEventSink<ItemDestroyedEvent> *apSink);
void RegisterForItemGrabbed(BSTEventSink<ItemGrabbedEvent> *apSink);
void RegisterForItemMoved(BSTEventSink<ItemMovedEvent> *apSink);
void RegisterForItemPlaced(BSTEventSink<ItemPlacedEvent> *apSink);
void RegisterForItemRepaired(BSTEventSink<ItemRepairedEvent> *apSink);
void RegisterForItemScrappedEvent(BSTEventSink<ItemScrappedEvent> *apSink);
void RegisterForPickRefChangeEvent(BSTEventSink<PickRefUpdateEvent> *apSink);
void RegisterForPlacementStatusEvent(BSTEventSink<PlacementStatusEvent> *apSink);
void RegisterForPowerOff(BSTEventSink<PowerOffEvent> *apSink);
void RegisterForPowerOn(BSTEventSink<PowerOnEvent> *apSink);
void RegisterForWorkshopModeEvent(BSTEventSink<WorkshopModeEvent> *apSink);
void UnregisterForBuildableAreaEvent(BSTEventSink<BuildableAreaEvent> *apSink);
void UnregisterForItemDestroyed(BSTEventSink<ItemDestroyedEvent> *apSink);
void UnregisterForItemGrabbed(BSTEventSink<ItemGrabbedEvent> *apSink);
void UnregisterForItemMoved(BSTEventSink<ItemMovedEvent> *apSink);
void UnregisterForItemPlaced(BSTEventSink<ItemPlacedEvent> *apSink);
void UnregisterForItemRepaired(BSTEventSink<ItemRepairedEvent> *apSink);
void UnregisterForItemScrappedEvent(BSTEventSink<ItemScrappedEvent> *apSink);
void UnregisterForPickRefChangeEvent(BSTEventSink<PickRefUpdateEvent> *apSink);
void UnregisterForPlacementStatusEvent(BSTEventSink<PlacementStatusEvent> *apSink);
void UnregisterForPowerOff(BSTEventSink<PowerOffEvent> *apSink);
void UnregisterForPowerOn(BSTEventSink<PowerOnEvent> *apSink);
void UnregisterForWorkshopModeEvent(BSTEventSink<WorkshopModeEvent> *apSink);

}  // namespace Workshop
