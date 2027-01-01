#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscraphashmap.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/ai/powerarmor.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/powerarmormodmenu.h"
#include "game/interface/menus/powerarmormodmenu.local.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
namespace { extern const char *pRepairConfirmButtonLabelC; }
extern BGSDefaultObject ExamineMenuCraftingLoopSound_DO;
extern SettingT<GameSettingCollection> sCantEquipBrokenItem;
extern SettingT<GameSettingCollection> sNoNeedToRepairMessage;
namespace BGSTypedFormValuePair { void Clear(BSTArray<BSTTuple<TESForm *, SharedVal> > *&arpPairs); }
namespace InventoryUserUIUtils { bool IsValidItem(const BGSInventoryItem &arItem, unsigned int auiStackID); }
namespace SendHUDMessage { void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning); }
namespace UIUtils {
void PlayMenuSound(const BGSSoundDescriptorForm *apSoundForm, bool abOverrideToUIOutputModel);
}
namespace UIUtils {
void SetText(Scaleform::GFx::Value &arTextField, const char *apText, bool abHTML, bool abCapitalize);
}

namespace {

RepairFailureCallback::RepairFailureCallback(ExamineMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

void RepairFailureCallback::OnAccept() {}

}  // namespace

PowerArmorModMenu::~PowerArmorModMenu() {
    QWorkbenchRef()->RemoveTemporaryInventoryItems();
    TaskQueueInterface::GetInstance()->QueueSyncPowerArmorFurnitureVisuals(QWorkbenchRef(), false, nullptr, false, false);
    pPlayer->RemoveTemporaryInventoryItems();
}

void PowerArmorModMenu::BuildCanceled() {
    bRepairing = false;
}

void PowerArmorModMenu::BuildConfirmed(bool) {
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    if (pitem) {
        bool ownerIsWorkbench = false;
        const BGSInventoryItem *pequippedItem = nullptr;
        if (pitem->GetStackAt(rcurrEntry.QStackID(0))->IsTemporary()) {
            ownerIsWorkbench = true;
            QWorkbenchRef()->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                if (arItem.QObject() == pitem->QObject())
                    pequippedItem = &arItem;
                return pequippedItem ? BSContainer::Stop : BSContainer::Continue;
            });
        }

        if (bRepairing) {
            BGSInventoryItem::CheckStackIDFunctor findStackFunctor(rcurrEntry.QStackID(0));
            BGSInventoryItem::SetHealthFunctor setHealthFunctor(1.0f);
            pPlayer->FindAndWriteStackDataForInventoryItem(pitem->QObject(), findStackFunctor, setHealthFunctor,
                                                           BGSInventoryList::StandardObjectCompareCallbackFn, false);
            if (pequippedItem) {
                BGSInventoryItem::CheckStackIDFunctor findEquippedStackFunctor(0);
                QWorkbenchRef()->FindAndWriteStackDataForInventoryItem(pitem->QObject(), findEquippedStackFunctor, setHealthFunctor,
                                                                       BGSInventoryList::StandardObjectCompareCallbackFn, false);
            }
            ConsumeSelectedItems(true, static_cast<BGSSoundDescriptorForm *>(ExamineMenuCraftingLoopSound_DO.QForm()));
            UpdateOptimizedAutoBuildInv();
            UpdateItemList(GetSelectedIndex());
            ItemList.Invoke("RefreshList", nullptr);
            CreateModdedInventoryItem();
            UpdateItemCard(false);
            bRepairing = false;
            RepairData.pRecipe = nullptr;
            MenuObj.Invoke("UpdateButtons", nullptr);
        } else {
            ExamineMenu::BuildConfirmed(ownerIsWorkbench);
        }
    }
}

void PowerArmorModMenu::CreateModdedInventoryItem() {
    ExamineMenu::CreateModdedInventoryItem();
    bQueuedPreviewedPieceAttach = true;
}

