#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstset.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptcustomeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcustomeventhandler.local.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptCustomEventHandler.cpp"

namespace GameScript { namespace Internal {

CustomEventRelay::CustomEventRelay() {}

bool CustomEventRelay::QHasRelays() const {
    return EventsMap.QSize() != 0;
}

void CustomEventRelay::CustomEventToFunctionName(const BSFixedString &asEventName, BSFixedString &arsFunctionName) {
    BSStaticStringT<1024> sBuffer;
    sBuffer.SPrintF("::remote_%s", asEventName.QString());
    arsFunctionName << sBuffer.QString();
}

void CustomEventRelay::AddRelay(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apDestObj) {
    BSTSmartPointer<CustomEventTargets> pList;
    if (!EventsMap.GetAt(asEventName, pList) || !pList) {
        pList = BSTSmartPointer<CustomEventTargets>(new CustomEventTargets);
        EventsMap.SetAt(asEventName, pList);
    }
    pList->TargetsSet.AddElement(apDestObj);
}

void CustomEventRelay::RemoveRelay(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apDestObj) {
    BSTSmartPointer<CustomEventTargets> pList;
    if (EventsMap.GetAt(asEventName, pList) && pList) {
        pList->TargetsSet.RemoveElement(apDestObj);
        if (pList->TargetsSet.QSize() == 0)
            EventsMap.Remove(asEventName);
    }
}

void CustomEventRelay::RemoveAllRelays(const BSTSmartPointer<BSScript::Object> &apDestObj) {
    EventsMap.ConditionalRemove([&apDestObj](const BSFixedString &, const BSTSmartPointer<CustomEventTargets> &apTargets,
                                             bool &arbRemove) -> BSContainer::ForEachResult {
        arbRemove = apTargets == 0;
        if (!arbRemove) {
            apTargets->TargetsSet.RemoveElement(apDestObj);
            arbRemove = apTargets->TargetsSet.QSize() == 0;
        }
        return BSContainer::Continue;
    });
}

void CustomEventRelay::RelayEvent(const BSTSmartPointer<BSScript::Object> &apEventSource, const BSFixedString &asEventName,
                                  const BSScrapArray<BSScript::Variable> &aArgsA, BSScript::IVirtualMachine &arVM) const {
    BSTSmartPointer<CustomEventTargets> pTargetList;
    if (EventsMap.GetAt(asEventName, pTargetList) && pTargetList) {
        BSFixedString sFullEventName;
        BSTSmartPointer<BSScript::ObjectTypeInfo> pRootType;
        BSTSmartPointer<BSScript::Object> pCastedEventSource(apEventSource);

        pTargetList->TargetsSet.ForEach([&pRootType, &asEventName, &sFullEventName, &arVM, &apEventSource, &pCastedEventSource,
                                         &aArgsA](const BSTSmartPointer<BSScript::Object> &apTarget) -> BSContainer::ForEachResult {
            // the first target that has the function tells which script the sender is for all of them
            if (!pRootType) {
                CustomEventToFunctionName(asEventName, sFullEventName);
                BSTSmartPointer<BSScript::ObjectTypeInfo> pTargetType;
                apTarget->QObjectType(pTargetType);

                BSTSmartPointer<BSScript::IFunction> pFunction;
                while (pTargetType && !pRootType) {
                    if (pTargetType->GetStateFunction(BSScript::Constants::sEmptyStateNameC, sFullEventName, pFunction, true) && pFunction &&
                        pFunction->GetParamCount() >= 1) {
                        BSFixedString sParamName;
                        BSScript::TypeInfo ParamType;
                        pFunction->GetParam(0, sParamName, ParamType);

                        BSTSmartPointer<BSScript::ObjectTypeInfo> pPotentialType(ParamType.GetObjectTypeInfo());
                        BSTSmartPointer<BSScript::Object> pCastedObject;
                        if (pPotentialType && arVM.CastObject(apEventSource, pPotentialType, pCastedObject) && pCastedObject) {
                            pRootType = pPotentialType;
                            pCastedEventSource = pCastedObject;
                        }
                    }
                    pTargetType->QParent(pTargetType);
                }
            }

            if (pRootType) {
                arVM.DispatchMethodCall(
                    apTarget, sFullEventName,
                    [&pCastedEventSource, &pRootType, &aArgsA, &arVM](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                        const bool bRetVal = pCastedEventSource != 0;
                        if (bRetVal) {
                            // the sender, then all arguments of the event in one array
                            arArgs.SetSize(2);
                            BSScript::Variable SourceObj;
                            SourceObj.FromObject(pCastedEventSource, pRootType);
                            arArgs[0] = SourceObj;
                            arArgs[1] = BSScript::TypeTraits<BSScript::ArrayWrapper<BSScript::Variable>>::CreateVarFromValue(
                                BSScript::ArrayWrapper<BSScript::Variable>(aArgsA, arVM), arVM);
                        }
                        return bRetVal;
                    });
            }
            return BSContainer::Continue;
        });
    }
}

void CustomEventRelay::PreSave(BSScript::IVMSaveLoadInterface &arSaveLoadInterface) const {
    EventsMap.ForEach([&arSaveLoadInterface](const BSFixedString &asEventName,
                                             const BSTSmartPointer<CustomEventTargets> &) -> BSContainer::ForEachResult {
        arSaveLoadInterface.GetWritableStringTable().AddToStringTable(asEventName);
        return BSContainer::Continue;
    });
}

bool CustomEventRelay::Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const {
    bool bRetVal = arStorage.Write(EventsMap.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        auto saveRelayFunctor = [&bRetVal, &aSaveLoadInterface, &arStorage](
                                    const BSFixedString &asEventName,
                                    const BSTSmartPointer<CustomEventTargets> &apTargets) -> BSContainer::ForEachResult {
            bRetVal = bRetVal && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, asEventName);
            if (apTargets) {
                bRetVal = bRetVal && arStorage.Write(apTargets->TargetsSet.QSize()) == BSStorageDefs::NONE;
                auto saveTargetFunctor = [&bRetVal, &arStorage, &aSaveLoadInterface](
                                             const BSTSmartPointer<BSScript::Object> &apTarget) -> BSContainer::ForEachResult {
                    bRetVal = bRetVal && arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apTarget.GetPtr())) == BSStorageDefs::NONE;
                    return bRetVal ? BSContainer::Continue : BSContainer::Stop;
                };
                apTargets->TargetsSet.ForEach(saveTargetFunctor);
            } else {
                bRetVal = bRetVal && arStorage.Write(0u) == BSStorageDefs::NONE;
            }
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        };
        EventsMap.ForEach(saveRelayFunctor);
    }
    return bRetVal;
}

