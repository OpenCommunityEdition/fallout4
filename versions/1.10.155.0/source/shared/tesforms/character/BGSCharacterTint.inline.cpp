// The inline functions and templates of headers that the original's compiler wrote out for BGSCharacterTint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSCharacterTint { class __declspec(dllexport) Entry; }
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) Entry; } }
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) Group; } }
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) Mask; } }
namespace BGSCharacterTint { class __declspec(dllexport) MaskEntry; }
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) Palette; } }
namespace BGSCharacterTint { class __declspec(dllexport) PaletteEntry; }
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) TextureSet; } }
namespace BGSCharacterTint { class __declspec(dllexport) TextureSetEntry; }
namespace BGSCharacterTint { class __declspec(dllexport) Entries; }
class __declspec(dllexport) BGSColorForm;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/gameplay/bgscolorform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><BGSCharacterTint::BlendOp>(BGSCharacterTint::BlendOp &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<unsigned short>(unsigned short);
template unsigned int BSCRC32::CRC<BGSCharacterTint::Entry *>(BGSCharacterTint::Entry *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSCharacterTint::Entry *>(BGSCharacterTint::Entry *const &, unsigned int, BSIntToType<8>);
template void ClearArray<BGSCharacterTint::Entry, BSTArrayHeapAllocator>(BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> &, bool);
template void ClearArray<BGSCharacterTint::Template::Group, BSTArrayHeapAllocator>(BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::ConstructItems<BGSCharacterTint::Entry *const &>(unsigned int, unsigned int, BGSCharacterTint::Entry *const &);
template void BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::ConstructItems<BGSCharacterTint::Template::Entry *const &>(unsigned int, unsigned int, BGSCharacterTint::Template::Entry *const &);
template void BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::ConstructItems<BGSCharacterTint::Template::Group *const &>(unsigned int, unsigned int, BGSCharacterTint::Template::Group *const &);
template void BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::ConstructItems<BGSCharacterTint::Template::Palette::ColorValue const &>(unsigned int, unsigned int, BGSCharacterTint::Template::Palette::ColorValue const &);
template unsigned int Find<BGSCharacterTint::Entry *, ArrayEqualFunctor<BGSCharacterTint::Entry *, BGSCharacterTint::Entry *>, BSTArrayHeapAllocator, BGSCharacterTint::Entry *>(BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> const &, BGSCharacterTint::Entry *const &, unsigned int, ArrayEqualFunctor<BGSCharacterTint::Entry *, BGSCharacterTint::Entry *> const &);
template unsigned int Find<BGSCharacterTint::Entry *, BSTArrayHeapAllocator, BGSCharacterTint::Entry *>(BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> const &, BGSCharacterTint::Entry *const &);
template BSContainer::ForEachResult BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry>>(BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry> &);
template BSContainer::ForEachResult BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>>(BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSCharacterTint::Entry *const &, unsigned int &) const;
template bool TESFile::GetChunkDataStructArrayStream<BGSCharacterTint::Template::Palette::ColorValue>(BGSCharacterTint::Template::Palette::ColorValue *, unsigned int);
template bool TESForm::InitItemT<BGSColorForm>(BGSColorForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSColorForm, TESForm::DefaultFormIDResolver<BGSColorForm>>(BGSColorForm *&, unsigned int &, TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSCharacterTint::Entry *const &, unsigned int const &)>(void (&)(BGSCharacterTint::Entry *const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSCharacterTint::Entry *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSCharacterTint::Entry *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BGSCharacterTint::Entry *&& std::move<BGSCharacterTint::Entry *&>(BGSCharacterTint::Entry *&);
template BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>::ArrayElementDeleter();
template BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSCharacterTint::Entry *>::BSTArrayConstIterator(BGSCharacterTint::Entry *const *);
template BSTArrayConstIterator<BGSCharacterTint::Entry *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSCharacterTint::Entry *> const &);
template BSTArrayConstIterator<BGSCharacterTint::Template::Entry *>::BSTArrayConstIterator(BGSCharacterTint::Template::Entry *const *);
template BSTArrayConstIterator<BGSCharacterTint::Template::Group *>::BSTArrayConstIterator(BGSCharacterTint::Template::Group *const *);
template BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue>::BSTArrayConstIterator(BGSCharacterTint::Template::Palette::ColorValue const *);
template BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue>::BSTArrayConstIterator(BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue> const &);
template BSTArrayIterator<BGSCharacterTint::Entry *>::BSTArrayIterator(BGSCharacterTint::Entry **);
template BSTArrayIterator<BGSCharacterTint::Entry *>::BSTArrayIterator(BSTArrayIterator<BGSCharacterTint::Entry *> const &);
template BSTArrayIterator<BGSCharacterTint::Template::Entry *>::BSTArrayIterator(BGSCharacterTint::Template::Entry **);
template BSTArrayIterator<BGSCharacterTint::Template::Group *>::BSTArrayIterator(BGSCharacterTint::Template::Group **);
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>::BSTArrayIterator(BGSCharacterTint::Template::Palette::ColorValue *);
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>::BSTArrayIterator(BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> const &);
template BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *, unsigned int>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *, unsigned int, BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *, unsigned int>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *, unsigned int>::BSTScatterTableDefaultKVStorage(BGSCharacterTint::Entry *const &, unsigned int const &);
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSCharacterTint::Entry *const &, unsigned int const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSCharacterTint::Entry *, unsigned int>::BSTScrapHashMap();
template BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSCharacterTint::Entry *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSCharacterTint::Template::Entry *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSCharacterTint::Template::Group *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSCharacterTint::Entry *>::~BSTArrayIterator();
template BSTArrayIterator<BGSCharacterTint::Template::Entry *>::~BSTArrayIterator();
template BSTArrayIterator<BGSCharacterTint::Template::Group *>::~BSTArrayIterator();
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *, unsigned int>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *, unsigned int, BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSCharacterTint::Entry *, unsigned int>::~BSTScrapHashMap();
template BSTArrayIterator<BGSCharacterTint::Entry *> const & BSTArrayIterator<BGSCharacterTint::Entry *>::operator=(BSTArrayIterator<BGSCharacterTint::Entry *> const &);
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> const & BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>::operator=(BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTArrayConstIterator<BGSCharacterTint::Entry *>::operator!=(BSTArrayConstIterator<BGSCharacterTint::Entry *> const &) const;
template bool BSTArrayConstIterator<BGSCharacterTint::Template::Entry *>::operator!=(BSTArrayConstIterator<BGSCharacterTint::Template::Entry *> const &) const;
template bool BSTArrayConstIterator<BGSCharacterTint::Template::Group *>::operator!=(BSTArrayConstIterator<BGSCharacterTint::Template::Group *> const &) const;
template bool BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue>::operator!=(BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue> const &) const;
template BGSCharacterTint::Entry *& BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSCharacterTint::Entry *const & BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSCharacterTint::Template::Palette::ColorValue & BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSCharacterTint::Template::Palette::ColorValue const & BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSCharacterTint::Entry *const & BSTArrayConstIterator<BGSCharacterTint::Entry *>::operator*() const;
template BGSCharacterTint::Template::Entry *const & BSTArrayConstIterator<BGSCharacterTint::Template::Entry *>::operator*() const;
template BGSCharacterTint::Template::Group *const & BSTArrayConstIterator<BGSCharacterTint::Template::Group *>::operator*() const;
template BGSCharacterTint::Template::Palette::ColorValue const & BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue>::operator*() const;
template BGSCharacterTint::Entry *& BSTArrayIterator<BGSCharacterTint::Entry *>::operator*() const;
template BGSCharacterTint::Template::Entry *& BSTArrayIterator<BGSCharacterTint::Template::Entry *>::operator*() const;
template BGSCharacterTint::Template::Group *& BSTArrayIterator<BGSCharacterTint::Template::Group *>::operator*() const;
template BGSCharacterTint::Template::Palette::ColorValue & BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>::operator*() const;
template BSTArrayConstIterator<BGSCharacterTint::Entry *> & BSTArrayConstIterator<BGSCharacterTint::Entry *>::operator++();
template BSTArrayConstIterator<BGSCharacterTint::Template::Entry *> & BSTArrayConstIterator<BGSCharacterTint::Template::Entry *>::operator++();
template BSTArrayConstIterator<BGSCharacterTint::Template::Group *> & BSTArrayConstIterator<BGSCharacterTint::Template::Group *>::operator++();
template BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue> & BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue>::operator++();
template BSTArrayIterator<BGSCharacterTint::Entry *> & BSTArrayIterator<BGSCharacterTint::Entry *>::operator++();
template BSTArrayIterator<BGSCharacterTint::Template::Entry *> & BSTArrayIterator<BGSCharacterTint::Template::Entry *>::operator++();
template BSTArrayIterator<BGSCharacterTint::Template::Group *> & BSTArrayIterator<BGSCharacterTint::Template::Group *>::operator++();
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> & BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry>::operator()(BGSCharacterTint::Entry *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>::operator()(BGSCharacterTint::Template::Group *);
template bool ArrayEqualFunctor<BGSCharacterTint::Entry *, BGSCharacterTint::Entry *>::operator()(BGSCharacterTint::Entry *const &, BGSCharacterTint::Entry *const &) const;
template BGSColorForm * TESForm::DefaultFormIDResolver<BGSColorForm>::operator()(unsigned int &);
template unsigned int BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::Add(BGSCharacterTint::Entry *&&);
template unsigned int BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::Add(BGSCharacterTint::Entry *const &);
template unsigned int BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::Add(BGSCharacterTint::Template::Entry *const &);
template unsigned int BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::Add(BGSCharacterTint::Template::Group *const &);
template unsigned int BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::Add(BGSCharacterTint::Template::Palette::ColorValue const &);
template unsigned int BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSCharacterTint::Entry *const &, unsigned int const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *, unsigned int, BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *, unsigned int>>>::GetAt(BGSCharacterTint::Entry *const &, unsigned int &) const;
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSCharacterTint::Entry *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSCharacterTint::Entry *const &, unsigned int &) const;
template unsigned int BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSCharacterTint::Entry *>);
template unsigned int BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>);
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<unsigned int (*)(), &BGSCharacterTint::Template::Palette::ColorValue::GetSaveSize>;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>::Hash(BGSCharacterTint::Entry *const &) const;
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSCharacterTint::Entry *const &);
template bool BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSCharacterTint::Entry *const &, unsigned int const &);
template unsigned int BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<const BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator> & (BGSCharacterTint::Template::Palette::*)() const, &BGSCharacterTint::Template::Palette::QColorValues>;
template struct Emit<const BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> & (BGSCharacterTint::Entries::*)() const, &BGSCharacterTint::Entries::QEntries>;
template struct Emit<const BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator> & (BGSCharacterTint::Template::Group::*)() const, &BGSCharacterTint::Template::Group::QEntriesA>;
template BGSCharacterTint::Entry *const & BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *, unsigned int>::QKey() const;
template BGSCharacterTint::Entry *const & BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BGSCharacterTint::Entry *> BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSCharacterTint::Entry *>);
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>);
template BSTArrayIterator<BGSCharacterTint::Entry *> BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSCharacterTint::Entry *>);
template void BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue>);
template void BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *, unsigned int, BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *, unsigned int>>>::SetAt(BGSCharacterTint::Entry *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSCharacterTint::Entry *const &, unsigned int const &);
template bool BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BGSCharacterTint::Entry *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BGSCharacterTint::Entry *, 8>::Swap(BGSCharacterTint::Entry **, BGSCharacterTint::Entry **);
template BSTArrayIterator<BGSCharacterTint::Entry *> BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSCharacterTint::Entry *> BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSCharacterTint::Template::Entry *> BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSCharacterTint::Template::Entry *> BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSCharacterTint::Template::Group *> BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSCharacterTint::Template::Group *> BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue> BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSCharacterTint::Entry *> BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSCharacterTint::Entry *> BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSCharacterTint::Template::Entry *> BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSCharacterTint::Template::Entry *> BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSCharacterTint::Template::Group *> BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSCharacterTint::Template::Group *> BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSCharacterTint::Template::Palette::ColorValue> BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSCharacterTint::Template::Palette::ColorValue> BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>::CopyTo<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>(BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator> &) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSCharacterTint::Template::Palette::ColorValue(); }
#pragma inline_depth()
