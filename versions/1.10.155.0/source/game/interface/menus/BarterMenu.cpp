#include "bscore/bsassert.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/bartermenu.h"
#include "game/interface/menus/bartermenu.local.h"
#include "game/interface/menus/containermenubase.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/uimessagedata.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace InterfaceStrings { const BSFixedString &QBarterMenu(); }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\BarterMenu.cpp"

extern BSPointerHandle<Actor> hPlayer;
extern SettingT<GameSettingCollection> sInvestConfirm;
extern SettingT<GameSettingCollection> sInvestedInStore;
namespace GamePlayFormulas { void SetBarterSelling(bool abBarterSelling); }
namespace InventoryUserUIUtils { bool IsValidItem(const BGSInventoryItem &arItem, unsigned int auiStackID); }
namespace InvestmentMade { void NotifyOfInvestmentMade(); }
namespace SendHUDMessage { void ShowHUDMessage(const char *apMessage, const char *apSound, bool abThrottle, bool abWarning); }
namespace UIUtils {
void PlayMenuSound(const BGSSoundDescriptorForm *apSoundForm, bool abOverrideToUIOutputModel);
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}

OpenBarterMenuMessage::OpenBarterMenuMessage(Actor &arBarterRef) : hBarterRef(arBarterRef.GetActorHandle()) {
}

OpenBarterMenuMessage::~OpenBarterMenuMessage() {}

BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > OpenBarterMenuMessage::GetBarterRef(UIMessage &arMessage) {
    IUIMessageData *pData = arMessage.QData();
    return static_cast<OpenBarterMenuMessage *>(pData)->hBarterRef;
}

namespace nsBarterMenu {

ValidFunc::ValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, Actor *apVendor, ContainerMenuBase &arMenu) :
    ContainerMenuBase::IValidFunc(ahInventoryRef, arMenu), pVendor(apVendor) {}

bool ValidFunc::operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const {
    bool bvalid = InventoryUserUIUtils::IsValidItem(arItem, aStackID) && (hInventoryRef != pPlayer->GetHandle() || !arItem.IsQuestObject(0));
    if (bvalid) {
        bool bitemIsStolen = false;
        unsigned int stackID = 0;
        arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
            TESForm *powner = arStack.QExtra().GetOwner();
            bitemIsStolen = powner && !pPlayer->IsFriendAnOwner(powner, arItem.GetInventoryValue(stackID++, false));
            return bitemIsStolen ? BSContainer::Stop : BSContainer::Continue;
        });
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spinventoryRef(hInventoryRef);
        bvalid = !pVendor || pVendor->CalculateSellsBuysObject(arItem.QObject(), hInventoryRef == pPlayer->GetHandle(), bitemIsStolen, false, false);
    }
    return bvalid;
}

VendorCapsTooLowCallback::VendorCapsTooLowCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void VendorCapsTooLowCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->CompleteTrade();
    pThisMenu->SetMessageBoxMode(false);
    pThisMenu->SetConfirmingTrade(false);
}

CancelTradeInProgressCallback::CancelTradeInProgressCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void CancelTradeInProgressCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->ClearTradingData();
    pThisMenu->SetMessageBoxMode(false);
}

ConfirmTradeCallback::ConfirmTradeCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void ConfirmTradeCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->CompleteTrade();
    pThisMenu->SetMessageBoxMode(false);
    pThisMenu->SetConfirmingTrade(false);
}

HideMenuCallback::HideMenuCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void HideMenuCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QBarterMenu(), UIMT_HIDE);
    pThisMenu->SetMessageBoxMode(false);
    pThisMenu->SetConfirmingTrade(false);
}

ConfirmInvestmentCallback::ConfirmInvestmentCallback(BarterMenu *apThisMenu, unsigned int aNumCaps) : pThisMenu(apThisMenu),
                                                     NumCaps(aNumCaps) {}

void ConfirmInvestmentCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->CompleteInvestment(NumCaps);
    pThisMenu->SetMessageBoxMode(false);
}

}  // namespace nsBarterMenu

