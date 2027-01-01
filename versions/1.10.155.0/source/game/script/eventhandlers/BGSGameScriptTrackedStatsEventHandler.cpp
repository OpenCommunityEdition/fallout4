#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.local.h"
#include "shared/misc/miscstats.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptTrackedStatsEventHandler.cpp"

namespace {

const BSFixedString OnTrackedStatsEventC("OnTrackedStatsEvent");

void DispatchTrackedStatsEvent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aStat, const int aValue,
                               BSScript::IVirtualMachine &arVM) {
    arVM.DispatchMethodCall(aspObject, OnTrackedStatsEventC, [&aStat, aValue, &arVM](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 30);
        arArgs.SetSize(2);
        arArgs[0] = BSScript::TypeTraits<BSFixedString>::CreateVarFromValue(aStat, arVM);
        arArgs[1] = BSScript::TypeTraits<int>::CreateVarFromValue(aValue, arVM);
        return true;
    });
}

}  // namespace

namespace GameScript { namespace Internal {

bool StatsEventList::QEmpty() const {
    return Objects.QSize() == 0;
}

void StatsEventList::Register(const BSTSmartPointer<BSScript::Object> &aspObject, int aThreshold) {
    unsigned int uiIndex =
        Find(Objects, aspObject, 0, [](const RegisteredObject &arLeft, const BSTSmartPointer<BSScript::Object> &aspRight) -> bool {
            return arLeft.First == aspRight;
        });
    if (uiIndex == 0xFFFFFFFF)
        Objects.Add(RegisteredObject(aspObject, aThreshold));
    else
        Objects[uiIndex].Second = aThreshold;
}

void StatsEventList::Unregister(const BSTSmartPointer<BSScript::Object> &aspObject) {
    Objects.ConditionalRemove(
        [&aspObject](const RegisteredObject &arObject, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = arObject.First == aspObject;
            return arbRemove ? BSContainer::Stop : BSContainer::Continue;
        },
        true);
}

void StatsEventList::DispatchEvents(const BSFixedString &aStat, const int aValue, BSScript::IVirtualMachine &arVM) {
    // an object gets the event once and has to register again
    Objects.ConditionalRemove(
        [&aStat, aValue, &arVM](const RegisteredObject &arObject, bool &arbRemove) -> BSContainer::ForEachResult {
            arbRemove = aValue >= arObject.Second;
            if (arbRemove)
                DispatchTrackedStatsEvent(arObject.First, aStat, aValue, arVM);
            return BSContainer::Continue;
        },
        true);
}

bool StatsEventList::Save(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &,
                          BSStorage &arStorage) const {
    bool bRetVal = arStorage.Write(Objects.QSize()) == BSStorageDefs::NONE;
    Objects.ForEach([&aSaveLoadInterface, &arStorage, &bRetVal](const RegisteredObject &arObject) -> BSContainer::ForEachResult {
        bRetVal = arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(arObject.First.GetPtr())) == BSStorageDefs::NONE;
        bRetVal = bRetVal && arStorage.Write(arObject.Second) == BSStorageDefs::NONE;
        return bRetVal ? BSContainer::Continue : BSContainer::Stop;
    });
    return bRetVal;
}

bool StatsEventList::SaveEmpty(BSStorage &arStorage) {
    return arStorage.Write(0u) == BSStorageDefs::NONE;
}

bool StatsEventList::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &,
                          const BSStorage &aStorage, bool &arDataValid) {
    unsigned int uiCount = 0;
    bool bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurObject = 0; bRetVal && uiCurObject < uiCount; ++uiCurObject) {
        unsigned __int64 uiObjectHandle = 0;
        int iThreshold;
        bRetVal = aStorage.Read(uiObjectHandle) == BSStorageDefs::NONE && aStorage.Read(iThreshold) == BSStorageDefs::NONE;
        if (bRetVal) {
            BSTSmartPointer<BSScript::Object> spObject;
            if (aSaveLoadInterface.GetObjectBySaveHandle(uiObjectHandle, spObject)) {
                Objects.Add(RegisteredObject(spObject, iThreshold));
            } else {
                arDataValid = false;
                BSTSmartPointer<BSScript::IVirtualMachine> spVM;
                QGlobalScriptVM(spVM);
                spVM->PostErrorToLogger(
                    [&uiObjectHandle](BSFixedString &arsError) {
                        BSStaticStringT<1024> sErrorBuffer;
                        sErrorBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding stats event registration", uiObjectHandle);
                        arsError << sErrorBuffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_ERROR);
            }
        }
    }
    return bRetVal;
}

void StatsEventList::DumpEventInformationToLog(const char *apLinePrefix, const char *apEvent, const unsigned __int64 aObject,
                                               const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const {
    for (const RegisteredObject &rObject : Objects) {
        const BSTSmartPointer<BSScript::Object> &spRegisteredObj = rObject.First;
        if (spRegisteredObj && spRegisteredObj->GetHandle() == aObject) {
            // without a name, all scripts of the object
            if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *spRegisteredObj)) {
                const int iThreshold = rObject.Second;
                arLogger.PostError(
                    [apLinePrefix, apEvent, &spRegisteredObj, iThreshold](BSFixedString &arMessage) {
                        char pObjectName[1024];
                        spRegisteredObj->CastToString(pObjectName, sizeof(pObjectName), false);

                        BSStaticStringT<1024> buffer;
                        buffer.SPrintF("%s%s registered for tracked stat \"%s\" at threshold %d", apLinePrefix, pObjectName, apEvent, iThreshold);
                        arMessage << buffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_INFO);
            }
        }
    }
}

}}  // namespace GameScript::Internal

