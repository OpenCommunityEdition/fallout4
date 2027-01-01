#pragma once
#include "bscore/bscoretypes.h"
#include <utility>

template <class T, class U>
struct BSTTuple {
    typedef BSTTuple<T, U> TupleType;

    BSTTuple() {}
    BSTTuple(const T &arFirst, const U &arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple<T, U> &arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}
    BSTTuple(BSTTuple<T, U> &&arOtherPair) : First(std::move(arOtherPair.First)), Second(std::move(arOtherPair.Second)) {}

    void Set(const BSTTuple<T, U> &aRhs) {
        First = aRhs.First;
        Second = aRhs.Second;
    }

    void Set(BSTTuple<T, U> &&aRhs) {
        First = std::move(aRhs.First);
        Second = std::move(aRhs.Second);
    }

    BSTTuple<T, U> &operator=(const BSTTuple<T, U> &arOtherPair) {
        if (&arOtherPair != this)
            Set(arOtherPair);
        return *this;
    }

    BSTTuple<T, U> &operator=(BSTTuple<T, U> &&arOtherPair) {
        if (&arOtherPair != this)
            Set(std::move(arOtherPair));
        return *this;
    }

    T First;
    U Second;
};

template <class T, class U>
bool operator==(const BSTTuple<T, U> &arLeft, const BSTTuple<T, U> &arRight) {
    return arLeft.First == arRight.First && arLeft.Second == arRight.Second;
}

template <class T, class U, class V>
struct BSTTuple3 : public BSTTuple<T, U> {
    typedef BSTTuple<T, U> BaseType;
    typedef BSTTuple3<T, U, V> TupleType;

    BSTTuple3() {}
    BSTTuple3(const T &arFirst, const U &arSecond, const V &arThird) : BaseType(arFirst, arSecond), Third(arThird) {}
    BSTTuple3(const BSTTuple3<T, U, V> &arOtherTuple) : BaseType(arOtherTuple), Third(arOtherTuple.Third) {}
    BSTTuple3(BSTTuple3<T, U, V> &&arOtherTuple) : BaseType(std::move(arOtherTuple)), Third(std::move(arOtherTuple.Third)) {}

    void Set(const BSTTuple3<T, U, V> &aRhs) {
        BaseType::Set(aRhs);
        Third = aRhs.Third;
    }

    void Set(BSTTuple3<T, U, V> &&aRhs) {
        BaseType::Set(std::move(aRhs));
        Third = std::move(aRhs.Third);
    }

    BSTTuple3<T, U, V> &operator=(const BSTTuple3<T, U, V> &amOtherTuple) {
        if (&amOtherTuple != this)
            Set(amOtherTuple);
        return *this;
    }

    BSTTuple3<T, U, V> &operator=(BSTTuple3<T, U, V> &&amOtherTuple) {
        if (&amOtherTuple != this)
            Set(std::move(amOtherTuple));
        return *this;
    }

    V Third;
};

// Functors to sort and search arrays of tuples.
namespace TupleUtils {

template <class T, class U>
struct FirstObjectSortingFunctor {
    typedef BSTTuple<T, U> TupleType;

    FirstObjectSortingFunctor() {}

    int operator()(const TupleType &arP0, const TupleType &arP1) const {
        int iResult = 0;
        if (arP0.First > arP1.First)
            iResult = 1;
        else if (arP1.First > arP0.First)
            iResult = -1;
        return iResult;
    }
};

template <class T, class U>
struct SecondObjectSortingFunctor {
    typedef BSTTuple<T, U> TupleType;

    SecondObjectSortingFunctor() {}

    int operator()(const TupleType &arP0, const TupleType &arP1) const {
        int iResult = 0;
        if (arP0.Second > arP1.Second)
            iResult = 1;
        else if (arP1.Second > arP0.Second)
            iResult = -1;
        return iResult;
    }
};

template <class T, class U>
struct SecondObjectReverseSortingFunctor : public SecondObjectSortingFunctor<T, U> {
    typedef BSTTuple<T, U> TupleType;

    int operator()(const TupleType &arP0, const TupleType &arP1) const {
        return -SecondObjectSortingFunctor<T, U>::operator()(arP0, arP1);
    }
};

template <class T, class U>
class SecondObjectGreaterThanOperator {
public:
    typedef BSTTuple<T, U> TupleType;

    SecondObjectGreaterThanOperator() {}
    bool operator()(const TupleType &arP0, const TupleType &arP1) const { return arP0.Second > arP1.Second; }
};

template <class T, class U>
struct FirstObjectComparisonFunctor {
    FirstObjectComparisonFunctor() {}
    bool operator()(const BSTTuple<T, U> &arP0, const T &arP1) const { return arP1 == arP0.First; }
};

template <class T, class U>
struct SecondObjectComparisonFunctor {
    SecondObjectComparisonFunctor() {}
    bool operator()(const BSTTuple<T, U> &arP0, const U &arP1) const { return arP1 == arP0.Second; }
};

template <class T, class U>
struct BothObjectsComparisonFunctor {
    typedef BSTTuple<T, U> TupleType;

    BothObjectsComparisonFunctor() {}
    bool operator()(const TupleType &arP0, const TupleType &arP1) const { return arP0 == arP1; }
};

}  // namespace TupleUtils
