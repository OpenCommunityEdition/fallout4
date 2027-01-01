// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadGame.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSFormChanges;
struct __declspec(dllexport) SaveGameFormInfo;
class __declspec(dllexport) BGSSaveLoadReferencesMap;
class __declspec(dllexport) BGSChangeFlags;
class __declspec(dllexport) BGSLoadFormData;
class __declspec(dllexport) BGSSaveLoadGlobalData;
class __declspec(dllexport) IOManager;
class __declspec(dllexport) BGSUnloadedFormBuffer;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BGSSaveLoadFile;
class __declspec(dllexport) TESFileCollection;
class __declspec(dllexport) BGSLoadFormBuffer;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bsmain/iomanager.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadchangesmap.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadgame.local.h"
#include "game/savegame/bgssaveloadglobaldata.h"
#include "game/savegame/bgssaveloadreferencesmap.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsunloadedformbuffer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::ConstructItems<BGSLoadFormData *const &>(unsigned int, unsigned int, BGSLoadFormData *const &);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSFormChanges, BSTDefaultScatterTable<unsigned int, BGSFormChanges>>>::ForEach<GatherChangedFormsFunctor>(GatherChangedFormsFunctor &) const;
template BGSLoadFormData *&& std::move<BGSLoadFormData *&>(BGSLoadFormData *&);
template BSScrapArray<BSTTuple<unsigned int, unsigned int>>::BSScrapArray(unsigned int);
template BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BGSLoadFormData *>::BSTArrayConstIterator(BGSLoadFormData *const *);
template BGSSaveLoadUtilities::ScrapBuffer<4096>::ScrapBuffer(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> const *);
template BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSLoadFormData *>::~BSTArrayConstIterator();
template BGSSaveLoadUtilities::ScrapBuffer<4096>::~ScrapBuffer();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template bool BSTArrayConstIterator<BGSLoadFormData *>::operator!=(BSTArrayConstIterator<BGSLoadFormData *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTTuple<unsigned int, unsigned int> & BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, BGSFormChanges const &) const;
template unsigned int BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::Add(BGSLoadFormData *&&);
template unsigned int BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::Add(BGSLoadFormData *const &);
template unsigned int BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSFormChanges, BSTDefaultScatterTable<unsigned int, BGSFormChanges>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSFormChanges, BSTDefaultScatterTable<unsigned int, BGSFormChanges>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetAllowChanges>;
template BGSLoadFormData *const & BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSFormChanges, BSTDefaultScatterTable<unsigned int, BGSFormChanges>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, BGSFormChanges &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, BGSFormChanges &) const;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetGlobalAllowChanges>;
template BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> const *);
template bool BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSFormChanges, BSTDefaultScatterTable<unsigned int, BGSFormChanges>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSFormChanges, BSTDefaultScatterTable<unsigned int, BGSFormChanges>>>::Remove(unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template bool BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::SetAt(unsigned int, BGSLoadFormData *const &);
template struct Emit<void (TESDataHandler::*)(bool), &TESDataHandler::SetDontRemoveIDs>;
template struct Emit<bool (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetGlobalAllowChanges>;
template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetInitingForms>;
template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetLoadingMovedRefs>;
template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetSaveGameLoading>;
template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetSaveGameSaving>;
template BSTArrayConstIterator<BGSLoadFormData *> BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSLoadFormData *> BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSFormChanges, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif
