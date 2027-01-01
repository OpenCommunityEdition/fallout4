#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstpriorityqueue.h"
#include "bscore/bstsingleton.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class GameVM;
template <class T, class U> class BSTDefaultBinaryHeap;
template <class T> class BSTThreadScrapFunction;
template <class T> class GreaterThanOperator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
}

namespace GameScript {
class TimerEventHandler;
}

namespace GameScript {
namespace Internal {
class ScriptTimer;
}}

namespace GameScript {

class TimerEventHandler : public BSTSingletonSDM<TimerEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    struct WaitingTimer {
        WaitingTimer(unsigned int auiTargetTime, unsigned int auiStackID, BSScript::IVirtualMachine *apVM)
            : uiTargetTime(auiTargetTime), uiStackID(auiStackID), pVM(apVM) {}

        WaitingTimer() : uiTargetTime(0), uiStackID(0) {}
        bool operator>(const WaitingTimer &aOther) const { return uiTargetTime > aOther.uiTargetTime; }
        unsigned int uiTargetTime;
        unsigned int uiStackID;
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    };
    struct ScriptTimerCompare {
        bool operator()(const BSTSmartPointer<Internal::ScriptTimer> &arElement1, const BSTSmartPointer<Internal::ScriptTimer> &arElement2);
    };
    virtual ~TimerEventHandler();
private:
    TimerEventHandler(const TimerEventHandler &apGameVM);
public:
    TimerEventHandler(GameVM *apGameVM);
    void Update(unsigned int &aruiTimersCount);
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid);
    void WaitLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    void WaitMenuModeLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    void WaitGameTimeLatent(float afTimeInHours, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    void StartTimer(float afTimeInSeconds, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject);
    void CancelTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject);
    void CancelAllTimers(const BSTSmartPointer<BSScript::Object> &apObject);
    void StartGameTimeTimer(float afTimeInHours, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject);
    void CancelGameTimeTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object> &apObject);
    void CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object> &apObject);
    void DumpTimerInfoToLog() const;
    void ForEachTimer(const BSScript::Object &aObject,
                      const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &aFunctor) const;
    void ForEachGameTimeTimer(const BSScript::Object &aObject,
                              const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &aFunctor) const;
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                   BSScript::ErrorLogger &arLogger) const;
private:
    TimerEventHandler &operator=(const TimerEventHandler &);
    bool LoadWaitingTimer(const BSStorage &aStorage, unsigned int auiCurTime, unsigned int auiMaxTime,
                          BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> &arTargetQueue);
    bool LoadTimer(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, unsigned int auiCurTime,
                   unsigned int auiMaxTime,
                   BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer>, ScriptTimerCompare, BSTDefaultBinaryHeap> &arTargetQueue,
                   bool &arDataValid);
    GameVM &rGameVM;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock WaitTimerLock;
    BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitingTimers;
    BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> MenuModeWaitingTimers;
    BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> GameTimeWaitingTimers;
    mutable BSSpinLock TimerLock;
    BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer>, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueue;
    BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer>, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerGameTimeQueue;
};

}  // namespace GameScript