EQUIP_TYPE PowerArmorModMenu::GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry &arEntry) const {
    bool bequipped = false;
    arEntry.ForEachEntryStack([&bequipped](const BGSInventoryItem::Stack &arStack, unsigned int) -> BSContainer::ForEachResult {
        if (arStack.IsTemporary())
            bequipped = true;
        return bequipped ? BSContainer::Stop : BSContainer::Continue;
    });
    return bequipped ? ET_EQUIPPED : ET_NONE;
}

bool PowerArmorModMenu::GetCanRepairSelectedItem() {
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    return pitem && pitem->GetExtraDataAt(rcurrEntry.QStackID(0)) && pitem->GetExtraDataAt(rcurrEntry.QStackID(0))->IsDamaged()
        && CheckRequirements(RepairData, true);
}

bool PowerArmorModMenu::GetIsValidInventoryItem(const BGSInventoryItem &arItem, unsigned int auiStackID) const {
    bool isValid = InventoryUserUIUtils::IsValidItem(arItem, auiStackID);
    if (isValid) {
        TESObjectARMO *parmo = GetFormAsTypeChecked<TESObjectARMO>(arItem.QObject());
        isValid = parmo && parmo->HasKeyword(PowerArmor::GetArmorKeyword(), arItem.GetInstanceData(auiStackID));
    }
    return isValid;
}

const char *PowerArmorModMenu::GetMenuName() const {
    return InterfaceStrings::QPowerArmorModMenu().QString();
}

bool PowerArmorModMenu::GetWorkbenchHasInventory() const {
    return true;
}

void PowerArmorModMenu::HighlightWeaponPart() {
    BSScrapArray<BGSMod::Attachment::Mod *> possibleObjectModsA;
    TESBoundObject *pobj = GetModdedInventoryItem()->QObject();
    BGSMod::Template::Items *ptemplate = pobj->GetObjectTemplate();
    ptemplate->ForEachItem([&possibleObjectModsA](BGSMod::Template::Item *apItem) -> BSContainer::ForEachResult {
        apItem->ForEachUniqueAttachmentInHierarchy([&possibleObjectModsA](const BGSMod::Attachment::Instance &aInst) -> BSContainer::ForEachResult {
            AddUnique(possibleObjectModsA, aInst.pMod);
            return BSContainer::Continue;
        });
        return BSContainer::Continue;
    });

    NiAVObject *p3d = QWorkbenchRef()->Get3D();
    NiNode *pnode = p3d ? p3d->IsNode() : nullptr;
    if (pnode) {
        pnode->ForEachChild([&possibleObjectModsA](NiAVObject *ap3D) -> BSContainer::ForEachResult {
            if (ap3D && ap3D->IsGeometry() && !ap3D->GetAppCulled()) {
                const BSConnectPoint::ChildOrigin *powningFormIDExtra = BSConnectPoint::ChildOrigin::Find(ap3D);
                if (powningFormIDExtra && powningFormIDExtra->QID()) {
                    const BGSMod::Attachment::Mod *pskinSourceMod = BGSObjectInstanceExtra::GetModFromID(powningFormIDExtra->QID());
                    if (Find(possibleObjectModsA, pskinSourceMod) < 0xFFFFFFFF) {
                        BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(ap3D));
                        VatsEffectControl::AddTarget(sptarget);
                        VatsEffectControl::Enable(false, false);
                    }
                }
            }
            return BSContainer::Continue;
        });
    }
    QueueItemHighlight();
}

void PowerArmorModMenu::OnSwitchBaseItem() {
    BGSTypedFormValuePair::Clear(RepairData.pRequiredItems);
    RepairData.pRecipe = nullptr;
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    if (pitem) {
        TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
            BGSConstructibleObject *pobject = static_cast<BGSConstructibleObject *>(apForm);
            if (pobject->QCreatedItem() == pitem->QObject()) {
                RepairData.pRecipe = pobject;
                pobject->CalcRequiredItemListForTier(RepairData.pRequiredItems, 0);
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        });
    }
}

