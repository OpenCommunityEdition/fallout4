#pragma once
#include "bscore/bscoretypes.h"

namespace BSContainer { template <class T, class U, class V> class ForEachKeyFunctor; template <class T, class U, class V> class ForEachValueFunctor; }

namespace BSContainer {

template <class T, class U>
class HashMapDeleter {
    // TODO operator(): BSContainer::ForEachResult operator()(const DEPENDENT &, U)
};

template <class T, class U, class V>
class ForEachValueFunctor {
    // TODO ForEachValueFunctor: DEPENDENT ForEachValueFunctor()
    // TODO ForEachValueFunctor: DEPENDENT ForEachValueFunctor(const BSContainer::ForEachValueFunctor<T, U, V> &)
    // TODO ForEachValueFunctor: DEPENDENT ForEachValueFunctor(V &)
    // TODO ~ForEachValueFunctor: DEPENDENT ~ForEachValueFunctor()
public:
    const BSContainer::ForEachValueFunctor<T, U, V> & operator=(const BSContainer::ForEachValueFunctor<T, U, V> &);
    BSContainer::ForEachResult operator()(const T &, const U &);
private:
    V & rFunctor;
};

template <class T, class U, class V>
class ForEachKeyFunctor {
    ForEachKeyFunctor();
public:
    ForEachKeyFunctor(const BSContainer::ForEachKeyFunctor<T, U, V> & arFunctor);
    // TODO ForEachKeyFunctor: void ForEachKeyFunctor(DEPENDENT)
    ~ForEachKeyFunctor();
    const BSContainer::ForEachKeyFunctor<T, U, V> & operator=(const BSContainer::ForEachKeyFunctor<T, U, V> &);
    BSContainer::ForEachResult operator()(const T &, const U &);
    // TODO rFunctor: its type differs between instantiations, such as BSContainer::ForEachResult (*)(const bhkNPCollisionObject *)
};

}  // namespace BSContainer
