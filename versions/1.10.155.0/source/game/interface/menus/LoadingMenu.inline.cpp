// The inline functions and templates of headers that the original's compiler wrote out for LoadingMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) TESLoadScreen;
namespace Interface3D { class __declspec(dllexport) Renderer; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/loadingmenu.h"
#include "game/interface/menus/loadingmenu.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/globalfunc.h"
#include "shared/tesforms/gameplay/tesloadscreen.h"

template void ArrayQuickSortRecursive<TESLoadScreen *, LoadScreenSortFunc, BSScrapArrayAllocator>(BSTArray<TESLoadScreen *, BSScrapArrayAllocator> &, LoadScreenSortFunc const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESLoadScreen *, LoadScreenSortFunc, BSTArrayHeapAllocator>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &, LoadScreenSortFunc const &, unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::ConstructItems<TESLoadScreen *const &>(unsigned int, unsigned int, TESLoadScreen *const &);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::ConstructItems<TESLoadScreen *const &>(unsigned int, unsigned int, TESLoadScreen *const &);
template unsigned int Find<TESLoadScreen *, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *>, BSTArrayHeapAllocator, TESLoadScreen *>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> const &, TESLoadScreen *const &, unsigned int, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *> const &);
template void TESDataHandler::ForEachFormOfType<CollectGoodLoadingScreensFunctor>(ENUM_FORM_ID, CollectGoodLoadingScreensFunctor &);
template void QuickSort<TESLoadScreen *, LoadScreenSortFunc, BSScrapArrayAllocator>(BSTArray<TESLoadScreen *, BSScrapArrayAllocator> &, LoadScreenSortFunc const &);
template void QuickSort<TESLoadScreen *, LoadScreenSortFunc, BSTArrayHeapAllocator>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &, LoadScreenSortFunc const &);
template bool RemoveFirstEqual<TESLoadScreen *, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *>, BSTArrayHeapAllocator, TESLoadScreen *>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &, TESLoadScreen *const &, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *> const &);
template bool RemoveFirstEqual<TESLoadScreen *, BSTArrayHeapAllocator, TESLoadScreen *>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &, TESLoadScreen *const &);
template BSScrapArray<TESLoadScreen *>::BSScrapArray();
template BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::BSTArray();
template TMenuFactory<LoadingMenu, g_pLoadingMenuNameA>::TMenuFactory(void (*)());
template BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::~BSTArray();
template TESLoadScreen *& BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESLoadScreen *& BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESLoadScreen *const & BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *>::operator()(TESLoadScreen *const &, TESLoadScreen *const &) const;
template unsigned int BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::Add(TESLoadScreen *const &);
template unsigned int BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::Add(TESLoadScreen *const &);
template unsigned int BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<LoadingMenu, g_pLoadingMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<TESLoadScreen *, 8>::Swap(TESLoadScreen **, TESLoadScreen **);
