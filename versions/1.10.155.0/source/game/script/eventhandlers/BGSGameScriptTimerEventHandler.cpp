#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstpriorityqueue.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/misc/calendar.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.local.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptTimerEventHandler.cpp"
static const unsigned int uiMaxTimeOffsetC = 24 * 60 * 60 * 1000;

namespace {

const BSFixedString sOnTimerEventC("OnTimer");
const BSFixedString sOnTimerGameTimeEventC("OnTimerGameTime");

}  // namespace

namespace GameScript { namespace {

FindTimerItemWithObjectAndIDFunctor::FindTimerItemWithObjectAndIDFunctor(unsigned int auiTimerID, const BSScript::Object &aTargetObj) :
                                                                         TargetObj(aTargetObj), uiTimerID(auiTimerID), bFound(false) {}

RemoveTimerItemWithObjectFunctor::RemoveTimerItemWithObjectFunctor(const BSScript::Object &aTargetObj) : TargetObj(aTargetObj) {}

BSContainer::ForEachResult RemoveTimerItemWithObjectFunctor::operator()(const BSTSmartPointer<Internal::ScriptTimer,
                                                                      BSTSmartPointerIntrusiveRefCount> &apObj, bool &arbRemove) const {
    arbRemove = apObj->pObject == &TargetObj;
    return BSContainer::Continue;
}

}}  // namespace GameScript

namespace GameScript {

TimerEventHandler::TimerEventHandler(GameVM *apGameVM) : rGameVM(*apGameVM) {
    QGlobalScriptVM(pVM);
}

TimerEventHandler::~TimerEventHandler() {}

void TimerEventHandler::Update(unsigned int &aruiTimersCount) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 211);

    unsigned int uiCurTime = rGameVM.GetCurrentVMTime();
    unsigned int uiCurMenuModeTime = rGameVM.GetCurrentVMMenuModeTime();
    unsigned int uiCurGameTime = rGameVM.GetCurrentVMGameTime();

    auto resumeWaits = [this](BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> &arTimers,
                              unsigned int auiCurTime) {
        WaitingTimer topTimer;
        BSScript::Variable noneVarValue;
        bool bNeedLatentReturn;
        do {
            {
                BSAutoLock<BSSpinLock> autoLock(WaitTimerLock);
                bNeedLatentReturn = arTimers.Peek(topTimer) && topTimer.uiTargetTime <= auiCurTime;
                if (bNeedLatentReturn)
                    arTimers.Pop();
            }
            // not under the lock: the script can wait again at once
            if (bNeedLatentReturn)
                topTimer.pVM->ReturnFromLatent(topTimer.uiStackID, noneVarValue);
        } while (bNeedLatentReturn);
    };
    resumeWaits(WaitingTimers, uiCurTime);
    resumeWaits(MenuModeWaitingTimers, uiCurMenuModeTime);
    resumeWaits(GameTimeWaitingTimers, uiCurGameTime);

    auto pingTimers = [this](BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer>, ScriptTimerCompare, BSTDefaultBinaryHeap> &arTimers,
                             unsigned int auiCurTime, unsigned int &aruiTimerCount, const BSFixedString &arEventName) {
        aruiTimerCount = 0;
        BSTSmartPointer<Internal::ScriptTimer> pTopTimer;
        bool bTimerFound;
        do {
            {
                BSAutoLock<BSSpinLock> autoLock(TimerLock);
                if (aruiTimerCount == 0)
                    aruiTimerCount = arTimers.QSize();

                bTimerFound = arTimers.Peek(pTopTimer) && pTopTimer->uiTargetTime <= auiCurTime;
                if (bTimerFound)
                    arTimers.Pop();
            }
            if (bTimerFound)
                pVM->DispatchMethodCall(pTopTimer->pObject, arEventName, SingleSimpleArgument<unsigned int>(pTopTimer->uiTimerID, *pVM));
        } while (bTimerFound);
    };
    unsigned int uiRealTimerCount = 0;
    pingTimers(TimerQueue, uiCurTime, uiRealTimerCount, sOnTimerEventC);
    unsigned int uiGameTimeTimerCount = 0;
    if (!pPlayer->IsSleepingorResting())
        pingTimers(TimerGameTimeQueue, uiCurGameTime, uiGameTimeTimerCount, sOnTimerGameTimeEventC);
    aruiTimersCount = uiRealTimerCount + uiGameTimeTimerCount;
}

