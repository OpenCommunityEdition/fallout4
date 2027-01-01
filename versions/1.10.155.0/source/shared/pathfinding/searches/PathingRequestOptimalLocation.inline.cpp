// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestOptimalLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestOptimalLocation;

#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"

template AutoRegisterCreator<PathingRequestOptimalLocation, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator<PathingRequestOptimalLocation, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestOptimalLocation, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>::BSTDerivedCreator();
template AutoRegisterCreator<PathingRequestOptimalLocation, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestOptimalLocation, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestOptimalLocation, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>::~BSTDerivedCreator();
template void BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
