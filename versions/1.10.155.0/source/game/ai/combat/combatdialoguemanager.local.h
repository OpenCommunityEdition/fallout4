#pragma once

class AITimer;
class BSReadWriteLock;
class GameSettingCollection;
template <class T> class CombatBlackboardKey;
template <class T> class SettingT;

enum TIMER {
    TIMER_NONE,
    TIMER_PERSONAL,
    TIMER_GROUP,
    TIMER_BOTH,
};

struct CombatDialogueTopicData {
    const char * pName;  // 0x0
    CombatBlackboardKey<AITimer> * pTimerKey;  // 0x8
    SettingT<GameSettingCollection> * pTimeMinSetting;  // 0x10
    SettingT<GameSettingCollection> * pTimeMaxSetting;  // 0x18
    SettingT<GameSettingCollection> * pGlobalTimeSetting;  // 0x20
    SettingT<GameSettingCollection> * pDistanceMultSetting;  // 0x28
    TIMER eTimer;  // 0x30
    TIMER eFailureTimer;  // 0x34
};

struct AutoCombatDialogueWriteLock {
    AutoCombatDialogueWriteLock(BSReadWriteLock * apLock);
    ~AutoCombatDialogueWriteLock();
    bool QLocked() const;
    BSReadWriteLock * pLock;  // 0x0
};

namespace `anonymous-namespace' {

enum DIALOGUE_RESULT {
    DIALOGUE_RESULT_NONE,
    DIALOGUE_RESULT_CANT_TALK,
    DIALOGUE_RESULT_TIMER,
    DIALOGUE_RESULT_GLOBAL_TIMER,
    DIALOGUE_RESULT_TOO_FAR,
    DIALOGUE_RESULT_NOT_FOUND,
    DIALOGUE_RESULT_FAILED,
    DIALOGUE_RESULT_SUCCESS,
    DIALOGUE_RESULT_COUNT,
};

}  // namespace `anonymous-namespace'
