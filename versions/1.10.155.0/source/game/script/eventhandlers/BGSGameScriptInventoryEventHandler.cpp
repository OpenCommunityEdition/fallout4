#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstset.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptinventoryeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptinventoryeventhandler.local.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptInventoryEventHandler.cpp"

namespace {

const BSFixedString sOnContainerChangedEventC("OnContainerChanged");
const BSFixedString sOnEquippedEventC("OnEquipped");
const BSFixedString sOnHolotapeChatterEventC("OnHolotapeChatter");
const BSFixedString sOnHolotapePlayEventC("OnHolotapePlay");
const BSFixedString sOnItemAddedEventC("OnItemAdded");
const BSFixedString sOnItemRemovedEventC("OnItemRemoved");
const BSFixedString sOnItemEquippedEventC("OnItemEquipped");
const BSFixedString sOnItemUnequippedEventC("OnItemUnequipped");
const BSFixedString sOnUnequippedEventC("OnUnequipped");

// A form is its own filter; keywords and components stand for all that have them.
bool SimpleFormPassesFilter(const TESForm &aBaseObjectToCheck, const TESObjectREFR *apRefrToCheck, const TESForm *apFormToCheckAgainst) {
    bool bRetVal = apFormToCheckAgainst != 0;
    if (bRetVal) {
        const unsigned int uiFormIDToCheckAgainst = apFormToCheckAgainst->GetFormID();
        bRetVal = aBaseObjectToCheck.GetFormID() == uiFormIDToCheckAgainst ||
                  (apRefrToCheck && apRefrToCheck->GetFormID() == uiFormIDToCheckAgainst);
        if (!bRetVal) {
            switch (apFormToCheckAgainst->GetFormType()) {
            case KYWD_ID:
                // the reference can have keywords of its own
                if (apRefrToCheck)
                    bRetVal = apRefrToCheck->HasKeyword(static_cast<const BGSKeyword *>(apFormToCheckAgainst), 0);
                if (!bRetVal) {
                    const BGSKeywordForm *const pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&aBaseObjectToCheck);
                    if (pKeywordForm)
                        bRetVal = pKeywordForm->HasKeyword(static_cast<const BGSKeyword *>(apFormToCheckAgainst), 0);
                }
                break;
            case CMPO_ID:
                if (aBaseObjectToCheck.GetFormType() == MISC_ID) {
                    bRetVal = BGSTypedFormValuePair::GetFormValue(static_cast<const TESObjectMISC &>(aBaseObjectToCheck).QComponentData(),
                                                                  apFormToCheckAgainst) != 0;
                }
                break;
            }
        }
    }
    return bRetVal;
}

inline bool FormPassesFilter(const TESForm *apBaseObjectToCheck, const TESObjectREFR *apRefrToCheck, const TESForm *apFormToCheckAgainst) {
    bool bRetVal = apFormToCheckAgainst == 0;
    if (!bRetVal && apBaseObjectToCheck) {
        if (apFormToCheckAgainst->GetFormType() == FLST_ID) {
            static_cast<const BGSListForm *>(apFormToCheckAgainst)
                ->ForEachIDAndItemInList([&bRetVal, &apBaseObjectToCheck, &apRefrToCheck](unsigned int, const TESForm *apForm) -> BSContainer::ForEachResult {
                    bRetVal = SimpleFormPassesFilter(*apBaseObjectToCheck, apRefrToCheck, apForm);
                    return bRetVal ? BSContainer::Stop : BSContainer::Continue;
                });
        } else {
            bRetVal = SimpleFormPassesFilter(*apBaseObjectToCheck, apRefrToCheck, apFormToCheckAgainst);
        }
    }
    return bRetVal;
}

}  // namespace

