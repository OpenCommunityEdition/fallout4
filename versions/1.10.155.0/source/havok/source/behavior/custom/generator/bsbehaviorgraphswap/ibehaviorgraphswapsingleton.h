#pragma once

class BSBehaviorGraphSwapGenerator;
class IBehaviorGraphSwapSingleton;
class hkbContext;

class IBehaviorGraphSwapSingleton {
protected:
    virtual ~IBehaviorGraphSwapSingleton();
private:
    virtual void OnActivateImpl(const hkbContext &, BSBehaviorGraphSwapGenerator &) = 0;
    virtual void OnDeactivateImpl(const hkbContext &, BSBehaviorGraphSwapGenerator &) = 0;
public:
    static void OnActivate(const hkbContext &, BSBehaviorGraphSwapGenerator &);
    static void OnDeactivate(const hkbContext &, BSBehaviorGraphSwapGenerator &);
protected:
    static void SetInstance(IBehaviorGraphSwapSingleton * apInstance);
    IBehaviorGraphSwapSingleton();
private:
    static IBehaviorGraphSwapSingleton * pInstance;
};
