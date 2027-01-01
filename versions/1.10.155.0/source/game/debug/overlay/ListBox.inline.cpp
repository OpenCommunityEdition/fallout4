// The inline functions and templates of headers that the original's compiler wrote out for ListBox.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <new>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template void ClearArray<ListBox::Column, BSTArrayHeapAllocator>(BSTArray<ListBox::Column *, BSTArrayHeapAllocator> &, bool);
#ifndef BETAVERSION
template BSContainer::ForEachResult BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<ListBox::Column>>(BSContainer::ArrayElementDeleter<ListBox::Column> &);
#endif
#ifndef BETAVERSION
template BSContainer::ForEachResult BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::ForEach<ListBox::ColumnShowHide>(ListBox::ColumnShowHide &);
#endif
#ifndef BETAVERSION
template BSContainer::ArrayElementDeleter<ListBox::Column>::ArrayElementDeleter();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<ListBox::Column *>::BSTArrayConstIterator(ListBox::Column *const *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<ListBox::Column *>::BSTArrayIterator(ListBox::Column **);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<ListBox::Column *>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<ListBox::Column *>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<ListBox::Column *>::operator!=(BSTArrayConstIterator<ListBox::Column *> const &) const;
#endif
#ifndef BETAVERSION
template ListBox::Column *& BSTArrayIterator<ListBox::Column *>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<ListBox::Column *> & BSTArrayIterator<ListBox::Column *>::operator++();
#endif
#ifndef BETAVERSION
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<ListBox::Column>::operator()(ListBox::Column *);
#endif
#ifndef BETAVERSION
template struct Emit<BSContainer::ForEachResult (ListBox::ColumnShowHide::*)(ListBox::Column *), &ListBox::ColumnShowHide::operator()>;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<ListBox::Column *> BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::begin();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<ListBox::Column *> BSTArray<ListBox::Column *, BSTArrayHeapAllocator>::end();
#endif
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, bool a0) { ::new (p) ListBox::ColumnShowHide(a0); }
#endif
#pragma inline_depth()
