#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsmallsharedarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescriptfragmentsystem.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bgsgamescriptobjectbindpolicy.h"
#include "game/script/bgsgamescriptobjectbindpolicy.local.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgstesobjectrefrbindings.local.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/genericstack.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptObjectBindPolicy.cpp"

namespace GameScript { namespace {

ConvertPropertyFunctor::ConvertPropertyFunctor(unsigned __int64 ahCObjHandle, const BSTSmartPointer<BSScript::ObjectTypeInfo> &apObjType,
                                               BSScript::IVirtualMachine &arVM, BSScript::IVMObjectBindInterface *apBindInterface,
                                               bool abConstOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable> &arTargetMap)
    : hCObjHandle(ahCObjHandle), pObjType(apObjType), rVM(arVM), pBindInterface(apBindInterface), rTargetMap(arTargetMap),
      uiNonConvertedProperties(0), bConstOnly(abConstOnly) {}

unsigned int ConvertPropertyFunctor::QNonConvertedProperties() const {
    return uiNonConvertedProperties;
}

BSContainer::ForEachResult ConvertPropertyFunctor::operator()(const BSFixedString &asPropName,
                                                              const BSScript::BoundScript::SimpleValue &akValue) {
    if (akValue.QDiffType() != BSScript::BoundScript::DIFF_DELETE) {
        // the property can be one of a parent script
        BSScript::PropertyTypeInfo PropType = pObjType->GetProperty(asPropName, true);
        if (PropType.QType().GetRawType() == BSScript::TypeInfo::NONE) {
            BSTSmartPointer<BSScript::ObjectTypeInfo> pParentType;
            pObjType->QParent(pParentType);
            while (pParentType && PropType.QType().GetRawType() == BSScript::TypeInfo::NONE) {
                PropType = pParentType->GetProperty(asPropName, true);
                pParentType->QParent(pParentType);
            }
        }

        bool bConvertThisProperty = true;
        if (bConstOnly)
            bConvertThisProperty = PropType.QIsAutoProp() && pObjType->GetVariableIsConst(PropType.QAutoVarIndex(), true);

        if (bConvertThisProperty) {
            AutoMemContext tempMemContext(MC_VM_OBJECT, true, BS_FILE, 203);
            if (PropType.QType().GetRawType() != BSScript::TypeInfo::NONE) {
                BSScript::Variable NewVar;
                if (ConvertSimpleValueToVar(akValue, PropType.QType(), asPropName, "Property", NewVar))
                    rTargetMap.SetAt(asPropName, NewVar);
                else
                    ++uiNonConvertedProperties;
            } else {
                BSFixedString sObjAttachedToString;
                rVM.GetObjectHandlePolicy().ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                char sMsg[512];
                BSsprintf(sMsg, sizeof(sMsg),
                          "Property %s on script %s attached to %s cannot be initialized because the script no longer contains that property",
                          static_cast<const char *>(asPropName), static_cast<const char *>(pObjType->QName()),
                          static_cast<const char *>(sObjAttachedToString));
                rVM.PostErrorToLogger(sMsg, BSScript::ErrorLogger::ERR_WARNING);
                ++uiNonConvertedProperties;
            }
        } else {
            ++uiNonConvertedProperties;
        }
    } else {
        ++uiNonConvertedProperties;
    }
    return BSContainer::Continue;
}

bool ConvertPropertyFunctor::ConvertSimpleValueToVar(const BSScript::BoundScript::SimpleValue &aValue, const BSScript::TypeInfo &aDestType,
                                                     const BSFixedString &asPropName, const char *asElementErrorName,
                                                     BSScript::Variable &arVar) {
    bool bRetVal = true;
    if (aDestType.GetRawType() == aValue.QType()) {
        if (BSScript::TypeInfo::IsArrayType(aValue.QType())) {
            BSScrapArray<BSScript::BoundScript::SimpleValue> ElementValuesA;
            aValue.AsArray(ElementValuesA);
            BSTSmartPointer<BSScript::Array> pNewArray;
            if (rVM.CreateArray(aDestType, ElementValuesA.QSize(), pNewArray)) {
                int uiCurDest = 0;
                ElementValuesA.ForEach([&aDestType, &bRetVal, this, &asPropName, &pNewArray,
                                        &uiCurDest](const BSScript::BoundScript::SimpleValue &aCurValue) -> BSContainer::ForEachResult {
                    BSScript::Variable NewVar;
                    BSScript::TypeInfo ElementTypeInfo(aDestType, false);
                    bRetVal = ConvertSimpleValueToVar(aCurValue, ElementTypeInfo, asPropName, "Element of array in property", NewVar);
                    if (bRetVal)
                        pNewArray->GetElementViaIndex(uiCurDest) = NewVar;
                    ++uiCurDest;
                    return bRetVal ? BSContainer::Continue : BSContainer::Stop;
                });
                if (bRetVal) {
                    arVar = BSScript::Variable(aDestType);
                    arVar.FromArray(pNewArray);
                }
            } else {
                bRetVal = false;
                rVM.PostErrorToLogger(
                    [this, &asElementErrorName, &asPropName](BSFixedString &arsError) {
                        BSFixedString sObjAttachedToString;
                        rVM.GetObjectHandlePolicy().ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                        char sMsg[512];
                        BSsprintf(sMsg, sizeof(sMsg),
                                  "%s %s on script %s attached to %s cannot be bound because an array could not be created", asElementErrorName,
                                  static_cast<const char *>(asPropName), static_cast<const char *>(pObjType->QName()),
                                  static_cast<const char *>(sObjAttachedToString));
                        arsError << sMsg;
                    },
                    BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            switch (aValue.QType()) {
            case BSScript::TypeInfo::INT: {
                int iVal;
                aValue.AsInt(iVal);
                arVar = BSScript::TypeTraits<int>::CreateVarFromValue(iVal, rVM);
                break;
            }

            case BSScript::TypeInfo::FLOAT: {
                float fVal;
                aValue.AsFloat(fVal);
                arVar = BSScript::TypeTraits<float>::CreateVarFromValue(fVal, rVM);
                break;
            }

            case BSScript::TypeInfo::STRING: {
                BSFixedString sVal;
                aValue.AsString(sVal);
                arVar = BSScript::TypeTraits<BSFixedString>::CreateVarFromValue(sVal, rVM);
                break;
            }

            case BSScript::TypeInfo::BOOL: {
                bool bVal;
                aValue.AsBool(bVal);
                arVar = BSScript::TypeTraits<bool>::CreateVarFromValue(bVal, rVM);
                break;
            }

            case BSScript::TypeInfo::VAR:
                bRetVal = false;
                rVM.PostErrorToLogger(
                    [this, &asElementErrorName, &asPropName](BSFixedString &arsError) {
                        BSFixedString sObjAttachedToString;
                        rVM.GetObjectHandlePolicy().ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                        char sMsg[512];
                        BSsprintf(sMsg, sizeof(sMsg),
                                  "%s %s on script %s attached to %s cannot be bound because var type property values are unsupported in plugins",
                                  asElementErrorName, static_cast<const char *>(asPropName), static_cast<const char *>(pObjType->QName()),
                                  static_cast<const char *>(sObjAttachedToString));
                        arsError << sMsg;
                    },
                    BSScript::ErrorLogger::ERR_ERROR);
                break;

            case BSScript::TypeInfo::OBJECT: {
                BSScript::IObjectHandlePolicy &rHandlePolicy = rVM.GetObjectHandlePolicy();
                unsigned __int64 hObjHandle = rHandlePolicy.EmptyHandle();
                aValue.AsObjectHandle(hObjHandle);
                BSTSmartPointer<BSScript::ObjectTypeInfo> pDestObjType(aDestType.GetObjectTypeInfo());
                BSFixedString sDestObjTypeName(pDestObjType->QName());
                if (hObjHandle != rHandlePolicy.EmptyHandle()) {
                    BSTSmartPointer<BSScript::Object> pObj;
                    rVM.FindBoundObject(hObjHandle, static_cast<const char *>(sDestObjTypeName), false, pObj, false);
                    if (!pObj) {
                        // no script of that type on the object yet: it gets one, if its base type allows that
                        unsigned int uiTypeID = 0;
                        if (rVM.GetTypeIDForScriptObject(sDestObjTypeName, uiTypeID) &&
                            pBindInterface->TypeCanBeBound(sDestObjTypeName, hObjHandle)) {
                            if (rVM.CreateObject(sDestObjTypeName, pObj)) {
                                rVM.GetObjectBindPolicy().BindObject(pObj, hObjHandle);
                            } else {
                                bRetVal = false;
                                rVM.PostErrorToLogger(
                                    [&rHandlePolicy, this, &asElementErrorName, &asPropName, &sDestObjTypeName](BSFixedString &arsError) {
                                        BSFixedString sObjAttachedToString;
                                        rHandlePolicy.ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                                        char sMsg[512];
                                        BSsprintf(sMsg, sizeof(sMsg),
                                                  "%s %s on script %s attached to %s cannot be bound because an object of type %s could not be "
                                                  "created",
                                                  asElementErrorName, static_cast<const char *>(asPropName),
                                                  static_cast<const char *>(pObjType->QName()), static_cast<const char *>(sObjAttachedToString),
                                                  static_cast<const char *>(sDestObjTypeName));
                                        arsError << sMsg;
                                    },
                                    BSScript::ErrorLogger::ERR_ERROR);
                            }
                        } else {
                            bRetVal = false;
                            rVM.PostErrorToLogger(
                                [&rHandlePolicy, &hObjHandle, this, &asElementErrorName, &asPropName](BSFixedString &arsError) {
                                    BSFixedString sObjToBindString;
                                    rHandlePolicy.ConvertHandleToString(hObjHandle, sObjToBindString);
                                    BSFixedString sObjAttachedToString;
                                    rHandlePolicy.ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                                    char sMsg[512];
                                    BSsprintf(sMsg, sizeof(sMsg),
                                              "%s %s on script %s attached to %s cannot be bound because %s is not the right type",
                                              asElementErrorName, static_cast<const char *>(asPropName),
                                              static_cast<const char *>(pObjType->QName()), static_cast<const char *>(sObjAttachedToString),
                                              static_cast<const char *>(sObjToBindString));
                                    arsError << sMsg;
                                },
                                BSScript::ErrorLogger::ERR_ERROR);
                        }
                    }

                    if (pObj) {
                        arVar = BSScript::Variable(BSScript::TypeInfo(pDestObjType, false));
                        arVar.FromObject(pObj);
                    }
                } else {
                    arVar = BSScript::Variable(BSScript::TypeInfo(pDestObjType, false));
                }
                break;
            }

            case BSScript::TypeInfo::STRUCT: {
                BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> StructElements;
                aValue.AsStruct(StructElements);
                BSTSmartPointer<BSScript::StructTypeInfo> pStructType(aDestType.GetStructTypeInfo());
                BSTSmartPointer<BSScript::Struct> pNewStruct;
                if (rVM.CreateStruct(pStructType->QName(), pNewStruct)) {
                    StructElements.ForEach([&pStructType, &bRetVal, this, &asPropName, &pNewStruct, &asElementErrorName](
                                               const BSFixedString &asElementName,
                                               const BSScript::BoundScript::SimpleValue &aElementValue) -> BSContainer::ForEachResult {
                        unsigned int uiIndex = pStructType->GetVariableIndex(asElementName);
                        if (uiIndex != 0xFFFFFFFF) {
                            BSScript::TypeInfo ElementType = pStructType->GetVariable(asElementName, true);
                            BSScript::Variable ElementVar;
                            bRetVal = ConvertSimpleValueToVar(aElementValue, ElementType, asPropName, "Struct variable of property", ElementVar);
                            if (bRetVal)
                                pNewStruct->GetVariableViaIndex(uiIndex) = ElementVar;
                        } else {
                            // the struct has changed since the plugin was saved
                            rVM.PostErrorToLogger(
                                [&](BSFixedString &arsError) {
                                    BSFixedString sObjAttachedToString;
                                    rVM.GetObjectHandlePolicy().ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                                    char sMsg[512];
                                    BSsprintf(sMsg, sizeof(sMsg),
                                              "warning: %s %s on script %s attached to %s has a value for variable %s on struct %s, but the struct no longer contains that variable. Skipping.",
                                              asElementErrorName, static_cast<const char *>(asPropName),
                                              static_cast<const char *>(pObjType->QName()), static_cast<const char *>(sObjAttachedToString),
                                              static_cast<const char *>(asElementName), static_cast<const char *>(pStructType->QName()));
                                    arsError << sMsg;
                                },
                                BSScript::ErrorLogger::ERR_WARNING);
                        }
                        return bRetVal ? BSContainer::Continue : BSContainer::Stop;
                    });
                    if (bRetVal)
                        arVar = BSScript::TypeTraits<BSTSmartPointer<BSScript::Struct>>::CreateVarFromValue(pNewStruct, rVM);
                } else {
                    bRetVal = false;
                    rVM.PostErrorToLogger(
                        [this, &asElementErrorName, &asPropName, &pStructType](BSFixedString &arsError) {
                            BSFixedString sObjAttachedToString;
                            rVM.GetObjectHandlePolicy().ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                            char sMsg[512];
                            BSsprintf(sMsg, sizeof(sMsg),
                                      "%s %s on script %s attached to %s cannot be bound because a struct of type %s could not be created",
                                      asElementErrorName, static_cast<const char *>(asPropName), static_cast<const char *>(pObjType->QName()),
                                      static_cast<const char *>(sObjAttachedToString), static_cast<const char *>(pStructType->QName()));
                            arsError << sMsg;
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                }
                break;
            }
            }
        }
    } else {
        rVM.PostErrorToLogger(
            [this, &asElementErrorName, &asPropName](BSFixedString &arsError) {
                BSFixedString sObjAttachedToString;
                rVM.GetObjectHandlePolicy().ConvertHandleToString(hCObjHandle, sObjAttachedToString);
                char sMsg[512];
                BSsprintf(sMsg, sizeof(sMsg),
                          "%s %s on script %s attached to %s cannot be initialized because the value is the incorrect type", asElementErrorName,
                          static_cast<const char *>(asPropName), static_cast<const char *>(pObjType->QName()),
                          static_cast<const char *>(sObjAttachedToString));
                arsError << sMsg;
            },
            BSScript::ErrorLogger::ERR_ERROR);
        bRetVal = false;
    }
    return bRetVal;
}

RemoveDiskLoadedAliasFunctor::RemoveDiskLoadedAliasFunctor(BSScript::ObjectBindPolicy &arkBindPolicy,
                                                           const BSScript::IObjectHandlePolicy &arkHandlePolicy)
    : rkBindPolicy(arkBindPolicy), rkHandlePolicy(arkHandlePolicy) {}

BSContainer::ForEachResult RemoveDiskLoadedAliasFunctor::operator()(const BGSBaseAlias *apAlias) {
    if (apAlias) {
        unsigned __int64 hAlias = rkHandlePolicy.GetHandleForObject(ALIAS_ID, apAlias);
        rkBindPolicy.ClearDiskLoadedBoundInfo(hAlias);
    }
    return BSContainer::Continue;
}

// The NPC whose scripts an NPC gets through its templates
const TESNPC *GetScriptedNPCBase(const TESNPC *apNPC) {
    const TESNPC *pRetVal = apNPC;
    const TESNPC *pCurBase = apNPC;
    while (pCurBase && pCurBase->GetTemplateUseFlag(TESActorBaseData::TU_SCRIPT)) {
        TESForm *pTemplate = pCurBase->GetTemplateForm(TESActorBaseData::TU_SCRIPT);
        pCurBase = pTemplate && pTemplate->GetFormType() == NPC__ID ? static_cast<const TESNPC *>(pTemplate) : 0;
        if (pCurBase)
            pRetVal = pCurBase;
    }
    return pRetVal;
}

UniqueIDCompareFunctor::UniqueIDCompareFunctor(const unsigned short ausTargetID) : TargetID(ausTargetID) {}

bool UniqueIDCompareFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    unsigned short usItemID = 0;
    unsigned int uiContainerID = 0;
    arStack.QExtra().GetUniqueID(usItemID, uiContainerID);
    return usItemID == TargetID;
}

RemoveUniqueIDAndRefrFunctor::RemoveUniqueIDAndRefrFunctor() {
    bShouldSplitStacks = false;
}

void RemoveUniqueIDAndRefrFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    ExtraDataList &rExtra = arStack.QExtra();
    rExtra.RemoveExtra(EXTRA_UNIQUE_ID);
    if (rExtra.HasExtra(EXTRA_REFERENCE_HANDLE)) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> spRefr(rExtra.GetOriginalReferenceHandle());
        bool bRemoveExtra = spRefr == 0;
        if (!bRemoveExtra)
            bRemoveExtra = !spRefr->GetRefPersists();
        if (bRemoveExtra)
            rExtra.RemoveExtra(EXTRA_REFERENCE_HANDLE);
    }
}

}}  // namespace GameScript

namespace GameScript {

void ObjectBindPolicy::InitScripts(unsigned __int64 auiCObjHandle) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 640);
    BSScrapArray<BSScript::MergedBoundScript> kBoundInfo;
    GetBoundInfo(auiCObjHandle, kBoundInfo);
    InitScriptsImpl(auiCObjHandle, kBoundInfo, true);
}

