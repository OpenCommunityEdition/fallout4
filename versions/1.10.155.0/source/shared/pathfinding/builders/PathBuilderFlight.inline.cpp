// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderFlight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSPathingSearchAreaRestrictions;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) PathingRequestFlyAction;
class __declspec(dllexport) PathingRequestFlyOrbit;
class __declspec(dllexport) PathingRequestFlyLand;
class __declspec(dllexport) PathingRequestFly;
class __declspec(dllexport) PathingRequestFlyHover;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsscraplist.h"
#include "bscore/bstarray.h"
#include "bscore/bstlist.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearcharearestrictions.h"
#include "bspathfinding/bspathingspace.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/builders/pathbuilderflight.local.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/pathfinding/searches/pathingrequestflytakeoff.h"

template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add<NiPoint3, float, float>(NiPoint3, float, float);
template void BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::ConstructItems<PathBuilderFlight::ActionInfo const &>(unsigned int, unsigned int, PathBuilderFlight::ActionInfo const &);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<NiPoint3, float, float>(unsigned int, unsigned int, NiPoint3, float, float);
template AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestFlyAction, PathBuilderFlight::PathBuilderFlyActionPath>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>::AutoRegisterPathBuilderFactory(unsigned int);
template BSScrapArray<PathBuilderFlight::ActionInfo>::BSScrapArray(unsigned int);
template BSScrapArray<NiPoint3>::BSScrapArray(unsigned int);
template BSScrapArray<NiPoint3>::BSScrapArray(unsigned int, unsigned int);
template BSScrapList<PathBuilderFlight::ActionPathData>::BSScrapList();
template BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPoint3, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPoint3, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::BSTList();
template BSTListConstIterator<PathBuilderFlight::ActionPathData>::BSTListConstIterator(BSTListNode<PathBuilderFlight::ActionPathData> *);
template BSTListConstIterator<PathBuilderFlight::ActionPathData>::BSTListConstIterator(BSTListConstIterator<PathBuilderFlight::ActionPathData> const &);
template BSTListIterator<PathBuilderFlight::ActionPathData>::BSTListIterator(BSTListNode<PathBuilderFlight::ActionPathData> *);
template BSTListIterator<PathBuilderFlight::ActionPathData>::BSTListIterator(BSTListIterator<PathBuilderFlight::ActionPathData> const &);
template BSTListScrapAllocator<PathBuilderFlight::ActionPathData>::BSTListScrapAllocator();
template BSTSmartPointer<BSPathingSpace, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<PathingRequestFlyTakeOff, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyTakeOff *);
template AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<PathingRequestFlyAction, PathBuilderFlight::PathBuilderFlyActionPath>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>::~AutoRegisterPathBuilderFactory();
template BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::~BSTArray();
template BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::~BSTList();
template BSTListConstIterator<PathBuilderFlight::ActionPathData>::~BSTListConstIterator();
template BSTListIterator<PathBuilderFlight::ActionPathData>::~BSTListIterator();
template BSTSmartPointer<BSPathingSpace, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequestFlyTakeOff, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template bool BSTListConstIterator<PathBuilderFlight::ActionPathData>::operator!=(BSTListConstIterator<PathBuilderFlight::ActionPathData> const &) const;
template PathBuilderFlight::ActionInfo & BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::operator[](unsigned int);
template PathingRequestFlyTakeOff * BSTSmartPointer<PathingRequestFlyTakeOff, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyAction & BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyLand & BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyOrbit & BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyTakeOff & BSTSmartPointer<PathingRequestFlyTakeOff, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTListIterator<PathBuilderFlight::ActionPathData> & BSTListIterator<PathBuilderFlight::ActionPathData>::operator++();
template PathingRequestFlyTakeOff * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyTakeOff>::Acquire(PathingRequestFlyTakeOff *);
template unsigned int BSTArray<float, BSScrapArrayAllocator>::Add(float &&);
template unsigned int BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::Add(PathBuilderFlight::ActionInfo const &);
template void BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::AddBack(BSTListNode<PathBuilderFlight::ActionPathData> *);
template bool BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::AddBack(PathBuilderFlight::ActionPathData const &);
template unsigned int BSTArray<float, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::AddUninitialized();
template BSTListNode<PathBuilderFlight::ActionPathData> * BSTListScrapAllocator<PathBuilderFlight::ActionPathData>::Allocate();
template BSTListIterator<PathBuilderFlight::ActionPathData> BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::Begin();
template void BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Clear(bool);
template void BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::Clear();
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTListNode<PathBuilderFlight::ActionPathData>::ConstructT(PathBuilderFlight::ActionPathData const &);
template bool BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::CreateList();
template BSTListNode<PathBuilderFlight::ActionPathData> * BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::CreateNode(PathBuilderFlight::ActionPathData const &);
template void BSTListScrapAllocator<PathBuilderFlight::ActionPathData>::Deallocate(BSTListNode<PathBuilderFlight::ActionPathData> *);
template void BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::DestroyList();
template void BSTListNode<PathBuilderFlight::ActionPathData>::DestroyT();
template void BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTListIterator<PathBuilderFlight::ActionPathData> BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::End();
template BSPathingGoal const & BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template PathBuilderFlight::ActionPathData const & BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::GetAt(BSTListConstIterator<PathBuilderFlight::ActionPathData>) const;
template bool BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::Insert(BSTListNode<PathBuilderFlight::ActionPathData> *, BSTListNode<PathBuilderFlight::ActionPathData> *);
template bool BSTList<PathBuilderFlight::ActionPathData, ::BSTListScrapAllocator>::QEmpty() const;
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyTakeOff>::Release(PathingRequestFlyTakeOff *);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::RemoveLast();
template bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::SetAllocSize(unsigned int);

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
