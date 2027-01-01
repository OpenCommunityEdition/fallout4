// The inline functions and templates of headers that the original's compiler wrote out for DataFilesOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ListBox;
class __declspec(dllexport) MenuCursor;
#endif

#ifdef BETAVERSION
#include <new>
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/menucursor.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bssystemdir.h"
#include "shared/fileio/tesfile.h"
#endif

#ifdef BETAVERSION
// template ListBox::Column *&& std::move<ListBox::Column *&>(ListBox::Column *&);
#ifndef BETAVERSION
template BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template ListBox::Column *& BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::operator[](unsigned int);
#endif
template TESFile *& BSTArray<TESFile *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator[](unsigned int);
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator-=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &);
#ifndef BETAVERSION
template unsigned int BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::Add(ListBox::Column *&&);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template void BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::Clear(bool);
#endif
template void BSTPointDefaultOps<unsigned int>::ComponentSub(BSTPoint2Base<unsigned int> &, BSTPoint2Base<unsigned int> const &, BSTPoint2Base<unsigned int> const &);
#ifndef BETAVERSION
template void BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
template MenuCursor & BSTSingletonSDM<MenuCursor, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuCursor & BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstance();
template MenuCursor *& BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstancePtr();
template void BSTArray<TESFile *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
#ifndef BETAVERSION
template void BSTArrayInternal::SwapItems<TESFile *, 8>::Swap(TESFile **, TESFile **);
#endif
template BSTArrayIterator<TESFile *> BSTArray<TESFile *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESFile *> BSTArray<TESFile *, BSTArrayHeapAllocator>::end();
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, BasicOverlay * a0, const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & a1, const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & a2) { ::new (p) ListBox::ColumnInfo(a0, a1, a2); }
#endif
#pragma inline_depth()
