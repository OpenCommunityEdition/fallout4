#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboyinventorydata.local.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobject.h"

extern BGSDefaultObject VaultSuit_DO;
namespace { extern ItemEntrySorter ItemSorter_G; }
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;

SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);

namespace PipboyInventoryUtils {

bool IsUnderwear(const TESBoundObject *apObj) {
    return apObj && apObj->GetFormTypeAsChar() == 29 && (apObj->GetFilledSlots() & 0x7C0) != 0;
}

bool IsVaultSuit(const TESBoundObject *apObj) {
    const BGSKeywordForm *pFormAsKeywordFormConst = BGSKeywordForm::GetFormAsKeywordFormConst(apObj);
    if (pFormAsKeywordFormConst)
        return pFormAsKeywordFormConst->HasKeyword(static_cast<const BGSKeyword *>(VaultSuit_DO.QForm()), 0);
    return false;
}

}  // namespace PipboyInventoryUtils

PipboyInventoryData::SORT_ON_FIELD PipboyInventoryData::QCurrentSort() const {
    return ItemSorter_G.CurrentSort;
}

SettingT<GameSettingCollection> fItemCompare_Worse3Ratio("fItemCompare_Worse3Ratio", 0.6f);
SettingT<GameSettingCollection> fItemCompare_Worse2Ratio("fItemCompare_Worse2Ratio", 0.8f);
SettingT<GameSettingCollection> fItemCompare_Worse1Ratio("fItemCompare_Worse1Ratio", 1.0f);
SettingT<GameSettingCollection> fItemCompare_Better3Ratio("fItemCompare_Better3Ratio", 1.4f);
SettingT<GameSettingCollection> fItemCompare_Better2Ratio("fItemCompare_Better2Ratio", 1.2f);
SettingT<GameSettingCollection> fItemCompare_Better1Ratio("fItemCompare_Better1Ratio", 1.0f);

BSEventNotifyControl PipboyInventoryData::ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent &arPerkEntryUpdatedEvent,
                                                       BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> *apTEventSource) {
    if (arPerkEntryUpdatedEvent.hOwner == hPlayer && arPerkEntryUpdatedEvent.pPerkEntry &&
        arPerkEntryUpdatedEvent.pPerkEntry->GetType() != PERK_ENTRY_TYPE_ABILITY) {
        QueueItemCardRepopulate(WEAP_ID);
        QueueItemCardRepopulate(ARMO_ID);
        QueueItemCardRepopulate(ALCH_ID);
    }
    return Continue;
}

BSEventNotifyControl PipboyInventoryData::ProcessEvent(const PlayerDifficultySettingChanged::Event &arEvent,
                                                       BSTEventSource<PlayerDifficultySettingChanged::Event> *apTEventSource) {
    QueueItemCardRepopulate(WEAP_ID);
    QueueItemCardRepopulate(ARMO_ID);
    QueueItemCardRepopulate(ALCH_ID);
    QueueItemCardRepopulate(AMMO_ID);
    return Continue;
}

BSEventNotifyControl PipboyInventoryData::ProcessEvent(const PerkValueEvents::PerkValueChangedEvent &arPerkValueChangedEvent,
                                                       BSTEventSource<PerkValueEvents::PerkValueChangedEvent> *apTEventSource) {
    if (arPerkValueChangedEvent.hOwner == hPlayer) {
        QueueItemCardRepopulate(WEAP_ID);
        QueueItemCardRepopulate(ARMO_ID);
        QueueItemCardRepopulate(ALCH_ID);
    }
    return Continue;
}

BSEventNotifyControl PipboyInventoryData::ProcessEvent(const InventoryInterface::FavoriteChangedEvent &arFavoriteChangedEvent,
                                                       BSTEventSource<InventoryInterface::FavoriteChangedEvent> *apTEventSource) {
    LockDataGroup();
    RepopulateItem(arFavoriteChangedEvent.pItemAffected);
    UnlockDataGroup();
    return Continue;
}