bool CustomEventRelay::SaveEmpty(BSStorage &arStorage) {
    return arStorage.Write(0u) == BSStorageDefs::NONE;
}

bool CustomEventRelay::Load(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                            BSScript::IVirtualMachine &arVM, bool &arbDataValid, BSTSmartPointer<CustomEventRelay> &arpNewRelay) {
    unsigned int uiEventCount = 0;
    bool bRetVal = aStorage.Read(uiEventCount) == BSStorageDefs::NONE;

    BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets>, BSTDefaultScatterTable> EventsMap(uiEventCount);
    for (unsigned int uiCurEvent = 0; uiCurEvent < uiEventCount && bRetVal; ++uiCurEvent) {
        BSFixedString sEventName;
        unsigned int uiTargetCount = 0;
        bRetVal = aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, sEventName) &&
                  aStorage.Read(uiTargetCount) == BSStorageDefs::NONE;

        BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> TargetSet(uiTargetCount);
        for (unsigned int uiCurTarget = 0; uiCurTarget < uiTargetCount && bRetVal; ++uiCurTarget) {
            unsigned __int64 uiObjHandle = 0;
            bRetVal = aStorage.Read(uiObjHandle) == BSStorageDefs::NONE;
            if (bRetVal) {
                BSTSmartPointer<BSScript::Object> pTargetObj;
                if (aSaveLoadInterface.GetObjectBySaveHandle(uiObjHandle, pTargetObj)) {
                    TargetSet.AddElement(pTargetObj);
                } else {
                    arVM.PostErrorToLogger(
                        [&uiObjHandle](BSFixedString &arsError) {
                            BSStaticStringT<1024> sBuffer;
                            sBuffer.SPrintF("Object save handle 0x%016I64X doesn't exist, custom event relay target will be dropped", uiObjHandle);
                            arsError << sBuffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                    arbDataValid = false;
                }
            }
        }

        if (bRetVal) {
            if (TargetSet.QSize() > 0) {
                BSTSmartPointer<CustomEventTargets> pTargetList(new CustomEventTargets);
                pTargetList->TargetsSet.Swap(TargetSet);
                EventsMap.SetAt(sEventName, pTargetList);
            }
        } else {
            arVM.PostErrorToLogger("Failed to load event target list for event relay", BSScript::ErrorLogger::ERR_ERROR);
        }
    }

    if (bRetVal && EventsMap.QSize() > 0) {
        arpNewRelay = BSTSmartPointer<CustomEventRelay>(new CustomEventRelay);
        arpNewRelay->EventsMap.Swap(EventsMap);
    }
    return bRetVal;
}

void CustomEventRelay::DumpReceiversToLog(const char *apLinePrefix, BSScript::ErrorLogger &arLogger) const {
    EventsMap.ForEach([apLinePrefix, &arLogger](const BSFixedString &aEventName,
                                                const BSTSmartPointer<CustomEventTargets> &aspTargets) -> BSContainer::ForEachResult {
        if (aspTargets) {
            aspTargets->TargetsSet.ForEach(
                [apLinePrefix, &arLogger, &aEventName](const BSTSmartPointer<BSScript::Object> &aspTargetObj) -> BSContainer::ForEachResult {
                    if (aspTargetObj) {
                        arLogger.PostError(
                            [apLinePrefix, &aEventName, &aspTargetObj](BSFixedString &arMessage) {
                                char pTargetName[1024];
                                aspTargetObj->CastToString(pTargetName, sizeof(pTargetName), false);

                                BSStaticStringT<1024> buffer;
                                buffer.SPrintF("%s%s listening for event %s", apLinePrefix, pTargetName, aEventName.QString());
                                arMessage << buffer.QString();
                            },
                            BSScript::ErrorLogger::ERR_INFO);
                    }
                    return BSContainer::Continue;
                });
        }
        return BSContainer::Continue;
    });
}

void CustomEventRelay::DumpEventInformationToLog(const char *apLinePrefix, const BSTSmartPointer<BSScript::Object> &aspSender,
                                                 const unsigned __int64 aTargetObj, const BSFixedString &aScriptName,
                                                 BSScript::ErrorLogger &arLogger) const {
    EventsMap.ForEach([apLinePrefix, &aspSender, aTargetObj, &aScriptName, &arLogger](
                          const BSFixedString &aEventName, const BSTSmartPointer<CustomEventTargets> &aspTargets) -> BSContainer::ForEachResult {
        if (aspTargets) {
            aspTargets->TargetsSet.ForEach([apLinePrefix, &aspSender, aTargetObj, &aScriptName, &arLogger, &aEventName](
                                               const BSTSmartPointer<BSScript::Object> &aspTargetObj) -> BSContainer::ForEachResult {
                if (aspTargetObj && aspTargetObj->GetHandle() == aTargetObj) {
                    // without a name, all scripts of the object
                    if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspTargetObj)) {
                        arLogger.PostError(
                            [apLinePrefix, &aEventName, &aspSender, &aspTargetObj](BSFixedString &arMessage) {
                                char pTargetName[1024];
                                aspTargetObj->CastToString(pTargetName, sizeof(pTargetName), false);

                                char pSourceName[1024];
                                if (aspSender)
                                    aspSender->CastToString(pSourceName, sizeof(pSourceName), false);
                                else
                                    strcpy_s(pSourceName, "<unknown>");

                                BSStaticStringT<1024> buffer;
                                buffer.SPrintF("%s%s listening for event %s from %s", apLinePrefix, pTargetName, aEventName.QString(), pSourceName);
                                arMessage << buffer.QString();
                            },
                            BSScript::ErrorLogger::ERR_INFO);
                    }
                }
                return BSContainer::Continue;
            });
        }
        return BSContainer::Continue;
    });
}

}}  // namespace GameScript::Internal

