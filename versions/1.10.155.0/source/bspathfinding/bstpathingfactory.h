#pragma once
#include "bscore/bsassert.h"
#include "bspathfinding/bspathingstream.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#ifdef BS_ALT_BSTPATHINGFACTORY   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSPathfinding/BSTPathingFactory.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\bspathfinding\\BSTPathingFactory.h"
#endif

// Sends objects of classes derived from T through a pathing stream, each after the number of its type. Zero stands for no object.
template <class T, template <class> class RefCountPolicy, int iSize>
class BSTPathingFactoryManager : public BSTCreateFactoryManager<unsigned int, T, iSize> {
public:
    typedef BSTSmartPointer<T, RefCountPolicy> SmartPointerType;

    static bool Read(BSPathingStreamRead &arStream, SmartPointerType &aspRetObject) {
        unsigned int iType;
        arStream.Read(iType);

        if (iType) {
            aspRetObject = BSTCreateFactoryManager<unsigned int, T, iSize>::Create(iType);
            BSASSERT(51, aspRetObject, "BSTPathingFactoryManager::Read() - Could not create an object of this type");
            aspRetObject->Read(arStream);
        } else {
            aspRetObject = nullptr;
        }
        return true;
    }

    static bool Write(BSPathingStreamWrite &arStream, const SmartPointerType &aspObject) {
        if (aspObject) {
            arStream.Write(aspObject->GetType());
            aspObject->Write(arStream);
        } else {
            arStream.Write(0u);
        }
        return true;
    }
};

template <class T, int iSize>
class BSTSmartPointerPathingFactoryManager : public BSTPathingFactoryManager<T, BSTSmartPointerIntrusiveRefCount, iSize> {};

template <class T, class FactoryManager>
struct AutoRegisterPathing : public AutoRegisterCreator<T, FactoryManager> {
    AutoRegisterPathing(unsigned int aiIdentifier) : AutoRegisterCreator<T, FactoryManager>(aiIdentifier) {
        BSASSERT(117, aiIdentifier, "PathingFactory - 0 is not a valid type identifier, Objects will not be created properly");
    }
};

template <class T, class BaseClass, int iSize>
struct AutoRegisterSmartPtrDerivedPathingType
    : public AutoRegisterCreator<T, BSTSmartPointerPathingFactoryManager<BaseClass, iSize> > {
    AutoRegisterSmartPtrDerivedPathingType(unsigned int aiIdentifier)
        : AutoRegisterCreator<T, BSTSmartPointerPathingFactoryManager<BaseClass, iSize> >(aiIdentifier) {
        BSASSERT(128, aiIdentifier, "PathingFactory - 0 is not a valid type identifier, Objects will not be created properly");
    }
};
