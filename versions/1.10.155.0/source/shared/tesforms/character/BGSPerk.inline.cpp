// The inline functions and templates of headers that the original's compiler wrote out for BGSPerk.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPerkEntry;
class __declspec(dllexport) TESConditionItem;
class __declspec(dllexport) TESCondition;
class __declspec(dllexport) BGSEntryPointPerkEntry;
class __declspec(dllexport) BGSPerk;
class __declspec(dllexport) BGSAbilityPerkEntry;
class __declspec(dllexport) BGSQuestPerkEntry;
struct __declspec(dllexport) CONDITION_ITEM_DATA;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void ClearArray<BGSPerkEntry, BSTArrayHeapAllocator>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PerkAdded::Event> *const &>(unsigned int, unsigned int, BSTEventSink<PerkAdded::Event> *const &);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::ConstructItems<BGSPerkEntry *const &>(unsigned int, unsigned int, BGSPerkEntry *const &);
template unsigned int Find<BSTEventSink<PerkAdded::Event> *, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *>, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *> const &);
template unsigned int Find<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &);
template unsigned int Find<BGSPerkEntry *, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *>, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &, unsigned int, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *> const &);
template unsigned int Find<BGSPerkEntry *, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &);
template unsigned int FindFirstGreaterEqualSorted<BGSPerkEntry *, int (BGSPerkEntry *, BGSPerkEntry *), BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &, int (&)(BGSPerkEntry *, BGSPerkEntry *));
template unsigned int FindFirstGreaterEqualSorted<BGSPerkEntry *, int (BGSPerkEntry *, BGSPerkEntry *), BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &, int (&)(BGSPerkEntry *, BGSPerkEntry *), bool &);
template BSContainer::ForEachResult BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSPerkEntry>>(BSContainer::ArrayElementDeleter<BGSPerkEntry> &);
template bool IsInArray<BSTEventSink<PerkAdded::Event> *, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *>, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *> const &);
template bool IsInArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &);
template bool RemoveFirstEqual<BGSPerkEntry *, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *>, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, BGSPerkEntry *const &, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *> const &);
template bool RemoveFirstEqual<BGSPerkEntry *, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, BGSPerkEntry *const &);
template unsigned int SortedInsert<BGSPerkEntry *, int (BGSPerkEntry *, BGSPerkEntry *), BSTArrayHeapAllocator>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, BGSPerkEntry *const &, int (&)(BGSPerkEntry *, BGSPerkEntry *));
template BSContainer::ArrayElementDeleter<BGSPerkEntry>::ArrayElementDeleter<BGSPerkEntry>();
template BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *>::BSTArrayConstIterator(BSTEventSink<PerkAdded::Event> *const *);
template BSTArrayConstIterator<BGSPerkEntry *>::BSTArrayConstIterator(BGSPerkEntry *const *);
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::BSTArrayIterator(BSTEventSink<PerkAdded::Event> **);
template BSTArrayIterator<BGSPerkEntry *>::BSTArrayIterator(BGSPerkEntry **);
template BSTEventSource<PerkAdded::Event>::BSTEventSource<PerkAdded::Event>();
template ConcreteFormFactory<BGSPerk, 95>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::ConcreteObjectFormFactory(char const *);
template BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::~BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *>::~BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *>();
template BSTArrayConstIterator<BGSPerkEntry *>::~BSTArrayConstIterator<BGSPerkEntry *>();
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::~BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>();
template BSTArrayIterator<BGSPerkEntry *>::~BSTArrayIterator<BGSPerkEntry *>();
template ConcreteFormFactory<BGSPerk, 95>::~ConcreteFormFactory<BGSPerk, 95>();
template ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::~ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>();
template bool BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *> const &) const;
template bool BSTArrayConstIterator<BGSPerkEntry *>::operator!=(BSTArrayConstIterator<BGSPerkEntry *> const &) const;
template BSTEventSink<PerkAdded::Event> *const & BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSPerkEntry *const & BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PerkAdded::Event> *& BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::operator*() const;
template BGSPerkEntry *& BSTArrayIterator<BGSPerkEntry *>::operator*() const;
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *> & BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::operator++();
template BSTArrayIterator<BGSPerkEntry *> & BSTArrayIterator<BGSPerkEntry *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSPerkEntry>::operator()(BGSPerkEntry *);
template bool ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *>::operator()(BSTEventSink<PerkAdded::Event> *const &, BSTEventSink<PerkAdded::Event> *const &) const;
template bool ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *>::operator()(BGSPerkEntry *const &, BGSPerkEntry *const &) const;
template unsigned int BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PerkAdded::Event> *const &);
template unsigned int BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<BGSPerk, 95>::Create();
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSPerk, 95>::GetFormID() const;
template char const * ConcreteFormFactory<BGSPerk, 95>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::GetObjectType() const;
template bool BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSPerkEntry *const &);
template bool BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<PerkAdded::Event>::Notify(PerkAdded::Event const &);
template void BSTEventSource<PerkAdded::Event>::RegisterSink(BSTEventSink<PerkAdded::Event> *);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<PerkAdded::Event>::UnregisterSink(BSTEventSink<PerkAdded::Event> *);
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *> BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSPerkEntry *> BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *> BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSPerkEntry *> BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::end();