namespace GameScript {

CustomEventHandler::CustomEventHandler() {
    QGlobalScriptVM(pVM);
}

CustomEventHandler::~CustomEventHandler() {}

void CustomEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 492);
    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
    CustomEventRelays.Clear(false);
}

void CustomEventHandler::PreSave(BSScript::IVMSaveLoadInterface &arSaveLoadInterface) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 501);
    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
    auto preSaveFunctor = [&arSaveLoadInterface](const BSTSmartPointer<BSScript::Object> &,
                                                 const BSTSmartPointer<Internal::CustomEventRelay> &apRelay) -> BSContainer::ForEachResult {
        apRelay->PreSave(arSaveLoadInterface);
        return BSContainer::Continue;
    };
    CustomEventRelays.ForEach(preSaveFunctor);
}

bool CustomEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 538);
    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
    bool bRetVal = arStorage.Write(CustomEventRelays.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        auto saveFunctor = [&bRetVal, &arStorage,
                            &aSaveLoadInterface](const BSTSmartPointer<BSScript::Object> &apObject,
                                                 const BSTSmartPointer<Internal::CustomEventRelay> &apRelay) -> BSContainer::ForEachResult {
            bRetVal = bRetVal && arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObject.GetPtr())) == BSStorageDefs::NONE;
            if (apRelay)
                bRetVal = bRetVal && apRelay->Save(arStorage, aSaveLoadInterface);
            else
                bRetVal = bRetVal && Internal::CustomEventRelay::SaveEmpty(arStorage);
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        };
        CustomEventRelays.ForEach(saveFunctor);
    }
    return bRetVal;
}