void TimerEventHandler::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 284);
    {
        BSAutoLock<BSSpinLock> autoLock(WaitTimerLock);
        WaitingTimers.Clear(true);
        MenuModeWaitingTimers.Clear(true);
        GameTimeWaitingTimers.Clear(true);
    }
    {
        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        TimerQueue.Clear(true);
        TimerGameTimeQueue.Clear(true);
    }
}

bool TimerEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 307);
    bool bRetVal = true;
    unsigned int uiCurTime = rGameVM.GetCurrentVMTime();
    unsigned int uiCurNonMenuModeTime = rGameVM.GetCurrentVMMenuModeTime();
    unsigned int uiCurGameTime = rGameVM.GetCurrentVMGameTime();

    // the times are saved as distances from now
    auto waitSaveFunctor = [&bRetVal, this, &arStorage](const WaitingTimer &aTimer, unsigned int auiCurrentTime,
                          unsigned int auiMaxOffset) -> BSContainer::ForEachResult {
        if (bRetVal) {
            int iTimeOffset = aTimer.uiTargetTime - auiCurrentTime;
            if (auiMaxOffset > 0 && static_cast<unsigned int>(abs(iTimeOffset)) > auiMaxOffset) {
                pVM->PostErrorToLogger(
                    [&aTimer, &auiCurrentTime, &iTimeOffset](BSFixedString &arsError) {
                        BSStaticStringT<1024> sErrorBuffer;
                        sErrorBuffer.SPrintF("Wait offset for stack ID %u is over the maximum - forcing to 1 second before save. (Target: %u, Current: %u, Offset: %d)",
                                             aTimer.uiStackID, aTimer.uiTargetTime, auiCurrentTime, iTimeOffset);
                        arsError << sErrorBuffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_WARNING);
                iTimeOffset = 1000;
            }

            bRetVal = arStorage.Write(iTimeOffset) == BSStorageDefs::NONE;
            bRetVal = bRetVal && arStorage.Write(aTimer.uiStackID) == BSStorageDefs::NONE;
        }
        return bRetVal ? BSContainer::Continue : BSContainer::Stop;
    };
    {
        BSAutoLock<BSSpinLock> autoLock(WaitTimerLock);
        bRetVal = arStorage.Write(WaitingTimers.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            WaitingTimers.ForEach([&waitSaveFunctor, &uiCurTime](const WaitingTimer &aTimer) -> BSContainer::ForEachResult {
                return waitSaveFunctor(aTimer, uiCurTime, uiMaxTimeOffsetC);
            });
        }
        bRetVal = bRetVal && arStorage.Write(MenuModeWaitingTimers.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            MenuModeWaitingTimers.ForEach([&waitSaveFunctor, &uiCurNonMenuModeTime](const WaitingTimer &aTimer) -> BSContainer::ForEachResult {
                return waitSaveFunctor(aTimer, uiCurNonMenuModeTime, uiMaxTimeOffsetC);
            });
        }
        bRetVal = bRetVal && arStorage.Write(GameTimeWaitingTimers.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            GameTimeWaitingTimers.ForEach([&waitSaveFunctor, &uiCurGameTime](const WaitingTimer &aTimer) -> BSContainer::ForEachResult {
                return waitSaveFunctor(aTimer, uiCurGameTime, 0);
            });
        }
    }

    if (bRetVal) {
        auto timerSaveFunctor = [&bRetVal, this, &arStorage, &aSaveLoadInterface](const BSTSmartPointer<Internal::ScriptTimer> &apScript, unsigned int auiCurrentTime,
                              unsigned int auiMaxOffset) -> BSContainer::ForEachResult {
            bRetVal = bRetVal && apScript;
            if (bRetVal) {
                int iTimeOffset = apScript->uiTargetTime - auiCurrentTime;
                if (auiMaxOffset > 0 && static_cast<unsigned int>(abs(iTimeOffset)) > auiMaxOffset) {
                    pVM->PostErrorToLogger(
                        [&apScript, &auiCurrentTime, &iTimeOffset](BSFixedString &arsError) {
                            char sObjectName[1024];
                            apScript->pObject->CastToString(sObjectName, sizeof(sObjectName), false);
                            BSStaticStringT<1024> sErrorBuffer;
                            sErrorBuffer.SPrintF("Update offset for object %s is over the maximum - forcing to 1 second before save. (Target: %u, Current: %u, Offset: %d)",
                                                 sObjectName, apScript->uiTargetTime, auiCurrentTime, iTimeOffset);
                            arsError << sErrorBuffer.QString();
                        },
                        BSScript::ErrorLogger::ERR_WARNING);
                    iTimeOffset = 1000;
                }

                bRetVal = bRetVal && arStorage.Write(iTimeOffset) == BSStorageDefs::NONE;
                bRetVal = bRetVal && arStorage.Write(apScript->uiTimerID) == BSStorageDefs::NONE;
                bRetVal = bRetVal && arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apScript->pObject.GetPtr())) == BSStorageDefs::NONE;
            }
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        };

        BSAutoLock<BSSpinLock> kAutoLock(TimerLock);
        bRetVal = arStorage.Write(TimerQueue.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            TimerQueue.ForEach([&timerSaveFunctor, &uiCurTime](const BSTSmartPointer<Internal::ScriptTimer> &apScript) -> BSContainer::ForEachResult {
                return timerSaveFunctor(apScript, uiCurTime, uiMaxTimeOffsetC);
            });
        }
        bRetVal = bRetVal && arStorage.Write(TimerGameTimeQueue.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            TimerGameTimeQueue.ForEach([&timerSaveFunctor, &uiCurGameTime](const BSTSmartPointer<Internal::ScriptTimer> &apScript) -> BSContainer::ForEachResult {
                return timerSaveFunctor(apScript, uiCurGameTime, 0);
            });
        }
    }
    return bRetVal;
}