bool BarterMenuTentativeInventoryUIInterface::RemoveEntry(const BGSInventoryItem &arItem, unsigned int aStackID) {
    bool modified = false;
    StackedEntriesA.ConditionalRemove([&](InventoryUserUIInterfaceEntry &arEntry, bool &arbRemove) -> BSContainer::ForEachResult {
        const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle());
        if (pitem == &arItem) {
            arEntry.RemoveStackID(aStackID);
            arbRemove = arEntry.QStackIndexArray().QEmpty();
            modified = true;
        }
        return BSContainer::Continue;
    });
    return modified;
}

void BarterMenu::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry &arEntry,
                                 Scaleform::GFx::Value &arMenuObj) {
    ContainerMenuBase::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
    const BGSInventoryItem *apItem = BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle());
    if (apItem) {
        arMenuObj.SetMember("handle", static_cast<Scaleform::UInt32>(arEntry.QInvHandle()));
        Scaleform::GFx::Value stackArray;
        pUIMovie->CreateArray(&stackArray);
        stackArray.SetArraySize(arEntry.QStackIndexArray().QSize());
        unsigned int i = 0;
        arEntry.ForEachEntryStack([&](const BGSInventoryItem::Stack &, unsigned int aTestStackID) -> BSContainer::ForEachResult {
            stackArray.SetElement(i++, static_cast<Scaleform::UInt32>(aTestStackID));
            return BSContainer::Continue;
        });
        arMenuObj.SetMember("stackArray", stackArray);
    }
}

void BarterMenu::PopulateMenuObjBarterProperties(Scaleform::GFx::Value &arMenuObj, bool abMarkTentative, int aiBarterCount) {
    if (abMarkTentative)
        arMenuObj.SetMember("count", static_cast<Scaleform::UInt32>(0));
    arMenuObj.SetMember("barterCount", static_cast<Scaleform::SInt32>(aiBarterCount));
}