namespace GameScript { namespace Internal {

InventoryFilter::InventoryFilter() {}

void InventoryFilter::AddFilter(const TESForm *apFilterForm) {
    if (apFilterForm)
        Filters.AddElement(apFilterForm->GetFormID());
    else
        Filters.AddElement(0);
}

void InventoryFilter::RemoveFilter(const TESForm *apFilterForm) {
    if (apFilterForm)
        Filters.RemoveElement(apFilterForm->GetFormID());
    else
        Filters.RemoveElement(0);
}

bool InventoryFilter::PassesFilter(const TESForm *apBaseObject, const TESObjectREFR *apRefr) const {
    bool bFound = false;
    if (apBaseObject || apRefr) {
        Filters.ForEach([&bFound, &apBaseObject, &apRefr](unsigned int auiFormID) -> BSContainer::ForEachResult {
            TESForm *const pFilterForm = TESForm::GetFormByNumericID(auiFormID);
            bFound = FormPassesFilter(apBaseObject, apRefr, pFilterForm);
            return bFound ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bFound;
}

bool InventoryFilter::Save(BSStorage &arStorage) const {
    bool bRetVal = arStorage.Write(Filters.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        auto writeFunctor = [&bRetVal, &arStorage](unsigned int auiFormID) -> BSContainer::ForEachResult {
            bRetVal = bRetVal && WriteFormIDToSave(arStorage, auiFormID);
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        };
        Filters.ForEach(writeFunctor);
    }
    return bRetVal;
}

bool InventoryFilter::SaveEmpty(BSStorage &arStorage) {
    return arStorage.Write(0u) == BSStorageDefs::NONE;
}

bool InventoryFilter::Load(const BSStorage &aStorage, unsigned short ausLoadVersion) {
    unsigned int uiFilterCount = 0;
    unsigned int uiListFilterCount = 0;
    bool bRetVal = aStorage.Read(uiFilterCount) == BSStorageDefs::NONE;

    // the first version had the form lists on their own
    if (bRetVal && ausLoadVersion < 2)
        bRetVal = aStorage.Read(uiListFilterCount) == BSStorageDefs::NONE;

    unsigned int uiFormID = 0;
    for (unsigned int uiCurFilter = 0; bRetVal && uiCurFilter < uiFilterCount; ++uiCurFilter) {
        bRetVal = ReadFormIDFromSave(aStorage, uiFormID);
        if (bRetVal)
            Filters.AddElement(uiFormID);
    }

    if (bRetVal && ausLoadVersion < 2) {
        for (unsigned int uiCurListFilter = 0; bRetVal && uiCurListFilter < uiListFilterCount; ++uiCurListFilter) {
            bRetVal = ReadFormIDFromSave(aStorage, uiFormID);
            if (bRetVal)
                Filters.AddElement(uiFormID);
        }
    }
    return bRetVal;
}

void InventoryFilter::DumpEventInformationToLog(const char *apLinePrefix, BSScript::ErrorLogger &arLogger) const {
    Filters.ForEach([&arLogger, &apLinePrefix](const unsigned int aFormID) -> BSContainer::ForEachResult {
        TESForm *const pFilterForm = TESForm::GetFormByNumericID(aFormID);
        arLogger.PostError(
            [apLinePrefix, pFilterForm](BSFixedString &arMessage) {
                BSStaticStringT<1024> buffer;
                buffer.SPrintF("%s%s (%08X)", apLinePrefix, pFilterForm ? pFilterForm->GetFormEditorID() : "<null form>",
                               pFilterForm ? pFilterForm->GetFormID() : 0);
                arMessage << buffer.QString();
            },
            BSScript::ErrorLogger::ERR_INFO);
        return BSContainer::Continue;
    });
}

}}  // namespace GameScript::Internal

namespace GameScript {

InventoryEventHandler::InventoryEventHandler(GameVM *apGameVM) : rGameVM(*apGameVM), rHandlePolicy(apGameVM->QHandlePolicy()) {
    QGlobalScriptVM(pVM);
}

InventoryEventHandler::~InventoryEventHandler() {}

void InventoryEventHandler::RegisterForAllGameEvents() {
    TESObjectREFR_Events::RegisterForContainerChanged(this);
    TESObjectREFR_Events::RegisterForEquip(this);
    TESObjectREFR_Events::RegisterForHolotapeChatter(this);
    TESObjectREFR_Events::RegisterForHolotapePlay(this);
}

void InventoryEventHandler::UnregisterForAllGameEvents() {
    TESObjectREFR_Events::UnregisterForContainerChanged(this);
    TESObjectREFR_Events::UnregisterForEquip(this);
    TESObjectREFR_Events::UnregisterForHolotapeChatter(this);
    TESObjectREFR_Events::UnregisterForHolotapePlay(this);
}

void InventoryEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 331);
    BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
    InventoryFilters.Clear(false);
}

bool InventoryEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
    BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
    bool bRetVal = arStorage.Write(InventoryFilters.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        auto saveFunctor = [&bRetVal, &arStorage,
                            &aSaveLoadInterface](const BSTSmartPointer<BSScript::Object> &apObject,
                                                 const BSTSmartPointer<Internal::InventoryFilter> &apFilter) -> BSContainer::ForEachResult {
            bRetVal = bRetVal && arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObject.GetPtr())) == BSStorageDefs::NONE;
            if (apFilter)
                bRetVal = bRetVal && apFilter->Save(arStorage);
            else
                bRetVal = bRetVal && Internal::InventoryFilter::SaveEmpty(arStorage);
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        };
        InventoryFilters.ForEach(saveFunctor);
    }
    return bRetVal;
}

