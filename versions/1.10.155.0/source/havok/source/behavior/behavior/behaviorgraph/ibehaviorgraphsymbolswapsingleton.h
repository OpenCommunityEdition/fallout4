#pragma once

class IBehaviorGraphSymbolSwapSingleton;
class hkbBehaviorGraph;
class hkbContext;

namespace BehaviorSymbolSwapUserData {

enum SymbolSwapStatus {
    SSS_NOT_SWAPPING,
};

}  // namespace BehaviorSymbolSwapUserData

class IBehaviorGraphSymbolSwapSingleton {
protected:
    virtual ~IBehaviorGraphSymbolSwapSingleton() {}
private:
    virtual void OnCloneImpl(const hkbBehaviorGraph &, const hkbBehaviorGraph &, hkbBehaviorGraph &) = 0;
    virtual void OnSubBehaviorActivateImpl(const hkbContext &, hkbBehaviorGraph &) = 0;
    virtual void OnSubBehaviorDeactivateImpl(const hkbContext &, hkbBehaviorGraph &) = 0;
    virtual int GetExternalEventIDImpl(hkbBehaviorGraph &, hkbBehaviorGraph &, int) = 0;
public:

    static void OnClone(const hkbBehaviorGraph &a0, const hkbBehaviorGraph &a1, hkbBehaviorGraph &a2) {
        if (pInstance)
            pInstance->OnCloneImpl(a0, a1, a2);
    }

    static void OnSubBehaviorActivate(const hkbContext &a0, hkbBehaviorGraph &a1) {
        if (pInstance)
            pInstance->OnSubBehaviorActivateImpl(a0, a1);
    }

    static void OnSubBehaviorDeactivate(const hkbContext &a0, hkbBehaviorGraph &a1) {
        if (pInstance)
            pInstance->OnSubBehaviorDeactivateImpl(a0, a1);
    }

    static int GetExternalEventID(hkbBehaviorGraph &a0, hkbBehaviorGraph &a1, int a2) {
        return pInstance ? pInstance->GetExternalEventIDImpl(a0, a1, a2) : 0;
    }

protected:
    static void SetInstance(IBehaviorGraphSymbolSwapSingleton * apInstance) { pInstance = apInstance; }
    IBehaviorGraphSymbolSwapSingleton() {}
private:
    static IBehaviorGraphSymbolSwapSingleton * pInstance;
};
