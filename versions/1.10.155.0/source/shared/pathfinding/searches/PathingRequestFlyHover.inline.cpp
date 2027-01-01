// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFlyHover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"

template bool BSPathingStreamRead::Read<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>(BSTArray<BSPathingGoal, BSTArrayHeapAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>(BSTArray<BSPathingGoal, BSTArrayHeapAllocator> const &);
template AutoRegisterCreator<PathingRequestFlyHover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator<PathingRequestFlyHover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyHover, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSPathingGoal>::BSTArrayConstIterator(BSPathingGoal const *);
template BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::BSTDerivedCreator();
template AutoRegisterCreator<PathingRequestFlyHover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestFlyHover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyHover, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArrayConstIterator<BSPathingGoal>::~BSTArrayConstIterator();
template BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::~BSTDerivedCreator();
template bool BSTArrayConstIterator<BSPathingGoal>::operator!=(BSTArrayConstIterator<BSPathingGoal> const &) const;
template BSPathingGoal & BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPathingGoal const & BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::AddUninitialized();
template BSPathingRequest * BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSPathingStream::Trait<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSPathingGoal, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSPathingGoal>::Read(BSPathingStreamRead &, BSPathingGoal &);
template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSPathingStream::Trait<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSPathingGoal, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSPathingGoal>::Write(BSPathingStreamWrite &, BSPathingGoal const &);
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::end() const;