void ObjectBindPolicy::InitInventoryItemScripts(unsigned __int64 auiInventoryObj, unsigned __int64 auiBaseObj) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 656);
    BSScrapArray<BSScript::MergedBoundScript> kBoundInfo;
    GetBoundInfo(auiBaseObj, kBoundInfo);
    InitScriptsImpl(auiInventoryObj, kBoundInfo, true);
}

// Objects can have properties with objects that are not loaded yet, so the properties are only set when all are there.
void ObjectBindPolicy::ResolveScriptProperties() {
    AutoMemContext tempMemContext(MC_VM_OBJECT, true, BS_FILE, 669);
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    bResolveCalled = true;
    bInitialLoadDone = true;

    InitQueuedObjects kInitFunctor(*this);
    kQueuedAliases.ForEach(kInitFunctor);
    kQueuedAliases.Clear(true);

    ResolveObjectListFunctor kResolveFunctor(*this);
    kQueuedObjects.ForEach(kResolveFunctor);
    kQueuedObjects.ClearEach(ClearQueuedObjects(), true);
}

void ObjectBindPolicy::StartSaveLoad() {
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    bResolveCalled = false;
    bIgnoringClear = true;
}

void ObjectBindPolicy::EndSaveLoad() {
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    bIgnoringClear = false;
    ResolveScriptProperties();
}

