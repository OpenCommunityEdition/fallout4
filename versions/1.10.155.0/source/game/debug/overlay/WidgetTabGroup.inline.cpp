// The inline functions and templates of headers that the original's compiler wrote out for WidgetTabGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmenu/bsguiwidget.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template BSContainer::ForEachResult BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::ForEach<WidgetTabGroup::Tab::DoHide>(WidgetTabGroup::Tab::DoHide const &);
#ifndef BETAVERSION
template BSContainer::ForEachResult BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::ForEach<WidgetTabGroup::Tab::DoShow>(WidgetTabGroup::Tab::DoShow const &);
#endif
#ifndef BETAVERSION
template BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::BSTArray();
#endif
template BSTArrayConstIterator<BSGUIWidget *>::BSTArrayConstIterator(BSGUIWidget *const *);
template BSTArrayIterator<BSGUIWidget *>::BSTArrayIterator(BSGUIWidget **);
#ifndef BETAVERSION
template BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::~BSTArray();
#endif
template BSTArrayConstIterator<BSGUIWidget *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSGUIWidget *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSGUIWidget *>::operator!=(BSTArrayConstIterator<BSGUIWidget *> const &) const;
#ifndef BETAVERSION
template WidgetTabGroup::Tab *& BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::operator[](unsigned int);
#endif
template BSGUIWidget *& BSTArrayIterator<BSGUIWidget *>::operator*() const;
template BSTArrayIterator<BSGUIWidget *> & BSTArrayIterator<BSGUIWidget *>::operator++();
#ifndef BETAVERSION
template struct Emit<BSContainer::ForEachResult (WidgetTabGroup::Tab::DoHide::*)(BSGUIWidget *) const, &WidgetTabGroup::Tab::DoHide::operator()>;
#endif
#ifndef BETAVERSION
template struct Emit<BSContainer::ForEachResult (WidgetTabGroup::Tab::DoShow::*)(BSGUIWidget *) const, &WidgetTabGroup::Tab::DoShow::operator()>;
#endif
#ifndef BETAVERSION
template void BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
#ifndef BETAVERSION
template struct Emit<void (WidgetTabGroup::Tab::*)(bool), &WidgetTabGroup::Tab::ShowHide>;
#endif
template BSTArrayIterator<BSGUIWidget *> BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSGUIWidget *> BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::end();
#endif