void BarterMenu::DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer) {
    if (!ConfirmingTrade) {
        const InventoryUserUIInterfaceEntry *psourceEntry = GetInventoryItemByListIndex(abFromContainer, auiItemIndex);
        if (psourceEntry) {
            const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(psourceEntry->QInvHandle());
            if (pitem) {
                bool isTentative = false;
                if (abFromContainer) {
                    ContainerTentativeInv.ForEachEntry([&](InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
                        isTentative = &arEntry == psourceEntry;
                        return isTentative ? BSContainer::Stop : BSContainer::Continue;
                    });
                } else {
                    PlayerTentativeInv.ForEachEntry([&](InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
                        isTentative = &arEntry == psourceEntry;
                        return isTentative ? BSContainer::Stop : BSContainer::Continue;
                    });
                }

                // The real entry for a tentative one.
                if (isTentative == true) {
                    bool foundRealStack = false;
                    InventoryUserUIInterface *pinvToSearch = &PlayerInv;
                    if (!abFromContainer)
                        pinvToSearch = &ContainerInv;
                    pinvToSearch->ForEachEntry([&](const InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
                        const BGSInventoryItem *ptestItem = BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle());
                        if (ptestItem == pitem) {
                            arEntry.ForEachEntryStack([&](const BGSInventoryItem::Stack &, unsigned int aStackID) -> BSContainer::ForEachResult {
                                psourceEntry->ForEachEntryStack([&](const BGSInventoryItem::Stack &, unsigned int aTestStackID) -> BSContainer::ForEachResult {
                                    if (aTestStackID == aStackID)
                                        foundRealStack = true;
                                    return foundRealStack ? BSContainer::Stop : BSContainer::Continue;
                                });
                                if (foundRealStack)
                                    psourceEntry = &arEntry;
                                return foundRealStack ? BSContainer::Stop : BSContainer::Continue;
                            });
                        }
                        return foundRealStack ? BSContainer::Stop : BSContainer::Continue;
                    });
                }

                unsigned int clampedAmount = auiAmount;
                ClampItemAmountByWeight(*pitem, psourceEntry->QStackID(0), clampedAmount, clampedAmount, abFromContainer);
                BarterMenu::ItemBarterData *pbarterData = nullptr;
                if (!BarteredItems.GetAt(psourceEntry->QInvHandle(), pbarterData) || !pbarterData)
                    pbarterData = new BarterMenu::ItemBarterData;

                bool realOwnerIsPlayer = GetPlayerOwnsItem(*pitem);
                GamePlayFormulas::SetBarterSelling(realOwnerIsPlayer);
                TESBoundObject *pobj = pitem ? pitem->QObject() : nullptr;
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcontainer(QContainerRef());
                if (pobj && spcontainer) {
                    NiPointer<TESObjectREFR> spdroppedItem;
                    ExtraAliasInstanceArray *paliasextra = nullptr;
                    int itotalCount = 0;
                    bool updatedTentativePlayerItems = false;
                    bool updatedTentativeContainerItems = false;
                    psourceEntry->QStackIndexArray().ForEach([&](unsigned short aStackID) -> BSContainer::ForEachResult {
                        const BGSInventoryItem::Stack *pstack = pitem->GetStackAt(aStackID);
                        if (pstack) {
                            int currentCount = 0;
                            pbarterData->StackQuantityMap.GetAt(aStackID, currentCount);
                            if (currentCount != 0 || !isTentative) {
                                const int amountNeededFromStack = clampedAmount - abs(itotalCount);
                                int amountStackHas = pstack->QCount() - (isTentative ? 0 : abs(currentCount));
                                if (isTentative && amountStackHas > abs(currentCount))
                                    amountStackHas = abs(currentCount);
                                const int amountFromStack = BSMIN(amountNeededFromStack, amountStackHas);
                                const int amountToPlayer = abFromContainer ? amountFromStack : -amountFromStack;
                                itotalCount += amountToPlayer;
                                int totalGottenFromStack = amountToPlayer + currentCount;
                                pbarterData->StackQuantityMap.SetAt(aStackID, totalGottenFromStack);
                                pbarterData->CapsOwedByPlayer += amountToPlayer * pitem->GetInventoryValue(aStackID, false);
                                if (totalGottenFromStack > 0) {
                                    if (!GetPlayerOwnsItem(*pitem)) {
                                        PlayerTentativeInv.AddEntry(*pitem, BSPointerHandle<TESObjectREFR>(realOwnerIsPlayer ? pPlayer->GetHandle() : QContainerRef()), pobj, aStackID,
                                                                    realOwnerIsPlayer ? PlayerItemSorter : ContainerItemSorter);
                                        updatedTentativePlayerItems = true;
                                    }
                                } else if (PlayerTentativeInv.RemoveEntry(*pitem, aStackID)) {
                                    updatedTentativePlayerItems = true;
                                }
                                if (totalGottenFromStack < 0) {
                                    if (GetPlayerOwnsItem(*pitem)) {
                                        ContainerTentativeInv.AddEntry(*pitem, BSPointerHandle<TESObjectREFR>(realOwnerIsPlayer ? pPlayer->GetHandle() : QContainerRef()), pobj, aStackID,
                                                                       realOwnerIsPlayer ? PlayerItemSorter : ContainerItemSorter);
                                        updatedTentativeContainerItems = true;
                                    }
                                } else if (ContainerTentativeInv.RemoveEntry(*pitem, aStackID)) {
                                    updatedTentativeContainerItems = true;
                                }
                                if (!spdroppedItem)
                                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pstack->QExtra().GetItemDropper(), spdroppedItem);
                                if (!paliasextra)
                                    paliasextra = pstack->QExtra().GetExtraAliasInstanceArray();
                            }
                        }
                        return static_cast<unsigned int>(abs(itotalCount)) != clampedAmount ? BSContainer::Continue : BSContainer::Stop;
                    });

                    pbarterData->StackQuantityMap.ConditionalRemove([](unsigned int, int aCount, bool &arRemove) -> BSContainer::ForEachResult {
                        arRemove = aCount == 0;
                        return BSContainer::Continue;
                    });
                    bool removeBarterData = false;
                    if (pbarterData->StackQuantityMap.QSize() == 0)
                        removeBarterData = true;
                    else
                        BarteredItems.SetAt(psourceEntry->QInvHandle(), pbarterData);

                    if (updatedTentativeContainerItems)
                        UpdateList(true);
                    if (updatedTentativePlayerItems)
                        UpdateList(false);
                    BarteredItems.ForEach([this](const InventoryInterface::Handle &arhItem, BarterMenu::ItemBarterData *apBarterData) -> BSContainer::ForEachResult {
                        UpdateBarterPropertiesOnList(arhItem, apBarterData);
                        return BSContainer::Continue;
                    });
                    MenuObj.Invoke("InvalidateLists", nullptr);
                    if (removeBarterData) {
                        BarteredItems.RemoveAt(psourceEntry->QInvHandle(), pbarterData);
                        delete pbarterData;
                        pbarterData = nullptr;
                    }
                    UpdateEncumbranceAndCaps(false, 0);
                    UpdateEncumbranceAndCaps(true, 0);
                    MenuObj.SetMember("canInvest", GetInvestableCaps() != 0);
                    UIUtils::PlayMenuSound(abFromContainer ? BGSPickupPutdownSounds::GetPickupSound(pobj, true) :
                                                             BGSPickupPutdownSounds::GetPutdownSound(pobj, true), true);
                }
            }
        }
    }
}