bool TimerEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 445);
    const unsigned int uiCurTime = rGameVM.GetCurrentVMTime();
    const unsigned int uiCurNonMenuModeTime = rGameVM.GetCurrentVMMenuModeTime();
    const unsigned int uiCurGameTime = rGameVM.GetCurrentVMGameTime();

    bool bRetVal;
    {
        BSAutoLock<BSSpinLock> autoLock(WaitTimerLock);
        unsigned int uiCount = 0;
        bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
        for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem)
            bRetVal = LoadWaitingTimer(aStorage, uiCurTime, uiMaxTimeOffsetC, WaitingTimers);
        if (bRetVal) {
            bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
            for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem)
                bRetVal = LoadWaitingTimer(aStorage, uiCurNonMenuModeTime, uiMaxTimeOffsetC, MenuModeWaitingTimers);
        }
        if (bRetVal) {
            bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
            for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem)
                bRetVal = LoadWaitingTimer(aStorage, uiCurGameTime, 0, GameTimeWaitingTimers);
        }
    }

    if (bRetVal) {
        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        unsigned int uiCount = 0;
        bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
        for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem)
            bRetVal = LoadTimer(aStorage, aSaveLoadInterface, uiCurTime, uiMaxTimeOffsetC, TimerQueue, arDataValid);
    }
    if (bRetVal) {
        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        unsigned int uiCount = 0;
        bRetVal = aStorage.Read(uiCount) == BSStorageDefs::NONE;
        for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem)
            bRetVal = LoadTimer(aStorage, aSaveLoadInterface, uiCurGameTime, 0, TimerGameTimeQueue, arDataValid);
    }
    return bRetVal;
}