void ObjectBindPolicy::ResetAllScripts() {
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    InitQueuedObjects kInitFunctor(*this);
    kInitiallyLoadedObjects.ForEach(kInitFunctor);
}

void ObjectBindPolicy::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 721);
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    kQueuedObjects.ClearEach(ClearQueuedObjects(), true);
    kQueuedAliases.Clear(true);
}

void ObjectBindPolicy::ResolveNPCTemplate(unsigned __int64 auiNPCHandle) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    TESNPC *pNPC = static_cast<TESNPC *>(rHandlePolicy.GetObjectForHandle(NPC__ID, auiNPCHandle));
    if (pNPC && !pNPC->IsCreated()) {
        const TESNPC *pScriptedBase = GetScriptedNPCBase(pNPC);
        if (pScriptedBase && pScriptedBase != pNPC) {
            unsigned __int64 hBaseObjHandle = rHandlePolicy.GetHandleForObject(NPC__ID, pScriptedBase);
            BSScrapArray<BSTSmartPointer<BSScript::BoundScript>> kBoundInfo;
            GetBoundInfoDiff(hBaseObjHandle, kBoundInfo);
            AddBoundInfo(auiNPCHandle, kBoundInfo);
        }
    }
}

void ObjectBindPolicy::HandleObjectDeletion(unsigned __int64 auiCObjHandle) {
    pBindInterface->HandleCObjectDeletion(auiCObjHandle);
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    if (!kInitiallyLoadedObjects.GetIsElement(auiCObjHandle))
        ClearBoundInfo(auiCObjHandle);
}

