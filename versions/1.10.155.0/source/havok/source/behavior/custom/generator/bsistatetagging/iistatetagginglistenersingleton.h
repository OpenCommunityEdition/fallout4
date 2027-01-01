#pragma once

class IiStateTaggingListenerSingleton;
class hkbContext;
class hkbStateMachine;

class IiStateTaggingListenerSingleton {
protected:
    virtual ~IiStateTaggingListenerSingleton() {}
private:
    virtual void OnStateListenerEnterImpl(const hkbContext &, const hkbStateMachine &, int, int) = 0;
    virtual void OnStateListenerExitImpl(const hkbContext &, const hkbStateMachine &, int, int) = 0;
public:

    static void OnStateListenerEnter(const hkbContext &a0, const hkbStateMachine &a1, int a2, int a3) {
        if (pInstance)
            pInstance->OnStateListenerEnterImpl(a0, a1, a2, a3);
    }

    static void OnStateListenerExit(const hkbContext &a0, const hkbStateMachine &a1, int a2, int a3) {
        if (pInstance)
            pInstance->OnStateListenerExitImpl(a0, a1, a2, a3);
    }

protected:
    static void SetInstance(IiStateTaggingListenerSingleton * apInstance) { pInstance = apInstance; }
    IiStateTaggingListenerSingleton() {}
private:
    static IiStateTaggingListenerSingleton * pInstance;
};