void TimerEventHandler::WaitLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 523);
    if (afTimeInSeconds > 0.0f) {
        unsigned int uiTimeInMS = static_cast<unsigned int>(afTimeInSeconds * 1000.0f);
        uiTimeInMS = uiTimeInMS < uiMaxTimeOffsetC ? uiTimeInMS : uiMaxTimeOffsetC;
        unsigned int uiTargetTime = rGameVM.GetCurrentVMTime() + uiTimeInMS;

        BSAutoLock<BSSpinLock> autoLock(WaitTimerLock);
        WaitingTimers.Push(WaitingTimer(uiTargetTime, auiStackID, apVM));
    } else {
        apVM->ReturnFromLatent(auiStackID, BSScript::Variable::QNoneValue());
    }
}

void TimerEventHandler::WaitMenuModeLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 543);
    if (afTimeInSeconds > 0.0f) {
        unsigned int uiTimeInMS = static_cast<unsigned int>(afTimeInSeconds * 1000.0f);
        uiTimeInMS = uiTimeInMS < uiMaxTimeOffsetC ? uiTimeInMS : uiMaxTimeOffsetC;
        unsigned int uiTargetTime = rGameVM.GetCurrentVMMenuModeTime() + uiTimeInMS;

        BSAutoLock<BSSpinLock> autoLock(WaitTimerLock);
        MenuModeWaitingTimers.Push(WaitingTimer(uiTargetTime, auiStackID, apVM));
    } else {
        apVM->ReturnFromLatent(auiStackID, BSScript::Variable::QNoneValue());
    }
}

void TimerEventHandler::WaitGameTimeLatent(float afTimeInHours, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 563);
    if (afTimeInHours > 0.0f) {
        float fTimeInDays = afTimeInHours * (1.0f / 24.0f);
        float fTargetTime = Calendar::QInstance().GetDaysPassedExact() + fTimeInDays;
        unsigned int uiTargetTime = static_cast<unsigned int>(fTargetTime * 1000.0f);

        BSAutoLock<BSSpinLock> autoLock(WaitTimerLock);
        GameTimeWaitingTimers.Push(WaitingTimer(uiTargetTime, auiStackID, apVM));
    } else {
        apVM->ReturnFromLatent(auiStackID, BSScript::Variable::QNoneValue());
    }
}

void TimerEventHandler::StartTimer(float afTimeInSeconds, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 583);
    if (apObject) {
        // not less than a frame
        unsigned int uiInterval = 33;
        if (afTimeInSeconds > 0.0f) {
            unsigned int uiIntervalInMS = static_cast<unsigned int>(afTimeInSeconds * 1000.0f);
            uiIntervalInMS = uiIntervalInMS < uiMaxTimeOffsetC ? uiIntervalInMS : uiMaxTimeOffsetC;
            uiInterval = uiIntervalInMS > uiInterval ? uiIntervalInMS : uiInterval;
        }

        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        BSTSmartPointer<Internal::ScriptTimer> pTimer;
        FindTimerItemWithObjectAndIDFunctor kFunctor(auiTimerID, *apObject);
        bool bFound = TimerQueue.Find(kFunctor, pTimer);
        if (bFound) {
            pTimer->uiTargetTime = rGameVM.GetCurrentVMTime() + uiInterval;
            TimerQueue.AdjustPriority(pTimer);
        } else {
            pTimer = new Internal::ScriptTimer(rGameVM.GetCurrentVMTime() + uiInterval, auiTimerID, apObject);
            TimerQueue.Push(pTimer);
        }
    }
}

void TimerEventHandler::CancelTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 619);
        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        FindTimerItemWithObjectAndIDFunctor kFunctor(auiTimerID, *apObject);
        TimerQueue.RemoveAt(kFunctor);
    }
}

void TimerEventHandler::CancelAllTimers(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 632);
        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        RemoveTimerItemWithObjectFunctor kFunctor(*apObject);
        TimerQueue.ConditionalRemove(kFunctor);
    }
}