bool CustomEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 586);
    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
    unsigned int uiRelayCount = 0;
    bool bRetVal = aStorage.Read(uiRelayCount) == BSStorageDefs::NONE;
    CustomEventRelays.Reserve(uiRelayCount);

    unsigned __int64 uiObjectID = 0;
    BSTSmartPointer<BSScript::Object> spObject;
    for (unsigned int uiCurRelay = 0; bRetVal && uiCurRelay < uiRelayCount; ++uiCurRelay) {
        bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
        if (bRetVal) {
            BSTSmartPointer<Internal::CustomEventRelay> spNewRelay;
            bool bRelayValid = true;
            bRetVal = Internal::CustomEventRelay::Load(aStorage, aSaveLoadInterface, *pVM, bRelayValid, spNewRelay);

            if (aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, spObject)) {
                // a relay whose targets are all gone is not worth keeping
                if (bRetVal && spNewRelay && spNewRelay->QHasRelays())
                    CustomEventRelays.SetAt(spObject, spNewRelay);
                arDataValid = arDataValid && bRelayValid;
            } else {
                arDataValid = false;
                pVM->PostErrorToLogger(
                    [&uiObjectID](BSFixedString &arsError) {
                        BSStaticStringT<1024> sBuffer;
                        sBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding custom event relay", uiObjectID);
                        arsError << sBuffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_ERROR);
            }
        }
    }
    return bRetVal;
}

bool CustomEventHandler::CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object> &apObject, const BSFixedString &asEventName) const {
    BSFixedString sFunctionName;
    Internal::CustomEventRelay::CustomEventToFunctionName(asEventName, sFunctionName);

    BSTSmartPointer<BSScript::ObjectTypeInfo> pCurType;
    apObject->QObjectType(pCurType);
    bool bHandles = false;
    BSTSmartPointer<BSScript::IFunction> pFunction;
    while (pCurType && !bHandles) {
        bHandles = pCurType->GetStateFunction(BSScript::Constants::sEmptyStateNameC, sFunctionName, pFunction, true) && pFunction;
        pCurType->QParent(pCurType);
    }
    return bHandles;
}

void CustomEventHandler::RegisterForCustomEvent(const BSTSmartPointer<BSScript::Object> &apEventSource, const BSFixedString &asEventName,
                                                const BSTSmartPointer<BSScript::Object> &apEventTarget) {
    if (apEventSource && apEventTarget && asEventName != BSFixedString::QEmptyString()) {
        BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
        BSTSmartPointer<Internal::CustomEventRelay> pRelay;
        if (!CustomEventRelays.GetAt(apEventSource, pRelay) || !pRelay) {
            pRelay = BSTSmartPointer<Internal::CustomEventRelay>(new Internal::CustomEventRelay);
            CustomEventRelays.SetAt(apEventSource, pRelay);
        }
        pRelay->AddRelay(asEventName, apEventTarget);
    }
}