namespace {

// Where an item comes from and who has it does not matter when stacks are compared.
bool ContainerExcludeOriginalRefQualifier(const BSExtraData *apExtraData) {
    switch (apExtraData->GetExtraType()) {
    case EXTRA_ORIGINAL_REFERENCE:
    case EXTRA_COUNT:
    case EXTRA_FAVORITE:
        return false;
    }
    return true;
}

}  // namespace

void BarterMenu::ClearTradingData() {
    BSContainer::ClearHashMap(BarteredItems, false);
    ContainerTentativeInv.ClearEntries();
    PlayerTentativeInv.ClearEntries();
    PlayerInv.QueueListUpdate();
    ContainerInv.QueueListUpdate();
    InventoryUpdateData::SetSuppressInventoryUpdateMessages(false);
    std::unique_ptr<InventoryUpdateData> pinvDataPlayer(new InventoryUpdateData);
    pinvDataPlayer->SetInventoryRef(hPlayer);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QBarterMenu(), UIMT_INVENTORY_UPDATE, pinvDataPlayer);
    std::unique_ptr<InventoryUpdateData> pinvDataContainer(new InventoryUpdateData);
    pinvDataContainer->SetInventoryRef(QContainerRef());
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QBarterMenu(), UIMT_INVENTORY_UPDATE, pinvDataContainer);
}

