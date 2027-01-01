#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsmenu/ui.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/interface/menus/looksmenu.h"
#include "game/misc/chargenutils.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.local.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptMenuEventHandler.cpp"

namespace GameScript { namespace {

const BSFixedString sOnMenuOpenCloseEventC("OnMenuOpenCloseEvent");
const BSFixedString sOnLooksMenuEventC("OnLooksMenuEvent");
const BSFixedString sOnTutorialEventC("OnTutorialEvent");

// Takes an object out of the list of one event, or out of all lists if the name is empty.
template <class T>
void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object> &apObject, const BSFixedString &asEventName,
                            BSTHashMap<BSFixedString, BSTSmartPointer<T>, BSTDefaultScatterTable> &arMap) {
    if (asEventName != BSFixedString::QEmptyString()) {
        BSTSmartPointer<T> pList;
        if (arMap.GetAt(asEventName, pList)) {
            bool bCleanup = pList == 0;
            if (!bCleanup) {
                pList->RemoveAllRegistrations(apObject);
                bCleanup = pList->QEmpty();
            }
            if (bCleanup)
                arMap.Remove(asEventName);
        }
    } else {
        arMap.ConditionalRemove(
            [&apObject](const BSFixedString &, const BSTSmartPointer<T> &apList, bool &arbRemove) -> BSContainer::ForEachResult {
                arbRemove = true;
                if (apList) {
                    apList->RemoveAllRegistrations(apObject);
                    arbRemove = apList->QEmpty();
                }
                return BSContainer::Continue;
            });
    }
}

}}  // namespace GameScript

namespace GameScript { namespace Internal {

void EventRegistrationObjectList::AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister) {
    RegistrationSet.AddElement(apObjToRegister);
}

void EventRegistrationObjectList::RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister) {
    RegistrationSet.RemoveElement(apObjToUnregister);
}

void EventRegistrationObjectList::HandleEvent(BSScript::IVirtualMachine &aVM, const BSFixedString &arMenuName, bool abOpening) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 124);
    RegistrationSet.ForEach(
        [&aVM, &arMenuName, &abOpening](const BSTSmartPointer<BSScript::Object> &apObj) -> BSContainer::ForEachResult {
            if (apObj) {
                aVM.DispatchMethodCall(apObj, sOnMenuOpenCloseEventC,
                                       [&arMenuName, &aVM, &abOpening](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                                           AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 132);
                                           arArgs.SetSize(2);
                                           arArgs[0] = BSScript::TypeTraits<BSFixedString>::CreateVarFromValue(arMenuName, aVM);
                                           arArgs[1] = BSScript::TypeTraits<bool>::CreateVarFromValue(abOpening, aVM);
                                           return true;
                                       });
            }
            return BSContainer::Continue;
        });
}

void EventRegistrationObjectList::HandleEvent(BSScript::IVirtualMachine &aVM, const BSFixedString &arEventName,
                                              const BGSMessage *apAssocMessage) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 151);
    RegistrationSet.ForEach(
        [&aVM, &arEventName, &apAssocMessage](const BSTSmartPointer<BSScript::Object> &apObj) -> BSContainer::ForEachResult {
            if (apObj) {
                aVM.DispatchMethodCall(
                    apObj, sOnTutorialEventC, [&arEventName, &aVM, &apAssocMessage](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 159);
                        arArgs.SetSize(2);
                        arArgs[0] = BSScript::TypeTraits<BSFixedString>::CreateVarFromValue(arEventName, aVM);
                        arArgs[1] = BSScript::TypeTraits<const BGSMessage *>::CreateVarFromValue(apAssocMessage, aVM);
                        return true;
                    });
            }
            return BSContainer::Continue;
        });

    // a tutorial event comes only once
    RegistrationSet.Clear(false);
}

bool EventRegistrationObjectList::Save(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &,
                                       BSStorage &arStorage) const {
    return SaveSet(RegistrationSet, SortBySaveIDFunctor(aSaveLoadInterface),
                   [&arStorage, &aSaveLoadInterface](const BSTSmartPointer<BSScript::Object> &apObj) -> BSContainer::ForEachResult {
                       return arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObj.GetPtr())) == BSStorageDefs::NONE
                                  ? BSContainer::Continue
                                  : BSContainer::Stop;
                   },
                   arStorage);
}

bool EventRegistrationObjectList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptySet(arStorage);
}

