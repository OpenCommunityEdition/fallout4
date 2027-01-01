#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescripthandlepolicy.local.h"
#include "game/script/bgsgamevm.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectsetting.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/genericstack.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptHandlePolicy.cpp"
namespace GameScript { namespace { BSTArray<BSTSmartPointer<BSInputEnableLayer> > kPersistedInputLayers; } }
namespace GameScript { namespace { bool PersistObject(unsigned __int64); } }
namespace GameScript { namespace { bool ReleaseObject(unsigned __int64); } }
namespace GameScript { bool WriteFormIDToSave(BSStorage &, unsigned int); }
namespace GameScript { bool ReadFormIDFromSaveNoRemap(const BSStorage &, unsigned int &); }

namespace GameScript { namespace {

unsigned short GetType(unsigned __int64 ahHandle) {
    return ahHandle >> 48;
}

bool HandleIsAliasOrForm(unsigned __int64 ahHandle) {
    return GetType(ahHandle) == HANDLE_TYPE_FORM_OR_ALIAS;
}

bool HandleIsInventoryID(unsigned __int64 ahHandle) {
    return GetType(ahHandle) == HANDLE_TYPE_INVENTORY_ID;
}

bool HandleIsActiveEffectID(unsigned __int64 ahHandle) {
    return GetType(ahHandle) == HANDLE_TYPE_ACTIVE_EFFECT_ID;
}

bool HandleIsInputEnableLayerID(unsigned __int64 ahHandle) {
    return GetType(ahHandle) == HANDLE_TYPE_INPUT_ENABLE_LAYER_ID;
}

unsigned short GetAliasID(unsigned __int64 ahHandle) {
    unsigned short usAliasID = 0xFFFF;
    if (HandleIsAliasOrForm(ahHandle)) {
        unsigned __int64 uiMaskedAlias = ahHandle & 0xFFFF00000000;
        usAliasID = static_cast<unsigned short>(uiMaskedAlias >> 32);
    }
    return usAliasID;
}

unsigned int GetFormID(unsigned __int64 ahHandle) {
    unsigned int uiFormID = 0;
    if (HandleIsAliasOrForm(ahHandle))
        uiFormID = static_cast<unsigned int>(ahHandle);
    return uiFormID;
}

unsigned short GetUniqueInventoryID(unsigned __int64 ahHandle) {
    unsigned short usItemID = 0;
    if (HandleIsInventoryID(ahHandle)) {
        unsigned __int64 uiMaskedItemID = ahHandle & 0xFFFF00000000;
        usItemID = static_cast<unsigned short>(uiMaskedItemID >> 32);
    }
    return usItemID;
}

unsigned int GetContainerID(unsigned __int64 ahHandle) {
    unsigned int uiFormID = 0;
    if (HandleIsInventoryID(ahHandle))
        uiFormID = static_cast<unsigned int>(ahHandle);
    return uiFormID;
}

unsigned short GetActiveEffectID(unsigned __int64 ahHandle) {
    unsigned short usEffectID = 0;
    if (HandleIsActiveEffectID(ahHandle)) {
        unsigned __int64 uiMaskedEffectID = ahHandle & 0xFFFF00000000;
        usEffectID = static_cast<unsigned short>(uiMaskedEffectID >> 32);
    }
    return usEffectID;
}

unsigned int GetEffectTargetID(unsigned __int64 ahHandle) {
    unsigned int uiFormID = 0;
    if (HandleIsActiveEffectID(ahHandle))
        uiFormID = static_cast<unsigned int>(ahHandle);
    return uiFormID;
}

unsigned int GetInputEnableLayerID(unsigned __int64 ahHandle) {
    unsigned int uiLayerID = 0xFFFFFFFF;
    if (HandleIsInputEnableLayerID(ahHandle))
        uiLayerID = static_cast<unsigned int>(ahHandle);
    return uiLayerID;
}

BGSBaseAlias *GetAlias(unsigned short ausAliasID, unsigned int auiFormID) {
    BGSBaseAlias *pRetVal = 0;
    TESForm *pForm = TESForm::GetFormByNumericID(auiFormID);
    if (pForm && pForm->GetFormTypeAsChar() == QUST_ID && ausAliasID != 0xFFFF)
        pRetVal = static_cast<TESQuest *>(pForm)->GetAlias(ausAliasID);
    return pRetVal;
}

FindBaseObjVisitor::FindBaseObjVisitor(unsigned short ausTargetInventoryID) : pFoundObj(0), pCurrentObj(0),
                                       usTargetInventoryID(ausTargetInventoryID) {}

TESForm *FindBaseObjVisitor::QFoundObj() const {
    return pFoundObj;
}

BSContainer::ForEachResult FindBaseObjVisitor::operator()(const BGSInventoryItem &arItem) {
    pCurrentObj = arItem.QObject();
    arItem.ForEachExtraList(*this);
    return pFoundObj ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindBaseObjVisitor::operator()(const ExtraDataList &arItem) {
    unsigned short usValue = 0;
    unsigned int uiValue = 0;
    arItem.GetUniqueID(usValue, uiValue);
    if (usValue == usTargetInventoryID)
        pFoundObj = pCurrentObj;
    return static_cast<BSContainer::ForEachResult>(!pFoundObj);
}

TESForm *GetInventoryObjectBase(unsigned short ausUniqueID, unsigned int auiContainerID) {
    TESForm *pBaseObj = 0;
    TESForm *pForm = TESForm::GetFormByNumericID(auiContainerID);
    TESObjectREFR *pRefr = pForm ? pForm->IsReference() : 0;
    if (pRefr) {
        FindBaseObjVisitor kVisitor(ausUniqueID);
        pRefr->ForEachInventoryItem(kVisitor);
        pBaseObj = kVisitor.QFoundObj();
    }
    return pBaseObj;
}

FindRefrObjVisitor::FindRefrObjVisitor(unsigned short ausTargetInventoryID) : pFoundRef(0), eResult(BSContainer::Continue),
                                       usTargetInventoryID(ausTargetInventoryID) {}

BSContainer::ForEachResult FindRefrObjVisitor::operator()(const BGSInventoryItem &arItem) {
    arItem.ForEachExtraList(*this);
    return eResult;
}

BSContainer::ForEachResult FindRefrObjVisitor::operator()(const ExtraDataList &arExtra) {
    unsigned short usInventoryID = 0;
    unsigned int uiContainerID = 0;
    arExtra.GetUniqueID(usInventoryID, uiContainerID);
    if (usInventoryID == usTargetInventoryID) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRef(
            arExtra.GetOriginalReferenceHandle());
        pFoundRef = spRef;
        eResult = BSContainer::Stop;
    }
    return eResult;
}

TESObjectREFR *FindRefrObjVisitor::QFoundObj() const {
    return pFoundRef;
}

TESObjectREFR *GetInventoryObjectRefr(unsigned short ausUniqueID, unsigned int auiContainerID) {
    TESObjectREFR *pFoundRef = 0;
    TESForm *pForm = TESForm::GetFormByNumericID(auiContainerID);
    TESObjectREFR *pRefr = pForm ? pForm->IsReference() : 0;
    if (pRefr) {
        FindRefrObjVisitor kVisitor(ausUniqueID);
        pRefr->ForEachInventoryItem(kVisitor);
        pFoundRef = kVisitor.QFoundObj();
    }
    return pFoundRef;
}

FindUniqueIDVisitor::FindUniqueIDVisitor(const TESObjectREFR *apRefr) : pRefr(apRefr), eResult(BSContainer::Continue), usUniqueID(0) {}

BSContainer::ForEachResult FindUniqueIDVisitor::operator()(const ExtraDataList &arExtra) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > pOriginalRef(
        arExtra.GetOriginalReferenceHandle());
    if (pOriginalRef && pOriginalRef->GetFormID() == pRefr->GetFormID()) {
        unsigned int uiContainerID = 0;
        arExtra.GetUniqueID(usUniqueID, uiContainerID);
        eResult = BSContainer::Stop;
    }
    return eResult;
}

unsigned short FindUniqueIDVisitor::QFoundID() const {
    return usUniqueID;
}

AddUniqueIDVisitor::AddUniqueIDVisitor(const TESObjectREFR *apRefr, unsigned short ausNewUniqueID, unsigned int auiNewBaseID) :
                                       pRefr(apRefr), uiNewBaseID(auiNewBaseID), usNewUniqueID(ausNewUniqueID), bSuccess(false) {}

bool AddUniqueIDVisitor::CompareData(const BGSInventoryItem::Stack &arStack) {
    bool bRetVal = false;
    if (!bSuccess) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRefInWorld(
            arStack.QExtra().GetOriginalReferenceHandle());
        if (spRefInWorld != 0 && spRefInWorld->GetFormID() == pRefr->GetFormID())
            bRetVal = true;
    }
    return bRetVal;
}

