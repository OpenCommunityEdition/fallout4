#pragma once
#include "game/ai/combat/combatptr.h"

class CombatBehaviorThread;
class CombatDelegateBase;

class CombatDelegateBase {
public:
    typedef void (*VoidFunctionType)();
    CombatDelegateBase(CombatBehaviorThread * apThread, const void * apObject, void (*apFunction)());
    CombatDelegateBase(const void * apObject, void (*apFunction)());
    CombatDelegateBase();
    bool operator==(const CombatPtr & arDelegate) const;
    bool operator==(const CombatDelegateBase & arDelegate) const;
    const CombatPtr & QObject() const;
protected:
    CombatPtr pObjectPtr;  // 0x0
    void (*pFunction)();  // 0x10
};

template <class T>
class CombatDelegate : public CombatDelegateBase {
    // TODO typedef void (*FunctionType)(const CombatPtr &, DEPENDENT &)
    // TODO CombatDelegate: void CombatDelegate(CombatBehaviorThread *, const void *, void (*)(const CombatPtr &, DEPENDENT &))
    // TODO CombatDelegate: void CombatDelegate(const void *, void (*)(const CombatPtr &, DEPENDENT &))
public:
    CombatDelegate();
    // TODO operator(): void operator()(DEPENDENT &)
};

namespace CombatDelegateUtilities {

template <class T, class U, class V>
struct CombatDelegateFactory1 {
    // TODO typedef CombatDelegate<DEPENDENT> DelegateType
};

}  // namespace CombatDelegateUtilities