bool EventRegistrationObjectList::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &,
                                       const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 206);
    return LoadSet(
        RegistrationSet,
        [&aStorage, &aSaveLoadInterface](BSTSmartPointer<BSScript::Object> &arpObj, bool &arKeyValid) -> bool {
            unsigned __int64 uiObjectID = 0;
            bool bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
            if (bRetVal) {
                if (!aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, arpObj)) {
                    arKeyValid = false;

                    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
                    QGlobalScriptVM(pVM);
                    pVM->PostErrorToLogger(
                        [&uiObjectID](BSFixedString &arsError) {
                            BSStaticStringT<1024> sBuffer;
                            sBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding menu open/close registrations", uiObjectID);
                            arsError << sBuffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_ERROR);
                }
            }
            return bRetVal;
        },
        aStorage, arDataValid);
}

void EventRegistrationObjectList::DumpEventInformationToLog(const char *apLinePrefix, const char *apEventMessage, const char *apEventData,
                                                            const unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                            BSScript::ErrorLogger &arLogger) const {
    RegistrationSet.ForEach([apLinePrefix, apEventMessage, apEventData, aObject, &aScriptName,
                             &arLogger](const BSTSmartPointer<BSScript::Object> &aspTargetObj) -> BSContainer::ForEachResult {
        if (aspTargetObj && aspTargetObj->GetHandle() == aObject) {
            // without a name, all scripts of the object
            if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspTargetObj)) {
                arLogger.PostError(
                    [apLinePrefix, apEventMessage, apEventData, &aspTargetObj](BSFixedString &arMessage) {
                        char pObjectName[1024];
                        aspTargetObj->CastToString(pObjectName, sizeof(pObjectName), false);

                        BSStaticStringT<1024> buffer;
                        buffer.SPrintF("%s%s is registered for %s \"%s\"", apLinePrefix, pObjectName, apEventMessage, apEventData);
                        arMessage << buffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_INFO);
            }
        }
        return BSContainer::Continue;
    });
}

}}  // namespace GameScript::Internal

namespace GameScript {

MenuEventHandler::MenuEventHandler() {
    QGlobalScriptVM(pVM);
}

MenuEventHandler::~MenuEventHandler() {}

void MenuEventHandler::RegisterForAllGameEvents() {
    if (UI::QInitialized()) {
        UI::QInstance().BSTEventSource<MenuOpenCloseEvent>::RegisterSink(this);
        UI::QInstance().BSTEventSource<TutorialEvent>::RegisterSink(this);
    }
    if (LooksMenuEventHelper::QInitialized())
        LooksMenuEventHelper::QInstance().RegisterSink(this);
}

void MenuEventHandler::UnregisterForAllGameEvents() {
    if (UI::QInitialized()) {
        UI::QInstance().BSTEventSource<MenuOpenCloseEvent>::UnregisterSink(this);
        UI::QInstance().BSTEventSource<TutorialEvent>::UnregisterSink(this);
    }
    if (LooksMenuEventHelper::QInitialized())
        LooksMenuEventHelper::QInstance().UnregisterSink(this);
}

void MenuEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 302);

    BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
    MenuOpenCloseEvents.Clear(false);

    BSAutoLock<BSSpinLock> looksAutoLock(LooksMenuEventLock);
    LooksMenuEventListeners.Clear(true);

    BSAutoLock<BSSpinLock> tutorialLock(TutorialEventLock);
    TutorialEventListeners.Clear(false);
}

bool MenuEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 322);

    auto eventDataCompare = [](const BSFixedString &arLeft, const BSFixedString &arRight) -> __int64 {
        return BSstricmp(arLeft.QString(), arRight.QString());
    };
    auto eventDataSave = [&arStorage](const BSFixedString &arString) -> bool {
        return arStorage.WriteString(arString.QString(), true) == BSStorageDefs::NONE;
    };
    bool bRetVal = true;
    auto listenerSaver = [&bRetVal, &arStorage,
                          &aSaveLoadInterface](BSTSmartPointer<BSScript::Object> apObj) -> BSContainer::ForEachResult {
        bRetVal = bRetVal && arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObj.GetPtr())) == BSStorageDefs::NONE;
        return bRetVal ? BSContainer::Continue : BSContainer::Stop;
    };

    {
        BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
        bRetVal = SaveMap(MenuOpenCloseEvents, eventDataCompare, eventDataSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    {
        BSAutoLock<BSSpinLock> looksAutoLock(LooksMenuEventLock);
        bRetVal = bRetVal && arStorage.Write(LooksMenuEventListeners.QSize()) == BSStorageDefs::NONE;
        if (bRetVal)
            LooksMenuEventListeners.ForEach(listenerSaver);
    }
    {
        BSAutoLock<BSSpinLock> tutorialLock(TutorialEventLock);
        bRetVal = SaveMap(TutorialEventListeners, eventDataCompare, eventDataSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    return bRetVal;
}

}  // namespace GameScript

namespace GameScript { namespace LoadGameHelper {

bool LoadListeners(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage,
                   BSTArray<BSTSmartPointer<BSScript::Object>> &arListenerArray, bool &arDataValid) {
    unsigned int uiCount = 0;
    bool bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
        unsigned __int64 uiObjectID;
        bRetVal = bRetVal && aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
        if (bRetVal) {
            BSTSmartPointer<BSScript::Object> pObj;
            if (aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, pObj))
                arListenerArray.Add(pObj);
            else
                arDataValid = false;
        }
    }
    return bRetVal;
}

}}  // namespace GameScript::LoadGameHelper

