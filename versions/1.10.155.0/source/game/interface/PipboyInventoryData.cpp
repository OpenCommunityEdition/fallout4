#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboyinventorydata.local.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboythrottlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace PowerArmor { BGSKeyword *GetFrameKeyword(); }
extern BSPointerHandle<Actor> hPlayer;
namespace InventoryUserUIUtils { bool IsValidItem(const BGSInventoryItem &arItem, const BGSInventoryItem::Stack *apStack); }
extern BGSDefaultObject VaultSuit_DO;
namespace { extern ItemEntrySorter ItemSorter_G; }
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;
extern BGSDefaultObject HC_ActorValueCausesAlchemyItemRepopulateList;

SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
const BSFixedString PipboyInventoryData::TextKeySC("text");
const BSFixedString PipboyInventoryData::FormIDKeySC("formID");
const BSFixedString PipboyInventoryData::CountKeySC("count");
const BSFixedString PipboyInventoryData::EquipStateKeySC("equipState");
const BSFixedString PipboyInventoryData::FavoriteKeySC("favorite");
const BSFixedString PipboyInventoryData::TaggedForSearchKeySC("taggedForSearch");
const BSFixedString PipboyInventoryData::CanFavoriteKeySC("canFavorite");
const BSFixedString PipboyInventoryData::ComponentFormIDKeySC("componentFormID");
const BSFixedString PipboyInventoryData::HandleIDKeySC("HandleID");
const BSFixedString PipboyInventoryData::StackIDKeySC("StackID");
const BSFixedString PipboyInventoryData::ItemCardInfoKeySC("itemCardInfoList");
const BSFixedString PipboyInventoryData::DifferenceKeySC("difference");
const BSFixedString PipboyInventoryData::DiffRatingKeySC("diffRating");
const BSFixedString PipboyInventoryData::DurationKeySC("duration");
const BSFixedString PipboyInventoryData::ValueKeySC("value");
const BSFixedString PipboyInventoryData::PrecisionKeySC("precision");
const BSFixedString PipboyInventoryData::HPGainKeySC("CurrentHPGain");
const BSFixedString PipboyInventoryData::DamageTypeKeySC("damageType");
const BSFixedString PipboyInventoryData::FilterFlagKeySC("filterFlag");
const BSFixedString PipboyInventoryData::ComponentsKeySC("components");
const BSFixedString PipboyInventoryData::ComponentOwnersKeySC("componentOwners");
const BSFixedStringCS PipboyInventoryData::ItemCardWeightKeySC("$wt");
const BSFixedStringCS PipboyInventoryData::ItemCardValueKeySC("$val");
const BSFixedStringCS PipboyInventoryData::ItemCardAccuracyKeySC("$acc");
const BSFixedStringCS PipboyInventoryData::ItemCardRangeKeySC("$rng");
const BSFixedStringCS PipboyInventoryData::ItemCardAttackSpeedKeySC("$speed");
const BSFixedStringCS PipboyInventoryData::ItemCardRoFKeySC("$ROF");
const BSFixedStringCS PipboyInventoryData::ItemCardDamageKeySC("$dmg");
const BSFixedStringCS PipboyInventoryData::ItemCardRatioFormatSC("%u/%u");
const BSFixedStringCS PipboyInventoryData::ItemCardHealthKeySC("$health");
const BSFixedStringCS PipboyInventoryData::ItemCardHPKeySC("$HP");
const BSFixedStringCS PipboyInventoryData::ItemCardDefenseRatingKeySC("$dr");
const BSFixedStringCS PipboyInventoryData::ItemCardChargeKeySC("$charge");
const BSFixedString PipboyInventoryData::PaperdollKeySC("PaperdollSection");
const BSFixedString PipboyInventoryData::UnderwearTypeKeySC("UnderwearType");
const BSFixedString PipboyInventoryData::InventoryComponentsKeySC("InvComponents");
const BSFixedString PipboyInventoryData::HolotapeKeySC("HolotapePlaying");
const BSFixedString PipboyInventoryData::ValueTypeKeySC("ValueType");
const BSFixedString PipboyInventoryData::SortedIDSKeySC("sortedIDS");
const BSFixedString PipboyInventoryData::ShowAsPercentKeySC("showAsPercent");
const BSFixedString PipboyInventoryData::ScaleWithDurationKeySC("scaleWithDuration");
const BSFixedString PipboyInventoryData::FavoriteIconTypeKeySC("favIconType");
const BSFixedString PipboyInventoryData::IsLegendaryKeySC("isLegendary");
const BSFixedString PipboyInventoryData::IsPowerArmorItemKeySC("isPowerArmorItem");
const BSFixedString PipboyInventoryData::ShowAsDescriptionKeySC("showAsDescription");
const BSFixedString PipboyInventoryData::VersionKeySC("version");
const BSFixedString PipboyInventoryData::StimpakIDKeySC("stimpakObjectID");
const BSFixedString PipboyInventoryData::RadawayIDKeySC("radawayObjectID");
const BSFixedString PipboyInventoryData::StimpakIDIsValidKeySC("stimpakObjectIDIsValid");
const BSFixedString PipboyInventoryData::RadawayIDIsValidKeySC("radawayObjectIDIsValid");
const BSFixedString PipboyInventoryData::SortModeKeySC("sortMode");

