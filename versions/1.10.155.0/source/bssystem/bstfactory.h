#pragma once
#include "bscore/bststatichashmap.h"

template <class T, class U, int V, template <class> class W> class BSTFactoryManager;
template <class T> class BSTSingletonImplicit;
template <class T> struct BSTScatterTableDefaultHashPolicy;

template <class T, class U, int V, template <class> class W>
class BSTFactoryManager : public W<BSTFactoryManager<T, U, V, BSTSingletonImplicit>> {
public:
    typedef T IdentifierT;
    typedef U FactoryT;
    typedef BSTStaticHashMap<T, const U *, V, BSTScatterTableDefaultHashPolicy> FactoryMap;
    bool RegisterFactory(const T & arName, const U * apFactory);
    bool UnregisterFactory(const T &);
    const U * GetFactory(const T & arName);
    // TODO Begin: typename BSTScatterTableBase<BSTScatterTableTraits<T, const U *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<T>, typename BSTStaticHashMapBase<T, const U *, V, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<T, const U *, BSTScatterTableDefaultKVStorage> >, DEPENDENT> >::ConstIterator Begin()
    // TODO End: typename BSTScatterTableBase<BSTScatterTableTraits<T, const U *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<T>, typename BSTStaticHashMapBase<T, const U *, V, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<T, const U *, BSTScatterTableDefaultKVStorage> >, DEPENDENT> >::ConstIterator End()
    // TODO GetAt: void GetAt(const typename BSTScatterTableBase<BSTScatterTableTraits<T, const U *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<T>, typename BSTStaticHashMapBase<T, const U *, V, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<T, const U *, BSTScatterTableDefaultKVStorage> >, DEPENDENT> >::ConstIterator &, T &, const U *&)
private:
    BSTStaticHashMap<T, const U *, V, BSTScatterTableDefaultHashPolicy> Factories;
};

template <class T, class U>
class AutoRegisterFactory : public T {
public:
    AutoRegisterFactory(const unsigned int & aIdentifier);
};
