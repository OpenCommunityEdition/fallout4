#pragma once

class BSBehaviorGraphSwapGenerator;
class IBehaviorGraphSwapSingleton;
class hkbContext;

class IBehaviorGraphSwapSingleton {
protected:
    virtual ~IBehaviorGraphSwapSingleton() {}
private:
    virtual void OnActivateImpl(const hkbContext &, BSBehaviorGraphSwapGenerator &) = 0;
    virtual void OnDeactivateImpl(const hkbContext &, BSBehaviorGraphSwapGenerator &) = 0;
public:

    static void OnActivate(const hkbContext &a0, BSBehaviorGraphSwapGenerator &a1) {
        if (pInstance)
            pInstance->OnActivateImpl(a0, a1);
    }

    static void OnDeactivate(const hkbContext &a0, BSBehaviorGraphSwapGenerator &a1) {
        if (pInstance)
            pInstance->OnDeactivateImpl(a0, a1);
    }

protected:
    static void SetInstance(IBehaviorGraphSwapSingleton * apInstance) { pInstance = apInstance; }
    IBehaviorGraphSwapSingleton() {}
private:
    static IBehaviorGraphSwapSingleton * pInstance;
};