namespace PipboyInventoryUtils {

bool MatchesSlot(const TESObjectARMO *apArmor, unsigned int aSlot) {
    unsigned int uifilledSlots = apArmor ? const_cast<TESObjectARMO *>(apArmor)->GetFilledSlots() : 0;
    bool bmatch = false;
    if (aSlot < 9) {
        switch (aSlot) {
        case 0:
            if (!(uifilledSlots & 0x7C0)) {
                if (!apArmor || !apArmor->HasKeyword(PowerArmor::GetFrameKeyword(), 0))
                    return false;
            }
            return true;
        case 1:
            bmatch = uifilledSlots & 0x4000 ? true : false;
            break;
        case 2:
            bmatch = uifilledSlots & 0x8000 ? true : false;
            break;
        case 3:
            bmatch = uifilledSlots & 0x1000 ? true : false;
            break;
        case 4:
            bmatch = uifilledSlots & 0x2000 ? true : false;
            break;
        case 5:
            bmatch = uifilledSlots & 0x800 ? true : false;
            break;
        case 6:
            bmatch = uifilledSlots & 0x10001 ? true : false;
            break;
        case 7:
            bmatch = uifilledSlots & 0x20000 ? true : false;
            break;
        case 8:
            bmatch = (uifilledSlots & 0xC0000) == 0xC0000;
            break;
        default:
            bmatch = false;
            break;
        }
    }
    return bmatch;
}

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

PipboyInventoryData::PipboyInventoryData(PipboyThrottleManager &arThrottleManager, PipboyObject &arInventoryObject) :
                                         PipboyDataGroup(arThrottleManager, arInventoryObject), rInventoryObject(arInventoryObject) {}

void PipboyInventoryData::DoClearData() {
    ClearAllItems();
    rInventoryObject.Clear();
}

void PipboyInventoryData::PopulateComparisonInfoForItem(ENUM_FORM_ID aItemTypeID, PipboyObject *apItemObj) {
    BSScrapArray<StackEntry *> comparisonItems;
    GetComparisonItems(aItemTypeID, comparisonItems);
    PopulateComparisonInfo(aItemTypeID, apItemObj, comparisonItems);
}

void PipboyInventoryData::GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<StackEntry *> &aComparisonItems) {
    aComparisonItems.Clear(true);
    pPlayer->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        if (arItem.QObject()->GetFormType() == aItemTypeID && arItem.IsEquipped(false)) {
            const BGSInventoryItem::Stack *pstack = arItem.GetStackAt(arItem.GetEquippedStackID());
            StackEntry *pstackEntry = GetMergeableStackEntry(&arItem, pstack);
            if (pstackEntry)
                aComparisonItems.Add(pstackEntry);
        }
        return BSContainer::Continue;
    });
}

namespace {

int ItemEntrySorter::BaseObjSorter(const BGSInventoryItem *apItem1, const BGSInventoryItem *apItem2) const {
    int retVal = 0;
    if (apItem1->QObject()->GetFormID() < apItem2->QObject()->GetFormID())
        retVal = -1;
    else if (apItem1->QObject()->GetFormID() > apItem2->QObject()->GetFormID())
        retVal = 1;
    return retVal;
}

}  // namespace

PipboyInventoryData::SORT_ON_FIELD PipboyInventoryData::QCurrentSort() const {
    return ItemSorter_G.CurrentSort;
}

