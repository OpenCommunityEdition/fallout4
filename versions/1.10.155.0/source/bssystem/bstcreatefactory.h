#pragma once
#include "bssystem/bstfactory.h"

class CombatObjectBase;
template <class T, class U, int V> class BSTCreateFactoryManager;
template <class T, class U> struct BSTDerivedCreator;
template <class T> class BSTSingletonImplicit;
template <class T> struct IBSTCreator;

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T * Create() const = 0;
    virtual void Destroy(const T *) const = 0;
};

template <class T, class U, int V>
class BSTCreateFactoryManager : public BSTFactoryManager<T, IBSTCreator<U>, V, BSTSingletonImplicit> {
public:
    typedef U BaseClassT;
    typedef BSTFactoryManager<T, IBSTCreator<U>, V, BSTSingletonImplicit> BSTFactoryType;
    static U * Create(const T & arIdentifier);
    static void Destroy(const T & arIdentifier, const U * apCreatedObject);
};

template <class T, class U>
struct BSTDerivedCreator : public IBSTCreator<CombatObjectBase> {
    virtual CombatObjectBase * Create() const;
    virtual void Destroy(const CombatObjectBase * apCreatedObject) const;
};

template <class T, class U>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> > {
    AutoRegisterCreator(const unsigned int & arIdentifier);
};
