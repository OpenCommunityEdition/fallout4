#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstpriorityqueue.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class GameVM;
template <class T, class U> class BSTDefaultBinaryHeap;
template <class T> class BSTThreadScrapFunction;
template <class T> class GreaterThanOperator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class TimerEventHandler; }
namespace GameScript { namespace Internal { class ScriptTimer; }}

namespace GameScript {

class TimerEventHandler : public BSTSingletonSDM<TimerEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    struct WaitingTimer {
        WaitingTimer(unsigned int auiTargetTime, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
        WaitingTimer();
        bool operator>(const WaitingTimer &aOther) const;
        unsigned int uiTargetTime;
        unsigned int uiStackID;
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    };
    struct ScriptTimerCompare {
        bool operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &arElement1, const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &arElement2);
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
    void StartTimer(float afTimeInSeconds, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void CancelTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void StartGameTimeTimer(float afTimeInHours, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void CancelGameTimeTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void DumpTimerInfoToLog() const;
    void ForEachTimer(const BSScript::Object &aObject, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &aFunctor) const;
    void ForEachGameTimeTimer(const BSScript::Object &aObject, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &aFunctor) const;
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    TimerEventHandler &operator=(const TimerEventHandler &);
    bool LoadWaitingTimer(const BSStorage &aStorage, unsigned int auiCurTime, unsigned int auiMaxTime, BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> &arTargetQueue);
    bool LoadTimer(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, unsigned int auiCurTime, unsigned int auiMaxTime, BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, ScriptTimerCompare, BSTDefaultBinaryHeap> &arTargetQueue, bool &arDataValid);
    GameVM &rGameVM;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSSpinLock WaitTimerLock;
    BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitingTimers;
    BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> MenuModeWaitingTimers;
    BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> GameTimeWaitingTimers;
    BSSpinLock TimerLock;
    BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueue;
    BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerGameTimeQueue;
};

}  // namespace GameScript