void ObjectBindPolicy::EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle) {
    InitScripts(auiCObjHandle);

    // the script with the fragments of a form is not in its own list
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    if (rHandlePolicy.HandleIsType(0, auiCObjHandle)) {
        TESForm *pForm = static_cast<TESForm *>(rHandlePolicy.GetObjectForHandle(0, auiCObjHandle));
        if (pForm) {
            BSTSmartPointer<BSScript::BoundScript> pFragmentBindInfo;
            if (GameVM::QInstance().QFragmentSystem().GetFragmentBoundInfo(pForm->GetFormID(), pFragmentBindInfo) && pFragmentBindInfo) {
                BSScrapArray<BSScript::MergedBoundScript> FragmentScriptA(1);
                FragmentScriptA.Add(BSScript::MergedBoundScript(pFragmentBindInfo, BSTSmartPointer<BSScript::BoundScript>()));
                InitScriptsImpl(auiCObjHandle, FragmentScriptA, false);
            }
        }
    }
}

void ObjectBindPolicy::ObjectNoLongerNeeded(unsigned __int64 aCObjHandle) {
    RefrOrInventoryObj Refr(aCObjHandle);
    if (Refr.QReference())
        Refr.QReference()->SetFormRetainsID(false);

    if (IsInContainer(Refr)) {
        UniqueIDCompareFunctor findUniqueID(Refr.QUniqueID());
        RemoveUniqueIDAndRefrFunctor cleanItem;
        Refr.QContainer()->FindAndWriteStackDataForInventoryItem(findUniqueID, cleanItem, false);
    }
}

void ObjectBindPolicy::AddBoundInfoImpl(unsigned __int64 auiCObjHandle) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    if (auiCObjHandle != rHandlePolicy.EmptyHandle() && !rHandlePolicy.HasParent(auiCObjHandle)) {
        InitScripts(auiCObjHandle);
    } else {
        BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
        if (!bInitialLoadDone && !kInitiallyLoadedObjects.GetIsElement(auiCObjHandle)) {
            AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 837);
            kInitiallyLoadedObjects.AddElement(auiCObjHandle);
        }
    }
}

void ObjectBindPolicy::ClearBoundInfoImpl(unsigned __int64 auiCObjHandle) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 848);
    BSScript::IObjectHandlePolicy &rObjHandlePolicy = pVM->GetObjectHandlePolicy();
    BSAutoLock<BSSpinLock> kLock(kQueueLock);
    if (auiCObjHandle != rObjHandlePolicy.EmptyHandle() && !rObjHandlePolicy.HasParent(auiCObjHandle)) {
        QueuedObjectArray QueuedArray;
        if (kQueuedObjects.RemoveAt(auiCObjHandle, QueuedArray))
            QueuedArray.Clear();
    }

    unsigned int uiExistingAlias = Find(kQueuedAliases, auiCObjHandle);
    if (uiExistingAlias != 0xFFFFFFFF)
        kQueuedAliases.Remove(uiExistingAlias);
}