namespace GameScript {

TrackedStatsEventHandler::TrackedStatsEventHandler() {
    QGlobalScriptVM(spVM);
}

TrackedStatsEventHandler::~TrackedStatsEventHandler() {}

void TrackedStatsEventHandler::RegisterForAllGameEvents() {
    TESObjectREFR_Events::RegisterForTrackedStatsEvent(this);
}

void TrackedStatsEventHandler::UnregisterForAllGameEvents() {
    TESObjectREFR_Events::UnregisterForTrackedStatsEvent(this);
}

void TrackedStatsEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 253);
    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    RegisteredObjects.Clear(false);
}

bool TrackedStatsEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                        const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const {
    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    auto compareKeyFunctor = [](const BSFixedString &arLeft, const BSFixedString &arRight) -> int {
        return BSstricmp(arLeft.QString(), arRight.QString());
    };
    auto saveKeyFunctor = [&arStorage](const BSFixedString &arStat) -> bool {
        BSStorageDefs::ErrorCode eRetVal = arStorage.WriteString(arStat.QString(), false);
        return eRetVal == BSStorageDefs::NONE;
    };
    return SaveMap(RegisteredObjects, compareKeyFunctor, saveKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, arStorage);
}

bool TrackedStatsEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                        const BSScript::IHandleReaderWriter &aHandleReaderWriter, unsigned short aLoadedVersion,
                                        const BSStorage &aStorage, bool &arDataValid) {
    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    bool bRetVal;
    if (aLoadedVersion <= 11) {
        // the objects of old saves had no stats with them: read over them
        unsigned int uiEventCount = 0;
        bRetVal = aStorage.Read(uiEventCount) == BSStorageDefs::NONE;
        for (unsigned int uiCurEvent = 0; uiCurEvent < uiEventCount && bRetVal; ++uiCurEvent) {
            unsigned __int64 uiObjectHandle;
            bRetVal = aStorage.Read(uiObjectHandle) == BSStorageDefs::NONE;
        }
    } else {
        auto loadKeyFunctor = [&aStorage](BSFixedString &arStat, bool &arKeyValid) -> bool {
            arKeyValid = true;
            return aStorage.ReadString(arStat, false) == BSStorageDefs::NONE;
        };
        bRetVal = LoadMap(RegisteredObjects, loadKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }
    return bRetVal;
}

bool TrackedStatsEventHandler::RegisterObjForEvent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aStat,
                                                   const int aThreshold) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 327);
    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    int iCurrentValue = 0;
    bool bRetVal = MiscStatManager::GetValue(aStat, iCurrentValue);
    if (bRetVal) {
        if (iCurrentValue >= aThreshold) {
            DispatchTrackedStatsEvent(aspObject, aStat, iCurrentValue, *spVM);
        } else {
            AddToMapAndCall(RegisteredObjects, aStat, [&aspObject, aThreshold](const BSTSmartPointer<Internal::StatsEventList> &aspList) {
                aspList->Register(aspObject, aThreshold);
            });
        }
    }
    return bRetVal;
}

void TrackedStatsEventHandler::UnregisterObjForEvent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aStat) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 354);
    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    GetFromMapCallAndClear(RegisteredObjects, aStat,
                           [&aspObject](const BSTSmartPointer<Internal::StatsEventList> &aspList) { aspList->Unregister(aspObject); });
}

void TrackedStatsEventHandler::UnregisterForAllStatEvents(const BSTSmartPointer<BSScript::Object> &aspObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 366);
    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    RegisteredObjects.ConditionalRemove([&aspObject](const BSFixedString &, const BSTSmartPointer<Internal::StatsEventList> &aspList,
                                                     bool &arbRemove) -> BSContainer::ForEachResult {
        arbRemove = aspList == 0;
        if (!arbRemove) {
            aspList->Unregister(aspObject);
            arbRemove = aspList->QEmpty();
        }
        return BSContainer::Continue;
    });
}

BSEventNotifyControl TrackedStatsEventHandler::ProcessEvent(const TESTrackedStatsEvent &aEvt, BSTEventSource<TESTrackedStatsEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 386);
    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    GetFromMapCallAndClear(RegisteredObjects, aEvt.sStat, [&aEvt, this](const BSTSmartPointer<Internal::StatsEventList> &aspList) {
        aspList->DispatchEvents(aEvt.sStat, aEvt.iValue, *spVM);
    });
    return Continue;
}

void TrackedStatsEventHandler::DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aObject,
                                                         const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sTracked stat events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    BSAutoLock<BSSpinLock> autoLock(TrackedStatsLock);
    RegisteredObjects.ForEach([aObject, &aScriptName, &arLogger, &indentedPrefix](
                                  const BSFixedString &aStat, const BSTSmartPointer<Internal::StatsEventList> &aspList) -> BSContainer::ForEachResult {
        if (aspList)
            aspList->DumpEventInformationToLog(indentedPrefix.QString(), aStat.QString(), aObject, aScriptName, arLogger);
        return BSContainer::Continue;
    });
}

}  // namespace GameScript