bool InventoryEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage,
                                     unsigned short aLoadVersion, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 388);
    BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
    unsigned int uiFilterCount = 0;
    bool bRetVal = aStorage.Read(uiFilterCount) == BSStorageDefs::NONE;
    InventoryFilters.Reserve(uiFilterCount);

    unsigned __int64 uiObjectID = 0;
    BSTSmartPointer<BSScript::Object> spObject;
    for (unsigned int uiCurFilter = 0; bRetVal && uiCurFilter < uiFilterCount; ++uiCurFilter) {
        bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
        if (bRetVal) {
            BSTSmartPointer<Internal::InventoryFilter> spNewFilter(new Internal::InventoryFilter);
            bRetVal = spNewFilter->Load(aStorage, aLoadVersion);
            if (bRetVal && spNewFilter->QHasFilters()) {
                if (aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, spObject)) {
                    InventoryFilters.SetAt(spObject, spNewFilter);
                } else {
                    arDataValid = false;
                    pVM->PostErrorToLogger(
                        [&uiObjectID](BSFixedString &arsError) {
                            BSStaticStringT<1024> sBuffer;
                            sBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding inventory event filter", uiObjectID);
                            arsError << sBuffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                }
            }
        }
    }
    return bRetVal;
}

void InventoryEventHandler::AddInventoryEventFilter(const BSTSmartPointer<BSScript::Object> &apObject, const TESForm *apFilter) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 431);
    BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
    BSTSmartPointer<Internal::InventoryFilter> pFilter;
    if (!InventoryFilters.GetAt(apObject, pFilter) || !pFilter) {
        pFilter = BSTSmartPointer<Internal::InventoryFilter>(new Internal::InventoryFilter);
        InventoryFilters.SetAt(apObject, pFilter);
    }
    pFilter->AddFilter(apFilter);
}

void InventoryEventHandler::RemoveInventoryEventFilter(const BSTSmartPointer<BSScript::Object> &apObject, const TESForm *apFilter) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 447);
    BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
    BSTSmartPointer<Internal::InventoryFilter> pFilter;
    if (InventoryFilters.GetAt(apObject, pFilter) && pFilter) {
        pFilter->RemoveFilter(apFilter);
        if (!pFilter->QHasFilters())
            InventoryFilters.Remove(apObject);
    }
}

void InventoryEventHandler::RemoveAllInventoryEventFilters(const BSTSmartPointer<BSScript::Object> &apObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 462);
    BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
    InventoryFilters.Remove(apObject);
}

bool InventoryEventHandler::ValidInventoryFilter(const TESForm *apFilter) {
    bool bValid = apFilter == 0;
    if (!bValid) {
        ENUM_FORM_ID eType = apFilter->GetFormType();
        bValid = eType == FLST_ID || eType == KYWD_ID || eType == CMPO_ID || TESContainer::ContainerCanHoldType(eType);
    }
    return bValid;
}