void ObjectBindPolicy::ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle) {
    BSScript::IObjectHandlePolicy &rObjHandlePolicy = pVM->GetObjectHandlePolicy();
    if (rObjHandlePolicy.HandleIsType(0, auiCObjHandle)) {
        TESForm *pForm = static_cast<TESForm *>(rObjHandlePolicy.GetObjectForHandle(0, auiCObjHandle));
        if (pForm)
            GameVM::QInstance().QFragmentSystem().ClearFragments(pForm->GetFormID());
    }

    if (rObjHandlePolicy.HandleIsType(QUST_ID, auiCObjHandle)) {
        TESQuest *pQuest = static_cast<TESQuest *>(rObjHandlePolicy.GetObjectForHandle(QUST_ID, auiCObjHandle));
        if (pQuest) {
            RemoveDiskLoadedAliasFunctor kFunctor(*this, rObjHandlePolicy);
            pQuest->ForEachAlias(kFunctor);
        }
    }

    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 893);
    BSAutoLock<BSSpinLock> kLock(kQueueLock);
    if (auiCObjHandle != rObjHandlePolicy.EmptyHandle() && !rObjHandlePolicy.HasParent(auiCObjHandle)) {
        QueuedObjectArray QueuedArray;
        if (kQueuedObjects.RemoveAt(auiCObjHandle, QueuedArray))
            QueuedArray.Clear();
    }

    unsigned int uiExistingAlias = Find(kQueuedAliases, auiCObjHandle);
    if (uiExistingAlias != 0xFFFFFFFF)
        kQueuedAliases.Remove(uiExistingAlias);
}

void ObjectBindPolicy::ClearAllBoundInfoImpl() {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 917);
    BSAutoLock<BSSpinLock> kLock(kQueueLock);
    kQueuedObjects.ClearEach(ClearQueuedObjects(), true);
    kQueuedAliases.Clear(true);
}

void ObjectBindPolicy::PostBindObject(unsigned __int64 aCObjHandle) const {
    BSScript::IObjectHandlePolicy &rObjHandlePolicy = pVM->GetObjectHandlePolicy();
    TESObjectREFR *pRefr = static_cast<TESObjectREFR *>(rObjHandlePolicy.GetObjectForHandle(REFR_ID, aCObjHandle));
    if (pRefr)
        pRefr->SetFormRetainsID(true);
}

