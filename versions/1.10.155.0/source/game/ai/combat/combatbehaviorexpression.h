#pragma once
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviortree.h"

// Conditions and values of a behavior tree, which are evaluated when a thread comes to their node. The tree is built with these
// classes: a function of a context or of the actor is an expression, and so is what the operators make of expressions.

template <class T> class CombatBehaviorExpression;

// How an operator finds its result, R being the type that is asked for.
struct OpEquals {
    template <class R, class T, class U>
    static bool Apply(const T &arValue1, const U &arValue2) {
        return static_cast<U>(arValue1) == arValue2;
    }
};

struct OpNotEquals {
    template <class R, class T, class U>
    static bool Apply(const T &arValue1, const U &arValue2) {
        return static_cast<U>(arValue1) != arValue2;
    }
};

struct OpLessThan {
    template <class R, class T, class U>
    static bool Apply(const T &arValue1, const U &arValue2) {
        return static_cast<U>(arValue1) < arValue2;
    }
};

struct OpGreaterThan {
    template <class R, class T, class U>
    static bool Apply(const T &arValue1, const U &arValue2) {
        return static_cast<U>(arValue1) > arValue2;
    }
};

struct OpAnd {
    template <class R, class T, class U>
    static bool Apply(const T &arValue1, const U &arValue2) {
        return static_cast<R>(arValue1) && static_cast<R>(arValue2);
    }
};

struct OpOr {
    template <class R, class T, class U>
    static bool Apply(const T &arValue1, const U &arValue2) {
        return static_cast<R>(arValue1) || static_cast<R>(arValue2);
    }
};

struct OpNot {
    template <class R> static bool Apply(const R &arValue1) { return !arValue1; }
};

template <class T, class U, class V>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const T &arValue1, const U &arValue2) : Value1(arValue1), Value2(arValue2) {}
    operator CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, V> >() const {
        return CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, V> >(*this);
    }

    template <class R> operator R() const { return V::template Apply<R>(Value1, Value2); }

protected:
    T Value1;
    U Value2;
};

template <class T, class U>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const T &arValue1) : Value1(arValue1) {}
    operator CombatBehaviorExpression<CombatBehaviorUnaryExpression<T, U> >() const {
        return CombatBehaviorExpression<CombatBehaviorUnaryExpression<T, U> >(*this);
    }

    template <class R> operator R() const { return U::template Apply<R>(static_cast<R>(Value1)); }

protected:
    T Value1;
};

template <class T>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const T &arValue) : Value(arValue) {}
    template <class R> operator R() const { return static_cast<R>(Value); }
    void operator()() const { Value(); }

    template <class U>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpEquals> > operator==(const U &arValue2) {
        return CombatBehaviorBinaryExpression<T, U, OpEquals>(Value, arValue2);
    }

    template <class U>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpNotEquals> > operator!=(const U &arValue2) {
        return CombatBehaviorBinaryExpression<T, U, OpNotEquals>(Value, arValue2);
    }

    template <class U>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpLessThan> > operator<(const U &arValue2) {
        return CombatBehaviorBinaryExpression<T, U, OpLessThan>(Value, arValue2);
    }

    template <class U>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpGreaterThan> > operator>(const U &arValue2) {
        return CombatBehaviorBinaryExpression<T, U, OpGreaterThan>(Value, arValue2);
    }

    template <class U>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpAnd> > operator&&(const U &arValue2) {
        return CombatBehaviorBinaryExpression<T, U, OpAnd>(Value, arValue2);
    }

    template <class U>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpOr> > operator||(const U &arValue2) {
        return CombatBehaviorBinaryExpression<T, U, OpOr>(Value, arValue2);
    }

    CombatBehaviorExpression<CombatBehaviorUnaryExpression<T, OpNot> > operator!() {
        return CombatBehaviorUnaryExpression<T, OpNot>(Value);
    }

protected:
    T Value;
};

// Functions, with up to two arguments that are expressions or constants.
template <class T>
class CombatBehaviorFunc {
public:
    CombatBehaviorFunc(T aFunc) : Function(aFunc) {}
    operator CombatBehaviorExpression<CombatBehaviorFunc<T> >() const {
        return CombatBehaviorExpression<CombatBehaviorFunc<T> >(*this);
    }

    template <class R> operator R() const { return Function(); }
    void operator()() const { Function(); }

protected:
    T Function;
};

template <class T, class U>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(T aFunc, const U &arData1) : Function(aFunc), Data1(arData1) {}
    operator CombatBehaviorExpression<CombatBehaviorFunc1<T, U> >() const {
        return CombatBehaviorExpression<CombatBehaviorFunc1<T, U> >(*this);
    }

    template <class R> operator R() const { return Function(Data1); }
    void operator()() const { Function(Data1); }

protected:
    T Function;
    U Data1;
};

template <class T, class U, class V>
class CombatBehaviorFunc2 {
public:
    CombatBehaviorFunc2(const T aFunc, const U &arData1, const V &arData2) : Function(aFunc), Data1(arData1), Data2(arData2) {}
    operator CombatBehaviorExpression<CombatBehaviorFunc2<T, U, V> >() const {
        return CombatBehaviorExpression<CombatBehaviorFunc2<T, U, V> >(*this);
    }

    template <class R> operator R() const { return Function(Data1, Data2); }
    void operator()() const { Function(Data1, Data2); }

protected:
    T Function;
    U Data1;
    V Data2;
};

// Functions of a class T, called for the object that CombatBehaviorController::GetClass finds.
template <class T, class U>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(U aFunc) : Function(aFunc) {}
    operator CombatBehaviorExpression<CombatBehaviorMemberFunc<T, U> >() const {
        return CombatBehaviorExpression<CombatBehaviorMemberFunc<T, U> >(*this);
    }

    template <class R> operator R() const { return (CombatBehaviorController::GetClass<T>()->*Function)(); }
    void operator()() const { (CombatBehaviorController::GetClass<T>()->*Function)(); }

protected:
    U Function;
};

template <class T, class U, class V>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(U aFunc, const V &arData1) : Function(aFunc), Data1(arData1) {}
    operator CombatBehaviorExpression<CombatBehaviorMemberFunc1<T, U, V> >() const {
        return CombatBehaviorExpression<CombatBehaviorMemberFunc1<T, U, V> >(*this);
    }

    template <class R> operator R() const { return (CombatBehaviorController::GetClass<T>()->*Function)(Data1); }
    void operator()() const { (CombatBehaviorController::GetClass<T>()->*Function)(Data1); }

protected:
    U Function;
    V Data1;
};
