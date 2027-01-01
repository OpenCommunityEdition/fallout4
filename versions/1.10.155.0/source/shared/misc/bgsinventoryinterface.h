#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\misc\\BGSInventoryInterface.h"

class BGSEquipSlot;
class BGSInventoryInterface;
class BGSInventoryItem;
class BSTArrayHeapAllocator;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace InventoryInterface { class Handle; struct CountChangedEvent; struct FavoriteChangedEvent; }

namespace InventoryInterface {

class Handle {
public:
    typedef unsigned int ID;
    Handle(const unsigned int & arhCopy);
    Handle(const InventoryInterface::Handle & arhCopy);
    Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, unsigned int auiInventoryIndex) {
        ConstructHandle(ahItemOwner, auiInventoryIndex);
    }
    Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, TESBoundObject * auiInventoryIndex);
    InventoryInterface::Handle & operator=(const InventoryInterface::Handle & arhAssignee) { return *this = arhAssignee.uiID; }
    InventoryInterface::Handle & operator=(const unsigned int & arhAssignee);
    ~Handle();
    operator const unsigned int &() const { return uiID; }
    bool operator==(const InventoryInterface::Handle &arhTest) const { return uiID == arhTest.uiID; }
    void Invalidate();
protected:
    static unsigned int NextHandleID() { return uiNextHandleID++; }
private:
    void ConstructHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, unsigned int auiInventoryIndex);
public:
    static const unsigned int INVALID_HANDLE;
private:
    static unsigned int uiNextHandleID;
    unsigned int uiID;  // 0x0
};

struct CountChangedEvent {
    CountChangedEvent(unsigned int auiInventoryOwnerID, const unsigned int &arItem, int aiCount, int aiOldCount)
        : uiInventoryOwnerID(auiInventoryOwnerID), uiItemID(arItem), iNewCount(aiCount), iOldCount(aiOldCount) {}
    unsigned int uiInventoryOwnerID;  // 0x0
    unsigned int uiItemID;  // 0x4
    int iNewCount;  // 0x8
    int iOldCount;  // 0xc
};

struct FavoriteChangedEvent {
    FavoriteChangedEvent(const BGSInventoryItem *apItemAffected) : pItemAffected(apItemAffected) {}
    const BGSInventoryItem * pItemAffected;  // 0x0
};

}  // namespace InventoryInterface

class BGSInventoryInterface : public BSTSingletonSDM<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<InventoryInterface::CountChangedEvent>, public BSTEventSource<InventoryInterface::FavoriteChangedEvent> {
public:
    struct Agent {
        Agent(const unsigned int &arHandleID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, unsigned int auiListIndex)
            : uiHandleID(arHandleID), hItemOwner(ahItemOwner), usListIndex(auiListIndex), usRefCount(1) {
            BSASSERT(119, auiListIndex <= 0xffff, "BGSInventoryInterface::Agent constructor encountered invalid data in its constructor.");
        }
        bool operator==(const unsigned int &) const;
        unsigned int uiHandleID;  // 0x0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hItemOwner;  // 0x4
        unsigned short usListIndex;  // 0x8
        unsigned short usRefCount;  // 0xa
    };
    struct EquippedItemData {
        EquippedItemData() : Obj(0, 0), uiStackCount(0), Slots(0), bEquipStateLocked(false), bShouldEquip(false) {}
        BGSObjectInstance Obj;  // 0x0
        unsigned int uiStackCount;  // 0x10
        BGSInventoryEquipSlots Slots;  // 0x14
        bool bEquipStateLocked;  // 0x18
        bool bShouldEquip;  // 0x19
    };
    BGSInventoryInterface() {}
    const BGSInventoryItem * RequestInventoryItem(const unsigned int & arHandleID) const;
    static bool IsValidHandle(const unsigned int & arHandleID);
    TESBoundObject * GetObjectA(const unsigned int & arHandleID) const;
    const TBO_InstanceData * GetInstanceData(const unsigned int & arHandleID, unsigned int auiStackID) const;
    const char * GetDisplayFullName(const unsigned int & arHandleID, unsigned int auiStackID) const;
    int GetItemCount(const unsigned int & arHandleID) const;
    bool GetItemHasExtra(const unsigned int & arHandleID, unsigned int auiStackID, EXTRA_DATA_TYPE aeExtra) const;
    const ExtraDataList * GetFirstExtra(const unsigned int & arHandleID) const;
    bool IsItemQuestObject(const unsigned int & arHandleID, unsigned int auiStackID) const;
    TESForm * GetItemOwnership(const unsigned int & arHandleID) const;
    unsigned int GetStealValue(const unsigned int & arHandleID, unsigned int auiStackID, TESObjectREFR * apContainerRef, int aiAmountToTake, bool abDefaultStolen) const;
    char GetQuickkeyIndex(const unsigned int & arHandleID, unsigned int auiStackID);
    bool IsFavorite(const unsigned int & arHandleID, unsigned int auiStackID);
    unsigned int FindFeaturedItemStack(const unsigned int & arHandleID);
    void SetPlayerHasTakenStack(const unsigned int & arHandleID, unsigned int aStackID);
    unsigned int FindStackPlayerHasNotTaken(const unsigned int & arHandleID, unsigned int & arStackCount);
    void GetEquippedItemData(const unsigned int & arHandleID, unsigned int auiStackID, BGSInventoryInterface::EquippedItemData & arData);
    void EquipItem(const unsigned int & arHandleID, unsigned int auiNumber, const ExtraDataList * apExtra, bool abEquip, const BGSEquipSlot * apEquipSlot, bool abForceEquip);
    void RemoveItemExtra(const unsigned int & arHandleID, EXTRA_DATA_TYPE aeExtraType, unsigned int apExtra);
    void RemoveItemExtra(const unsigned int & arHandleID, EXTRA_DATA_TYPE aeExtraType, const ExtraDataList * apExtra);
    void ModItemCount(const unsigned int & arHandleID, int aiDelta, unsigned int auiStackID);
    void SetQuickkeyIndex(const unsigned int & arHandleID, unsigned int auiStackID, char acSetting);
    void ToggleFavorite(const unsigned int & arHandleID, unsigned int auiStackID);
    bool ForceMergeStacks(const unsigned int & arHandleID);
    int operator()(const unsigned int & arTargetID, const BGSInventoryInterface::Agent & arCompareObj) const {
        if (arTargetID < arCompareObj.uiHandleID)
            return -1;
        return arTargetID > arCompareObj.uiHandleID ? 1 : 0;
    }
    void RemoveAllAgents(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);
    void HandleItemRemoval(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner, unsigned int auiRemovedIndex, unsigned int auiMaxIndex);
protected:
    static BGSInventoryItem *MakeWritable(const BGSInventoryItem *apReadOnlyItem) { return const_cast<BGSInventoryItem *>(apReadOnlyItem); }
    void IncRefCount(const unsigned int & arHandleID);
    void DecRefCount(const unsigned int & arHandleID);
private:
    BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator> AgentArray;  // 0xb8
};