namespace GameScript {

bool MenuEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                const BSScript::IHandleReaderWriter &aHandleReaderWriter, const BSStorage &aStorage,
                                unsigned short aLoadedVersion, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 404);

    auto eventDataLoad = [&aStorage](BSFixedString &arString, bool &) -> bool {
        return aStorage.ReadString(arString, true) == BSStorageDefs::NONE;
    };

    bool bRetVal = true;
    {
        BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
        bRetVal = LoadMap(MenuOpenCloseEvents, eventDataLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }

    BSAutoLock<BSSpinLock> looksAutoLock(LooksMenuEventLock);
    LooksMenuEventListeners.Clear(true);
    if (aLoadedVersion >= 6)
        bRetVal = bRetVal && LoadGameHelper::LoadListeners(aSaveLoadInterface, aStorage, LooksMenuEventListeners, arDataValid);

    if (aLoadedVersion >= 8) {
        if (aLoadedVersion >= 10) {
            BSAutoLock<BSSpinLock> tutorialLock(TutorialEventLock);
            bRetVal = LoadMap(TutorialEventListeners, eventDataLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
        } else {
            // those saves have no names with the objects, so nothing can be done with them
            BSTArray<BSTSmartPointer<BSScript::Object>> oldListeners;
            bRetVal = bRetVal && LoadGameHelper::LoadListeners(aSaveLoadInterface, aStorage, oldListeners, arDataValid);
        }
    }
    return bRetVal;
}

void MenuEventHandler::RegisterForMenuOpenCloseEvent(const BSTSmartPointer<BSScript::Object> &apObject, const BSFixedString &arMenuName) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 448);
        BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
        AddToMapAndCall(MenuOpenCloseEvents, arMenuName, [&apObject](const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) {
            apList->AddRegistration(apObject);
        });
    }
}

void MenuEventHandler::UnregisterForMenuOpenCloseEvent(const BSTSmartPointer<BSScript::Object> &apObject, const BSFixedString &arMenuName) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 464);
        BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
        GetFromMapCallAndClear(MenuOpenCloseEvents, arMenuName,
                               [&apObject](const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) {
                                   apList->RemoveRegistration(apObject);
                               });
    }
}

void MenuEventHandler::UnregisterForAllMenuOpenCloseEvents(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 479);
        BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
        UnregisterForAllEvents(apObject, BSFixedString::QEmptyString(), MenuOpenCloseEvents);
    }
}

bool MenuEventHandler::ValidMenuName(const BSFixedString &arMenuName) {
    return UI::QInitialized() && UI::QInstance().IsMenuRegistered(arMenuName);
}

BSEventNotifyControl MenuEventHandler::ProcessEvent(const MenuOpenCloseEvent &arEvent, BSTEventSource<MenuOpenCloseEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 499);

    const BSFixedString &rMenuName = arEvent.QMenuName();
    const bool bIsOpening = arEvent.QMenuOpening();
    auto dispatchFunctor = [this, &rMenuName, &bIsOpening](const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) {
        apList->HandleEvent(*pVM, rMenuName, bIsOpening);
    };

    BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
    GetFromMapCallAndClear(MenuOpenCloseEvents, rMenuName, dispatchFunctor);
    return Continue;
}

BSEventNotifyControl MenuEventHandler::ProcessEvent(const LooksMenuEvent &arEvent, BSTEventSource<LooksMenuEvent> *) {
    BSAutoLock<BSSpinLock> autoLock(LooksMenuEventLock);
    LooksMenuEventListeners.ForEach([this, &arEvent](BSTSmartPointer<BSScript::Object> apObj) -> BSContainer::ForEachResult {
        pVM->DispatchMethodCall(apObj, sOnLooksMenuEventC, [&arEvent, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 527);
            arArgs.SetSize(1);
            arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvent.QEventType(), *pVM);
            return true;
        });
        return BSContainer::Continue;
    });
    return Continue;
}

