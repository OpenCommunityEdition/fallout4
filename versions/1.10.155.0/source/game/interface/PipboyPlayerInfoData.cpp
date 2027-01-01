#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyplayerinfodata.h"
#include "game/interface/pipboythrottlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BSPointerHandle<Actor> hPlayer;
extern NiPointer<PlayerCharacter> pPlayer;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyThrottleManager &arThrottleManager,
    PipboyObject &arPlayerInfoObject) : PipboyDataGroup(arThrottleManager, arPlayerInfoObject), rPlayerInfoObject(arPlayerInfoObject) {
}

void PipboyPlayerInfoData::DoClearData() {
    rPlayerInfoObject.Clear();
}

const PipboyObject &PipboyPlayerInfoData::QDataObject() const {
    return rPlayerInfoObject;
}

BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const BGSInventoryItemEvent::Event &arEvent,
    BSTEventSource<BGSInventoryItemEvent::Event> *) {
    if (arEvent.hOwner == hPlayer) {
        const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(arEvent.hItem);
        if (pitem) {
            if (TESContainer::IsGold(pitem->QObject())) {
                UpdateGoldData();
            } else {
                unsigned char type = pitem->QObject()->GetFormTypeAsChar();
                if (type == 43) {
                    FillWeaponData();
                } else if (type == 29)
                    FillArmorData();
            }
        }
        UpdateCarryWeightData();
    }
    return Continue;
}

BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const ActorEquipManagerEvent::Event &arEvent,
                                                        BSTEventSource<ActorEquipManagerEvent::Event> *apTEventSource) {
    if (arEvent.pActorAffected == pPlayer) {
        if (arEvent.pItemAffected.QObject()->GetFormTypeAsChar() == 43)
            FillWeaponData();
        else if (arEvent.pItemAffected.QObject()->GetFormTypeAsChar() == 29) {
            FillArmorData();
            UpdateCarryWeightData();
        }
    }
    return Continue;
}

BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent &arPerkEntryUpdatedEvent,
                                                        BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> *apTEventSource) {
    if (arPerkEntryUpdatedEvent.hOwner == hPlayer) {
        LockDataGroup();
        UpdateCarryWeightData();
        FillArmorData();
        FillWeaponData();
        UnlockDataGroup();
    }
    return Continue;
}

BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PlayerDifficultySettingChanged::Event &arEvent,
                                                        BSTEventSource<PlayerDifficultySettingChanged::Event> *apTEventSource) {
    LockDataGroup();
    UpdateCarryWeightData();
    UnlockDataGroup();
    return Continue;
}

void PipboyPlayerInfoData::UpdateArmorData() {
    FillArmorData();
}

void PipboyPlayerInfoData::UpdateWeaponData() {
    FillWeaponData();
}

BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PlayerUpdateEvent &arPlayerUpdateEvent,
                                                        BSTEventSource<PlayerUpdateEvent> *apTEventSource) {
    LockDataGroup();
    UpdateHPGain();
    UnlockDataGroup();
    return Continue;
}

BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PlayerCharacterQuestEvent::Event &arEvent,
                                                        BSTEventSource<PlayerCharacterQuestEvent::Event> *apTEventSource) {
    LockDataGroup();
    UpdateCarryWeightData();
    UnlockDataGroup();
    return Continue;
}
