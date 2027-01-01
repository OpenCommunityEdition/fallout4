#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"

#undef BS_FILE
#ifdef BS_ALT_BSTFACTORY   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSTFactory.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\bssystem\\BSTFactory.h"
#endif

// The factories of a kind, by name. Each registers itself with an AutoRegisterFactory.
template <class T, class U, int V, template <class> class SingletonPolicy = BSTSingletonImplicit>
class BSTFactoryManager : public SingletonPolicy<BSTFactoryManager<T, U, V, SingletonPolicy> > {
public:
    typedef T IdentifierT;
    typedef U FactoryT;
    typedef BSTStaticHashMap<T, const U *, V> FactoryMap;
    typedef typename FactoryMap::ConstIterator ConstIterator;

    bool RegisterFactory(const T &arName, const U *apFactory) {
        BSASSERT(101, apFactory, "nullptr pointer passed in to RegisterFactory()");
        const U *pdummy = nullptr;
        BSASSERT(105, (Factories.GetAt(arName, pdummy), !pdummy),
                 "Registering a factory multiple times is not supported; have you accidentally placed an AutoCreateFactory in a header?");
        Factories.SetAt(arName, apFactory);
        return true;
    }

    bool UnregisterFactory(const T &arName) { return Factories.Remove(arName); }

    const U *GetFactory(const T &arName) {
        const U *pFactory = nullptr;
        Factories.GetAt(arName, pFactory);
        return pFactory;
    }

    ConstIterator Begin() const { return Factories.Begin(); }
    ConstIterator End() const { return Factories.End(); }
    void GetAt(const ConstIterator &arIter, T &arName, const U *&arpFactory) const { Factories.GetAt(arIter, arName, arpFactory); }

private:
    FactoryMap Factories;
};

// A static object of this class makes a factory known to its manager when the program starts.
template <class T, class FactoryManager>
class AutoRegisterFactory : public T {
public:
    AutoRegisterFactory(const typename FactoryManager::IdentifierT &aIdentifier) {
        FactoryManager::QInstance().RegisterFactory(aIdentifier, static_cast<const T *>(this));
    }
};
