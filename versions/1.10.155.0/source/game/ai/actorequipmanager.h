#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "game/gameenums.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicsystemdefs.h"

class Actor;
class ActorEquipManager;
class BGSEquipSlot;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class EquippedItem;
class SpellItem;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
struct ObjectEquipParams;
template <class T> class BGSObjectInstanceT;
template <class T> class BSScrapArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace ActorEquipManagerEvent { struct Event; }
namespace InventoryInterface { class Handle; }

namespace ActorEquipManagerEvent {

struct Event {
private:
    Event(const ActorEquipManagerEvent::Event &);
public:
    Event(ActorEquipManagerEvent::Type aChangeType, Actor * apActorAffected, const BGSObjectInstance & apItem, unsigned int auiStackID) :
        ChangeType(aChangeType),
        pItemAffected(apItem),
        pActorAffected(apActorAffected),
        uiStackID(auiStackID) {
    }
private:
    ActorEquipManagerEvent::Event & operator=(const ActorEquipManagerEvent::Event &);
public:
    ActorEquipManagerEvent::Type ChangeType;  // 0x0
    const BGSObjectInstance & pItemAffected;  // 0x8
    Actor * pActorAffected;  // 0x10
    unsigned int uiStackID;  // 0x18
};

}  // namespace ActorEquipManagerEvent

struct ObjectEquipParams {
    ObjectEquipParams(unsigned int auiStackID, unsigned int auiNumber, const BGSEquipSlot * apEquipSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked) :
        uiStackID(auiStackID),
        uiNumber(auiNumber),
        pEquipSlot(apEquipSlot),
        pSlotBeingReplaced(0),
        bQueueEquip(abQueueEquip),
        bForceEquip(abForceEquip),
        bPlayEquipSounds(abPlaySounds),
        bApplyNow(abApplyNow),
        bLocked(abLocked),
        bExtraWasDeleted(false) {
    }
    template <class T> const TBO_InstanceData *GetInstanceData(T aEquipItem) { return aEquipItem.QInstanceData(); }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer *);
    unsigned int uiStackID;  // 0x0
    unsigned int uiNumber;  // 0x4
    const BGSEquipSlot * pEquipSlot;  // 0x8
    const BGSEquipSlot * pSlotBeingReplaced;  // 0x10
    bool bQueueEquip;  // 0x18
    bool bForceEquip;  // 0x19
    bool bPlayEquipSounds;  // 0x1a
    bool bApplyNow;  // 0x1b
    bool bLocked;  // 0x1c
    bool bExtraWasDeleted;  // 0x1d
};

class ActorEquipManager : public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<ActorEquipManagerEvent::Event> {
public:
    enum CanEquipResult {
        SUCCESS,
        INVALID_ITEM,
        NO_MOD_EQUIP,
        PA_WHILE_NOT_IN_PA,
        NON_PA_WHILE_IN_PA,
        EQUIP_STATE_LOCKED,
        ITEM_BROKEN,
        NO_EQUIP_KEYWORD,
    };
    bool EquipObject(Actor * apActor, const BGSObjectInstance & arObject, unsigned int auiStackID, unsigned int auiNumber, const BGSEquipSlot * apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
    bool EquipSpell(Actor * apActor, SpellItem * apSpell, MagicSystem::CastingSource apSlot);
    bool EquipSpell(Actor * apActor, SpellItem * apSpell, const BGSEquipSlot * apSlot);
    void UnequipAll(Actor *);
    bool UnequipObject(Actor * apActor, const BGSObjectInstance & arObject, unsigned int auiNumber, const BGSEquipSlot * apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot * apSlotBeingReplaced);
    void UnequipSpell(Actor * apActor, SpellItem * apSpell, MagicSystem::CastingSource apSlot);
    void UnequipSpell(Actor * apActor, SpellItem * apSpell, const BGSEquipSlot * apSlot);
    bool UnequipSlot(Actor * apActor, const BGSEquipSlot * apSlot, bool abQueueEquip, bool abForceEquip);
    void UnequipItem(Actor * apActor, const EquippedItem & arEquippedItem, bool abQueueEquip);
    void UnequipItems(Actor * apActor, const BSScrapArray<EquippedItem> & arEquippedItemArray, bool abQueueEquip);
    void UnequipFormType(Actor & arActor, ENUM_FORM_ID aeFormType, bool abMultiple);
    bool ToggleEquipItem(Actor * apActor, const InventoryInterface::Handle & arhItem, unsigned int auiStackID, const BGSEquipSlot * apSlot, bool abAllowUnequip, bool abForceEquip);
    void ToggleEquipSpell(Actor * apActor, SpellItem * apSpell, const BGSEquipSlot * apSlot);
    bool IsSlotCurrentlyBeingReplaced(TESForm * apForm, const TBO_InstanceData * apData) const;
    ActorEquipManager::CanEquipResult CanEquip(Actor & arActor, const InventoryInterface::Handle & arhItem, unsigned int auiStackID);
protected:
    const BGSEquipSlot * GetDesiredEquipSlot(Actor * apEquipper, const BGSObjectInstance & arItem);
    const BGSEquipSlot * GetDesiredUnequipSlot(Actor * apEquipper, const BGSObjectInstance & arItem);
    bool UseObject(Actor *, const BGSObjectInstanceT<TESBoundObject> &, ObjectEquipParams &);
    void RestoreLastOneHandItem(Actor * apEquipper, const BGSObjectInstance & arLastHandItem, const BGSEquipSlot * apSlot);
};
