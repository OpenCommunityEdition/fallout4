#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.local.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptDistanceEventHandler.cpp"

namespace {

const BSFixedString sOnDistanceLessThanEvent("OnDistanceLessThan");
const BSFixedString sOnDistanceGreaterThanEvent("OnDistanceGreaterThan");

}  // namespace

namespace GameScript { namespace Internal {

DistanceEventData::DistanceEventData(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2,
                                     EventType aeEventType, float afDistance)
    : pObject(apObject), hObj1(ahObj1), hObj2(ahObj2), fDistanceSq(afDistance *afDistance), eEventType(aeEventType) {}

void DistanceEventData::ChangeDistance(float afNewDistance) {
    fDistanceSq = afNewDistance * afNewDistance;
}

bool DistanceEventData::Matches(const BSTSmartPointer<BSScript::Object> &apOtherObj) const {
    return pObject == apOtherObj;
}

// The two references can be given in any order.
bool DistanceEventData::Matches(const BSTSmartPointer<BSScript::Object> &apOtherObj, unsigned __int64 ahOtherObj1,
                                unsigned __int64 ahOtherObj2) const {
    return pObject == apOtherObj && ((ahOtherObj1 == hObj1 && ahOtherObj2 == hObj2) || (ahOtherObj1 == hObj2 && ahOtherObj2 == hObj1));
}

bool DistanceEventData::Matches(const BSTSmartPointer<BSScript::Object> &apOtherObj, unsigned __int64 ahOtherObj1,
                                unsigned __int64 ahOtherObj2, EventType aeOtherEventType) const {
    return Matches(apOtherObj, ahOtherObj1, ahOtherObj2) && eEventType == aeOtherEventType;
}

bool DistanceEventData::UsesObject(const unsigned __int64 aObject) const {
    return hObj1 == aObject || hObj2 == aObject;
}

DistanceEventData::DistanceEventData() : hObj1(0), hObj2(0), fDistanceSq(0.0f), eEventType(TYPE_LESS_THAN) {}

bool DistanceEventData::Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                             const BSScript::IHandleReaderWriter &aHandleReaderWriter) const {
    bool bRetVal = arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(pObject.GetPtr())) == BSStorageDefs::NONE;
    bRetVal = bRetVal && aHandleReaderWriter.WriteHandle(arStorage, hObj1);
    bRetVal = bRetVal && aHandleReaderWriter.WriteHandle(arStorage, hObj2);
    bRetVal = bRetVal && arStorage.Write(static_cast<unsigned char>(eEventType)) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arStorage.Write(fDistanceSq) == BSStorageDefs::NONE;
    return bRetVal;
}

