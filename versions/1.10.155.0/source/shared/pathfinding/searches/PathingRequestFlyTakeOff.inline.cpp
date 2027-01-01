// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFlyTakeOff.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestflytakeoff.h"

template AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyTakeOff, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>::BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyTakeOff, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyTakeOff, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>::~BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>();
template void BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
