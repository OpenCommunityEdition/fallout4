#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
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
#include "shared/misc/bgsinventorylist.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BSPointerHandle<Actor> hPlayer;
extern NiPointer<PlayerCharacter> pPlayer;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;

const BSFixedString PipboyPlayerInfoData::CurrentHealthKeySC("CurrHP");
const BSFixedString PipboyPlayerInfoData::MaxHealthKeySC("MaxHP");
const BSFixedString PipboyPlayerInfoData::InventoryEncumbranceKeySC("CurrWeight");
const BSFixedString PipboyPlayerInfoData::MaxInventoryEncumbranceKeySC("MaxWeight");
const BSFixedString PipboyPlayerInfoData::GoldKeySC("Caps");
const BSFixedString PipboyPlayerInfoData::PerkPointsKeySC("PerkPoints");
const BSFixedString PipboyPlayerInfoData::ActionPointKeySC("CurrAP");
const BSFixedString PipboyPlayerInfoData::MaxActionPointKeySC("MaxAP");
const BSFixedString PipboyPlayerInfoData::LevelKeySC("XPLevel");
const BSFixedString PipboyPlayerInfoData::ExperiencePercentKeySC("XPProgressPct");
const BSFixedString PipboyPlayerInfoData::PlayerNameKeySC("PlayerName");
const BSFixedString PipboyPlayerInfoData::DateMonthKeySC("DateMonth");
const BSFixedString PipboyPlayerInfoData::DateDayKeySC("DateDay");
const BSFixedString PipboyPlayerInfoData::DateYearKeySC("DateYear");
const BSFixedString PipboyPlayerInfoData::TimeHourKeySC("TimeHour");
const BSFixedString PipboyPlayerInfoData::TotalDamageKeySC("TotalDamages");
const BSFixedString PipboyPlayerInfoData::TotalResistKeySC("TotalResists");
const BSFixedString PipboyPlayerInfoData::SlotResistKeySC("SlotResists");
const BSFixedString PipboyPlayerInfoData::TypeKeySC("type");
const BSFixedString PipboyPlayerInfoData::ValueKeySC("value");
const BSFixedString PipboyPlayerInfoData::CurrentHPGainKeySC("CurrentHPGain");

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyThrottleManager &arThrottleManager,
    PipboyObject &arPlayerInfoObject) : PipboyDataGroup(arThrottleManager, arPlayerInfoObject), rPlayerInfoObject(arPlayerInfoObject) {
}

void PipboyPlayerInfoData::DoClearData() {
    rPlayerInfoObject.Clear();
}

const PipboyObject &PipboyPlayerInfoData::QDataObject() const {
    return rPlayerInfoObject;
}

BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const BGSInventoryListEvent::Event &arEvent,
                                                        BSTEventSource<BGSInventoryListEvent::Event> *apTEventSource) {
    if (arEvent.hOwner == hPlayer) {
        if (static_cast<unsigned short>(arEvent.ChangeType) >= 3) {
            if (arEvent.ChangeType == BGSInventoryListEvent::RemoveItem) {
                UpdateCarryWeightData();
                if (TESContainer::IsGold(arEvent.pObjAffected))
                    UpdateGoldData();
                else if (arEvent.pObjAffected->GetFormTypeAsChar() == 43)
                    FillWeaponData();
                else if (arEvent.pObjAffected->GetFormTypeAsChar() == 29)
                    FillArmorData();
            } else if (arEvent.ChangeType == BGSInventoryListEvent::UpdateWeight)
                UpdateCarryWeightData();
        } else {
            if (TESContainer::IsGold(arEvent.pObjAffected))
                UpdateGoldData();
            UpdateCarryWeightData();
        }
    } else if (pPlayer->QWeaponAmmoRef() && arEvent.hOwner == pPlayer->QWeaponAmmoRef()->GetHandle() &&
        arEvent.ChangeType == BGSInventoryListEvent::RemoveItem)
        UpdateCarryWeightData();
    return Continue;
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
