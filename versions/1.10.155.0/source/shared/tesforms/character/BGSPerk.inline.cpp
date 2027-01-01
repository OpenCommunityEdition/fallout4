// The inline functions and templates of headers that the original's compiler wrote out for BGSPerk.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace PerkAdded { struct __declspec(dllexport) Event; }
namespace PerkValueEvents { struct __declspec(dllexport) PerkEntryUpdatedEvent; }
class __declspec(dllexport) BGSPerkEntry;
class __declspec(dllexport) TESConditionItem;
class __declspec(dllexport) TESCondition;
class __declspec(dllexport) BGSEntryPointPerkEntry;
class __declspec(dllexport) BGSPerk;
class __declspec(dllexport) BGSAbilityPerkEntry;
class __declspec(dllexport) BGSQuestPerkEntry;
struct __declspec(dllexport) CONDITION_ITEM_DATA;
#ifdef BETAVERSION
class __declspec(dllexport) BGSEntryPoint;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/bgsperk.local.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#endif

template void ClearArray<BGSPerkEntry, BSTArrayHeapAllocator>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PerkAdded::Event> *const &>(unsigned int, unsigned int, BSTEventSink<PerkAdded::Event> *const &);
template void BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::ConstructItems<BGSPerkEntry *const &>(unsigned int, unsigned int, BGSPerkEntry *const &);
template unsigned int Find<BSTEventSink<PerkAdded::Event> *, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *>, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *> const &);
template unsigned int Find<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &);
template unsigned int Find<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>(BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *> const &);
template unsigned int Find<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>(BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &);
template unsigned int Find<BGSPerkEntry *, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *>, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &, unsigned int, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *> const &);
template unsigned int Find<BGSPerkEntry *, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &);
template unsigned int FindFirstGreaterEqualSorted<BGSPerkEntry *, int (BGSPerkEntry *, BGSPerkEntry *), BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &, int (&)(BGSPerkEntry *, BGSPerkEntry *));
template unsigned int FindFirstGreaterEqualSorted<BGSPerkEntry *, int (BGSPerkEntry *, BGSPerkEntry *), BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> const &, BGSPerkEntry *const &, int (&)(BGSPerkEntry *, BGSPerkEntry *), bool &);
template BSContainer::ForEachResult BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSPerkEntry>>(BSContainer::ArrayElementDeleter<BGSPerkEntry> &);
template bool IsInArray<BSTEventSink<PerkAdded::Event> *, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *>, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &, ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *> const &);
template bool IsInArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator, BSTEventSink<PerkAdded::Event> *>(BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkAdded::Event> *const &);
template bool IsInArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>(BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &, ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *> const &);
template bool IsInArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>(BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &);
template bool RemoveFirstEqual<BGSPerkEntry *, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *>, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, BGSPerkEntry *const &, ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *> const &);
template bool RemoveFirstEqual<BGSPerkEntry *, BSTArrayHeapAllocator, BGSPerkEntry *>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, BGSPerkEntry *const &);
template unsigned int SortedInsert<BGSPerkEntry *, int (BGSPerkEntry *, BGSPerkEntry *), BSTArrayHeapAllocator>(BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> &, BGSPerkEntry *const &, int (&)(BGSPerkEntry *, BGSPerkEntry *));
template BSContainer::ArrayElementDeleter<BGSPerkEntry>::ArrayElementDeleter();
template BSScrapArray<ExtraInstanceData>::BSScrapArray();
template BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *>::BSTArrayConstIterator(BSTEventSink<PerkAdded::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::BSTArrayConstIterator(BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const *);
template BSTArrayConstIterator<BGSPerkEntry *>::BSTArrayConstIterator(BGSPerkEntry *const *);
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::BSTArrayIterator(BSTEventSink<PerkAdded::Event> **);
template BSTArrayIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::BSTArrayIterator(BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> **);
template BSTArrayIterator<BGSPerkEntry *>::BSTArrayIterator(BGSPerkEntry **);
template BSTEventSource<PerkAdded::Event>::BSTEventSource();
template ConcreteFormFactory<BGSPerk, 95>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::ConcreteObjectFormFactory(char const *);
template BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSPerkEntry *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSPerkEntry *>::~BSTArrayIterator();
template ConcreteFormFactory<BGSPerk, 95>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::~ConcreteObjectFormFactory();
template bool BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PerkAdded::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSPerkEntry *>::operator!=(BSTArrayConstIterator<BGSPerkEntry *> const &) const;
template BSTEventSink<PerkAdded::Event> *const & BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const & BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSPerkEntry *const & BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ExtraInstanceData & BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTEventSink<PerkAdded::Event> *& BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::operator*() const;
template BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *& BSTArrayIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::operator*() const;
template BGSPerkEntry *& BSTArrayIterator<BGSPerkEntry *>::operator*() const;
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *> & BSTArrayIterator<BSTEventSink<PerkAdded::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *> & BSTArrayIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::operator++();
template BSTArrayIterator<BGSPerkEntry *> & BSTArrayIterator<BGSPerkEntry *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSPerkEntry>::operator()(BGSPerkEntry *);
template bool ArrayEqualFunctor<BSTEventSink<PerkAdded::Event> *, BSTEventSink<PerkAdded::Event> *>::operator()(BSTEventSink<PerkAdded::Event> *const &, BSTEventSink<PerkAdded::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>::operator()(BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &) const;
template bool ArrayEqualFunctor<BGSPerkEntry *, BGSPerkEntry *>::operator()(BGSPerkEntry *const &, BGSPerkEntry *const &) const;
template unsigned int BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PerkAdded::Event> *const &);
template unsigned int BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template TESForm * ConcreteFormFactory<BGSPerk, 95>::Create();
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSPerk, 95>::GetFormID() const;
template char const * ConcreteFormFactory<BGSPerk, 95>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::GetObjectType() const;
template bool BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSPerkEntry *const &);
template bool BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<PerkAdded::Event>::Notify(PerkAdded::Event const &);
template void BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::Notify(PerkValueEvents::PerkEntryUpdatedEvent const &);
template void BSTEventSource<PerkAdded::Event>::RegisterSink(BSTEventSink<PerkAdded::Event> *);
template void BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTEventSource<PerkAdded::Event>::UnregisterSink(BSTEventSink<PerkAdded::Event> *);
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *> BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *> BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSPerkEntry *> BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PerkAdded::Event> *> BSTArray<BSTEventSink<PerkAdded::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *> BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSPerkEntry *> BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool TESFile::GetChunkDataStructStream<QuestPerkEntryData>(QuestPerkEntryData &);
#endif