void ObjectBindPolicy::ReadExtraInfo(unsigned __int64 auiCObjHandle, unsigned short ausHandleVersion,
                                     const BSScript::IHandleReaderWriter &akHandleReaderWriter, const BSStorage &akStorage) {
    BSScript::IObjectHandlePolicy &rObjHandlePolicy = pVM->GetObjectHandlePolicy();
    if (rObjHandlePolicy.HandleIsType(0, auiCObjHandle)) {
        TESForm *pForm = static_cast<TESForm *>(rObjHandlePolicy.GetObjectForHandle(0, auiCObjHandle));
        if (pForm) {
            unsigned int uiFormID = pForm->GetFormID();
            if (pForm->GetFormType() == QUST_ID) {
                unsigned char ucVersion = 0;
                akStorage.Read(ucVersion);
                if (ucVersion >= 2) {
                    ReadQuestFragmentExtraInfo(uiFormID, ucVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
                    ReadAliases(akHandleReaderWriter, ausHandleVersion, akStorage);
                } else {
                    pVM->PostErrorToLogger("Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
                }
            } else if (pForm->GetFormType() == INFO_ID) {
                unsigned char ucVersion = 0;
                akStorage.Read(ucVersion);
                if (ucVersion >= 2)
                    ReadTopicInfoFragmentExtraInfo(uiFormID, ucVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
                else
                    pVM->PostErrorToLogger("Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
            } else if (pForm->GetFormType() == SCEN_ID) {
                unsigned char ucVersion = 0;
                akStorage.Read(ucVersion);
                if (ucVersion >= 2)
                    ReadSceneFragmentExtraInfo(uiFormID, ucVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
                else
                    pVM->PostErrorToLogger("Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
            } else if (pForm->GetFormType() == PACK_ID) {
                unsigned char ucVersion = 0;
                akStorage.Read(ucVersion);
                if (ucVersion >= 2)
                    ReadPackageFragmentExtraInfo(uiFormID, ucVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
                else
                    pVM->PostErrorToLogger("Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
            } else if (pForm->GetFormType() == PERK_ID) {
                unsigned char ucVersion = 0;
                akStorage.Read(ucVersion);
                if (ucVersion >= 2)
                    ReadPerkFragmentExtraInfo(uiFormID, ucVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
                else
                    pVM->PostErrorToLogger("Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
            } else if (pForm->GetFormType() == TERM_ID) {
                // terminals got fragments later
                unsigned char ucVersion = 0;
                akStorage.Read(ucVersion);
                ReadTerminalFragmentExtraInfo(uiFormID, ucVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
            }
        }
    }
}

bool ObjectBindPolicy::IsIgnoringClear() const {
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    return bIgnoringClear;
}

void ObjectBindPolicy::InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript> &aBoundInfoA,
                                       bool abCreateIfNecessary) {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    BSAutoLock<BSSpinLock> kAutoQueueLock(kQueueLock);
    QueuedObjectArray ObjectListA;
    kQueuedObjects.GetAt(auiObject, ObjectListA);

    BSTSmartPointer<BSScript::Object> pNewObj;
    bool bHasScripts = false;
    bool bHasAddOrEditScripts = false;
    bool bAddedQueuedObjects = false;
    for (const BSScript::MergedBoundScript &CurInfo : aBoundInfoA) {
        BSScript::BoundScript::DiffType eDiffType = CurInfo.GetDiffType();
        if (eDiffType != BSScript::BoundScript::DIFF_DELETE) {
            bHasScripts = true;
            bHasAddOrEditScripts =
                bHasAddOrEditScripts || eDiffType == BSScript::BoundScript::DIFF_ADD || eDiffType == BSScript::BoundScript::DIFF_EDIT;

            BSFixedString sScriptType(CurInfo.GetType());
            pVM->FindBoundObject(auiObject, static_cast<const char *>(sScriptType), true, pNewObj, true);
            if (!pNewObj) {
                if (abCreateIfNecessary) {
                    if (pBindInterface->TypeCanBeBound(sScriptType, auiObject)) {
                        if (pBindInterface->CreateObject(sScriptType, CurInfo.GetPropertyCount(), pNewObj)) {
                            pBindInterface->BindObject(pNewObj, auiObject, true);
                            if (bResolveCalled) {
                                ResolveProperties(auiObject, pNewObj, CurInfo, false);
                            } else {
                                bAddedQueuedObjects = true;
                                ObjectListA.Add(pNewObj, CurInfo);
                            }
                        }
                    } else if (rHandlePolicy.HandleIsType(ALIAS_ID, auiObject) && !bResolveCalled) {
                        // the quest of the alias may not be there yet: try again later
                        unsigned int uiExistingAlias = Find(kQueuedAliases, auiObject);
                        if (uiExistingAlias == 0xFFFFFFFF)
                            kQueuedAliases.Add(auiObject);
                    } else if (rHandlePolicy.HandleIsType(QUST_ID, auiObject) || rHandlePolicy.HandleIsType(INFO_ID, auiObject) ||
                               rHandlePolicy.HandleIsType(SCEN_ID, auiObject) || rHandlePolicy.HandleIsType(PACK_ID, auiObject) ||
                               rHandlePolicy.HandleIsType(ALIAS_ID, auiObject) || rHandlePolicy.HandleIsType(REFR_ID, auiObject) ||
                               rHandlePolicy.HandleIsType(ACTIVE_EFFECT_ID, auiObject) || rHandlePolicy.HandleIsType(PERK_ID, auiObject)) {
                        pVM->PostErrorToLogger(
                            [&rHandlePolicy, &auiObject, &sScriptType](BSFixedString &arsError) {
                                BSFixedString sObjName;
                                rHandlePolicy.ConvertHandleToString(auiObject, sObjName);
                                BSStaticStringT<512> sMsg;
                                sMsg.SPrintF("Unable to bind script %s to %s because their base types do not match",
                                             static_cast<const char *>(sScriptType), static_cast<const char *>(sObjName));
                                arsError << sMsg.QString();
                            },
                            BSScript::ErrorLogger::ERR_ERROR);
                    }
                }
            } else {
                // constant properties are not in the save, so an object that was loaded needs them again
                bool bAlreadyQueued = false;
                ObjectListA.ForEach([&bAlreadyQueued, &CurInfo](const QueuedObject &arObject) -> BSContainer::ForEachResult {
                    bAlreadyQueued = arObject.kBoundInfo.GetType() == CurInfo.GetType();
                    return bAlreadyQueued ? BSContainer::Stop : BSContainer::Continue;
                });
                if (!bAlreadyQueued)
                    ResolveProperties(auiObject, pNewObj, CurInfo, true);
            }
        }
    }

    if (bHasScripts) {
        TESForm *pForm = static_cast<TESForm *>(rHandlePolicy.GetObjectForHandle(0, auiObject));
        if (pForm) {
            pForm->SetFormRetainsID(true);
            if (bHasAddOrEditScripts && pForm->IsReference() && TESContainer::ContainerCanHoldForm(pForm))
                pForm->SetInGameFormFlags(8, true);
        }

        if (!bInitialLoadDone && !kInitiallyLoadedObjects.GetIsElement(auiObject)) {
            AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1171);
            kInitiallyLoadedObjects.AddElement(auiObject);
        }
    }

    if (bAddedQueuedObjects)
        kQueuedObjects.SetAt(auiObject, ObjectListA);
}

void ObjectBindPolicy::ResolveProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::Object> &akObject,
                                         const BSTSmartPointer<BSScript::BoundScript> &akBoundScript, bool abPostSaveConstOnly) {
    BSTScrapHashMap<BSFixedString, BSScript::Variable> kProperties;
    unsigned int uiNonConvertedProperties = 0;
    ConvertProperties(auiCObjTarget, akBoundScript, abPostSaveConstOnly, kProperties, uiNonConvertedProperties);
    pBindInterface->InitObjectProperties(akObject, kProperties, uiNonConvertedProperties, !abPostSaveConstOnly);
}

void ObjectBindPolicy::ResolveProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::Object> &akObject,
                                         const BSScript::MergedBoundScript &akBoundScript, bool abPostSaveConstOnly) {
    BSTScrapHashMap<BSFixedString, BSScript::Variable> kProperties(akBoundScript.GetMaxPropertyCount());
    unsigned int uiNonConvertedProperties = 0;
    ConvertProperties(auiCObjTarget, akBoundScript, abPostSaveConstOnly, kProperties, uiNonConvertedProperties);
    pBindInterface->InitObjectProperties(akObject, kProperties, uiNonConvertedProperties, !abPostSaveConstOnly);
}

void ObjectBindPolicy::ConvertProperties(unsigned __int64 auiCObjTarget, const BSTSmartPointer<BSScript::BoundScript> &akBoundScript,
                                         bool abConstOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable> &arkProperties,
                                         unsigned int &aruiNonConvertedProperties) const {
    AutoMemContext tempMemContext(MC_VM_OBJECT, true, BS_FILE, 1222);
    BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
    if (pVM->GetScriptObjectType(akBoundScript->QType(), pObjType) && pObjType) {
        BSTScrapHashMap<BSFixedString, BSScript::Variable> TempProperties(akBoundScript->QPropertyCount());
        ConvertPropertyFunctor kFunctor(auiCObjTarget, pObjType, *pVM, pBindInterface, abConstOnly, TempProperties);
        akBoundScript->ForEachProperty(kFunctor);
        arkProperties.Swap(TempProperties);
        aruiNonConvertedProperties = kFunctor.QNonConvertedProperties();
    } else {
        arkProperties.Clear();
        aruiNonConvertedProperties = 0;
    }
}

void ObjectBindPolicy::ConvertProperties(unsigned __int64 auiCObjTarget, const BSScript::MergedBoundScript &akBoundScript, bool abConstOnly,
                                         BSTScrapHashMap<BSFixedString, BSScript::Variable> &arkProperties,
                                         unsigned int &aruiNonConvertedProperties) const {
    AutoMemContext tempMemContext(MC_VM_OBJECT, true, BS_FILE, 1255);
    BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
    if (akBoundScript.QHasData() && pVM->GetScriptObjectType(akBoundScript.GetType(), pObjType) && pObjType) {
        BSTScrapHashMap<BSFixedString, BSScript::Variable> TempProperties(akBoundScript.GetPropertyCount());
        BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> kMergedProperties;
        akBoundScript.GetProperties(kMergedProperties);
        ConvertPropertyFunctor kFunctor(auiCObjTarget, pObjType, *pVM, pBindInterface, abConstOnly, TempProperties);
        kMergedProperties.ForEach(kFunctor);
        arkProperties.Swap(TempProperties);
        aruiNonConvertedProperties = kFunctor.QNonConvertedProperties();
    } else {
        arkProperties.Clear();
        aruiNonConvertedProperties = 0;
    }
}

void ObjectBindPolicy::ReadQuestFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                                  const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                                  const BSStorage &akStorage) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1292);
    FragmentSystem &rFragmentSystem = GameVM::QInstance().QFragmentSystem();

    unsigned short usFragmentCount = 0;
    akStorage.Read(usFragmentCount);
    if (ucVersion < 3) {
        // there was only the name of the script: read over it
        BSFixedString sAutoFragmentObj;
        ReadString(akStorage, sAutoFragmentObj);
    } else {
        BSTSmartPointer<BSScript::BoundScript> pFragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pFragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pFragmentScript);
    }

    unsigned int uiStageID = 0;
    unsigned int uiItemID = 0;
    BSFixedString sObjectName;
    BSFixedString sFunctionName;
    for (unsigned short usCurFragment = 0; usCurFragment < usFragmentCount; ++usCurFragment) {
        akStorage.Read(uiStageID);
        akStorage.Read(uiItemID);
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetQuestFragment(auiFormID, uiStageID, uiItemID, sObjectName, sFunctionName);
    }
}

void ObjectBindPolicy::ReadAliases(const BSScript::IHandleReaderWriter &arkHandleReaderWriter, unsigned short ausHandleVersion,
                                   const BSStorage &arkStorage) {
    unsigned short usCount = 0;
    arkStorage.Read(usCount);
    unsigned __int64 hAlias = pVM->GetObjectHandlePolicy().EmptyHandle();
    for (unsigned short usCurAlias = 0; usCurAlias < usCount; ++usCurAlias) {
        ReadObjectHandle(arkStorage, arkHandleReaderWriter, ausHandleVersion, hAlias);
        LoadFromBoundInfoBuffer(hAlias, arkHandleReaderWriter, arkStorage);
    }
}

void ObjectBindPolicy::ReadTopicInfoFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                                      const BSScript::IHandleReaderWriter &akHandleReaderWriter,
                                                      unsigned short ausHandleVersion, const BSStorage &akStorage) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1352);
    FragmentSystem &rFragmentSystem = GameVM::QInstance().QFragmentSystem();

    unsigned char ucFlags = 0;
    akStorage.Read(ucFlags);
    if (ucVersion < 3) {
        BSFixedString sAutoFragmentObj;
        ReadString(akStorage, sAutoFragmentObj);
    } else {
        BSTSmartPointer<BSScript::BoundScript> pFragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pFragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pFragmentScript);
    }

    BSFixedString sObjectName, sFunctionName;
    if ((ucFlags & BEGIN_FRAGMENT_EXISTS) != 0) {
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetTopicInfoBeginFragment(auiFormID, sObjectName, sFunctionName);
    }
    if ((ucFlags & END_FRAGMENT_EXISTS) != 0) {
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetTopicInfoEndFragment(auiFormID, sObjectName, sFunctionName);
    }
}

