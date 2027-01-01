// The inline functions and templates of headers that the original's compiler wrote out for TESActorBaseData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/gameplay/tesglobal.h"

template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::ConstructItems<TESFaction *const &>(unsigned int, unsigned int, TESFaction *const &);
template void TESForm::CopyMember<TESGlobal>(TESGlobal *, TESGlobal *&, TESForm *);
template unsigned int Find<TESFaction *, ArrayEqualFunctor<TESFaction *, TESFaction *>, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &, unsigned int, ArrayEqualFunctor<TESFaction *, TESFaction *> const &);
template unsigned int Find<TESFaction *, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &);
template bool TESForm::InitItemT<TESGlobal>(TESGlobal *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESGlobal, TESForm::DefaultFormIDResolver<TESGlobal>>(TESGlobal *&, unsigned int &, TESForm *);
template bool IsInArray<TESFaction *, ArrayEqualFunctor<TESFaction *, TESFaction *>, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &, ArrayEqualFunctor<TESFaction *, TESFaction *> const &);
template bool IsInArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>, TESFaction *>(BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>> const &, TESFaction *const &);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<1024> *);
template NiTMap<TESForm *, bool>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::NiTMapBase(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>();
template NiTMap<TESForm *, bool>::~NiTMap<TESForm *, bool>();
template NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::~NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>();
template TESFaction *const & BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<TESFaction *, TESFaction *>::operator()(TESFaction *const &, TESFaction *const &) const;
template TESGlobal * TESForm::DefaultFormIDResolver<TESGlobal>::operator()(unsigned int &);
template unsigned int BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::Add(TESFaction *const &);
template unsigned int BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1024>::Allocate(unsigned int, unsigned int);
template void * DFALL<NiTMapItem<TESForm *, bool>>::Allocate();
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::ClearValue(NiTMapItem<TESForm *, bool> *);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<1024>::Deallocate();
template void DFALL<NiTMapItem<TESForm *, bool>>::Deallocate(void *);
template void NiTMap<TESForm *, bool>::DeleteItem(NiTMapItem<TESForm *, bool> *);
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);
template bool NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::GetAt(TESForm *, bool &) const;
template bool NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::IsKeysEqual(TESForm *, TESForm *) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::KeyToHashIndex(TESForm *) const;
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTMapItem<TESForm *, bool> * NiTMap<TESForm *, bool>::NewItem();
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<1024>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<1024>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<1024>::QBuffer() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1024>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::RemoveAll();
template void BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::SetAt(TESForm *, bool);
template void NiTMapBase<DFALL<NiTMapItem<TESForm *, bool>>, TESForm *, bool>::SetValue(NiTMapItem<TESForm *, bool> *, TESForm *, bool);
