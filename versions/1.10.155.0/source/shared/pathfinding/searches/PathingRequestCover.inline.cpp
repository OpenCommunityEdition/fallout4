// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestCover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) PathingRequestCover;

#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"

template bool BSPathingStreamRead::Read<unsigned char>(unsigned char &);
template bool BSPathingStreamWrite::Write<unsigned char>(unsigned char const &);
template AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::BSTDerivedCreator<PathingRequestCover, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::~BSTDerivedCreator<PathingRequestCover, BSPathingRequest>();
template BSPathingRequest * BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