void PowerArmorModMenu::PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR> ahOwner, const InventoryUserUIInterfaceEntry &arEntry,
                                                 Scaleform::GFx::Value &arItemObj) {
    ExamineMenu::PopulateInventoryItemObj(ahOwner, arEntry, arItemObj);
    arItemObj.SetMember("equipState", static_cast<Scaleform::UInt32>(GetInventoryEntryEquipState(arEntry)));
}

void PowerArmorModMenu::PreDisplay() {
    if (bQueuedPreviewedPieceAttach) {
        VatsEffectControl::ClearTargets();
        VatsEffectControl::Disable(true);
        QWorkbenchRef()->RemoveTemporaryInventoryItems();
        if (ModdedInventoryItem.QObject())
            HighlightWeaponPart();
        TaskQueueInterface::GetInstance()->QueueSyncPowerArmorFurnitureVisuals(QWorkbenchRef(), true, &ModdedInventoryItem, false, false);
        bQueuedPreviewedPieceAttach = false;
    }
}

const WorkbenchMenuBase::ModChoiceData *PowerArmorModMenu::QCurrentModChoiceData() const {
    if (bRepairing)
        return &RepairData;
    return WorkbenchMenuBase::QCurrentModChoiceData();
}

void PowerArmorModMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    ExamineMenu::RegisterMenuComponents(arParams);
    AddTemporaryItemsToPlayer();
    UpdateItemList(0);
    Scaleform::GFx::Value allowEquip(true);
    MenuObj.SetMember("allowEquip", allowEquip);
    Scaleform::GFx::Value allowRepair(true);
    MenuObj.SetMember("allowRepair", allowRepair);
    Scaleform::GFx::Value allowRename(false);
    MenuObj.SetMember("allowRename", allowRename);
}

void PowerArmorModMenu::SetFilter() {
    Scaleform::GFx::Value filterer;
    ItemList.GetMember("filterer", &filterer);
    int ifilterFlag = GetInventoryFilterFlag();
    ifilterFlag = 4;  // only armor
    filterer.SetMember("itemFilter", static_cast<Scaleform::SInt32>(ifilterFlag));
}

void PowerArmorModMenu::ShowBuildFailureMessage() {
    if (bRepairing) {
        const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
        const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
        if (pitem) {
            if (!pitem->GetExtraDataAt(rcurrEntry.QStackID(0))->IsDamaged()) {
                SendHUDMessage::ShowHUDMessage(sNoNeedToRepairMessage.String(), nullptr, true, true);
            } else {
                ExamineConfirmMenu::InitDataRepairFailure *pinitData = new ExamineConfirmMenu::InitDataRepairFailure(*RepairData.pRequiredItems);
                auto lambda = [&](TESForm *apForm, unsigned int) -> BSContainer::ForEachResult {
                    if (apForm->IsBoundObject() && BSstrlen(TESFullName::GetFullName(apForm)) > 0) {
                        TESBoundObject *pingredient = static_cast<TESBoundObject *>(apForm);
                        if (!pinitData->AvailableComponents.QContainsKey(pingredient)) {
                            unsigned int totalAvailable = 0;
                            spSharedContainerRef->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                                unsigned int available = 0;
                                TESObjectMISC *pmisc = GetFormAsTypeChecked<TESObjectMISC>(arItem.QObject());
                                BGSComponent *psearchComponent = GetFormAsTypeChecked<BGSComponent>(pingredient);
                                if (pmisc && psearchComponent) {
                                    available = BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), psearchComponent);
                                    if (available) {
                                        unsigned int itemCount = 0;
                                        arItem.ForEachStack([&itemCount](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                                            itemCount += arStack.QCount();
                                            return BSContainer::Continue;
                                        });
                                        available *= itemCount;
                                    }
                                } else if (arItem.QObject() == pingredient) {
                                    arItem.ForEachStack([&available](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                                        available += arStack.QCount();
                                        return BSContainer::Continue;
                                    });
                                }
                                totalAvailable += available;
                                return BSContainer::Continue;
                            });
                            pinitData->AvailableComponents.SetAt(pingredient, totalAvailable);
                        }
                    }
                    return BSContainer::Continue;
                };
                BGSTypedFormValuePair::ForEachPair(lambda, RepairData.pRequiredItems);
                ShowConfirmMenu(pinitData, new RepairFailureCallback(this));
            }
            bRepairing = false;
        }
    } else {
        WorkbenchMenuBase::ShowBuildFailureMessage();
    }
}