void AddUniqueIDVisitor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetUniqueID(usNewUniqueID, uiNewBaseID);
    bSuccess = true;
}

bool AddUniqueIDVisitor::QSuccess() const {
    return bSuccess;
}

bool IsAliasType(unsigned int auiTypeID) {
    return auiTypeID == ALIAS_ID || auiTypeID == REF_ALIAS_ID || auiTypeID == LOC_ALIAS_ID || auiTypeID == REF_COLL_ALIAS_ID;
}

bool IsActiveEffectType(unsigned int auiTypeID) {
    return auiTypeID == ACTIVE_EFFECT_ID;
}

bool IsInputEnableLayerType(unsigned int auiTypeID) {
    return auiTypeID == INPUT_ENABLE_LAYER_ID;
}

bool IsFormType(unsigned int auiTypeID) {
    return !IsAliasType(auiTypeID) && !IsActiveEffectType(auiTypeID) && !IsInputEnableLayerType(auiTypeID);
}

bool FindInputLayerByID(const BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> &apCurLayer, unsigned int auiLayerID) {
    return apCurLayer && apCurLayer->QLayerID() == auiLayerID;
}

// Keeps what the handle refers to: a loaded reference gets promoted, and an input layer gets a place in the list of kept layers.
// Returns whether the handle is done with.
bool PersistObject(unsigned __int64 ahObject) {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    TESObjectREFR *pForm = static_cast<TESObjectREFR *>(pVM->GetObjectHandlePolicy().GetObjectForHandle(REFR_ID, ahObject));
    bool bRemove = pForm != 0;
    if (bRemove) {
        if (!pForm->IsStillLoading()) {
            TESForm *pPersistForm = TESForm::GetFormByNumericID(0x28A);
            BGSDynamicPersistenceManager::QInstance().PromoteReference(pForm, pPersistForm);
        } else {
            // it has to be tried again when the reference is there
            bRemove = false;
        }
    } else {
        BSTSmartPointer<BSInputEnableLayer> pInputLayer;
        bRemove = true;
        if (BSInputEnableManager::QInstance().GetLayerFromIDAlways(GetInputEnableLayerID(ahObject), pInputLayer) && pInputLayer != 0) {
            unsigned int uiIndex = Find(kPersistedInputLayers, pInputLayer->QLayerID(), 0, FindInputLayerByID);
            if (uiIndex == 0xFFFFFFFF)
                kPersistedInputLayers.Add(pInputLayer);
        }
    }
    return bRemove;
}

bool ReleaseObject(unsigned __int64 ahObject) {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    TESObjectREFR *pForm = static_cast<TESObjectREFR *>(pVM->GetObjectHandlePolicy().GetObjectForHandle(REFR_ID, ahObject));
    bool bRemove = pForm != 0;
    if (bRemove) {
        if (!pForm->IsStillLoading()) {
            TESForm *pPersistForm = TESForm::GetFormByNumericID(0x28A);
            BGSDynamicPersistenceManager::QInstance().DemoteReference(pForm, pPersistForm, false);
        } else {
            bRemove = false;
        }
    } else {
        BSInputEnableLayer *pInputLayer =
            static_cast<BSInputEnableLayer *>(pVM->GetObjectHandlePolicy().GetObjectForHandle(INPUT_ENABLE_LAYER_ID, ahObject));
        bRemove = true;
        if (pInputLayer) {
            unsigned int uiIndex = Find(kPersistedInputLayers, pInputLayer->QLayerID(), 0, FindInputLayerByID);
            if (uiIndex < kPersistedInputLayers.QSize())
                kPersistedInputLayers.Remove(uiIndex);
        }
    }
    return bRemove;
}

HandlePromoteFunctor::HandlePromoteFunctor() {}

BSContainer::ForEachResult HandlePromoteFunctor::operator()(unsigned __int64 akHandle, bool abWantPersist, bool &arbShouldDelete) {
    if (abWantPersist)
        arbShouldDelete = PersistObject(akHandle);
    else
        arbShouldDelete = ReleaseObject(akHandle);
    return BSContainer::Continue;
}