void BarterMenu::CompleteTrade() {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spvendorContainer(GetVendorContainer());
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spbarterContainer(QContainerRef());
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spvendor(hVendorActor);
    InventoryUpdateData::SetSuppressInventoryUpdateMessages(true);

    BarteredItems.ForEach([&](const InventoryInterface::Handle &arhItem, const BarterMenu::ItemBarterData *apData) -> BSContainer::ForEachResult {
        const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(arhItem);
        TESBoundObject *pobj = pitem ? pitem->QObject() : nullptr;
        if (pobj)
            pPlayer->AddPlayerAddItemEvent(pobj, spvendor->GetNPC(), spbarterContainer, AQUIRE_TYPE_CONTAINER);

        int iquantity = apData->GetBarterQuantity();
        unsigned int amountRemainingToTrade = abs(iquantity);
        if (iquantity > 0) {
            BSTHashMap<unsigned int, unsigned int> stackToStackMap;
            unsigned int maxSourceStack = 0;
            apData->StackQuantityMap.ForEach([&](unsigned int aStackID, int) -> BSContainer::ForEachResult {
                stackToStackMap.SetAt(aStackID, aStackID);
                if (aStackID > maxSourceStack)
                    maxSourceStack = aStackID;
                return BSContainer::Continue;
            });
            apData->StackQuantityMap.ForEach([&](unsigned int aStackID, int aQuantity) -> BSContainer::ForEachResult {
                const BGSInventoryItem::Stack *pstack = pitem ? pitem->GetStackAt(aStackID) : nullptr;
                if (pstack) {
                    TESObjectREFR *psourceRef = nullptr;
                    if (spbarterContainer == TESDataHandler::GetBarterContainer()) {
                        psourceRef = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(pstack->QExtra().GetOriginalReference());
                        if (psourceRef) {
                            if (psourceRef->GetObjectReference() == pobj) {
                                psourceRef->QExtra().SetOwnership(nullptr, false);
                                pPlayer->PickUpObject(psourceRef, aQuantity, false);
                            } else {
                                TESObjectREFR::RemoveItemData data(pobj, aQuantity, IRR_SELLING, 0, pPlayer, nullptr, nullptr);
                                bool bfound = false;
                                psourceRef->ForEachInventoryItem([&](const BGSInventoryItem &arTestItem) -> BSContainer::ForEachResult {
                                    if (pobj == arTestItem.QObject()) {
                                        arTestItem.ForEachStack([&](const BGSInventoryItem::Stack &arTestStack) -> BSContainer::ForEachResult {
                                            if (pstack->GetFlags(~BGSInventoryItem::Stack::QExcludedFlags()) == arTestStack.GetFlags(~BGSInventoryItem::Stack::QExcludedFlags())
                                                && !pstack->QExtra().CompareList(arTestStack.QExtra(), &ContainerExcludeOriginalRefQualifier))
                                                bfound = true;
                                            else
                                                data.StackDataA[0]++;
                                            return bfound ? BSContainer::Stop : BSContainer::Continue;
                                        });
                                        return BSContainer::Stop;
                                    }
                                    return BSContainer::Continue;
                                });
                                if (bfound)
                                    psourceRef->RemoveItem(data);
                            }
                        }
                    }

                    if (psourceRef != spvendorContainer) {
                        unsigned int currentStack = 0;
                        stackToStackMap.GetAt(aStackID, currentStack);
                        if (aQuantity == pitem->GetStackAt(currentStack)->QCount()) {
                            // The stacks behind this one move up when it goes.
                            for (unsigned int i = 0; i < maxSourceStack; i++) {
                                unsigned int mappedStack = 0;
                                if (stackToStackMap.GetAt(i, mappedStack) && mappedStack > currentStack)
                                    stackToStackMap.SetAt(i, mappedStack - 1);
                            }
                        }
                        TESObjectREFR::RemoveItemData data(pobj, aQuantity, IRR_SELLING, currentStack, nullptr, nullptr, nullptr);
                        spvendorContainer->RemoveItem(data);
                    }
                } else if (pitem) {
                    amountRemainingToTrade = 0;
                }
                return BSContainer::Continue;
            });
        } else if (iquantity < 0) {
            if (pitem) {
                TESObjectREFR::RemoveItemData data(pitem->QObject(), amountRemainingToTrade, IRR_SELLING, 0xFFFFFFFF, spvendorContainer, nullptr, nullptr);
                apData->StackQuantityMap.ForEach([&data](unsigned int aStackID, int) -> BSContainer::ForEachResult {
                    data.StackDataA.Add(aStackID);
                    return BSContainer::Continue;
                });
                pPlayer->RemoveItem(data);
            }
        }
        return BSContainer::Continue;
    });

    int capsOwedByPlayer = GetCapsOwedByPlayer();
    TESForm *pgoldForm = TESForm::GetFormByNumericID(0xF);
    if (capsOwedByPlayer > 0) {
        pPlayer->PayGoldToContainer(spvendorContainer, capsOwedByPlayer);
    } else {
        NiPointer<TESObjectREFR> spcontainer(TESDataHandler::GetBarterContainer());
        spcontainer->ForEachInventoryItem([&](const BGSInventoryItem &arTestItem) -> BSContainer::ForEachResult {
            if (arTestItem.QObject() == pgoldForm) {
                unsigned int uichestStackIndex = 0;
                arTestItem.ForEachStack([&](const BGSInventoryItem::Stack &arTestStack) -> BSContainer::ForEachResult {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sporiginalRef(arTestStack.QExtra().GetOriginalReference());
                    int capsToPay = BSMIN(static_cast<int>(arTestStack.QCount()), -capsOwedByPlayer);
                    sporiginalRef->PayGoldToContainer(pPlayer, capsToPay);
                    capsOwedByPlayer += capsToPay;
                    uichestStackIndex++;
                    return capsOwedByPlayer != 0 ? BSContainer::Continue : BSContainer::Stop;
                });
            }
            return BSContainer::Continue;
        });
        spvendorContainer->PayGoldToContainer(pPlayer, -capsOwedByPlayer);
    }
    pPlayer->SetItemOriginalReference(BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle<>::hNull), true, pgoldForm);

    ClearTradingData();
    BSPointerHandle<TESObjectREFR> hbarterContainer = TESDataHandler::QInstance().CreateBarterContainer(spvendor);
    SetContainerRef(hbarterContainer);
    UpdateList(true);
    MenuObj.Invoke("InvalidateLists", nullptr);
    MenuObj.SetMember("canInvest", GetInvestableCaps() != 0);
    UIUtils::PlayMenuSound("ITMBarter");
}

