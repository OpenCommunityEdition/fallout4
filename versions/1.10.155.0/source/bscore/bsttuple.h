#pragma once

template <class T, class U, class V> struct BSTTuple3;
template <class T, class U> struct BSTTuple;

template <class T, class U>
struct BSTTuple {
    typedef BSTTuple<T, U> TupleType;
    BSTTuple(BSTTuple<T, U> && arOtherPair);
    BSTTuple(const BSTTuple<T, U> & arOtherPair);
    BSTTuple(const T & arFirst, const U & arSecond);
    BSTTuple();
    void Set(BSTTuple<T, U> && aRhs);
    void Set(const BSTTuple<T, U> & aRhs);
    BSTTuple<T, U> & operator=(BSTTuple<T, U> && arOtherPair);
    BSTTuple<T, U> & operator=(const BSTTuple<T, U> & arOtherPair);
    T First;
    U Second;
};

template <class T, class U, class V>
struct BSTTuple3 : public BSTTuple<T, U> {
    typedef BSTTuple<T, U> BaseType;
    typedef BSTTuple3<T, U, V> TupleType;
    BSTTuple3(BSTTuple3<T, U, V> && arOtherTuple);
    BSTTuple3(const BSTTuple3<T, U, V> & arOtherTuple);
    BSTTuple3(const T & arFirst, const U & arSecond, const V & arThird);
    BSTTuple3();
    void Set(BSTTuple3<T, U, V> && aRhs);
    void Set(const BSTTuple3<T, U, V> & aRhs);
    BSTTuple3<T, U, V> & operator=(BSTTuple3<T, U, V> && amOtherTuple);
    BSTTuple3<T, U, V> & operator=(const BSTTuple3<T, U, V> & amOtherTuple);
    V Third;
};

namespace TupleUtils {

template <class T, class U>
struct FirstObjectSortingFunctor {
    typedef BSTTuple<T, U> TupleType;
    FirstObjectSortingFunctor();
    int operator()(const BSTTuple<T, U> & arP0, const BSTTuple<T, U> & arP1) const;
};

template <class T, class U>
struct SecondObjectSortingFunctor {
    typedef BSTTuple<T, float> TupleType;
    SecondObjectSortingFunctor();
    int operator()(const BSTTuple<T, float> & arP0, const BSTTuple<T, float> & arP1) const;
};

template <class T, class U>
struct SecondObjectReverseSortingFunctor : public TupleUtils::SecondObjectSortingFunctor<T, U> {
    typedef BSTTuple<T, U> TupleType;
    // TODO operator(): DEPENDENT operator()(const BSTTuple<T, U> &, const BSTTuple<T, U> &)
};

template <class T, class U>
class SecondObjectGreaterThanOperator {
public:
    typedef BSTTuple<T, U> TupleType;
    // TODO SecondObjectGreaterThanOperator: DEPENDENT SecondObjectGreaterThanOperator()
    // TODO operator(): DEPENDENT operator()(const BSTTuple<T, U> &, const BSTTuple<T, U> &)
};

template <class T, class U>
struct FirstObjectComparisonFunctor {
    FirstObjectComparisonFunctor();
    bool operator()(const BSTTuple<T, U> & arP0, const T & arP1) const;
};

template <class T, class U>
struct SecondObjectComparisonFunctor {
    SecondObjectComparisonFunctor();
    bool operator()(const BSTTuple<T, U> & arP0, const U & arP1) const;
};

template <class T, class U>
struct BothObjectsComparisonFunctor {
    typedef BSTTuple<T, T> TupleType;
    // TODO BothObjectsComparisonFunctor: DEPENDENT BothObjectsComparisonFunctor()
    // TODO operator(): DEPENDENT operator()(const BSTTuple<T, T> &, const BSTTuple<T, T> &)
};

}  // namespace TupleUtils
