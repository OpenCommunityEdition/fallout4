// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestSafeStraightLine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestSafeStraightLine;

#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"

template AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestSafeStraightLine, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>::BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestSafeStraightLine, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestSafeStraightLine, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>::~BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>();
template void BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
