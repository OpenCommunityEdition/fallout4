// The inline functions and templates of headers that the original's compiler wrote out for ActorOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bsmenu/bsguiwidget.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::ConstructItems<BSGUIWidget *const &>(unsigned int, unsigned int, BSGUIWidget *const &);
template BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>();
template BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::~BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>();
template unsigned int BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::Add(BSGUIWidget *const &);
template unsigned int BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
