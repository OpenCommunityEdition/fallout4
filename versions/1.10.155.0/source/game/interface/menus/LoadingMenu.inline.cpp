// The inline functions and templates of headers that the original's compiler wrote out for LoadingMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) TESLoadScreen;
namespace Interface3D { class __declspec(dllexport) Renderer; }

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "shared/tesforms/gameplay/tesloadscreen.h"

template void BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::ConstructItems<TESLoadScreen *const &>(unsigned int, unsigned int, TESLoadScreen *const &);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::ConstructItems<TESLoadScreen *const &>(unsigned int, unsigned int, TESLoadScreen *const &);
template unsigned int Find<TESLoadScreen *, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *>, BSTArrayHeapAllocator, TESLoadScreen *>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> const &, TESLoadScreen *const &, unsigned int, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *> const &);
template bool RemoveFirstEqual<TESLoadScreen *, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *>, BSTArrayHeapAllocator, TESLoadScreen *>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &, TESLoadScreen *const &, ArrayEqualFunctor<TESLoadScreen *, TESLoadScreen *> const &);
template bool RemoveFirstEqual<TESLoadScreen *, BSTArrayHeapAllocator, TESLoadScreen *>(BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &, TESLoadScreen *const &);
template BSScrapArray<TESLoadScreen *>::BSScrapArray();
template BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::BSTArray();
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
template void BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<TESLoadScreen *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
