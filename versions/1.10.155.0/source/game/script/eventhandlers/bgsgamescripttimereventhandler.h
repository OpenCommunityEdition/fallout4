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

class TimerEventHandler : public BSTSingletonSDM<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    struct WaitingTimer {
        WaitingTimer(unsigned int auiTargetTime, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
        WaitingTimer();
        bool operator>(const GameScript::TimerEventHandler::WaitingTimer & aOther) const;
        unsigned int uiTargetTime;  // 0x0
        unsigned int uiStackID;  // 0x4
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x8
    };
    struct ScriptTimerCompare {
        bool operator()(const BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> & arElement1, const BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> & arElement2);
    };
    virtual ~TimerEventHandler();
private:
    TimerEventHandler(const GameScript::TimerEventHandler & apGameVM);
public:
    TimerEventHandler(GameVM * apGameVM);
    void Update(unsigned int & aruiTimersCount);
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arDataValid);
    void WaitLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void WaitMenuModeLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void WaitGameTimeLatent(float afTimeInHours, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void StartTimer(float afTimeInSeconds, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void CancelTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void StartGameTimeTimer(float afTimeInHours, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void CancelGameTimeTimer(unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void DumpTimerInfoToLog() const;
    void ForEachTimer(const BSScript::Object & aObject, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> & aFunctor) const;
    void ForEachGameTimeTimer(const BSScript::Object & aObject, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> & aFunctor) const;
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::TimerEventHandler & operator=(const GameScript::TimerEventHandler &);
    bool LoadWaitingTimer(const BSStorage & aStorage, unsigned int auiCurTime, unsigned int auiMaxTime, BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTDefaultBinaryHeap> & arTargetQueue);
    bool LoadTimer(const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, unsigned int auiCurTime, unsigned int auiMaxTime, BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTDefaultBinaryHeap> & arTargetQueue, bool & arDataValid);
    GameVM & rGameVM;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
    BSSpinLock WaitTimerLock;  // 0x20
    BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTDefaultBinaryHeap> WaitingTimers;  // 0x28
    BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTDefaultBinaryHeap> MenuModeWaitingTimers;  // 0x40
    BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer, GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>, BSTDefaultBinaryHeap> GameTimeWaitingTimers;  // 0x58
    BSSpinLock TimerLock;  // 0x70
    BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueue;  // 0x78
    BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTDefaultBinaryHeap> TimerGameTimeQueue;  // 0x90
};

}  // namespace GameScript
