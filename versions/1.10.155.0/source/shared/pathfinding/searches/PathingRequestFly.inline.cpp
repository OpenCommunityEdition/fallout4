// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFly.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestFly;

#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"

template AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFly, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestFly, BSPathingRequest>::BSTDerivedCreator<PathingRequestFly, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFly, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestFly, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestFly, BSPathingRequest>::~BSTDerivedCreator<PathingRequestFly, BSPathingRequest>();
template void BSTDerivedCreator<PathingRequestFly, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