const InventoryUserUIInterfaceEntry *BarterMenu::GetInventoryItemByListIndex(bool aInContainer, unsigned int aIndex) {
    unsigned int tentativeCount = aInContainer ? ContainerTentativeInv.QNumEntries() : PlayerTentativeInv.QNumEntries();
    const InventoryUserUIInterfaceEntry *pentry = nullptr;
    if (aIndex < tentativeCount)
        pentry = aInContainer ? &ContainerTentativeInv.GetEntry(aIndex) : &PlayerTentativeInv.GetEntry(aIndex);
    else
        pentry = aInContainer ? &ContainerInv.GetEntry(aIndex - tentativeCount) : &PlayerInv.GetEntry(aIndex - tentativeCount);
    return pentry;
}

void BarterMenu::ConfirmInvestment() {
    Scaleform::GFx::Value result;
    MenuObj.GetMember("canInvest", &result);
    if (result.GetBool()) {
        unsigned int numCaps = GetInvestableCaps();
        if (numCaps) {
            char message[MAX_PATH];
            BSsprintf(message, sizeof(message), sInvestConfirm.String(), numCaps);
            MessageMenuManager::QInstance().Create("", message, new nsBarterMenu::ConfirmInvestmentCallback(this, numCaps), WARN_INGAME_MESSAGE,
                                                   "$OK", "$Cancel", nullptr, nullptr, false);
            SetMessageBoxMode(true);
        }
    }
}

bool BarterMenu::GetDisplayBarterValues() const {
    return true;
}

BSPointerHandle<TESObjectREFR> BarterMenu::GetVendorContainer() const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spchest(hVendorChestRef);
    return spchest ? spchest->GetHandle() : BSPointerHandle<TESObjectREFR>(hVendorActor);
}