void TimerEventHandler::StartGameTimeTimer(float afTimeInHours, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 645);
    if (apObject) {
        // not less than two minutes
        float fUpdateTime = afTimeInHours > 1.0f / 30.0f ? afTimeInHours : 1.0f / 30.0f;
        float fTimeInDays = fUpdateTime * (1.0f / 24.0f);
        unsigned int uiInterval = static_cast<unsigned int>(fTimeInDays * 1000.0f);

        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        BSTSmartPointer<Internal::ScriptTimer> pTimer;
        FindTimerItemWithObjectAndIDFunctor kFunctor(auiTimerID, *apObject);
        bool bFound = TimerGameTimeQueue.Find(kFunctor, pTimer);
        if (bFound) {
            pTimer->uiTargetTime = rGameVM.GetCurrentVMGameTime() + uiInterval;
            TimerGameTimeQueue.AdjustPriority(pTimer);
        } else {
            pTimer = new Internal::ScriptTimer(rGameVM.GetCurrentVMGameTime() + uiInterval, auiTimerID, apObject);
            TimerGameTimeQueue.Push(pTimer);
        }
    }
}

void TimerEventHandler::CancelGameTimeTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 678);
        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        FindTimerItemWithObjectAndIDFunctor kFunctor(auiTimerID, *apObject);
        TimerGameTimeQueue.RemoveAt(kFunctor);
    }
}

void TimerEventHandler::CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (apObject) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 691);
        BSAutoLock<BSSpinLock> autoLock(TimerLock);
        RemoveTimerItemWithObjectFunctor kFunctor(*apObject);
        TimerGameTimeQueue.ConditionalRemove(kFunctor);
    }
}

