// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestCover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) PathingRequestCover;

#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSPathingStreamRead::Read<unsigned char>(unsigned char &);
template bool BSPathingStreamWrite::Write<unsigned char>(unsigned char const &);
template AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::BSTDerivedCreator();
template AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestCover, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::~BSTDerivedCreator();
template BSPathingRequest * BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template struct Emit<bool (*)(BSPathingStreamRead &, unsigned char &), &BSPathingStream::Trait<unsigned char>::Read>;
template struct Emit<bool (*)(BSPathingStreamWrite &, unsigned char), &BSPathingStream::Trait<unsigned char>::Write>;