void BarterMenu::UpdateList(bool abInContainer) {
    Scaleform::GFx::Value listArray;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spvendorActor(hVendorActor);
    if (abInContainer) {
        nsBarterMenu::ValidFunc containerValidFunc(QContainerRef(), spvendorActor, *this);
        GamePlayFormulas::SetBarterSelling(false);
        MenuObj.GetMember("containerListArray", &listArray);
        UpdateList_Helper(ContainerInv, PartialContainerUpdateList, listArray, containerValidFunc, true);
        unsigned int i = 0;
        ContainerTentativeInv.ForEachEntry([&](const InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
            Scaleform::GFx::Value newItemObj;
            pUIMovie->CreateObject(&newItemObj);
            PopulateMenuObj(pPlayer->GetHandle(), arEntry, newItemObj);
            BarterMenu::ItemBarterData *pbarterData = nullptr;
            BarteredItems.GetAt(arEntry.QInvHandle(), pbarterData);
            int barterQuantity = 0;
            arEntry.ForEachEntryStack([&](const BGSInventoryItem::Stack &, unsigned int aStackID) -> BSContainer::ForEachResult {
                int partialQuantity = 0;
                pbarterData->StackQuantityMap.GetAt(aStackID, partialQuantity);
                barterQuantity += partialQuantity;
                return BSContainer::Continue;
            });
            PopulateMenuObjBarterProperties(newItemObj, true, barterQuantity);
            Scaleform::GFx::Value spliceParams[3] = {static_cast<Scaleform::UInt32>(i++), static_cast<Scaleform::UInt32>(0), newItemObj};
            listArray.Invoke("splice", nullptr, spliceParams, 3);
            return BSContainer::Continue;
        });
    } else {
        BSPointerHandle<TESObjectREFR> hplayerRef = pPlayer->GetHandle();
        nsBarterMenu::ValidFunc playerValidFunc(hplayerRef, spvendorActor, *this);
        GamePlayFormulas::SetBarterSelling(true);
        MenuObj.GetMember("playerListArray", &listArray);
        UpdateList_Helper(PlayerInv, PartialPlayerUpdateList, listArray, playerValidFunc, false);
        unsigned int i = 0;
        PlayerTentativeInv.ForEachEntry([&](const InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
            Scaleform::GFx::Value newItemObj;
            pUIMovie->CreateObject(&newItemObj);
            PopulateMenuObj(QContainerRef(), arEntry, newItemObj);
            BarterMenu::ItemBarterData *pbarterData = nullptr;
            BarteredItems.GetAt(arEntry.QInvHandle(), pbarterData);
            int barterQuantity = 0;
            arEntry.ForEachEntryStack([&](const BGSInventoryItem::Stack &, unsigned int aStackID) -> BSContainer::ForEachResult {
                int partialQuantity = 0;
                pbarterData->StackQuantityMap.GetAt(aStackID, partialQuantity);
                barterQuantity += partialQuantity;
                return BSContainer::Continue;
            });
            PopulateMenuObjBarterProperties(newItemObj, true, -barterQuantity);
            Scaleform::GFx::Value spliceParams[3] = {static_cast<Scaleform::UInt32>(i++), static_cast<Scaleform::UInt32>(0), newItemObj};
            listArray.Invoke("splice", nullptr, spliceParams, 3);
            return BSContainer::Continue;
        });
    }
    BarteredItems.ForEach([this](const InventoryInterface::Handle &arhItem, BarterMenu::ItemBarterData *apBarterData) -> BSContainer::ForEachResult {
        UpdateBarterPropertiesOnList(arhItem, apBarterData);
        return BSContainer::Continue;
    });
    MenuObj.Invoke("InvalidateLists", nullptr);
    UpdateEncumbranceAndCaps(abInContainer, 0);
}

unsigned int BarterMenu::GetItemValue(int auiItemIndex, bool abFromContainer) {
    unsigned int uivalue = 0;
    const InventoryUserUIInterfaceEntry *pcurrEntry = GetInventoryItemByListIndex(abFromContainer, auiItemIndex);
    if (pcurrEntry) {
        const BGSInventoryItem *apItem = BGSInventoryInterface::QInstance().RequestInventoryItem(pcurrEntry->QInvHandle());
        if (apItem) {
            GamePlayFormulas::SetBarterSelling(GetPlayerOwnsItem(*apItem));
            uivalue = apItem->GetInventoryValue(pcurrEntry->QStackID(0), false);
        }
    }
    return uivalue;
}

int BarterMenu::GetCapsOwedByPlayer() const {
    int itotal = 0;
    BarteredItems.ForEach([&itotal](const InventoryInterface::Handle &, BarterMenu::ItemBarterData *apData) -> BSContainer::ForEachResult {
        itotal += apData->CapsOwedByPlayer;
        return BSContainer::Continue;
    });
    return itotal;
}

void BarterMenu::SetMenuSuppressed(bool aSuppressed) {
    ContainerMenuBase::SetMenuSuppressed(aSuppressed);
    pCapsTransferBackground_mc->SetBackgroundEnabled(!aSuppressed);
}
