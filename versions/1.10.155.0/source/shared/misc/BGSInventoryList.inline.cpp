// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryItem;
namespace BGSInventoryListEvent { struct __declspec(dllexport) Event; }
class __declspec(dllexport) BGSLoadFormData;
class __declspec(dllexport) BGSInventoryList;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/objects/tesobject.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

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
template bool IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *, ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *, BSTEventSink<BGSInventoryListEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryListEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryListEvent::Event> *const &, ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *, BSTEventSink<BGSInventoryListEvent::Event> *> const &);
template bool IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryListEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryListEvent::Event> *const &);
template BSScrapArray<BGSInventoryItem::Stack *>::BSScrapArray<BGSInventoryItem::Stack *>();
template BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>();
template BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::BSTArrayConstIterator(BSTEventSink<BGSInventoryListEvent::Event> *const *);
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::BSTArrayIterator(BSTEventSink<BGSInventoryListEvent::Event> **);
template BSTArrayIterator<BGSInventoryItem>::BSTArrayIterator(BGSInventoryItem *);
template BSTEventSource<BGSInventoryListEvent::Event>::BSTEventSource<BGSInventoryListEvent::Event>();
template BSTTuple<unsigned int, unsigned int>::BSTTuple(unsigned int const &, unsigned int const &);
template BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::~BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>();
template BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::~BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::~BSTArrayConstIterator<BSTEventSink<BGSInventoryListEvent::Event> *>();
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *>::~BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *>();
template BSTArrayIterator<BGSInventoryItem>::~BSTArrayIterator<BGSInventoryItem>();
template BSTEventSource<BGSInventoryListEvent::Event>::~BSTEventSource<BGSInventoryListEvent::Event>();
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
template void BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSInventoryListEvent::Event>::Notify(BGSInventoryListEvent::Event const &);
template struct Emit<float (BGSInventoryList::InventoryWeightFunctor::*)() const, &BGSInventoryList::InventoryWeightFunctor::QWeight>;
template void BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *> BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BGSInventoryListEvent::Event> *> BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::end();