MergeHandlePromoteFunctor::MergeHandlePromoteFunctor(BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> &arDest) : rDest(arDest) {}

BSContainer::ForEachResult MergeHandlePromoteFunctor::operator()(unsigned __int64 akHandle, bool abWantPersist) {
    bool bWantPersistInDest;
    if (!rDest.GetAt(akHandle, bWantPersistInDest)) {
        rDest.SetAt(akHandle, abWantPersist);
    } else if (bWantPersistInDest != abWantPersist) {
        // one asks for what the other takes back, so nothing is left to do
        rDest.Remove(akHandle);
    }
    return BSContainer::Continue;
}

FindActiveEffectFunctor::FindActiveEffectFunctor(unsigned short ausEffectID) : usEffectID(ausEffectID) {}

ActiveEffect *FindActiveEffectFunctor::QEffect() const {
    return spEffect.GetPtr();
}

BSContainer::ForEachResult FindActiveEffectFunctor::operator()(const BSTSmartPointer<ActiveEffect> &aspEffect) {
    if (aspEffect && aspEffect->QUniqueID() == usEffectID)
        spEffect = aspEffect;
    return spEffect ? BSContainer::Stop : BSContainer::Continue;
}

}}  // namespace GameScript

namespace GameScript {

bool HandlePolicy::HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const {
    bool bRetVal = false;
    if (auiHandle != EmptyHandle()) {
        if (auiType == 0xFFFFFFFF) {
            bRetVal = true;
        } else if (HandleIsAliasOrForm(auiHandle)) {
            bool bIsAlias = GetAliasID(auiHandle) != 0xFFFF;
            if (IsAliasType(auiType)) {
                if (auiType == ALIAS_ID) {
                    bRetVal = bIsAlias;
                } else if (bIsAlias) {
                    BGSBaseAlias *pBaseAlias = GetAlias(GetAliasID(auiHandle), GetFormID(auiHandle));
                    if (pBaseAlias) {
                        if (auiType == LOC_ALIAS_ID)
                            bRetVal = BGSLocAlias::IsLocAlias(pBaseAlias) != 0;
                        else if (auiType == REF_COLL_ALIAS_ID)
                            bRetVal = BGSRefCollectionAlias::IsRefCollectionAlias(pBaseAlias) != 0;
                        else if (auiType == REF_ALIAS_ID)
                            bRetVal = BGSRefAlias::IsRefAlias(pBaseAlias) != 0;
                    }
                }
            } else if (IsFormType(auiType)) {
                if (auiType == NO_FORM) {
                    bRetVal = !bIsAlias;
                } else if (!bIsAlias) {
                    ENUM_FORM_ID eFormType = TESForm::GetFormTypeByNumericID(GetFormID(auiHandle));
                    bRetVal = eFormType == auiType;
                    if (!bRetVal) {
                        // these script types stand for more than one type of form
                        switch (auiType) {
                        case REFR_ID:
                            bRetVal = TESObjectREFR::IsReferenceFormType(eFormType);
                            break;
                        case KYWD_ID:
                            bRetVal = eFormType == LCRT_ID;
                            break;
                        case MISC_ID:
                            bRetVal = eFormType == KEYM_ID || eFormType == COBJ_ID || eFormType == SLGM_ID;
                            break;
                        case ACTI_ID:
                            bRetVal = eFormType == TACT_ID || eFormType == FLOR_ID || eFormType == FURN_ID;
                            break;
                        case STAT_ID:
                            bRetVal = eFormType == MSTT_ID;
                            break;
                        }
                    }
                }
            }
        } else if (HandleIsInventoryID(auiHandle)) {
            bRetVal = auiType == NO_FORM || auiType == REFR_ID;
        } else if (HandleIsActiveEffectID(auiHandle)) {
            bRetVal = IsActiveEffectType(auiType);
        } else if (HandleIsInputEnableLayerID(auiHandle)) {
            bRetVal = IsInputEnableLayerType(auiType);
        }
    }
    return bRetVal;
}

bool HandlePolicy::GetHandleType(unsigned __int64 auiHandle, unsigned int &aruiType) const {
    bool bRetVal = auiHandle != EmptyHandle();
    if (bRetVal) {
        if (HandleIsAliasOrForm(auiHandle)) {
            unsigned short usAliasID = GetAliasID(auiHandle);
            if (usAliasID != 0xFFFF) {
                BGSBaseAlias *pAlias = GetAlias(usAliasID, GetFormID(auiHandle));
                if (pAlias) {
                    if (BGSLocAlias::IsLocAlias(pAlias))
                        aruiType = LOC_ALIAS_ID;
                    else if (BGSRefCollectionAlias::IsRefCollectionAlias(pAlias))
                        aruiType = REF_COLL_ALIAS_ID;
                    else if (BGSRefAlias::IsRefAlias(pAlias))
                        aruiType = REF_ALIAS_ID;
                    else
                        bRetVal = false;
                } else {
                    bRetVal = false;
                }
            } else {
                aruiType = TESForm::GetFormTypeByNumericID(GetFormID(auiHandle));
                bRetVal = aruiType != NO_FORM;
            }
        } else if (HandleIsInventoryID(auiHandle)) {
            aruiType = REFR_ID;
        } else if (HandleIsActiveEffectID(auiHandle)) {
            aruiType = ACTIVE_EFFECT_ID;
        } else if (HandleIsInputEnableLayerID(auiHandle)) {
            aruiType = INPUT_ENABLE_LAYER_ID;
        } else {
            bRetVal = false;
        }
    }
    return bRetVal;
}

bool HandlePolicy::IsHandleLoaded(unsigned __int64 auiHandle) const {
    bool bRetVal = auiHandle == EmptyHandle();
    if (!bRetVal) {
        if (HandleIsAliasOrForm(auiHandle)) {
            unsigned short usAliasID = GetAliasID(auiHandle);
            if (usAliasID != 0xFFFF) {
                BGSBaseAlias *pAlias = GetAlias(usAliasID, GetFormID(auiHandle));
                bRetVal = pAlias && !pAlias->QOwningQuest()->IsStillLoading();
            } else {
                TESForm *pForm = TESForm::GetFormByNumericID(GetFormID(auiHandle));
                bRetVal = pForm && !pForm->IsStillLoading();
            }
        } else if (HandleIsInventoryID(auiHandle)) {
            TESObjectREFR *pRefr = GetInventoryObjectRefr(GetUniqueInventoryID(auiHandle), GetContainerID(auiHandle));
            bRetVal = pRefr && !pRefr->IsStillLoading();
        } else if (HandleIsActiveEffectID(auiHandle)) {
            TESForm *pForm = TESForm::GetFormByNumericID(GetEffectTargetID(auiHandle));
            bRetVal = pForm && !pForm->IsStillLoading();
        } else if (HandleIsInputEnableLayerID(auiHandle)) {
            bRetVal = BSInputEnableManager::QInstance().IsLayerInUse(GetInputEnableLayerID(auiHandle));
        }
    }
    return bRetVal;
}

bool HandlePolicy::IsHandleObjectAvailable(unsigned __int64 auiHandle) const {
    bool bRetVal = false;
    if (HandleIsAliasOrForm(auiHandle)) {
        unsigned short usAliasID = GetAliasID(auiHandle);
        if (usAliasID != 0xFFFF)
            bRetVal = GetAlias(usAliasID, GetFormID(auiHandle)) != 0;
        else
            bRetVal = TESForm::GetFormByNumericID(GetFormID(auiHandle)) != 0;
    } else if (HandleIsInventoryID(auiHandle)) {
        bRetVal = GetInventoryObjectBase(GetUniqueInventoryID(auiHandle), GetContainerID(auiHandle)) != 0;
    } else if (HandleIsActiveEffectID(auiHandle)) {
        bRetVal = TESForm::GetFormByNumericID(GetEffectTargetID(auiHandle)) != 0;
    } else if (HandleIsInputEnableLayerID(auiHandle)) {
        bRetVal = BSInputEnableManager::QInstance().IsLayerInUse(GetInputEnableLayerID(auiHandle));
    }
    return bRetVal;
}

bool HandlePolicy::ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const {
    return HandleIsInventoryID(aHandle) ||
           HandleIsAliasOrForm(aHandle) && TESDataHandler::QInstance().IsFormIDCreated(GetFormID(aHandle));
}

unsigned __int64 HandlePolicy::EmptyHandle() const {
    return 0xFFFF00000000;
}

unsigned __int64 HandlePolicy::GetHandleForObject(unsigned int auiType, const void *apObject) const {
    unsigned __int64 uiRetVal = EmptyHandle();
    if (IsAliasType(auiType)) {
        const BGSBaseAlias *pAlias = static_cast<const BGSBaseAlias *>(apObject);
        if (pAlias)
            uiRetVal = GetHandleForAliasID(pAlias->QID(), pAlias->QOwningQuest()->GetFormID());
    } else if (IsFormType(auiType)) {
        const TESForm *pForm = static_cast<const TESForm *>(apObject);
        if (pForm) {
            const TESObjectREFR *pRefr = pForm->IsReference();
            if (pRefr) {
                // what is in a container goes by the container and a number that is unique in it
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spContainer(
                    pRefr->QExtra().GetContainerReferenceHandle());
                const BGSInventoryItem *pInvItem = spContainer != 0 ? spContainer->GetInventoryItem(pRefr->GetObjectReference()) : 0;
                if (pInvItem) {
                    unsigned short usUniqueID = 0;
                    FindUniqueIDVisitor kFindFunctor(pRefr);
                    pInvItem->ForEachExtraList(kFindFunctor);
                    usUniqueID = kFindFunctor.QFoundID();
                    if (usUniqueID != 0) {
                        uiRetVal = GetHandleForInventoryID(usUniqueID, spContainer->GetFormID());
                    } else {
                        // it has no number so far
                        usUniqueID = spContainer->FindNextUniqueID();
                        unsigned int uiContainerID = spContainer->GetFormID();
                        AddUniqueIDVisitor kCompareAndWriteFunc(pRefr, usUniqueID, uiContainerID);
                        spContainer->FindAndWriteStackDataForInventoryItem(pRefr->GetObjectReference(), kCompareAndWriteFunc, kCompareAndWriteFunc,
                                                                           BGSInventoryList::StandardObjectCompareCallbackFn, false);
                        if (kCompareAndWriteFunc.QSuccess()) {
                            const_cast<TESObjectREFR *>(pRefr)->SetFormRetainsID(true);
                            uiRetVal = GetHandleForInventoryID(usUniqueID, uiContainerID);
                        }
                    }
                }
            }
            if (uiRetVal == EmptyHandle())
                uiRetVal = GetHandleForFormID(pForm->GetFormID());
        }
    } else if (IsActiveEffectType(auiType)) {
        const ActiveEffect *pEffect = static_cast<const ActiveEffect *>(apObject);
        if (pEffect && pEffect->QTarget() && pEffect->QUniqueID() != 0) {
            Actor *pActorTarget = pEffect->QTarget()->GetTargetAsActor();
            if (pActorTarget)
                uiRetVal = GetHandleForActiveEffectID(pEffect->QUniqueID(), pActorTarget->GetFormID());
        }
    } else if (IsInputEnableLayerType(auiType)) {
        const BSInputEnableLayer *pLayer = static_cast<const BSInputEnableLayer *>(apObject);
        if (pLayer)
            uiRetVal = GetHandleForInputEnableLayerID(pLayer->QLayerID());
    }
    return uiRetVal;
}

bool HandlePolicy::HasParent(unsigned __int64 ahChildHandle) const {
    return HandleIsType(64, ahChildHandle);
}

unsigned __int64 HandlePolicy::GetParentHandle(unsigned __int64 ahChildHandle) const {
    unsigned __int64 hParentObj = EmptyHandle();
    if (HandleIsAliasOrForm(ahChildHandle)) {
        TESObjectREFR *pObj = static_cast<TESObjectREFR *>(GetObjectForHandle(REFR_ID, ahChildHandle));
        if (pObj) {
            // a leveled character has the base object that the list was made from as its parent
            const TESForm *pParent = pObj->QExtra().GetLevCreaOriginalBase();
            if (!pParent)
                pParent = pObj->GetObjectReference();
            if (pParent)
                hParentObj = GetHandleForFormID(pParent->GetFormID());
        }
    } else if (HandleIsInventoryID(ahChildHandle)) {
        TESForm *pParent = GetInventoryObjectBase(GetUniqueInventoryID(ahChildHandle), GetContainerID(ahChildHandle));
        if (pParent)
            hParentObj = GetHandleForFormID(pParent->GetFormID());
    } else if (HandleIsActiveEffectID(ahChildHandle)) {
        ActiveEffect *pEffect = static_cast<ActiveEffect *>(GetObjectForHandle(ACTIVE_EFFECT_ID, ahChildHandle));
        if (pEffect && pEffect->QEffectSetting())
            hParentObj = GetHandleForFormID(pEffect->QEffectSetting()->GetFormID());
    }
    return hParentObj;
}

unsigned __int64 HandlePolicy::GetHandleScriptsMovedFrom(unsigned __int64 ahNewHandle) const {
    unsigned __int64 hMovedFromObj = EmptyHandle();
    if (HandleIsInventoryID(ahNewHandle)) {
        TESObjectREFR *pOriginalRef = GetInventoryObjectRefr(GetUniqueInventoryID(ahNewHandle), GetContainerID(ahNewHandle));
        if (pOriginalRef)
            hMovedFromObj = GetHandleForFormID(pOriginalRef->GetFormID());
    }
    return hMovedFromObj;
}

unsigned __int64 HandlePolicy::GetSaveRemappedHandle(unsigned __int64 aSaveHandle) const {
    unsigned __int64 RemappedHandle = EmptyHandle();
    if (HandleIsAliasOrForm(aSaveHandle)) {
        unsigned int uiNewFormID = 0;
        bool bRemapped = false;
        {
            BSAutoLock<BSSpinLock> Lock(RemapLock);
            bRemapped = ChangedFormIDs.GetAt(GetFormID(aSaveHandle), uiNewFormID);
        }
        if (bRemapped)
            RemappedHandle = GetHandleForAliasID(GetAliasID(aSaveHandle), uiNewFormID);
    }
    return RemappedHandle;
}

void *HandlePolicy::GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const {
    void *pObj = 0;
    if (HandleIsType(auiType, auiHandle)) {
        if (HandleIsAliasOrForm(auiHandle)) {
            unsigned int uiFormID = GetFormID(auiHandle);
            unsigned short usAliasID = GetAliasID(auiHandle);
            if (IsAliasType(auiType))
                pObj = GetAlias(usAliasID, uiFormID);
            else if (IsFormType(auiType))
                pObj = TESForm::GetFormByNumericID(uiFormID);
        } else if (HandleIsInventoryID(auiHandle)) {
            pObj = GetInventoryObjectRefr(GetUniqueInventoryID(auiHandle), GetContainerID(auiHandle));
        } else if (HandleIsActiveEffectID(auiHandle)) {
            unsigned short usEffectID = GetActiveEffectID(auiHandle);
            TESForm *pForm = TESForm::GetFormByNumericID(GetEffectTargetID(auiHandle));
            Actor *pActor = pForm ? pForm->IsActor() : 0;
            if (pActor) {
                FindActiveEffectFunctor kFunctor(usEffectID);
                pActor->ForEachActiveEffect(kFunctor);
                pObj = kFunctor.QEffect();
            }
        } else if (HandleIsInputEnableLayerID(auiHandle)) {
            BSTSmartPointer<BSInputEnableLayer> pInputLayer;
            if (BSInputEnableManager::QInstance().GetLayer(GetInputEnableLayerID(auiHandle), pInputLayer))
                pObj = pInputLayer.GetPtr();
        }
    }
    return pObj;
}

void HandlePolicy::PersistHandle(unsigned __int64 auiHandle) {
    if (HandleIsType(REFR_ID, auiHandle) || HandleIsType(INPUT_ENABLE_LAYER_ID, auiHandle)) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1107);
        BSAutoLock<BSSpinLock> kLock(kPersistLock);
        unsigned int uiRefCount = 0;
        if (!kPersistRefCount.GetAt(auiHandle, uiRefCount) || uiRefCount == 0) {
            bool bWantPersist;
            if (kQueuedPromotes.GetAt(auiHandle, bWantPersist) && !bWantPersist)
                kQueuedPromotes.Remove(auiHandle);
            else
                kQueuedPromotes.SetAt(auiHandle, true);
        }
        // a handle that was kept for a moment only has no count of its own
        if (uiRefCount == 0xFFFFFFFF)
            uiRefCount = 1;
        else
            ++uiRefCount;
        kPersistRefCount.SetAt(auiHandle, uiRefCount);
    }
}