bool DistanceEventData::LoadAndCreate(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                      const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSScript::IVirtualMachine &arVM,
                                      BSTSmartPointer<DistanceEventData> &arNewData) {
    BSTSmartPointer<DistanceEventData> pNewData(new DistanceEventData);
    unsigned __int64 uiObjectID = 0;
    bool bRetVal = aStorage.Read(uiObjectID) == BSStorageDefs::NONE;
    bRetVal = bRetVal && aHandleReaderWriter.ReadHandle(aStorage, pNewData->hObj1);
    bRetVal = bRetVal && aHandleReaderWriter.ReadHandle(aStorage, pNewData->hObj2);

    unsigned char ucType;
    bRetVal = bRetVal && aStorage.Read(ucType) == BSStorageDefs::NONE && ucType < TYPE_COUNT;
    if (bRetVal)
        pNewData->eEventType = static_cast<EventType>(ucType);
    bRetVal = bRetVal && aStorage.Read(pNewData->fDistanceSq) == BSStorageDefs::NONE;
    if (pNewData->fDistanceSq < 0.0f) {
        arVM.PostErrorToLogger("Distance event has negative squared distance - possibly invalid save. Forcing the value positive",
                               BSScript::ErrorLogger::ERR_WARNING);
        pNewData->fDistanceSq = -pNewData->fDistanceSq;
    }

    if (bRetVal) {
        if (aSaveLoadInterface.GetObjectBySaveHandle(uiObjectID, pNewData->pObject)) {
            arNewData = pNewData;
        } else {
            arNewData = 0;
            arVM.PostErrorToLogger(
                [&uiObjectID](BSFixedString &arsError) {
                    char sBuffer[1024];
                    BSsprintf(sBuffer, sizeof(sBuffer), "Object with save ID 0x%016I64X is missing, discarding distance event registration",
                              uiObjectID);
                    arsError << sBuffer;
                },
                BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        arNewData = 0;
    }
    return bRetVal;
}

void DistanceEventData::HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject) {
    auto changeHandle = [aOldObject, aNewObject](unsigned __int64 &arHandle) {
        if (arHandle == aOldObject)
            arHandle = aNewObject;
    };
    changeHandle(hObj1);
    changeHandle(hObj2);
}

void DistanceEventData::ConvertToLogMessage(const BSScript::IObjectHandlePolicy &aHandlePolicy, BSFixedString &arsMessage) const {
    char sObjectName[1024];
    if (pObject)
        pObject->CastToString(sObjectName, sizeof(sObjectName), false);
    else
        BSstrcpy(sObjectName, sizeof(sObjectName), "<nullptr>");

    BSFixedString sObjString1, sObjString2;
    aHandlePolicy.ConvertHandleToString(hObj1, sObjString1);
    aHandlePolicy.ConvertHandleToString(hObj2, sObjString2);

    BSStaticStringT<1024> sMessageBuffer;
    sMessageBuffer.SPrintF("\t%s Source: %s Target: %s Distance: %s %f units", sObjectName, static_cast<const char *>(sObjString1), static_cast<const char *>(sObjString2),
                           eEventType == TYPE_LESS_THAN ? "less than" : "greater than", BSSqrt(fDistanceSq));
    arsMessage << sMessageBuffer;
}

void DistanceEventData::DumpToLogIfMatches(const char *apLinePrefix, const unsigned __int64 aObject, const BSFixedString &aScriptName,
                                           const BSScript::IVirtualMachine &aVM) const {
    if (pObject && pObject->GetHandle() == aObject) {
        // without a name, all scripts of the object
        if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *pObject)) {
            aVM.GetErrorLogger().PostError(
                [apLinePrefix, &aScriptName, &aVM, this](BSFixedString &arMessage) {
                    char pObjectName[1024];
                    pObject->CastToString(pObjectName, sizeof(pObjectName), false);

                    const BSScript::IObjectHandlePolicy &rHandlePolicy = aVM.GetObjectHandlePolicy();
                    BSFixedString sObjString1, sObjString2;
                    rHandlePolicy.ConvertHandleToString(hObj1, sObjString1);
                    rHandlePolicy.ConvertHandleToString(hObj2, sObjString2);

                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("%s%s registered for distance event between %s and %s at distance: %s %f units", apLinePrefix, pObjectName,
                                   static_cast<const char *>(sObjString1), static_cast<const char *>(sObjString2), eEventType == TYPE_LESS_THAN ? "less than" : "greater than",
                                   BSSqrt(fDistanceSq));
                    arMessage << buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
        }
    }
}

// False only where an alias is not filled; without a reference or an alias there is just no reference.
bool DistanceEventData::GetObjectA(unsigned __int64 ahObj, const BSScript::IObjectHandlePolicy &aHandlePolicy, TESObjectREFR *&arpReference) {
    bool bRetVal = true;
    arpReference = static_cast<TESObjectREFR *>(aHandlePolicy.GetObjectForHandle(REFR_ID, ahObj));
    if (!arpReference) {
        const BGSRefAlias *const pAlias = static_cast<const BGSRefAlias *>(aHandlePolicy.GetObjectForHandle(REF_ALIAS_ID, ahObj));
        TESQuest *const pQuest = pAlias ? pAlias->QOwningQuest() : 0;
        if (pQuest) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> pAliasedObj(
                pQuest->GetAliasedRef(pAlias->QID()));
            arpReference = pAliasedObj;
            bRetVal = arpReference != 0;
        }
    }
    return bRetVal;
}

}}  // namespace GameScript::Internal

