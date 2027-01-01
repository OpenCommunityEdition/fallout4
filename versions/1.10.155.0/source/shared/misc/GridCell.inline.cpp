// The inline functions and templates of headers that the original's compiler wrote out for GridCell.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) GridArray;
#ifdef BETAVERSION
class __declspec(dllexport) BGSLocation;
#endif

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/gridarray.h"
#include "shared/misc/gridcell.h"
#include "shared/tesforms/world/tesobjectcell.h"
#ifdef BETAVERSION
#include "shared/tesforms/world/bgslocation.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int AddUnique<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>(BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator> &, GridCellArray::QueuedAttach const &);
template unsigned int AddUnique<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> &, GridCellArray::QueuedDetach const &);
template void BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::ConstructItems<GridCellArray::QueuedAttach const &>(unsigned int, unsigned int, GridCellArray::QueuedAttach const &);
template void BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::ConstructItems<GridCellArray::QueuedDetach const &>(unsigned int, unsigned int, GridCellArray::QueuedDetach const &);
template unsigned int Find<GridCellArray::QueuedAttach, ArrayEqualFunctor<GridCellArray::QueuedAttach, TESObjectCELL *>, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator> const &, TESObjectCELL *const &, unsigned int, ArrayEqualFunctor<GridCellArray::QueuedAttach, TESObjectCELL *> const &);
template unsigned int Find<GridCellArray::QueuedAttach, ArrayEqualFunctor<GridCellArray::QueuedAttach, GridCellArray::QueuedAttach>, BSTArrayHeapAllocator, GridCellArray::QueuedAttach>(BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator> const &, GridCellArray::QueuedAttach const &, unsigned int, ArrayEqualFunctor<GridCellArray::QueuedAttach, GridCellArray::QueuedAttach> const &);
template unsigned int Find<GridCellArray::QueuedAttach, BSTArrayHeapAllocator, GridCellArray::QueuedAttach>(BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator> const &, GridCellArray::QueuedAttach const &);
template unsigned int Find<GridCellArray::QueuedDetach, ArrayEqualFunctor<GridCellArray::QueuedDetach, GridCellArray::QueuedDetach>, BSTArrayHeapAllocator, GridCellArray::QueuedDetach>(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> const &, GridCellArray::QueuedDetach const &, unsigned int, ArrayEqualFunctor<GridCellArray::QueuedDetach, GridCellArray::QueuedDetach> const &);
template unsigned int Find<GridCellArray::QueuedDetach, BSTArrayHeapAllocator, GridCellArray::QueuedDetach>(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> const &, GridCellArray::QueuedDetach const &);
template bool RemoveFirstEqual<GridCellArray::QueuedAttach, ArrayEqualFunctor<GridCellArray::QueuedAttach, TESObjectCELL *>, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator> &, TESObjectCELL *const &, ArrayEqualFunctor<GridCellArray::QueuedAttach, TESObjectCELL *> const &);
template bool RemoveFirstEqual<GridCellArray::QueuedAttach, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator> &, TESObjectCELL *const &);
template bool RemoveFirstEqual<GridCellArray::QueuedDetach, ArrayEqualFunctor<GridCellArray::QueuedDetach, GridCellArray::QueuedDetach>, BSTArrayHeapAllocator, GridCellArray::QueuedDetach>(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> &, GridCellArray::QueuedDetach const &, ArrayEqualFunctor<GridCellArray::QueuedDetach, GridCellArray::QueuedDetach> const &);
template bool RemoveFirstEqual<GridCellArray::QueuedDetach, BSTArrayHeapAllocator, GridCellArray::QueuedDetach>(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> &, GridCellArray::QueuedDetach const &);
template BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<GridCellArray::QueuedAttach>::BSTArrayConstIterator(GridCellArray::QueuedAttach const *);
template BSTArrayConstIterator<GridCellArray::QueuedDetach>::BSTArrayConstIterator(GridCellArray::QueuedDetach const *);
template BSTArrayIterator<GridCellArray::QueuedAttach>::BSTArrayIterator(GridCellArray::QueuedAttach *);
template BSTArrayIterator<GridCellArray::QueuedDetach>::BSTArrayIterator(GridCellArray::QueuedDetach *);
template BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<GridCellArray::QueuedAttach>::~BSTArrayConstIterator();
template BSTArrayConstIterator<GridCellArray::QueuedDetach>::~BSTArrayConstIterator();
template BSTArrayIterator<GridCellArray::QueuedAttach>::~BSTArrayIterator();
template BSTArrayIterator<GridCellArray::QueuedDetach>::~BSTArrayIterator();
template struct Emit<bool (GridCellArray::QueuedAttach::*)(const GridCellArray::QueuedAttach &) const, &GridCellArray::QueuedAttach::operator==>;
template struct Emit<bool (GridCellArray::QueuedDetach::*)(const GridCellArray::QueuedDetach &) const, &GridCellArray::QueuedDetach::operator==>;
template bool BSTArrayConstIterator<GridCellArray::QueuedAttach>::operator!=(BSTArrayConstIterator<GridCellArray::QueuedAttach> const &) const;
template bool BSTArrayConstIterator<GridCellArray::QueuedDetach>::operator!=(BSTArrayConstIterator<GridCellArray::QueuedDetach> const &) const;
template GridCellArray::QueuedAttach & BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::operator[](unsigned int);
template GridCellArray::QueuedAttach const & BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template GridCellArray::QueuedDetach & BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::operator[](unsigned int);
template GridCellArray::QueuedDetach const & BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template GridCellArray::QueuedAttach & BSTArrayIterator<GridCellArray::QueuedAttach>::operator*() const;
template GridCellArray::QueuedDetach & BSTArrayIterator<GridCellArray::QueuedDetach>::operator*() const;
template BSTArrayIterator<GridCellArray::QueuedAttach> & BSTArrayIterator<GridCellArray::QueuedAttach>::operator++();
template BSTArrayIterator<GridCellArray::QueuedDetach> & BSTArrayIterator<GridCellArray::QueuedDetach>::operator++();
template bool ArrayEqualFunctor<GridCellArray::QueuedAttach, TESObjectCELL *>::operator()(GridCellArray::QueuedAttach const &, TESObjectCELL *const &) const;
template bool ArrayEqualFunctor<GridCellArray::QueuedAttach, GridCellArray::QueuedAttach>::operator()(GridCellArray::QueuedAttach const &, GridCellArray::QueuedAttach const &) const;
template bool ArrayEqualFunctor<GridCellArray::QueuedDetach, GridCellArray::QueuedDetach>::operator()(GridCellArray::QueuedDetach const &, GridCellArray::QueuedDetach const &) const;
template unsigned int BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::Add(GridCellArray::QueuedAttach const &);
template unsigned int BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::Add(GridCellArray::QueuedDetach const &);
template unsigned int BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<GridCellArray::QueuedAttach> BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<GridCellArray::QueuedDetach> BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<GridCellArray::QueuedAttach> BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<GridCellArray::QueuedDetach> BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, TESObjectCELL * a0) { ::new (p) GridCellArray::QueuedAttach(a0); }
void EmitCall2(void *p, TESObjectCELL * a0) { ::new (p) GridCellArray::QueuedDetach(a0); }
#pragma inline_depth()
