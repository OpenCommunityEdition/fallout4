// The inline functions and templates of headers that the original's compiler wrote out for TutorialMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/tutorialmenu.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

template void BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::ConstructItems<DEFAULT_OBJECT const &>(unsigned int, unsigned int, DEFAULT_OBJECT const &);
template unsigned int FindFirstGreaterEqualSorted<DEFAULT_OBJECT, ArrayQuickSortFunctor<DEFAULT_OBJECT>, BSTArrayHeapAllocator, DEFAULT_OBJECT>(BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> const &, DEFAULT_OBJECT const &, ArrayQuickSortFunctor<DEFAULT_OBJECT> const &);
template unsigned int FindFirstGreaterEqualSorted<DEFAULT_OBJECT, ArrayQuickSortFunctor<DEFAULT_OBJECT>, BSTArrayHeapAllocator, DEFAULT_OBJECT>(BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> const &, DEFAULT_OBJECT const &, ArrayQuickSortFunctor<DEFAULT_OBJECT> const &, bool &);
template unsigned int SortedInsert<DEFAULT_OBJECT, ArrayQuickSortFunctor<DEFAULT_OBJECT>, BSTArrayHeapAllocator>(BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> &, DEFAULT_OBJECT const &, ArrayQuickSortFunctor<DEFAULT_OBJECT> const &);
template unsigned int SortedInsert<DEFAULT_OBJECT, BSTArrayHeapAllocator>(BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> &, DEFAULT_OBJECT const &);
template BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::BSTArray();
template TMenuFactory<TutorialMenu, g_pTutorialMenuNameA>::TMenuFactory(void (*)());
template BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::~BSTArray();
template DEFAULT_OBJECT & BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::operator[](unsigned int);
template DEFAULT_OBJECT const & BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template int ArrayQuickSortFunctor<DEFAULT_OBJECT>::operator()(DEFAULT_OBJECT const &, DEFAULT_OBJECT const &) const;
template void BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<TutorialMenu, g_pTutorialMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::Insert(unsigned int, DEFAULT_OBJECT const &);
template bool BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