BSEventNotifyControl InventoryEventHandler::ProcessEvent(const TESContainerChangedEvent &arEvt, BSTEventSource<TESContainerChangedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 490);
    unsigned __int64 hInvObjHandle = rHandlePolicy.EmptyHandle();
    unsigned __int64 hItemRefHandle = rHandlePolicy.EmptyHandle();
    bool bHasValidUniqueID = arEvt.usUniqueID != 0;
    if (bHasValidUniqueID) {
        // the item is where it went to, if it is still in a container
        if (arEvt.uiNewContainerFormID != 0)
            hInvObjHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usUniqueID, arEvt.uiNewContainerFormID);
        else if (arEvt.uiOldContainerFormID != 0)
            hInvObjHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usUniqueID, arEvt.uiOldContainerFormID);
        else
            bHasValidUniqueID = false;
    }

    TESObjectREFR *pItemReference = 0;
    if (arEvt.uiReferenceFormID != 0) {
        TESForm *pForm = TESForm::GetFormByNumericID(arEvt.uiReferenceFormID);
        pItemReference = pForm ? pForm->IsReference() : 0;
        if (pItemReference)
            hItemRefHandle = rHandlePolicy.GetHandleForObject(pItemReference->GetFormType(), pItemReference);
    }

    TESForm *pForm = TESForm::GetFormByNumericID(arEvt.uiOldContainerFormID);
    TESObjectREFR *const pOldContainer = pForm ? pForm->IsReference() : 0;
    pForm = TESForm::GetFormByNumericID(arEvt.uiNewContainerFormID);
    TESObjectREFR *const pNewContainer = pForm ? pForm->IsReference() : 0;
    TESForm *const pBaseObj = TESForm::GetFormByNumericID(arEvt.uiBaseObjFormID);

    auto containerChangedArgs = [&pNewContainer, this, &pOldContainer](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 524);
        arArgs.SetSize(2);
        arArgs[0] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(pNewContainer, *pVM);
        arArgs[1] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(pOldContainer, *pVM);
        return true;
    };
    if (bHasValidUniqueID)
        pVM->SendEvent(hInvObjHandle, sOnContainerChangedEventC, containerChangedArgs, nullptr);
    if (hItemRefHandle != rHandlePolicy.EmptyHandle()) {
        if (bHasValidUniqueID)
            rGameVM.SendEventToRelated(hItemRefHandle, sOnContainerChangedEventC, containerChangedArgs, nullptr);
        else
            rGameVM.SendEventToObjectAndRelated(hItemRefHandle, sOnContainerChangedEventC, containerChangedArgs, nullptr);
    }

    auto containerEventArgs = [this, &pBaseObj, &arEvt, &pItemReference](BSScrapArray<BSScript::Variable> &arArgs,
                                                                         TESObjectREFR *apOtherContainer) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 546);
        arArgs.SetSize(4);
        BSScript::IVirtualMachine &rVM = *pVM;
        arArgs[0] = BSScript::TypeTraits<TESForm *>::CreateVarFromValue(pBaseObj, rVM);
        arArgs[1] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.iItemCount, rVM);
        arArgs[2] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(pItemReference, rVM);
        arArgs[3] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(apOtherContainer, rVM);
        return true;
    };
    auto inventoryFilter = [this, &pBaseObj, &pItemReference](const BSTSmartPointer<BSScript::Object> &apObject) -> bool {
        bool bRetVal = false;
        BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
        BSTSmartPointer<Internal::InventoryFilter> pFilter;
        if (InventoryFilters.GetAt(apObject, pFilter) && pFilter)
            bRetVal = pFilter->PassesFilter(pBaseObj, pItemReference);
        return bRetVal;
    };
    if (pOldContainer) {
        unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pOldContainer->GetFormType(), pOldContainer);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnItemRemovedEventC,
                                            std::bind(containerEventArgs, std::placeholders::_1, pNewContainer), inventoryFilter);
    }
    if (pNewContainer) {
        unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pNewContainer->GetFormType(), pNewContainer);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnItemAddedEventC,
                                            std::bind(containerEventArgs, std::placeholders::_1, pOldContainer), inventoryFilter);
    }
    return Continue;
}

BSEventNotifyControl InventoryEventHandler::ProcessEvent(const TESEquipEvent &arEvt, BSTEventSource<TESEquipEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 588);
    BSFixedString sActorFuncName = arEvt.bEquipped ? sOnItemEquippedEventC : sOnItemUnequippedEventC;
    TESForm *pForm = TESForm::GetFormByNumericID(arEvt.uiOriginalRefrFormID);
    TESObjectREFR *const pRefr = pForm ? pForm->IsReference() : 0;

    const unsigned __int64 hActorHandle = rHandlePolicy.GetHandleForObject(arEvt.hActor->GetFormType(), arEvt.hActor);
    TESForm *const pBaseObj = TESForm::GetFormByNumericID(arEvt.uiBaseObjectFormID);
    rGameVM.SendEventToObjectAndRelated(
        hActorHandle, sActorFuncName,
        [&pBaseObj, this, &pRefr](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 601);
            arArgs.SetSize(2);
            arArgs[0] = BSScript::TypeTraits<TESForm *>::CreateVarFromValue(pBaseObj, *pVM);
            arArgs[1] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(pRefr, *pVM);
            return true;
        },
        nullptr);

    if (arEvt.usUniqueID != 0 || pRefr) {
        BSFixedString sObjFuncName = arEvt.bEquipped ? sOnEquippedEventC : sOnUnequippedEventC;
        const bool bHasValidUniqueID = arEvt.usUniqueID != 0;
        if (bHasValidUniqueID) {
            const unsigned __int64 hObjHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usUniqueID, arEvt.hActor->GetFormID());
            pVM->SendEvent(hObjHandle, sObjFuncName, SingleActorArgument(arEvt.hActor, *pVM), nullptr);
        }
        if (pRefr) {
            const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pRefr->GetFormType(), pRefr);
            if (bHasValidUniqueID)
                rGameVM.SendEventToRelated(hObjHandle, sObjFuncName, SingleActorArgument(arEvt.hActor, *pVM), nullptr);
            else
                rGameVM.SendEventToObjectAndRelated(hObjHandle, sObjFuncName, SingleActorArgument(arEvt.hActor, *pVM), nullptr);
        }
    }
    return Continue;
}