void TimerEventHandler::DumpTimerInfoToLog() const {
    BSAutoLock<BSSpinLock> autoLock(TimerLock);
    pVM->PostErrorToLogger("Real-time timers:", BSScript::ErrorLogger::ERR_INFO);
    TimerQueue.ForEach([this](const BSTSmartPointer<Internal::ScriptTimer> &apScript) -> BSContainer::ForEachResult {
        if (apScript) {
            pVM->PostErrorToLogger(
                [&apScript](BSFixedString &arMessage) {
                    const unsigned int uiRealTimeLeft = apScript->uiTargetTime - GameVM::QInstance().GetCurrentVMTime();
                    const float fTimeInSeconds = uiRealTimeLeft * 0.001f;

                    char sObjectName[1024];
                    apScript->pObject->CastToString(sObjectName, sizeof(sObjectName), false);
                    BSStaticStringT<1024> sMessageBuffer;
                    sMessageBuffer.SPrintF("\t%s ID: %u - %.2f seconds left", sObjectName, apScript->uiTimerID, fTimeInSeconds);
                    arMessage << sMessageBuffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
        }
        return BSContainer::Continue;
    });

    pVM->PostErrorToLogger("Game-time timers:", BSScript::ErrorLogger::ERR_INFO);
    TimerGameTimeQueue.ForEach([this](const BSTSmartPointer<Internal::ScriptTimer> &apScript) -> BSContainer::ForEachResult {
        if (apScript) {
            pVM->PostErrorToLogger(
                [&apScript](BSFixedString &arMessage) {
                    const unsigned int uiGameTimeLeft = apScript->uiTargetTime - GameVM::QInstance().GetCurrentVMGameTime();
                    const float fTimeInDays = uiGameTimeLeft * 0.001f;
                    const float fTimeInHours = fTimeInDays * 24.0f;

                    char sObjectName[1024];
                    apScript->pObject->CastToString(sObjectName, sizeof(sObjectName), false);
                    BSStaticStringT<1024> sMessageBuffer;
                    sMessageBuffer.SPrintF("\t%s ID: %u - %.2f hours left", sObjectName, apScript->uiTimerID, fTimeInHours);
                    arMessage << sMessageBuffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
        }
        return BSContainer::Continue;
    });
}

void TimerEventHandler::ForEachTimer(const BSScript::Object &aObject,
                                     const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &aFunctor) const {
    BSAutoLock<BSSpinLock> autoLock(TimerLock);
    ScriptTimerRelayFunctor functorWrapper(aObject, aFunctor, false);
    TimerQueue.ForEach(functorWrapper);
}

void TimerEventHandler::ForEachGameTimeTimer(const BSScript::Object &aObject,
                                             const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &aFunctor) const {
    BSAutoLock<BSSpinLock> autoLock(TimerLock);
    ScriptTimerRelayFunctor functorWrapper(aObject, aFunctor, true);
    TimerGameTimeQueue.ForEach(functorWrapper);
}

void TimerEventHandler::DumpEventInformationToLog(const char *apLinePrefix, const unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                  BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sTimers:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    const unsigned int currentRealTime = GameVM::QInstance().GetCurrentVMTime();
    const unsigned int currentGameTime = GameVM::QInstance().GetCurrentVMGameTime();

    BSAutoLock<BSSpinLock> autoLock(TimerLock);
    TimerQueue.ForEach([aObject, &aScriptName, &arLogger, &indentedPrefix,
                        currentRealTime](const BSTSmartPointer<Internal::ScriptTimer> &apTimer) -> BSContainer::ForEachResult {
        if (apTimer) {
            apTimer->DumpToLogIfMatches(indentedPrefix.QString(), "real-time", "seconds", aObject, aScriptName, arLogger,
                                         [currentRealTime](unsigned int auiTargetTime) -> float {
                                             const unsigned int uiRealTimeLeft = auiTargetTime - currentRealTime;
                                             return uiRealTimeLeft * 0.001f;
                                         });
        }
        return BSContainer::Continue;
    });
    TimerGameTimeQueue.ForEach([aObject, &aScriptName, &arLogger, &indentedPrefix,
                        currentGameTime](const BSTSmartPointer<Internal::ScriptTimer> &apTimer) -> BSContainer::ForEachResult {
        if (apTimer) {
            apTimer->DumpToLogIfMatches(indentedPrefix.QString(), "game-time", "hours", aObject, aScriptName, arLogger,
                                         [currentGameTime](unsigned int auiTargetTime) -> float {
                                             const unsigned int uiGameTimeLeft = auiTargetTime - currentGameTime;
                                             const float fTimeInDays = uiGameTimeLeft * 0.001f;
                                             return fTimeInDays * 24.0f;
                                         });
        }
        return BSContainer::Continue;
    });
}

bool TimerEventHandler::LoadWaitingTimer(
    const BSStorage &aStorage, unsigned int auiCurTime, unsigned int auiMaxTime,
    BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> &arTargetQueue) {
    int iTimeOffset = 0;
    unsigned int uiStackID = 0;
    bool bRetVal = aStorage.Read(iTimeOffset) == BSStorageDefs::NONE && aStorage.Read(uiStackID) == BSStorageDefs::NONE;
    if (bRetVal) {
        if (auiMaxTime > 0 && static_cast<unsigned int>(abs(iTimeOffset)) > auiMaxTime) {
            pVM->PostErrorToLogger(
                [&uiStackID, &iTimeOffset, &auiCurTime](BSFixedString &arsError) {
                    BSStaticStringT<1024> sErrorBuffer;
                    sErrorBuffer.SPrintF("Loaded wait offset for stack ID %u is over the maximum value - forcing to 1 second. (Offset: %d, Current: %u)",
                                         uiStackID, iTimeOffset, auiCurTime);
                    arsError << sErrorBuffer.QString();
                },
                BSScript::ErrorLogger::ERR_WARNING);
            iTimeOffset = 1000;
        } else if (iTimeOffset < 0 && static_cast<unsigned int>(-iTimeOffset) > auiCurTime) {
            pVM->PostErrorToLogger(
                [&uiStackID, &iTimeOffset, &auiCurTime](BSFixedString &arsError) {
                    BSStaticStringT<1024> sErrorBuffer;
                    sErrorBuffer.SPrintF("Loaded update offset for stack ID %u is too negative for the current time - forcing to 1 second. (Offset: %d, Current: %u)",
                                         uiStackID, iTimeOffset, auiCurTime);
                    arsError << sErrorBuffer.QString();
                },
                BSScript::ErrorLogger::ERR_WARNING);
            iTimeOffset = 1000;
        }
        arTargetQueue.Push(WaitingTimer(auiCurTime + iTimeOffset, uiStackID, pVM.GetPtr()));
    }
    return bRetVal;
}

bool TimerEventHandler::LoadTimer(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                                  unsigned int auiCurTime, unsigned int auiMaxTime,
                                  BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer>, ScriptTimerCompare, BSTDefaultBinaryHeap> &arTargetQueue,
                                  bool &arDataValid) {
    int iTimeOffset = 0;
    unsigned int uiTimerID;
    unsigned __int64 uiObjectSaveID = 0;
    bool bRetVal = aStorage.Read(iTimeOffset) == BSStorageDefs::NONE && aStorage.Read(uiTimerID) == BSStorageDefs::NONE &&
                   aStorage.Read(uiObjectSaveID) == BSStorageDefs::NONE;
    if (bRetVal) {
        BSTSmartPointer<BSScript::Object> pScriptObject;
        if (aSaveLoadInterface.GetObjectBySaveHandle(uiObjectSaveID, pScriptObject)) {
            if (auiMaxTime > 0 && static_cast<unsigned int>(abs(iTimeOffset)) > auiMaxTime) {
                pVM->PostErrorToLogger(
                    [&pScriptObject, &iTimeOffset, &auiCurTime](BSFixedString &arsError) {
                        char sObjectName[1024];
                        pScriptObject->CastToString(sObjectName, sizeof(sObjectName), false);
                        BSStaticStringT<1024> sErrorBuffer;
                        sErrorBuffer.SPrintF("Loaded timer offset for %s is over the maximum value - forcing to 1 second. (Offset: %d, Current: %u)",
                                             sObjectName, iTimeOffset, auiCurTime);
                        arsError << sErrorBuffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_WARNING);
                iTimeOffset = 1000;
            } else if (iTimeOffset < 0 && static_cast<unsigned int>(-iTimeOffset) > auiCurTime) {
                pVM->PostErrorToLogger(
                    [&pScriptObject, &iTimeOffset, &auiCurTime](BSFixedString &arsError) {
                        char sObjectName[1024];
                        pScriptObject->CastToString(sObjectName, sizeof(sObjectName), false);
                        BSStaticStringT<1024> sErrorBuffer;
                        sErrorBuffer.SPrintF("Loaded timer offset for %s is too negative for the current time - forcing to 1 second. (Offset: %d, Current: %u)",
                                             sObjectName, iTimeOffset, auiCurTime);
                        arsError << sErrorBuffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_WARNING);
                iTimeOffset = 1000;
            }

            BSTSmartPointer<Internal::ScriptTimer> pNewUpdate(new Internal::ScriptTimer(auiCurTime + iTimeOffset, uiTimerID, pScriptObject));
            arTargetQueue.Push(pNewUpdate);
        } else {
            arDataValid = false;
            pVM->PostErrorToLogger(
                [&uiObjectSaveID](BSFixedString &arsError) {
                    BSStaticStringT<1024> sErrorBuffer;
                    sErrorBuffer.SPrintF("Object with save ID 0x%016I64X is missing, discarding timer event",
                                         uiObjectSaveID);
                    arsError << sErrorBuffer.QString();
                },
                BSScript::ErrorLogger::ERR_ERROR);
        }
    }
    return bRetVal;
}

bool TimerEventHandler::ScriptTimerCompare::operator()(const BSTSmartPointer<Internal::ScriptTimer> &arElement1, const BSTSmartPointer<Internal::ScriptTimer> &arElement2) {
    return !arElement1 || !arElement2 || arElement1->uiTargetTime > arElement2->uiTargetTime;
}

}  // namespace GameScript