namespace GameScript {

DistanceEventHandler::DistanceEventHandler() {
    QGlobalScriptVM(pVM);
}

DistanceEventHandler::~DistanceEventHandler() {}

void DistanceEventHandler::Update(unsigned int &aruiEventCount) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 360);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    aruiEventCount = DistanceEventA.QSize();

    if (aruiEventCount > 0) {
        auto sendEvent = [this](const BSTSmartPointer<BSScript::Object> &apObject, TESObjectREFR *apObj1, TESObjectREFR *apObj2,
                                float afDistance, Internal::DistanceEventData::EventType aeEventType) {
            pVM->DispatchMethodCall(
                apObject,
                aeEventType == Internal::DistanceEventData::TYPE_LESS_THAN ? sOnDistanceLessThanEvent : sOnDistanceGreaterThanEvent,
                [&](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 374);
                    arArgs.SetSize(3);
                    arArgs[0] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(apObj1, *pVM);
                    arArgs[1] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(apObj2, *pVM);
                    arArgs[2] = BSScript::TypeTraits<float>::CreateVarFromValue(afDistance, *pVM);
                    return true;
                });
        };

        // an event is sent once, the script has to register again
        BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
        DistanceEventA.ConditionalRemove(
            [&rHandlePolicy, &sendEvent](const BSTSmartPointer<Internal::DistanceEventData> &apEvent,
                                         bool &arbRemove) -> BSContainer::ForEachResult {
                arbRemove = apEvent == 0;
                if (!arbRemove)
                    arbRemove = apEvent->Update(rHandlePolicy, sendEvent);
                return BSContainer::Continue;
            },
            true);
    }
}

void DistanceEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 402);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    DistanceEventA.Clear(true);
}

bool DistanceEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                    const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 414);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    bool bRetVal = arStorage.Write(DistanceEventA.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        for (const BSTSmartPointer<Internal::DistanceEventData> &rEvent : DistanceEventA) {
            bRetVal = rEvent->Save(arStorage, aSaveLoadInterface, aHandleReaderWriter);
            if (!bRetVal)
                break;
        }
    }
    return bRetVal;
}

bool DistanceEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                    const BSScript::IHandleReaderWriter &aHandleReaderWriter, const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 442);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    unsigned int uiCount = 0;
    bool bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurEvent = 0; uiCurEvent < uiCount && bRetVal; ++uiCurEvent) {
        BSTSmartPointer<Internal::DistanceEventData> spData;
        bRetVal = Internal::DistanceEventData::LoadAndCreate(aStorage, aSaveLoadInterface, aHandleReaderWriter, *pVM, spData);
        if (spData)
            DistanceEventA.Add(spData);
        else
            arDataValid = false;
    }
    return bRetVal;
}

void DistanceEventHandler::RegisterForDistanceLessThanEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahObj1,
                                                            unsigned __int64 ahObj2, float afDistance) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 473);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    RegisterForDistanceEventImpl(apObject, ahObj1, ahObj2, Internal::DistanceEventData::TYPE_LESS_THAN, afDistance);
}

void DistanceEventHandler::RegisterForDistanceGreaterThanEvent(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahObj1,
                                                               unsigned __int64 ahObj2, float afDistance) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 485);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    RegisterForDistanceEventImpl(apObject, ahObj1, ahObj2, Internal::DistanceEventData::TYPE_GREATER_THAN, afDistance);
}

