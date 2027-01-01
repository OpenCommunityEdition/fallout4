#pragma once

class IStateMachineCallbackSingleton;
class hkbContext;
class hkbStateMachine;

namespace StateMachineUserData {

enum StateMachineCallbackType {
    CS_NO_CALLBACK,
    CS_SPEED_INFORMATION_CALLBACK = 4,
};

}  // namespace StateMachineUserData

class IStateMachineCallbackSingleton {
protected:
    virtual ~IStateMachineCallbackSingleton();
private:
    virtual void OnActivateImpl(const hkbContext &, const hkbStateMachine &) = 0;
    virtual void OnDeactivateImpl(const hkbContext &, const hkbStateMachine &) = 0;
public:
    static void OnActivate(const hkbContext &, const hkbStateMachine &);
    static void OnDeactivate(const hkbContext &, const hkbStateMachine &);
private:
    IStateMachineCallbackSingleton(const IStateMachineCallbackSingleton &);
protected:
    IStateMachineCallbackSingleton();
    static void SetInstance(IStateMachineCallbackSingleton * apInstance);
private:
    IStateMachineCallbackSingleton & operator=(const IStateMachineCallbackSingleton &);
    static IStateMachineCallbackSingleton * pInstance;
};