void HandlePolicy::ReleaseHandle(unsigned __int64 auiHandle) {
    BSAutoLock<BSSpinLock> kLock(kPersistLock);
    unsigned int uiRefCount;
    if (kPersistRefCount.GetAt(auiHandle, uiRefCount) && uiRefCount != 0) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1137);
        if (uiRefCount == 1 || uiRefCount == 0xFFFFFFFF) {
            bool bWantPersist;
            if (kQueuedPromotes.GetAt(auiHandle, bWantPersist) && bWantPersist)
                kQueuedPromotes.Remove(auiHandle);
            else
                kQueuedPromotes.SetAt(auiHandle, false);
            kPersistRefCount.Remove(auiHandle);
        } else {
            --uiRefCount;
            kPersistRefCount.SetAt(auiHandle, uiRefCount);
        }
    }
}

void HandlePolicy::ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString &arsString) const {
    char sBuffer[260];
    char sNameBuffer[80];
    if (auiHandle == EmptyHandle()) {
        BSstrcpy(sBuffer, sizeof(sBuffer), "None");
    } else if (HandleIsAliasOrForm(auiHandle)) {
        bool bHasObject = false;
        if (HandleIsType(NO_FORM, auiHandle)) {
            TESForm *pForm = static_cast<TESForm *>(GetObjectForHandle(NO_FORM, auiHandle));
            if (pForm) {
                if (pForm->GetFormTypeAsChar() == INFO_ID) {
                    // topic infos have no name, so the quest is given
                    TESTopic *pOwningTopic = static_cast<TESTopicInfo *>(pForm)->GetOwnerTopic();
                    TESQuest *pQuest = pOwningTopic && pOwningTopic->GetInitialized() ? pOwningTopic->GetOwnerQuest() : 0;
                    if (pQuest) {
                        BSstrncpy(sNameBuffer, pQuest->GetFormEditorID(), sizeof(sNameBuffer) - 1);
                        sNameBuffer[sizeof(sNameBuffer) - 1] = '\0';
                        BSsprintf(sBuffer, sizeof(sBuffer), "topic info %08X on quest %s (%08X)", pForm->GetFormID(), sNameBuffer,
                                  pQuest->GetFormID());
                    } else {
                        BSsprintf(sBuffer, sizeof(sBuffer), "topic info %08X on <nullptr quest>", pForm->GetFormID());
                    }
                } else {
                    BSstrncpy(sNameBuffer, pForm->GetFormEditorID(), sizeof(sNameBuffer) - 1);
                    sNameBuffer[sizeof(sNameBuffer) - 1] = '\0';
                    BSsprintf(sBuffer, sizeof(sBuffer), "%s (%08X)", sNameBuffer, pForm->GetFormID());
                }
                bHasObject = true;
            }
        } else if (HandleIsType(ALIAS_ID, auiHandle)) {
            BGSBaseAlias *pAlias = static_cast<BGSBaseAlias *>(GetObjectForHandle(ALIAS_ID, auiHandle));
            if (pAlias) {
                BSstrncpy(sNameBuffer, static_cast<const char *>(pAlias->QName()), sizeof(sNameBuffer) - 1);
                sNameBuffer[sizeof(sNameBuffer) - 1] = '\0';
                if (pAlias->QOwningQuest()) {
                    char sQuestNameBuffer[80];
                    BSstrncpy(sQuestNameBuffer, pAlias->QOwningQuest()->GetFormEditorID(), sizeof(sQuestNameBuffer) - 1);
                    sQuestNameBuffer[sizeof(sQuestNameBuffer) - 1] = '\0';
                    BSsprintf(sBuffer, sizeof(sBuffer), "alias %s on quest %s (%08X)", sNameBuffer, sQuestNameBuffer,
                              pAlias->QOwningQuest()->GetFormID());
                } else {
                    BSsprintf(sBuffer, sizeof(sBuffer), "alias %s on <nullptr quest> (%08X)", sNameBuffer, GetFormID(auiHandle));
                }
                bHasObject = true;
            }
        }
        if (!bHasObject) {
            unsigned int uiFormID = GetFormID(auiHandle);
            unsigned short usAliasID = GetAliasID(auiHandle);
            if (usAliasID != 0xFFFF) {
                TESForm *const pQuestForm = TESForm::GetFormByNumericID(uiFormID);
                if (pQuestForm) {
                    const char *const sFormName = pQuestForm->GetFormEditorID();
                    BSsprintf(sBuffer, sizeof(sBuffer), "<nullptr alias> (%hu) on %squest %s (%08X)", usAliasID,
                              pQuestForm->GetFormTypeAsChar() == QUST_ID ? "" : "NON-", sFormName, uiFormID);
                } else {
                    BSsprintf(sBuffer, sizeof(sBuffer), "<nullptr alias> (%hu) on <nullptr quest> (%08X)", usAliasID, uiFormID);
                }
            } else {
                BSsprintf(sBuffer, sizeof(sBuffer), "<nullptr form> (%08X)", uiFormID);
            }
        }
    } else if (HandleIsInventoryID(auiHandle)) {
        unsigned int uiContainerID = GetContainerID(auiHandle);
        unsigned short usItemID = GetUniqueInventoryID(auiHandle);
        TESForm *pContainer = TESForm::GetFormByNumericID(uiContainerID);
        if (pContainer) {
            BSstrncpy(sNameBuffer, pContainer->GetFormEditorID(), sizeof(sNameBuffer) - 1);
            sNameBuffer[sizeof(sNameBuffer) - 1] = '\0';
            BSsprintf(sBuffer, sizeof(sBuffer), "Item %hu in container %s (%08X)", usItemID, sNameBuffer, pContainer->GetFormID());
        } else {
            BSsprintf(sBuffer, sizeof(sBuffer), "Item %hu in <nullptr container> (%08X)", usItemID, uiContainerID);
        }
    } else if (HandleIsActiveEffectID(auiHandle)) {
        unsigned int uiTargetID = GetEffectTargetID(auiHandle);
        unsigned short usEffectID = GetActiveEffectID(auiHandle);
        TESForm *pTarget = TESForm::GetFormByNumericID(uiTargetID);
        if (pTarget) {
            BSstrncpy(sNameBuffer, pTarget->GetFormEditorID(), sizeof(sNameBuffer) - 1);
            sNameBuffer[sizeof(sNameBuffer) - 1] = '\0';
            BSsprintf(sBuffer, sizeof(sBuffer), "Active effect %hu on %s (%08X)", usEffectID, sNameBuffer, pTarget->GetFormID());
        } else {
            BSsprintf(sBuffer, sizeof(sBuffer), "Active effect %hu on <nullptr actor> (%08X)", usEffectID, uiTargetID);
        }
    } else if (HandleIsInputEnableLayerID(auiHandle)) {
        unsigned int uiLayerID = GetInputEnableLayerID(auiHandle);
        BSTSmartPointer<BSInputEnableLayer> pEnableLayer;
        if (BSInputEnableManager::QInstance().GetLayer(uiLayerID, pEnableLayer) && pEnableLayer != 0) {
            BSFixedString sDebugName;
            pEnableLayer->GetDebugName(sDebugName);
            if (sDebugName.QEmpty())
                BSsprintf(sBuffer, sizeof(sBuffer), "Input enable layer <no name> (%08X)", uiLayerID);
            else
                BSsprintf(sBuffer, sizeof(sBuffer), "Input enable layer %s (%08X)", static_cast<const char *>(sDebugName), uiLayerID);
        } else {
            BSsprintf(sBuffer, sizeof(sBuffer), "Invalid input enable layer (%08X)", uiLayerID);
        }
    } else {
        BSsprintf(sBuffer, sizeof(sBuffer), "Unknown handle (%016I64X)", auiHandle);
    }
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1316);
    arsString << sBuffer;
}