void DistanceEventHandler::UnregisterForDistanceEvents(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahObj1,
                                                       unsigned __int64 ahObj2) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 496);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    DistanceEventA.ConditionalRemove(
        [&apObject, &ahObj1, &ahObj2](const BSTSmartPointer<Internal::DistanceEventData> &apEvent,
                                      bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = apEvent->Matches(apObject, ahObj1, ahObj2);
            return BSContainer::Continue;
        },
        true);
}

void DistanceEventHandler::UnregisterForAllDistanceEvents(const BSTSmartPointer<BSScript::Object> &apObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 509);
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    DistanceEventA.ConditionalRemove(
        [&apObject](const BSTSmartPointer<Internal::DistanceEventData> &apEvent, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = apEvent->Matches(apObject);
            return BSContainer::Continue;
        },
        true);
}

bool DistanceEventHandler::ValidDistanceObject(unsigned __int64 ahObj) const {
    const BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    bool bRetVal = ahObj != rHandlePolicy.EmptyHandle();
    if (bRetVal) {
        // references and the aliases that stand for them
        bRetVal = rHandlePolicy.HandleIsType(REFR_ID, ahObj) || rHandlePolicy.HandleIsType(REF_ALIAS_ID, ahObj);
    }
    return bRetVal;
}

void DistanceEventHandler::ForceReleaseObject(unsigned __int64 aObject) {
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    DistanceEventA.ConditionalRemove(
        [aObject](const BSTSmartPointer<Internal::DistanceEventData> &apEvent, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = apEvent && apEvent->UsesObject(aObject);
            return BSContainer::Continue;
        });
}

void DistanceEventHandler::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    for (BSTSmartPointer<Internal::DistanceEventData> &rEvent : DistanceEventA) {
        if (rEvent)
            rEvent->HandleChanged(aOldHandle, aNewHandle);
    }
}

void DistanceEventHandler::DumpDistanceInfoToLog() const {
    BSScript::IObjectHandlePolicy &rHandlePolicy = pVM->GetObjectHandlePolicy();
    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    pVM->PostErrorToLogger("Distance registrations:", BSScript::ErrorLogger::ERR_INFO);
    for (const BSTSmartPointer<Internal::DistanceEventData> &pCurEvent : DistanceEventA) {
        if (pCurEvent) {
            pVM->PostErrorToLogger(
                [&pCurEvent, &rHandlePolicy](BSFixedString &arsMessage) { pCurEvent->ConvertToLogMessage(rHandlePolicy, arsMessage); },
                BSScript::ErrorLogger::ERR_INFO);
        }
    }
}

void DistanceEventHandler::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                     BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sDistance Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    BSAutoLock<BSSpinLock> autoLock(DistanceLock);
    for (const BSTSmartPointer<Internal::DistanceEventData> &rEvent : DistanceEventA) {
        if (rEvent)
            rEvent->DumpToLogIfMatches(indentedPrefix.QString(), aObject, aScriptName, *pVM);
    }
}

void DistanceEventHandler::RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object> &apObject, unsigned __int64 ahObj1,
                                                        unsigned __int64 ahObj2, unsigned char aeType, float afDistance) {
    if (aeType < Internal::DistanceEventData::TYPE_COUNT) {
        const Internal::DistanceEventData::EventType eCastedType = static_cast<Internal::DistanceEventData::EventType>(aeType);

        // a registration for the same two objects only gets the new distance
        for (BSTSmartPointer<Internal::DistanceEventData> &rEvent : DistanceEventA) {
            if (rEvent && rEvent->Matches(apObject, ahObj1, ahObj2, eCastedType)) {
                rEvent->ChangeDistance(afDistance);
                return;
            }
        }

        BSTSmartPointer<Internal::DistanceEventData> pNewEvent(
            new Internal::DistanceEventData(apObject, ahObj1, ahObj2, eCastedType, afDistance));
        DistanceEventA.Add(pNewEvent);
    }
}

}  // namespace GameScript
