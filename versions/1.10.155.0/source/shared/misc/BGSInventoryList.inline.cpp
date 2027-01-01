// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryItem;
namespace BGSInventoryListEvent { struct __declspec(dllexport) Event; }
class __declspec(dllexport) BGSLoadFormData;
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) BGSRefAlias;
class __declspec(dllexport) BGSInventoryList;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#ifdef BETAVERSION
#include "shared/misc/bgsinventorylist.local.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<BGSObjectInstance, TESBoundObject *>;
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::Add<unsigned int, unsigned int>(unsigned int, unsigned int);
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add<TESBoundObject *, ExtraDataList *, unsigned int>(TESBoundObject *, ExtraDataList *, unsigned int);
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add<TESBoundObject *, BGSInventoryItem::Stack>(TESBoundObject *, BGSInventoryItem::Stack);
template void BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSInventoryListEvent::Event> *const &>(unsigned int, unsigned int, BSTEventSink<BGSInventoryListEvent::Event> *const &);
template void BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::ConstructItems<BGSInventoryItem::Stack *const &>(unsigned int, unsigned int, BGSInventoryItem::Stack *const &);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::ConstructItems<unsigned int, unsigned int>(unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, ExtraDataList *, unsigned int>(unsigned int, unsigned int, TESBoundObject *, ExtraDataList *, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, BGSInventoryItem::Stack>(unsigned int, unsigned int, TESBoundObject *, BGSInventoryItem::Stack);
template unsigned int Find<BSTEventSink<BGSInventoryListEvent::Event> *, ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *, BSTEventSink<BGSInventoryListEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryListEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryListEvent::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *, BSTEventSink<BGSInventoryListEvent::Event> *> const &);
template unsigned int Find<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryListEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryListEvent::Event> *const &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BGSInventoryList::InventoryWeightFunctor>(BGSInventoryList::InventoryWeightFunctor &) const;
template void BGSInventoryList::ForEach<BGSInventoryList::InventoryWeightFunctor>(BGSInventoryList::InventoryWeightFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSMessage *>(BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BGSMessage *&) const;
template bool IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *, ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *, BSTEventSink<BGSInventoryListEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryListEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryListEvent::Event> *const &, ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *, BSTEventSink<BGSInventoryListEvent::Event> *> const &);
template bool IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryListEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryListEvent::Event> *const &);
template BSScrapArray<BGSInventoryItem::Stack *>::BSScrapArray();
template BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::BSTArrayConstIterator(BSTEventSink<BGSInventoryListEvent::Event> *const *);
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::BSTArrayIterator(BSTEventSink<BGSInventoryListEvent::Event> **);
template BSTArrayIterator<BGSInventoryItem>::BSTArrayIterator(BGSInventoryItem *);
template BSTEventSource<BGSInventoryListEvent::Event>::BSTEventSource();
template BSTTuple<unsigned int, unsigned int>::BSTTuple(unsigned int const &, unsigned int const &);
template BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSInventoryItem>::~BSTArrayIterator();
template BSTEventSource<BGSInventoryListEvent::Event>::~BSTEventSource();
template bool BSTArrayConstIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSInventoryListEvent::Event> *> const &) const;
template BSTEventSink<BGSInventoryListEvent::Event> *const & BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSInventoryItem::Stack *& BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSInventoryItem & BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSInventoryItem const & BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BGSInventoryListEvent::Event> *& BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::operator*() const;
template BGSInventoryItem & BSTArrayIterator<BGSInventoryItem>::operator*() const;
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *> & BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::operator++();
template BSTArrayIterator<BGSInventoryItem> & BSTArrayIterator<BGSInventoryItem>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *, BSTEventSink<BGSInventoryListEvent::Event> *>::operator()(BSTEventSink<BGSInventoryListEvent::Event> *const &, BSTEventSink<BGSInventoryListEvent::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSInventoryListEvent::Event> *const &);
template unsigned int BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::Add(BGSInventoryItem::Stack *const &);
template unsigned int BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSInventoryItem const & BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BGSMessage *, BSTDefaultScatterTable<BGSRefAlias const *, BGSMessage *>>>::GetAt(BGSRefAlias const *const &, BGSMessage *&) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BGSMessage *&) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSInventoryListEvent::Event>::Notify(BGSInventoryListEvent::Event const &);
template BGSRefAlias const *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSMessage *>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSMessage *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSMessage *>::QValue() const;
template BGSMessage *const & BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<float (BGSInventoryList::InventoryWeightFunctor::*)() const, &BGSInventoryList::InventoryWeightFunctor::QWeight>;
template void BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *> BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *> BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void BGSInventoryList::ForEach<SaveGameFunctor>(SaveGameFunctor &) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned char a0) { ::new (p) BGSInventoryItem::HasExtraDataFunctor(a0); }
#pragma inline_depth()