unsigned __int64 HandlePolicy::GetHandleForFormID(unsigned int auiFormID) {
    return auiFormID | 0xFFFF00000000;
}

unsigned __int64 HandlePolicy::GetHandleForAliasID(unsigned short ausAliasID, unsigned int auiQuestID) {
    unsigned __int64 uiShiftedAlias = static_cast<unsigned __int64>(ausAliasID) << 32;
    return uiShiftedAlias | auiQuestID;
}

unsigned __int64 HandlePolicy::GetHandleForInventoryID(unsigned short ausUniqueID, unsigned int auiContainerFormID) {
    unsigned __int64 uiShiftedUniqueID = static_cast<unsigned __int64>(ausUniqueID) << 32;
    return uiShiftedUniqueID | auiContainerFormID | static_cast<unsigned __int64>(HANDLE_TYPE_INVENTORY_ID) << 48;
}

unsigned __int64 HandlePolicy::GetHandleForActiveEffectID(unsigned short ausEffectID, unsigned int auiTargetFormID) {
    unsigned __int64 uiShiftedEffectID = static_cast<unsigned __int64>(ausEffectID) << 32;
    return uiShiftedEffectID | auiTargetFormID | static_cast<unsigned __int64>(HANDLE_TYPE_ACTIVE_EFFECT_ID) << 48;
}

