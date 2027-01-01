// The inline functions and templates of headers that the original's compiler wrote out for WidgetTabGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bsmenu/bsguiwidget.h"
#endif

#ifdef BETAVERSION
template BSTArrayConstIterator<BSGUIWidget *>::BSTArrayConstIterator(BSGUIWidget *const *);
template BSTArrayIterator<BSGUIWidget *>::BSTArrayIterator(BSGUIWidget **);
template BSTArrayConstIterator<BSGUIWidget *>::~BSTArrayConstIterator<BSGUIWidget *>();
template BSTArrayIterator<BSGUIWidget *>::~BSTArrayIterator<BSGUIWidget *>();
template bool BSTArrayConstIterator<BSGUIWidget *>::operator!=(BSTArrayConstIterator<BSGUIWidget *> const &) const;
template BSGUIWidget *& BSTArrayIterator<BSGUIWidget *>::operator*() const;
template BSTArrayIterator<BSGUIWidget *> & BSTArrayIterator<BSGUIWidget *>::operator++();
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSGUIWidget *> BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSGUIWidget *> BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::end();
#endif
