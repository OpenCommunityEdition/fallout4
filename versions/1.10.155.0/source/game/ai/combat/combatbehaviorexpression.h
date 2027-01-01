#pragma once
#include "game/ai/combat/combatbehaviortree.h"

struct OpNot;
template <class T, class U, class V> class CombatBehaviorBinaryExpression;
template <class T, class U> class CombatBehaviorFunc1;
template <class T, class U> class CombatBehaviorUnaryExpression;
template <class T> class CombatBehaviorExpression;
template <class T> class CombatBehaviorFunc;

struct OpEquals {
};

struct OpNotEquals {
};

struct OpLessThan {
};

struct OpGreaterThan {
};

struct OpAnd {
};

struct OpOr {
};

struct OpNot {
};

template <class T, class U, class V>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const T & arValue1, const U & arValue2);
    operator CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, V> >() const;
protected:
    T Value1;
    U Value2;
};

template <class T, class U>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const T & arValue1);
    operator CombatBehaviorExpression<CombatBehaviorUnaryExpression<T, OpNot> >() const;
protected:
    T Value1;
};

template <class T>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const T & arValue);
    void operator()() const;
    CombatBehaviorExpression<CombatBehaviorUnaryExpression<T, OpNot> > operator!();
protected:
    T Value;
};

template <class T>
class CombatBehaviorFunc {
public:
    CombatBehaviorFunc(T aFunc);
    void operator()() const;
    operator CombatBehaviorExpression<CombatBehaviorFunc<T> >() const;
protected:
    T Function;
};

template <class T, class U>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(T aFunc, const U & arData1);
    void operator()() const;
    operator CombatBehaviorExpression<CombatBehaviorFunc1<T, U> >() const;
protected:
    T Function;
    U Data1;
};

template <class T, class U, class V>
class CombatBehaviorFunc2 {
public:
    CombatBehaviorFunc2(const T aFunc, const CombatBehaviorTree::CombatBehaviorAttacker & arData1, const CombatBehaviorTree::CombatBehaviorTarget & arData2);
    void operator()() const;
    // TODO operator <type>: DEPENDENT operator <type>()
protected:
    T Function;
    CombatBehaviorTree::CombatBehaviorAttacker Data1;
    CombatBehaviorTree::CombatBehaviorTarget Data2;
};

template <class T, class U>
class CombatBehaviorMemberFunc {
    // TODO CombatBehaviorMemberFunc: void CombatBehaviorMemberFunc(DEPENDENT)
public:
    void operator()() const;
    // TODO operator <type>: DEPENDENT operator <type>()
    // TODO Function: its type differs between instantiations, such as const NiPointer<CombatInventoryItem> & (CombatBehaviorEquipContext::*)() const
};

template <class T, class U, class V>
class CombatBehaviorMemberFunc1 {
    // TODO CombatBehaviorMemberFunc1: void CombatBehaviorMemberFunc1(DEPENDENT, const DEPENDENT &)
public:
    void operator()() const;
    // TODO operator <type>: DEPENDENT operator <type>()
    // TODO Function: its type differs between instantiations, such as bool (CombatGroup::*)(Actor *) const
    // TODO Data1: its type differs between instantiations, such as CombatBehaviorTree::CombatBehaviorTarget
};