unsigned __int64 HandlePolicy::GetHandleForInputEnableLayerID(unsigned int auiLayerID) {
    return auiLayerID | 0x3000000000000;
}

void HandlePolicy::GetInventoryObjOrFormFromHandle(unsigned __int64 ahCObj, TESObjectREFR *&arpContainer, unsigned short &arusUniqueID,
                                                   TESForm *&arpForm) {
    arpContainer = 0;
    arusUniqueID = 0;
    arpForm = 0;
    if (HandleIsType(NO_FORM, ahCObj)) {
        if (HandleIsInventoryID(ahCObj)) {
            unsigned short usItemID = GetUniqueInventoryID(ahCObj);
            TESForm *pContainerForm = TESForm::GetFormByNumericID(GetContainerID(ahCObj));
            arpContainer = pContainerForm ? pContainerForm->IsReference() : 0;
            if (arpContainer)
                arusUniqueID = usItemID;
        } else {
            arpForm = static_cast<TESForm *>(GetObjectForHandle(NO_FORM, ahCObj));
            TESObjectREFR *const pRef = arpForm ? arpForm->IsReference() : 0;
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spContainer(
                BSPointerHandle<TESObjectREFR>(pRef ? pRef->QExtra().GetContainerReferenceHandle() : BSUntypedPointerHandle<21, 5>::hNull));
            if (spContainer != 0) {
                const BGSInventoryItem *const pInvItem = pRef ? spContainer->GetInventoryItem(pRef->GetObjectReference()) : 0;
                if (pInvItem) {
                    FindUniqueIDVisitor FindFunctor(pRef);
                    pInvItem->ForEachExtraList(FindFunctor);
                    arusUniqueID = FindFunctor.QFoundID();
                    if (arusUniqueID != 0) {
                        arpContainer = spContainer;
                        arpForm = 0;
                    }
                }
            }
        }
    }
}