BSEventNotifyControl MenuEventHandler::ProcessEvent(const TutorialEvent &arEvent, BSTEventSource<TutorialEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 545);

    const BSFixedString &rEventName = arEvent.QEventName();
    const BGSMessage *pAssocMessage = arEvent.QAssocMsg();
    auto dispatchFunctor = [this, &rEventName, &pAssocMessage](const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) {
        apList->HandleEvent(*pVM, rEventName, pAssocMessage);
    };

    BSAutoLock<BSSpinLock> autoLock(TutorialEventLock);
    GetFromMapCallAndClear(TutorialEventListeners, rEventName, dispatchFunctor);
    return Continue;
}

void MenuEventHandler::RegisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 570);
        BSAutoLock<BSSpinLock> autoLock(LooksMenuEventLock);
        LooksMenuEventListeners.Add(apObject);
    }
}

void MenuEventHandler::UnregisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 584);
        BSAutoLock<BSSpinLock> autoLock(LooksMenuEventLock);
        unsigned int uiIndex = Find(LooksMenuEventListeners, apObject);
        if (uiIndex != 0xFFFFFFFF)
            LooksMenuEventListeners.Remove(uiIndex);
    }
}

void MenuEventHandler::RegisterForTutorialEvent(const BSTSmartPointer<BSScript::Object> &apObject, const BSFixedString &arEventName) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 601);
        BSAutoLock<BSSpinLock> autoLock(TutorialEventLock);
        AddToMapAndCall(TutorialEventListeners, arEventName,
                        [&apObject](const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) {
                            apList->AddRegistration(apObject);
                        });
    }
}

void MenuEventHandler::UnregisterForTutorialEvent(const BSTSmartPointer<BSScript::Object> &apObject, const BSFixedString &arEventName) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 619);
        BSAutoLock<BSSpinLock> autoLock(TutorialEventLock);
        GetFromMapCallAndClear(TutorialEventListeners, arEventName,
                               [&apObject](const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) {
                                   apList->RemoveRegistration(apObject);
                               });
    }
}

void MenuEventHandler::UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 634);
        BSAutoLock<BSSpinLock> autoLock(TutorialEventLock);
        UnregisterForAllEvents(apObject, BSFixedString::QEmptyString(), TutorialEventListeners);
    }
}

void MenuEventHandler::DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                 BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sMenu Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    {
        BSAutoLock<BSSpinLock> autoLock(MenuOpenCloseLock);
        MenuOpenCloseEvents.ForEach([aObject, &aScriptName, &arLogger, &indentedPrefix](
                                        const BSFixedString &aMenuName,
                                        const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) -> BSContainer::ForEachResult {
            if (apList) {
                apList->DumpEventInformationToLog(indentedPrefix.QString(), "menu open/close events for", aMenuName.QString(), aObject,
                                                  aScriptName, arLogger);
            }
            return BSContainer::Continue;
        });
    }
    {
        BSAutoLock<BSSpinLock> autoLock(LooksMenuEventLock);
        LooksMenuEventListeners.ForEach([aObject, &aScriptName, &arLogger, &indentedPrefix](
                                            const BSTSmartPointer<BSScript::Object> &aspTargetObj) -> BSContainer::ForEachResult {
            if (aspTargetObj && aspTargetObj->GetHandle() == aObject) {
                // without a name, all scripts of the object
                if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspTargetObj)) {
                    arLogger.PostError(
                        [&indentedPrefix, &aspTargetObj](BSFixedString &arMessage) {
                            char pObjectName[1024];
                            aspTargetObj->CastToString(pObjectName, sizeof(pObjectName), false);

                            BSStaticStringT<1024> buffer;
                            buffer.SPrintF("%s%s is registered for looks menu events", indentedPrefix.QString(), pObjectName);
                            arMessage << buffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_INFO);
                }
            }
            return BSContainer::Continue;
        });
    }
    {
        BSAutoLock<BSSpinLock> autoLock(TutorialEventLock);
        TutorialEventListeners.ForEach([aObject, &aScriptName, &arLogger, &indentedPrefix](
                                           const BSFixedString &aEventName,
                                           const BSTSmartPointer<Internal::EventRegistrationObjectList> &apList) -> BSContainer::ForEachResult {
            if (apList) {
                apList->DumpEventInformationToLog(indentedPrefix.QString(), "tutorial event", aEventName.QString(), aObject, aScriptName,
                                                  arLogger);
            }
            return BSContainer::Continue;
        });
    }
}

}  // namespace GameScript
