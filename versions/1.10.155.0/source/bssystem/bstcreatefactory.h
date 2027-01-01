#pragma once
#include "bssystem/bstfactory.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSTCreateFactory.h"

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator() {}
    virtual T *Create() const = 0;
    virtual void Destroy(const T *apCreatedObject) const = 0;
};

// Creates objects of classes derived from U by their name.
template <class T, class U, int V>
class BSTCreateFactoryManager : public BSTFactoryManager<T, IBSTCreator<U>, V, BSTSingletonImplicit> {
public:
    typedef U BaseClassT;
    typedef BSTFactoryManager<T, IBSTCreator<U>, V, ::BSTSingletonImplicit> BSTFactoryType;

    static U *Create(const T &arIdentifier) {
        U *pRet = nullptr;
        const IBSTCreator<U> *pCreator = BSTFactoryType::QInstance().GetFactory(arIdentifier);
        if (pCreator)
            pRet = pCreator->Create();
        return pRet;
    }

    static void Destroy(const T &arIdentifier, const U *apCreatedObject) {
        const IBSTCreator<U> *pCreator = BSTFactoryType::QInstance().GetFactory(arIdentifier);
        BSASSERT(94, pCreator, "BSTCreateFactory::Destroy() - Could not find factory for this type");
        if (pCreator)
            pCreator->Destroy(apCreatedObject);
    }
};

template <class T, class U>
struct BSTDerivedCreator : public IBSTCreator<U> {
    virtual U *Create() const { return new T; }
    virtual void Destroy(const U *apCreatedObject) const { delete apCreatedObject; }
};

template <class T, class FactoryManager>
struct AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<T, typename FactoryManager::BaseClassT>, FactoryManager> {
    AutoRegisterCreator(const typename FactoryManager::IdentifierT &arIdentifier)
        : AutoRegisterFactory<BSTDerivedCreator<T, typename FactoryManager::BaseClassT>, FactoryManager>(arIdentifier) {}
};