void ObjectBindPolicy::ReadSceneFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                                  const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                                  const BSStorage &akStorage) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1393);
    FragmentSystem &rFragmentSystem = GameVM::QInstance().QFragmentSystem();

    unsigned char ucFlags = 0;
    akStorage.Read(ucFlags);
    if (ucVersion < 3) {
        BSFixedString sAutoFragmentObj;
        ReadString(akStorage, sAutoFragmentObj);
    } else {
        BSTSmartPointer<BSScript::BoundScript> pFragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pFragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pFragmentScript);
    }

    BSFixedString sObjectName, sFunctionName;
    if ((ucFlags & BEGIN_FRAGMENT_EXISTS) != 0) {
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetSceneBeginFragment(auiFormID, sObjectName, sFunctionName);
    }
    if ((ucFlags & END_FRAGMENT_EXISTS) != 0) {
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetSceneEndFragment(auiFormID, sObjectName, sFunctionName);
    }

    unsigned short usFragmentCount = 0;
    akStorage.Read(usFragmentCount);
    unsigned int uiIndex = 0;
    unsigned char ucType = 0;
    for (unsigned short usCurFragment = 0; usCurFragment < usFragmentCount; ++usCurFragment) {
        akStorage.Read(ucType);
        akStorage.Read(uiIndex);
        ReadFragment(akStorage, sObjectName, sFunctionName);
        switch (ucType) {
        case SCENE_ACTION_FRAGMENT:
            rFragmentSystem.SetSceneActionFragment(auiFormID, uiIndex, sObjectName, sFunctionName);
            break;
        case SCENE_BEGIN_PHASE_FRAGMENT:
            rFragmentSystem.SetScenePhaseBeginFragment(auiFormID, uiIndex, sObjectName, sFunctionName);
            break;
        case SCENE_END_PHASE_FRAGMENT:
            rFragmentSystem.SetScenePhaseEndFragment(auiFormID, uiIndex, sObjectName, sFunctionName);
            break;
        }
    }
}