void CustomEventHandler::UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object> &apEventSource, const BSFixedString &asEventName,
                                                  const BSTSmartPointer<BSScript::Object> &apEventTarget) {
    if (apEventSource && apEventTarget && asEventName != BSFixedString::QEmptyString()) {
        BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
        BSTSmartPointer<Internal::CustomEventRelay> pRelay;
        if (CustomEventRelays.GetAt(apEventSource, pRelay) && pRelay) {
            pRelay->RemoveRelay(asEventName, apEventTarget);
            if (!pRelay->QHasRelays())
                CustomEventRelays.Remove(apEventSource);
        }
    }
}

void CustomEventHandler::UnregisterForAllCustomEvents(const BSTSmartPointer<BSScript::Object> &apEventTarget) {
    if (apEventTarget) {
        BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
        CustomEventRelays.ConditionalRemove([&apEventTarget](const BSTSmartPointer<BSScript::Object> &,
                                                             const BSTSmartPointer<Internal::CustomEventRelay> &apRelay,
                                                             bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = apRelay == 0;
            if (!arbRemove) {
                apRelay->RemoveAllRelays(apEventTarget);
                arbRemove = !apRelay->QHasRelays();
            }
            return BSContainer::Continue;
        });
    }
}

void CustomEventHandler::SendCustomEvent(const BSTSmartPointer<BSScript::Object> &apEventSource, const BSFixedString &asEventName,
                                         const BSScrapArray<BSScript::Variable> &aArgsA) const {
    if (apEventSource && asEventName != BSFixedString::QEmptyString()) {
        BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
        BSTSmartPointer<Internal::CustomEventRelay> pRelay;
        if (CustomEventRelays.GetAt(apEventSource, pRelay) && pRelay)
            pRelay->RelayEvent(apEventSource, asEventName, aArgsA, *pVM);
    }
}

void CustomEventHandler::DumpPersistenceInformationToLog(const char *apLinePrefix, unsigned __int64 aObject,
                                                         BSScript::ErrorLogger &arLogger) const {
    DumpInformationToLogImpl(true, apLinePrefix, aObject, BSFixedString::QEmptyString(), arLogger);
}

void CustomEventHandler::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                   BSScript::ErrorLogger &arLogger) const {
    DumpInformationToLogImpl(false, apLinePrefix, aObject, aScriptName, arLogger);
}

void CustomEventHandler::DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char *apLinePrefix, unsigned __int64 aObject,
                                                  const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sCustom Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);
    CustomEventRelays.ForEach([aIncludePersistenceInfo, aObject, &aScriptName, &arLogger, &indentedPrefix](
                                  const BSTSmartPointer<BSScript::Object> &aspSender,
                                  const BSTSmartPointer<Internal::CustomEventRelay> &aspRelay) -> BSContainer::ForEachResult {
        // what listens to an object keeps it in memory
        if (aIncludePersistenceInfo && aspSender && aspSender->GetHandle() == aObject) {
            arLogger.PostError(
                [&aspSender, &indentedPrefix](BSFixedString &arMessage) {
                    char pSenderName[1024];
                    aspSender->CastToString(pSenderName, sizeof(pSenderName), false);

                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("%s%s has the following listening for events:", indentedPrefix.QString(), pSenderName);
                    arMessage << buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);

            if (aspRelay) {
                BSStaticStringT<64> receiverIndent;
                receiverIndent.SPrintF("%s\t", indentedPrefix.QString());
                aspRelay->DumpReceiversToLog(receiverIndent.QString(), arLogger);
            }
        }

        if (aspRelay) {
            aspRelay->DumpEventInformationToLog(indentedPrefix.QString(), aspSender, aObject,
                                                aIncludePersistenceInfo ? BSFixedString::QEmptyString() : aScriptName, arLogger);
        }
        return BSContainer::Continue;
    });
}

}  // namespace GameScript