namespace PipboyInventoryUtils {

int GetFilterFlag(const BGSInventoryItem *apInventoryItem, const BGSInventoryItem::Stack *apStack) {
    int ifilterFlag;
    TESBoundObject *pobj = apInventoryItem->QObject();
    switch (pobj->GetFormType()) {
    case WEAP_ID:
        ifilterFlag = 2;
        break;
    case AMMO_ID:
        ifilterFlag = 4096;
        break;
    case ARMO_ID:
        ifilterFlag = 4;
        break;
    case INGR_ID:
    case ALCH_ID:
        ifilterFlag = 8;
        break;
    case NOTE_ID:
        ifilterFlag = 8704;
        break;
    case MISC_ID: {
        TESForm *misc;
        if (pobj->GetFormType() == MISC_ID)
            misc = pobj;
        else
            misc = 0;
        if (misc->IsLooseMod()) {
            ifilterFlag = 2048;
        } else if ((!apStack || !apStack->QExtra().HasQuestObjectAlias()) && (static_cast<TESObjectMISC *>(misc)->QComponentData()
            && static_cast<TESObjectMISC *>(misc)->QComponentData()->QSize()))
            ifilterFlag = 1024;
        else
            ifilterFlag = 512;
        break;
    }
    case BOOK_ID:
        ifilterFlag = 640;
        break;
    default:
        ifilterFlag = 512;
        break;
    }
    if (apStack && apStack->QExtra().GetQuickkeyIndex() != -2)
        ifilterFlag |= 1;
    return ifilterFlag;
}

}  // namespace PipboyInventoryUtils

SettingT<GameSettingCollection> fItemCompare_Worse3Ratio("fItemCompare_Worse3Ratio", 0.6f);
SettingT<GameSettingCollection> fItemCompare_Worse2Ratio("fItemCompare_Worse2Ratio", 0.8f);
SettingT<GameSettingCollection> fItemCompare_Worse1Ratio("fItemCompare_Worse1Ratio", 1.0f);
SettingT<GameSettingCollection> fItemCompare_Better3Ratio("fItemCompare_Better3Ratio", 1.4f);
SettingT<GameSettingCollection> fItemCompare_Better2Ratio("fItemCompare_Better2Ratio", 1.2f);
SettingT<GameSettingCollection> fItemCompare_Better1Ratio("fItemCompare_Better1Ratio", 1.0f);

BSEventNotifyControl PipboyInventoryData::ProcessEvent(const BGSInventoryListEvent::Event &arEvent,
    BSTEventSource<BGSInventoryListEvent::Event> *) {
    if (arEvent.hOwner == hPlayer) {
        PipboyInventoryData *data = this;
        data->LockDataGroup();
        if (arEvent.ChangeType == BGSInventoryListEvent::Clear) {
            data->ClearAllItems();
            data->IncrementVersion();
        } else if (arEvent.pObjAffected) {
            const BGSInventoryItem *pinventoryItem = pPlayer->GetInventoryItem(arEvent.pObjAffected);
            const BGSInventoryItem::Stack *pstack = const_cast<BGSInventoryItem *>(pinventoryItem)->GetStackAt(arEvent.uiStackId);
            BGSInventoryListEvent::Type type = arEvent.ChangeType;
            if (type == BGSInventoryListEvent::RemoveItem || (pstack && !pstack->IsTemporary())) {
                if (type == BGSInventoryListEvent::AddNewItem) {
                    if (InventoryUserUIUtils::IsValidItem(*pinventoryItem, pstack))
                        data->RepopulateItem(pinventoryItem);
                } else if (type == BGSInventoryListEvent::ChangedStack) {
                    data->RepopulateItem(pinventoryItem);
                } else if (!type) {
                    data->RepopulateItem(pinventoryItem);
                } else if (type == BGSInventoryListEvent::RemoveItem)
                    data->RemoveItem(pinventoryItem);
            }
        }
        data->UnlockDataGroup();
    }
    return Continue;
}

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

bool HC_ActorValueCausesAlchemyItemRepopulate(const ActorValueInfo &rActorValue) {
    bool triggerRepopulate = false;
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL) {
        const BGSListForm *pformlist = static_cast<const BGSListForm *>(HC_ActorValueCausesAlchemyItemRepopulateList.QForm());
        if (pformlist) {
            pformlist->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
                ActorValueInfo *pinfo = GetFormAsTypeChecked<ActorValueInfo>(apForm);
                if (pinfo && pinfo == &rActorValue)
                    triggerRepopulate = true;
                return triggerRepopulate ? BSContainer::Stop : BSContainer::Continue;
            });
        }
    }
    return triggerRepopulate;
}

void PipboyInventoryData::RepopulateItemCards(bool aForceUpdate) {
    if (QueuedRepopulateCategories.QSize() > 0 && aForceUpdate) {
        LockDataGroup();
        QueuedRepopulateCategories.ForEach([&](ENUM_FORM_ID aItemType) -> BSContainer::ForEachResult {
            RepopulateItemCardOnSection(aItemType);
            return BSContainer::Continue;
        });
        QueuedRepopulateCategories.Clear();
        UnlockDataGroup();
    }
}
