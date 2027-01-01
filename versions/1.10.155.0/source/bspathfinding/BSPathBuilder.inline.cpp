// The inline functions and templates of headers that the original's compiler wrote out for BSPathBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bspathbuilder.h"

template void BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::ConstructItems<BSPathBuilder::VirtualNodeSegment const &>(unsigned int, unsigned int, BSPathBuilder::VirtualNodeSegment const &);
template unsigned int Find<bool, ArrayEqualFunctor<bool, bool>, BSScrapArrayAllocator, bool>(BSTArray<bool, BSScrapArrayAllocator> const &, bool const &, unsigned int, ArrayEqualFunctor<bool, bool> const &);
template unsigned int Find<bool, BSScrapArrayAllocator, bool>(BSTArray<bool, BSScrapArrayAllocator> const &, bool const &, unsigned int);
template BSScrapArray<int>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSPathBuilder::VirtualNodeSegment>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<bool>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<int, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<bool, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::~BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>();
template BSPathBuilder::VirtualNodeSegment & BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::operator[](unsigned int);
template bool const & BSTArray<bool, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<bool, bool>::operator()(bool const &, bool const &) const;
template unsigned int BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Add();
template unsigned int BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::Add(BSPathBuilder::VirtualNodeSegment const &);
template unsigned int BSTArray<bool, BSScrapArrayAllocator>::Add(bool &&);
template unsigned int BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSFastNavmeshTriLocation & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetFirst();
template BSNavmeshEdgeLocation & BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::GetFirst();
template BSNavmeshEdgeLocation const & BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::GetFirst() const;
template bool BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<int, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<bool, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