void PowerArmorModMenu::ShowCurrent3D() {
    UIUtils::SetText(ItemNameTextField, GetModdedInventoryItem() ? GetModdedInventoryItem()->GetDisplayFullName(0) : "", true, true);
    BSString description;
    BGSInventoryItem *pmoddedInventoryItem = GetModdedInventoryItem();
    if (pmoddedInventoryItem) {
        BGSMod::Attachment::Mod *plegendaryMod = pmoddedInventoryItem->GetExtraDataAt(0)->GetLegendaryMod();
        if (plegendaryMod)
            plegendaryMod->GetDescription(description, nullptr);
        MenuObj.SetMember("legendaryItemDescription", description.QString());
    }
}

void PowerArmorModMenu::ToggleItemEquipped() {
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    if (GetInventoryEntryEquipState(rcurrEntry) == ET_EQUIPPED)
        UnequipSelectedItem();
    else
        EquipSelectedItem();
}

void PowerArmorModMenu::UpdateModChoiceList() {
    SlotObjects.Clear();
    FindWeaponMods(GetCurrentObj(), ModSlotList);
    ExamineMenu::UpdateModChoiceList();
}

// The player can choose the pieces on the frame, too.
void PowerArmorModMenu::AddTemporaryItemsToPlayer() {
    pPlayer->RemoveTemporaryInventoryItems();
    TESObjectREFR *parmorRef = QWorkbenchRef();
    if (parmorRef) {
        parmorRef->ForEachInventoryItem([](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QObject()->GetFormType() == ARMO_ID) {
                BGSInventoryItem newItem(arItem);
                pPlayer->AddTemporaryInventoryItem(newItem);
            }
            return BSContainer::Continue;
        });
    }
}

void PowerArmorModMenu::AttachPreviewedPiece() {
    bQueuedPreviewedPieceAttach = true;
}

void PowerArmorModMenu::RemovePreviewedPiece() {}

void PowerArmorModMenu::EquipSelectedItem() {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    if (pitem) {
        unsigned int equippableStack = 0xFFFFFFFF;
        rcurrEntry.ForEachEntryStack([&equippableStack](const BGSInventoryItem::Stack &arStack, unsigned int aStackIndex) -> BSContainer::ForEachResult {
            if (!arStack.QExtra().IsBroken())
                equippableStack = aStackIndex;
            return equippableStack != 0xFFFFFFFF ? BSContainer::Stop : BSContainer::Continue;
        });
        if (equippableStack < 0xFFFFFFFF) {
            QWorkbenchRef()->RemoveTemporaryInventoryItems();
            TESBoundObject *pobj = pitem->QObject();
            TESObjectREFR::RemoveItemData rid(pobj, 1, IRR_STORE_IN_CONTAINER, equippableStack, QWorkbenchRef(), nullptr, nullptr);
            BSTSmartPointer<const ExtraDataList> spextra;
            spextra = &pitem->GetStackAt(equippableStack)->QExtra();
            pPlayer->RemoveItem(rid);
            PowerArmor::HandleItemTransfer(*QWorkbenchRef(), *pobj, false, spextra);
            UIUtils::PlayMenuSound(BGSPickupPutdownSounds::GetPickupSound(pobj, true), true);
            AddTemporaryItemsToPlayer();

            unsigned int newindex = 0xFFFFFFFF;
            unsigned int curindex = 0;
            InvInterface.ForEachEntry([&](const InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
                const BGSInventoryItem *pitemTest = BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle());
                if (pitemTest == pitem) {
                    arEntry.ForEachEntryStack([&](const BGSInventoryItem::Stack &arStack, unsigned int) -> BSContainer::ForEachResult {
                        if (!arStack.QExtra().CompareListForUI(*spextra))
                            newindex = curindex;
                        return newindex != 0xFFFFFFFF ? BSContainer::Stop : BSContainer::Continue;
                    });
                }
                curindex++;
                return newindex != 0xFFFFFFFF ? BSContainer::Stop : BSContainer::Continue;
            });
            UpdateItemList(newindex != 0xFFFFFFFF ? newindex : GetSelectedIndex());
            if (newindex != 0xFFFFFFFF)
                ItemList.SetMember("selectedIndex", static_cast<Scaleform::SInt32>(newindex));
            ItemList.Invoke("RefreshList", nullptr);
            MenuObj.Invoke("UpdateButtons", nullptr);
            CreateModdedInventoryItem();
            HighlightWeaponPart();
        } else {
            SendHUDMessage::ShowHUDMessage(sCantEquipBrokenItem.String(), nullptr, true, true);
        }
    }
}