void ObjectBindPolicy::ReadPackageFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                                    const BSScript::IHandleReaderWriter &akHandleReaderWriter,
                                                    unsigned short ausHandleVersion, const BSStorage &akStorage) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1461);
    FragmentSystem &rFragmentSystem = GameVM::QInstance().QFragmentSystem();

    unsigned char ucFlags = 0;
    akStorage.Read(ucFlags);
    if (ucVersion < 3) {
        BSFixedString sAutoFragmentObj;
        ReadString(akStorage, sAutoFragmentObj);
    } else {
        BSTSmartPointer<BSScript::BoundScript> pFragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pFragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pFragmentScript);
    }

    BSFixedString sObjectName, sFunctionName;
    if ((ucFlags & PACK_BEGIN_FRAGMENT_EXISTS) != 0) {
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetPackageBeginFragment(auiFormID, sObjectName, sFunctionName);
    }
    if ((ucFlags & PACK_END_FRAGMENT_EXISTS) != 0) {
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetPackageEndFragment(auiFormID, sObjectName, sFunctionName);
    }
    if ((ucFlags & PACK_CHANGE_FRAGMENT_EXISTS) != 0) {
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetPackageChangeFragment(auiFormID, sObjectName, sFunctionName);
    }
}

void ObjectBindPolicy::ReadPerkFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion,
                                                 const BSScript::IHandleReaderWriter &akHandleReaderWriter, unsigned short ausHandleVersion,
                                                 const BSStorage &akStorage) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1507);
    FragmentSystem &rFragmentSystem = GameVM::QInstance().QFragmentSystem();

    if (ucVersion < 3) {
        BSFixedString sAutoFragmentObj;
        ReadString(akStorage, sAutoFragmentObj);
    } else {
        BSTSmartPointer<BSScript::BoundScript> pFragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pFragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pFragmentScript);
    }

    BSFixedString sObjectName, sFunctionName;
    unsigned short usFragmentCount = 0;
    akStorage.Read(usFragmentCount);
    unsigned int uiEntryID = 0;
    for (unsigned short usCurFragment = 0; usCurFragment < usFragmentCount; ++usCurFragment) {
        akStorage.Read(uiEntryID);
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetPerkEntryFragment(auiFormID, uiEntryID, sObjectName, sFunctionName);
    }
}

void ObjectBindPolicy::ReadTerminalFragmentExtraInfo(unsigned int auiFormID, unsigned char,
                                                     const BSScript::IHandleReaderWriter &akHandleReaderWriter,
                                                     unsigned short ausHandleVersion, const BSStorage &akStorage) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1547);
    FragmentSystem &rFragmentSystem = GameVM::QInstance().QFragmentSystem();

    BSTSmartPointer<BSScript::BoundScript> pFragmentScript;
    ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pFragmentScript);
    rFragmentSystem.SetFragmentBoundInfo(auiFormID, pFragmentScript);

    BSFixedString sObjectName, sFunctionName;
    unsigned short usFragmentCount = 0;
    akStorage.Read(usFragmentCount);
    unsigned int uiMenuItemID = 0;
    for (unsigned short usCurFragment = 0; usCurFragment < usFragmentCount; ++usCurFragment) {
        akStorage.Read(uiMenuItemID);
        ReadFragment(akStorage, sObjectName, sFunctionName);
        rFragmentSystem.SetTerminalMenuItemFragment(auiFormID, uiMenuItemID, sObjectName, sFunctionName);
    }
}

void ObjectBindPolicy::ReadFragment(const BSStorage &akStorage, BSFixedString &arsObjName, BSFixedString &arsFuncName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 1573);
    unsigned char ucUnused;
    akStorage.Read(ucUnused);
    ReadString(akStorage, arsObjName);
    ReadString(akStorage, arsFuncName);
}

BSContainer::ForEachResult ObjectBindPolicy::ResolveQueuedObjectFunctor::operator()(const QueuedObject &arQueuedObj) {
    if (arQueuedObj.kCreatedObject && arQueuedObj.kBoundInfo.QHasData())
        rObjBindPolicy.ResolveProperties(kHandle, arQueuedObj.kCreatedObject, arQueuedObj.kBoundInfo, false);
    return BSContainer::Continue;
}

BSContainer::ForEachResult ObjectBindPolicy::ResolveObjectListFunctor::operator()(unsigned __int64 akHandle,
                                                                                  const BSTSmallSharedArray<QueuedObject> &akList) {
    ResolveQueuedObjectFunctor kFunctor(akHandle, rObjBindPolicy);
    akList.ForEach(kFunctor);
    return BSContainer::Continue;
}

BSContainer::ForEachResult ObjectBindPolicy::InitQueuedObjects::operator()(unsigned __int64 akHandle) {
    rObjBindPolicy.InitScripts(akHandle);
    return BSContainer::Continue;
}

void ObjectBindPolicy::ClearQueuedObjects::operator()(unsigned __int64, const BSTSmallSharedArray<QueuedObject> &arValue) const {
    BSTSmallSharedArray<QueuedObject> ToClear(arValue);
    ToClear.Clear();
}

}  // namespace GameScript
