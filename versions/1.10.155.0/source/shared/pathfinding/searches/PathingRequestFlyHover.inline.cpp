// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFlyHover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingGoal;

#include "bscore/bstarray.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"

template void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::ConstructItems<BSPathingGoal const &>(unsigned int, unsigned int, BSPathingGoal const &);
template bool BSPathingStreamRead::Read<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>(BSTArray<BSPathingGoal, BSTArrayHeapAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>(BSTArray<BSPathingGoal, BSTArrayHeapAllocator> const &);
template AutoRegisterCreator<PathingRequestFlyHover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyHover, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSPathingGoal, BSTArrayHeapAllocator> const &);
template BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSPathingGoal>::BSTArrayConstIterator(BSPathingGoal const *);
template BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::BSTDerivedCreator();
template AutoRegisterCreator<PathingRequestFlyHover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyHover, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSPathingGoal>::~BSTArrayConstIterator();
template BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::~BSTDerivedCreator();
template bool BSTArrayConstIterator<BSPathingGoal>::operator!=(BSTArrayConstIterator<BSPathingGoal> const &) const;
template BSPathingGoal & BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPathingGoal const & BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingGoal const & BSTArrayConstIterator<BSPathingGoal>::operator*() const;
template BSTArrayConstIterator<BSPathingGoal> & BSTArrayConstIterator<BSPathingGoal>::operator++();
template unsigned int BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::Add(BSPathingGoal const &);
template unsigned int BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::Clear(bool);
template BSPathingRequest * BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSPathingStream::Trait<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSPathingGoal, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSPathingGoal>::Read(BSPathingStreamRead &, BSPathingGoal &);
template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSPathingStream::Trait<BSTArray<BSPathingGoal, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSPathingGoal, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSPathingGoal>::Write(BSPathingStreamWrite &, BSPathingGoal const &);
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::CopyTo<BSPathingGoal, BSTArrayHeapAllocator>(BSTArray<BSPathingGoal, BSTArrayHeapAllocator> &) const;
#endif