void HandlePolicy::GetInventoryObjFromHandle(unsigned __int64 ahCObj, TESObjectREFR *&arpContainer, unsigned short &arusUniqueID,
                                             TESObjectREFR *&arpInWorldREFR) {
    arpContainer = 0;
    arusUniqueID = 0;
    arpInWorldREFR = 0;
    if (HandleIsType(REFR_ID, ahCObj)) {
        if (HandleIsInventoryID(ahCObj)) {
            unsigned short usItemID = GetUniqueInventoryID(ahCObj);
            TESForm *pContainerForm = TESForm::GetFormByNumericID(GetContainerID(ahCObj));
            arpContainer = pContainerForm ? pContainerForm->IsReference() : 0;
            if (arpContainer) {
                arusUniqueID = usItemID;
                arpInWorldREFR = GetInventoryObjectRefr(usItemID, GetContainerID(ahCObj));
            }
        } else {
            arpInWorldREFR = static_cast<TESObjectREFR *>(GetObjectForHandle(REFR_ID, ahCObj));
            if (arpInWorldREFR) {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spContainer(
                    arpInWorldREFR->QExtra().GetContainerReferenceHandle());
                const BGSInventoryItem *const pInvItem =
                    spContainer != 0 ? spContainer->GetInventoryItem(arpInWorldREFR->GetObjectReference()) : 0;
                if (pInvItem) {
                    FindUniqueIDVisitor FindFunctor(arpInWorldREFR);
                    pInvItem->ForEachExtraList(FindFunctor);
                    arusUniqueID = FindFunctor.QFoundID();
                    if (arusUniqueID != 0)
                        arpContainer = spContainer;
                }
            }
        }
    }
}

// Keeps the object until the next release of the handle, without counting it.
void HandlePolicy::TemporaryPersistHandle(unsigned __int64 auiHandle) {
    if (HandleIsType(REFR_ID, auiHandle) || HandleIsType(INPUT_ENABLE_LAYER_ID, auiHandle)) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1481);
        BSAutoLock<BSSpinLock> kLock(kPersistLock);
        unsigned int uiRefCount = 0;
        if (!kPersistRefCount.GetAt(auiHandle, uiRefCount) || uiRefCount == 0) {
            bool bWantPersist;
            if (kQueuedPromotes.GetAt(auiHandle, bWantPersist))
                kQueuedPromotes.Remove(auiHandle);
        }
        if (uiRefCount == 0) {
            uiRefCount = 0xFFFFFFFF;
            kPersistRefCount.SetAt(auiHandle, uiRefCount);
            PersistObject(auiHandle);
        }
    }
}

void HandlePolicy::UpdatePersistence() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1511);
    // the objects get promoted outside of the lock
    BSTHashMap<unsigned __int64, bool> kProcessingPromotes;
    {
        BSAutoLock<BSSpinLock> kLock(kPersistLock);
        kQueuedPromotes.Swap(kProcessingPromotes);
    }
    HandlePromoteFunctor PromoteFunctor;
    kProcessingPromotes.ConditionalRemove(PromoteFunctor);
    if (kProcessingPromotes.QSize() != 0) {
        // what could not be done yet is tried again the next time
        BSAutoLock<BSSpinLock> kLock(kPersistLock);
        if (kQueuedPromotes.QSize() == 0) {
            kProcessingPromotes.Swap(kQueuedPromotes);
        } else {
            MergeHandlePromoteFunctor MergePromoteFunctor(kQueuedPromotes);
            kProcessingPromotes.ClearEach(MergePromoteFunctor);
        }
    }
}

void HandlePolicy::DropAllPersistenceData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1557);
    BSAutoLock<BSSpinLock> kLock(kPersistLock);
    kPersistRefCount.Clear(false);
    kQueuedPromotes.Clear(false);
    kPersistedInputLayers.Clear(true);
}

