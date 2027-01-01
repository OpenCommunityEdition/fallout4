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
    virtual ~IBehaviorGraphSymbolSwapSingleton();
private:
    virtual void OnCloneImpl(const hkbBehaviorGraph &, const hkbBehaviorGraph &, hkbBehaviorGraph &) = 0;
    virtual void OnSubBehaviorActivateImpl(const hkbContext &, hkbBehaviorGraph &) = 0;
    virtual void OnSubBehaviorDeactivateImpl(const hkbContext &, hkbBehaviorGraph &) = 0;
    virtual int GetExternalEventIDImpl(hkbBehaviorGraph &, hkbBehaviorGraph &, int) = 0;
public:
    static void OnClone(const hkbBehaviorGraph &, const hkbBehaviorGraph &, hkbBehaviorGraph &);
    static void OnSubBehaviorActivate(const hkbContext &, hkbBehaviorGraph &);
    static void OnSubBehaviorDeactivate(const hkbContext &, hkbBehaviorGraph &);
    static int GetExternalEventID(hkbBehaviorGraph &, hkbBehaviorGraph &, int);
protected:
    static void SetInstance(IBehaviorGraphSymbolSwapSingleton * apInstance);
    IBehaviorGraphSymbolSwapSingleton();
private:
    static IBehaviorGraphSymbolSwapSingleton * pInstance;
};
