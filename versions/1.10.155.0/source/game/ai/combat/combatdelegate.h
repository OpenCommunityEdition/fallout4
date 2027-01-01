#pragma once
#include "game/ai/combat/combatptr.h"

class CombatBehaviorThread;

// A function that is called for an object.
class CombatDelegateBase {
public:
    typedef void (*VoidFunctionType)();

    CombatDelegateBase() : pFunction(0) {}
    CombatDelegateBase(const void *apObject, VoidFunctionType apFunction) : pObjectPtr(apObject), pFunction(apFunction) {}
    CombatDelegateBase(CombatBehaviorThread *apThread, const void *apObject, VoidFunctionType apFunction)
        : pObjectPtr(apThread, apObject), pFunction(apFunction) {}

    bool operator==(const CombatDelegateBase &arDelegate) const {
        return pObjectPtr == arDelegate.pObjectPtr && pFunction == arDelegate.pFunction;
    }

    bool operator==(const CombatPtr &arObjectPtr) const { return pObjectPtr == arObjectPtr; }
    const CombatPtr &QObject() const { return pObjectPtr; }

protected:
    CombatPtr pObjectPtr;
    VoidFunctionType pFunction;
};

// T is the type of a function, such as void(const CombatActorHitEvent &).
template <class T>
class CombatDelegate;

template <class T>
class CombatDelegate<void(T)> : public CombatDelegateBase {
public:
    typedef void (*FunctionType)(const CombatPtr &, T);

    CombatDelegate() {}
    CombatDelegate(const void *apObject, FunctionType apFunction)
        : CombatDelegateBase(apObject, reinterpret_cast<VoidFunctionType>(apFunction)) {}
    CombatDelegate(CombatBehaviorThread *apThread, const void *apObject, FunctionType apFunction)
        : CombatDelegateBase(apThread, apObject, reinterpret_cast<VoidFunctionType>(apFunction)) {}

    void operator()(T arData1) const { reinterpret_cast<FunctionType>(pFunction)(pObjectPtr, arData1); }
};

namespace CombatDelegateUtilities {

// Makes the delegate of a method of class T with the result U and the argument V.
template <class T, class U, class V>
struct CombatDelegateFactory1 {
    typedef CombatDelegate<void(V)> DelegateType;

    template <U (T::*pFunction)(V)>
    static void EvaluateFunction(const CombatPtr &arObjectPtr, V arData1) {
        T *pObject = arObjectPtr;
        (pObject->*pFunction)(arData1);
    }

    template <U (T::*pFunction)(V)> static DelegateType CreateDelegate(T *apObject) {
        return DelegateType(apObject, &EvaluateFunction<pFunction>);
    }
};

template <class T, class U, class V>
CombatDelegateFactory1<T, U, V> GetDelegateFactory(U (T::*)(V)) {
    return CombatDelegateFactory1<T, U, V>();
}

}  // namespace CombatDelegateUtilities
