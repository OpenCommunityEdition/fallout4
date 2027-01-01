// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestHide.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestHide;

#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"

template AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestHide, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::BSTDerivedCreator();
template AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestHide, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::~BSTDerivedCreator();
template void BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
