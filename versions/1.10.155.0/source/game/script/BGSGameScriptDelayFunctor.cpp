#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescriptdelayfunctor.h"

namespace GameScript { namespace {
bool bDelayFunctorFactoriesInitialized = false;
DelayFunctorFactory *pDelayFunctorFactoriesA[DelayFunctor::FUNCTOR_COUNT];
} }

namespace GameScript { namespace {

// The factories are static objects of many files, so the first one that gets here prepares the list.
void InitializeFactories() {
    if (!bDelayFunctorFactoriesInitialized) {
        memset(pDelayFunctorFactoriesA, 0, sizeof(pDelayFunctorFactoriesA));
        bDelayFunctorFactoriesInitialized = true;
    }
}

}}  // namespace GameScript

namespace GameScript {

DelayFunctor::~DelayFunctor() {}

bool DelayFunctor::WantsRequeue() const {
    return false;
}

bool DelayFunctor::Save(BSStorage &arStorage) const {
    unsigned char ucType = static_cast<unsigned char>(GetType());
    bool RetVal = ucType < FUNCTOR_COUNT && arStorage.Write(ucType) == BSStorageDefs::NONE;
    RetVal = RetVal && arStorage.Write(uiStackID) == BSStorageDefs::NONE;
    RetVal = RetVal && SaveImpl(arStorage);
    return RetVal;
}

bool DelayFunctor::LoadAndCreate(const BSStorage &aStorage, unsigned int aScriptSaveVersion, BSTSmartPointer<DelayFunctor> &arspNewFunctor,
                                 bool &arDataValid) {
    arspNewFunctor = 0;
    unsigned char ucType = 0;
    bool RetVal = aStorage.Read(ucType) == BSStorageDefs::NONE && ucType < FUNCTOR_COUNT;
    if (RetVal) {
        DelayFunctorFactory *pFactory = DelayFunctorFactory::GetFactory(static_cast<FunctorType>(ucType));
        RetVal = pFactory != 0;
        if (RetVal) {
            pFactory->Create(arspNewFunctor);
            if (arspNewFunctor)
                RetVal = arspNewFunctor->Load(aStorage, aScriptSaveVersion, arDataValid);
        }
    }
    return RetVal && arspNewFunctor != 0;
}

bool DelayFunctor::Load(const BSStorage &aStorage, unsigned int aScriptSaveVersion, bool &arDataValid) {
    bool RetVal = aStorage.Read(uiStackID) == BSStorageDefs::NONE;
    RetVal = RetVal && LoadImpl(aStorage, aScriptSaveVersion, arDataValid);
    return RetVal;
}

DelayFunctorFactory::~DelayFunctorFactory() {}

DelayFunctorFactory *DelayFunctorFactory::GetFactory(DelayFunctor::FunctorType aeType) {
    DelayFunctorFactory *pRetVal = 0;
    InitializeFactories();
    if (aeType < DelayFunctor::FUNCTOR_COUNT)
        pRetVal = pDelayFunctorFactoriesA[aeType];
    return pRetVal;
}

void DelayFunctorFactory::RegisterFactory(DelayFunctor::FunctorType aeType, DelayFunctorFactory *apFactory) {
    InitializeFactories();
    if (aeType < DelayFunctor::FUNCTOR_COUNT)
        pDelayFunctorFactoriesA[aeType] = apFactory;
}

void DelayFunctorFactory::UnregisterFactory(DelayFunctor::FunctorType aeType) {
    RegisterFactory(aeType, 0);
}

}  // namespace GameScript