void HandlePolicy::HandleSaveLoadRemap(unsigned int aOldFormID, unsigned int aNewFormID) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1569);
    BSAutoLock<BSSpinLock> Lock(RemapLock);
    ChangedFormIDs.SetAt(aOldFormID, aNewFormID);
}

unsigned int HandlePolicy::GetSaveRemappedFormID(unsigned int aSavedFormID) const {
    unsigned int RemappedID = aSavedFormID;
    BSAutoLock<BSSpinLock> Lock(RemapLock);
    ChangedFormIDs.GetAt(aSavedFormID, RemappedID);
    return RemappedID;
}

void HandlePolicy::DropSaveLoadRemapData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1588);
    BSAutoLock<BSSpinLock> Lock(RemapLock);
    ChangedFormIDs.Clear(false);
}

BaseHandleReaderWriter::BaseHandleReaderWriter(const BSScript::IObjectHandlePolicy &aHandlePolicy) : TheHandlePolicy(aHandlePolicy) {}

unsigned short BaseHandleReaderWriter::GetHandleVersion() const {
    return 2;
}

bool BaseHandleReaderWriter::WriteHandle(BSStorage &arkStorage, unsigned __int64 akObjHandle) const {
    unsigned short usSecondaryID = 0;
    unsigned int uiPrimaryID = 0;
    bool bPrimaryIDIsForm = true;
    if (HandleIsAliasOrForm(akObjHandle)) {
        usSecondaryID = GetAliasID(akObjHandle);
        uiPrimaryID = GetFormID(akObjHandle);
    } else if (HandleIsInventoryID(akObjHandle)) {
        usSecondaryID = GetUniqueInventoryID(akObjHandle);
        uiPrimaryID = GetContainerID(akObjHandle);
    } else if (HandleIsActiveEffectID(akObjHandle)) {
        usSecondaryID = GetActiveEffectID(akObjHandle);
        uiPrimaryID = GetEffectTargetID(akObjHandle);
    } else if (HandleIsInputEnableLayerID(akObjHandle)) {
        uiPrimaryID = GetInputEnableLayerID(akObjHandle);
        bPrimaryIDIsForm = false;
    }
    bool bRetVal = arkStorage.Write(GetType(akObjHandle)) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arkStorage.Write(usSecondaryID) == BSStorageDefs::NONE;
    if (bPrimaryIDIsForm)
        bRetVal = bRetVal && WriteFormID(arkStorage, uiPrimaryID);
    else
        bRetVal = bRetVal && arkStorage.Write(uiPrimaryID) == BSStorageDefs::NONE;
    return bRetVal;
}

bool BaseHandleReaderWriter::ReadHandle(const BSStorage &aStorage, unsigned __int64 &arObjHandle) const {
    unsigned __int64 uiEmptyHandle = TheHandlePolicy.EmptyHandle();
    unsigned __int64 uiValue = uiEmptyHandle;
    bool bReadHandleNoRemap = ReadHandleNoRemap(aStorage, uiValue);
    unsigned __int64 uiSaveRemappedHandle = TheHandlePolicy.GetSaveRemappedHandle(uiValue);
    arObjHandle = uiSaveRemappedHandle;
    if (uiSaveRemappedHandle == uiEmptyHandle)
        arObjHandle = uiValue;
    return bReadHandleNoRemap;
}

bool BaseHandleReaderWriter::ReadHandleNoRemap(const BSStorage &aStorage, unsigned __int64 &arObjHandle) const {
    unsigned short HandleType = 0;
    unsigned short SecondaryID = 0;
    unsigned int PrimaryID = 0;
    bool RetVal = aStorage.Read(HandleType) == BSStorageDefs::NONE;
    const bool PrimaryIDIsForm = HandleType != HANDLE_TYPE_INPUT_ENABLE_LAYER_ID;
    RetVal = RetVal && aStorage.Read(SecondaryID) == BSStorageDefs::NONE;
    if (PrimaryIDIsForm)
        RetVal = RetVal && ReadFormID(aStorage, PrimaryID);
    else
        RetVal = RetVal && aStorage.Read(PrimaryID) == BSStorageDefs::NONE;
    if (RetVal) {
        if (HandleType == HANDLE_TYPE_INVENTORY_ID)
            arObjHandle = HandlePolicy::GetHandleForInventoryID(SecondaryID, PrimaryID);
        else if (HandleType == HANDLE_TYPE_ACTIVE_EFFECT_ID)
            arObjHandle = HandlePolicy::GetHandleForActiveEffectID(SecondaryID, PrimaryID);
        else if (HandleType == HANDLE_TYPE_FORM_OR_ALIAS)
            arObjHandle = HandlePolicy::GetHandleForAliasID(SecondaryID, PrimaryID);
        else if (HandleType == HANDLE_TYPE_INPUT_ENABLE_LAYER_ID)
            arObjHandle = HandlePolicy::GetHandleForInputEnableLayerID(PrimaryID);
    } else {
        arObjHandle = TheHandlePolicy.EmptyHandle();
    }
    return RetVal;
}

DataFileHandleReaderWriter::DataFileHandleReaderWriter(TESFile &arDestFile, const BSScript::IObjectHandlePolicy &aHandlePolicy)
    : BaseHandleReaderWriter(aHandlePolicy), rkDestFile(arDestFile) {}

bool DataFileHandleReaderWriter::WriteFormID(BSStorage &arkStorage, unsigned int auiFormID) const {
    return arkStorage.Write(auiFormID) == BSStorageDefs::NONE;
}

bool DataFileHandleReaderWriter::ReadFormID(const BSStorage &arkStorage, unsigned int &aruiFormID) const {
    bool bRetVal = arkStorage.Read(aruiFormID) == BSStorageDefs::NONE;
    if (bRetVal)
        TESForm::AddCompileIndex(aruiFormID, &rkDestFile);
    else
        aruiFormID = 0;
    return bRetVal;
}

SaveFileHandleReaderWriter::SaveFileHandleReaderWriter(const BSScript::IObjectHandlePolicy &aHandlePolicy)
    : BaseHandleReaderWriter(aHandlePolicy) {}

bool SaveFileHandleReaderWriter::WriteFormID(BSStorage &arkStorage, unsigned int auiFormID) const {
    return WriteFormIDToSave(arkStorage, auiFormID);
}

bool SaveFileHandleReaderWriter::ReadFormID(const BSStorage &arkStorage, unsigned int &aruiFormID) const {
    return ReadFormIDFromSaveNoRemap(arkStorage, aruiFormID);
}

}  // namespace GameScript
