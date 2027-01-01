#pragma once

class IiStateTaggingListenerSingleton;
class hkbContext;
class hkbStateMachine;

class IiStateTaggingListenerSingleton {
protected:
    virtual ~IiStateTaggingListenerSingleton();
private:
    virtual void OnStateListenerEnterImpl(const hkbContext &, const hkbStateMachine &, int, int) = 0;
    virtual void OnStateListenerExitImpl(const hkbContext &, const hkbStateMachine &, int, int) = 0;
public:
    static void OnStateListenerEnter(const hkbContext &, const hkbStateMachine &, int, int);
    static void OnStateListenerExit(const hkbContext &, const hkbStateMachine &, int, int);
protected:
    static void SetInstance(IiStateTaggingListenerSingleton * apInstance);
    IiStateTaggingListenerSingleton();
private:
    static IiStateTaggingListenerSingleton * pInstance;
};