BSEventNotifyControl InventoryEventHandler::ProcessEvent(const HolotapeChatterEvent &arEvt, BSTEventSource<HolotapeChatterEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 640);
    auto chatterParamFunc = [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 644);
        arArgs.SetSize(2);
        arArgs[0] = BSScript::TypeTraits<BSFixedString>::CreateVarFromValue(arEvt.strChatter, *pVM);
        arArgs[1] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.fNumericData, *pVM);
        return true;
    };

    unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spRef->GetFormType(), arEvt.spRef);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnHolotapeChatterEventC, chatterParamFunc, nullptr);

    // the tape gets it, too
    if (arEvt.usTapeUniqueID != 0 || arEvt.spTapeRef) {
        const bool bHasValidUniqueID = arEvt.usTapeUniqueID != 0;
        if (bHasValidUniqueID) {
            hObjHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usTapeUniqueID, arEvt.uiTapeBaseID);
            pVM->SendEvent(hObjHandle, sOnHolotapeChatterEventC, chatterParamFunc, nullptr);
        }
        if (arEvt.spTapeRef) {
            hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spTapeRef->GetFormType(), arEvt.spTapeRef);
            if (bHasValidUniqueID)
                rGameVM.SendEventToRelated(hObjHandle, sOnHolotapeChatterEventC, chatterParamFunc, nullptr);
            else
                rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnHolotapeChatterEventC, chatterParamFunc, nullptr);
        }
    }
    return Continue;
}

BSEventNotifyControl InventoryEventHandler::ProcessEvent(const HolotapePlayEvent &arEvt, BSTEventSource<HolotapePlayEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 688);
    if (arEvt.usHolotapeRefID != 0 || arEvt.spHolotapeOriginalRef) {
        const bool bHasValidUniqueID = arEvt.usHolotapeRefID != 0;
        if (bHasValidUniqueID) {
            const unsigned __int64 hObjHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usHolotapeRefID, arEvt.uiHolotapeBaseID);
            pVM->SendEvent(hObjHandle, sOnHolotapePlayEventC, SingleObjectRefrHandleArgument(arEvt.spTerminal, *pVM), nullptr);
        }
        if (arEvt.spHolotapeOriginalRef) {
            const unsigned __int64 hObjHandle =
                rHandlePolicy.GetHandleForObject(arEvt.spHolotapeOriginalRef->GetFormType(), arEvt.spHolotapeOriginalRef);
            if (bHasValidUniqueID)
                rGameVM.SendEventToRelated(hObjHandle, sOnHolotapePlayEventC, SingleObjectRefrHandleArgument(arEvt.spTerminal, *pVM), nullptr);
            else
                rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnHolotapePlayEventC, SingleObjectRefrHandleArgument(arEvt.spTerminal, *pVM),
                                                    nullptr);
        }
    }
    return Continue;
}

void InventoryEventHandler::DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aObject,
                                                      const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sInventory Filters:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    BSAutoLock<BSSpinLock> autoLock(InventoryFilterLock);
    InventoryFilters.ForEach([aObject, aScriptName, &arLogger, &indentedPrefix](
                                 const BSTSmartPointer<BSScript::Object> &aspObject,
                                 const BSTSmartPointer<Internal::InventoryFilter> &aspFilter) -> BSContainer::ForEachResult {
        if (aspObject && aspObject->GetHandle() == aObject &&
            (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspObject))) {
            arLogger.PostError(
                [&indentedPrefix, &aspObject](BSFixedString &arMessage) {
                    char pObjectString[1024];
                    aspObject->CastToString(pObjectString, sizeof(pObjectString), false);

                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("%s%s contains inventory filters:", indentedPrefix.QString(), pObjectString);
                    arMessage << buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);

            BSStaticStringT<64> filterPrefix;
            filterPrefix.SPrintF("%s\t", indentedPrefix.QString());
            aspFilter->DumpEventInformationToLog(filterPrefix.QString(), arLogger);
        }
        return BSContainer::Continue;
    });
}

}  // namespace GameScript
