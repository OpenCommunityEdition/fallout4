// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestClosestGoal.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingStart;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/pathingrequestclosestgoal.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation const &>(unsigned int, unsigned int, BSPathingLocation const &);
template bool BSPathingStreamRead::Read<BSTArray<BSPathingLocation, BSTArrayHeapAllocator>>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<BSPathingLocation, BSTArrayHeapAllocator>>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator> const &);
template AutoRegisterCreator<PathingRequestClosestGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosestGoal, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray(unsigned int);
template BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray(unsigned int);
template BSScrapArray<BSPathingSolution>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPathingSolution, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<BSPathingLocation>::BSTArrayConstIterator(BSPathingLocation const *);
template BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestClosestGoal, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestClosestGoal *);
template AutoRegisterCreator<PathingRequestClosestGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestClosestGoal, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPathingSolution, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSPathingLocation>::~BSTArrayConstIterator();
template BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestClosestGoal, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template bool BSTArrayConstIterator<BSPathingLocation>::operator!=(BSTArrayConstIterator<BSPathingLocation> const &) const;
template BSPathingLocation & BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPathingLocation const & BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingSolution & BSTArray<BSPathingSolution, BSScrapArrayAllocator>::operator[](unsigned int);
template PathingRequestClosestGoal * BSTSmartPointer<PathingRequestClosestGoal, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSPathingLocation const & BSTArrayConstIterator<BSPathingLocation>::operator*() const;
template BSTArrayConstIterator<BSPathingLocation> & BSTArrayConstIterator<BSPathingLocation>::operator++();
template PathingRequestClosestGoal * BSTSmartPointerIntrusiveRefCount<PathingRequestClosestGoal>::Acquire(PathingRequestClosestGoal *);
template unsigned int BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::Add(BSPathingLocation const &);
template unsigned int BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathingSolution, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathingSolution, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingSolution, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#ifdef BETAVERSION
// template struct Emit<BSPathingSolution * (*)(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
#endif
template bool BSTArray<BSPathingSolution, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSPathingSolution, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template unsigned int BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<const BSTArray<BSPathingLocation, BSTArrayHeapAllocator> & (PathingRequestClosestGoal::*)() const, &PathingRequestClosestGoal::QGoals>;
template bool BSPathingStream::Trait<BSTArray<BSPathingLocation, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSPathingLocation, BSTArrayHeapAllocator> &);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestClosestGoal>::Release(PathingRequestClosestGoal *);
template bool BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSPathingStream::Trait<BSTArray<BSPathingLocation, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSPathingLocation, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<BSPathingLocation> BSTArray<BSPathingLocation, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingLocation> BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingLocation> BSTArray<BSPathingLocation, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSPathingLocation> BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator> &) const;
template bool BSTSmartPointer<PathingRequestClosestGoal, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSPathingRequest * BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>::Create() const;
#endif
