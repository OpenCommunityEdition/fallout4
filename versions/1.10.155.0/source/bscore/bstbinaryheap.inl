#pragma once

namespace InternalBinaryHeapAlg { template <class T> struct FindFunctor; }

namespace InternalBinaryHeapAlg {

template <class T>
struct FindFunctor {
    // TODO FindFunctor: DEPENDENT FindFunctor(const InternalBinaryHeapAlg::FindFunctor<T> &)
    // TODO FindFunctor: DEPENDENT FindFunctor(const T &)
    // TODO operator(): DEPENDENT operator()(const T &)
private:
    InternalBinaryHeapAlg::FindFunctor<T> & operator=(const InternalBinaryHeapAlg::FindFunctor<T> &);
    const T & rElementToFind;
};

}  // namespace InternalBinaryHeapAlg