void PowerArmorModMenu::RepairSelectedItem() {
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    if (pitem) {
        if (pitem->GetExtraDataAt(rcurrEntry.QStackID(0))->IsDamaged()) {
            bRepairing = true;
            TryCreate();
        } else {
            SendHUDMessage::ShowHUDMessage(sNoNeedToRepairMessage.String(), nullptr, true, true);
        }
    }
}

void PowerArmorModMenu::UnequipSelectedItem() {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    if (pitem) {
        const BGSInventoryItem *pequippedItem = nullptr;
        QWorkbenchRef()->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QObject() == pitem->QObject())
                pequippedItem = &arItem;
            return pequippedItem ? BSContainer::Stop : BSContainer::Continue;
        });
        if (pequippedItem) {
            QWorkbenchRef()->RemoveTemporaryInventoryItems();
            TESBoundObject *pobj = pitem->QObject();
            TESObjectREFR::RemoveItemData rid(pequippedItem->QObject(), 1, IRR_STORE_IN_CONTAINER, 0, pPlayer, nullptr, nullptr);
            BSTSmartPointer<const ExtraDataList> spextra;
            spextra = pitem->GetExtraDataAt(0);
            QWorkbenchRef()->RemoveItem(rid);
            PowerArmor::HandleItemTransfer(*QWorkbenchRef(), *pobj, false, spextra);
            UIUtils::PlayMenuSound(BGSPickupPutdownSounds::GetPutdownSound(pobj, true), true);
            pPlayer->RemoveTemporaryInventoryItems();
            AddTemporaryItemsToPlayer();
            UpdateItemList(GetSelectedIndex());
            ItemList.Invoke("RefreshList", nullptr);
            MenuObj.Invoke("UpdateButtons", nullptr);
            CreateModdedInventoryItem();
            HighlightWeaponPart();
        }
    }
}

void PowerArmorModMenu::GetBuildConfirmQuestion(char *apBufferA, unsigned int aBufferLength) const {
    if (QCurrentModChoiceData()->pRecipe) {
        BSsprintf(apBufferA, aBufferLength, "%s %s?", bRepairing ? "$$Repair" : "$$Make",
                  TESFullName::GetFullName(QCurrentModChoiceData()->pRecipe->QCreatedItem()));
    }
}

const char *PowerArmorModMenu::GetBuildConfirmButtonLabel() const {
    if (bRepairing)
        return pRepairConfirmButtonLabelC;
    return ExamineMenu::GetBuildConfirmButtonLabel();
}

void PowerArmorModMenu::ResetHighlight() {
    HighlightWeaponPart();
}
