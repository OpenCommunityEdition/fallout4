// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedurePatrol.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BGSIdleCollection;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) PatrolRefData;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSPathingLocation;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!=<PathingRequest, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSPathingLocation, BSScrapArrayAllocator>::ConstructItems<BSPathingLocation const &>(unsigned int, unsigned int, BSPathingLocation const &);
template BSPathingLocation && std::move<BSPathingLocation &>(BSPathingLocation &);
template BSScrapArray<BSPathingLocation>::BSScrapArray(unsigned int);
template BSTArray<BSPathingLocation, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSPathingLocation, BSScrapArrayAllocator>::~BSTArray<BSPathingLocation, BSScrapArrayAllocator>();
template BSPathingLocation & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Add(BSPathingLocation &&);
template unsigned int BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Add(BSPathingLocation const &);
template unsigned int BSTArray<BSPathingLocation, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPathingLocation, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::InitialReserve(unsigned int);
