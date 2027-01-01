// The inline functions and templates of headers that the original's compiler wrote out for BGSDynamicPersistenceManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESFileContainer;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) IOTask;
namespace BSResource { class __declspec(dllexport) IEntryDB; }

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/iomanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesfilecontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsdynamicpersistencemanager.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

template BSScrapArray<NiPointer<QueuedPromoteReferencesTask>>::BSScrapArray(BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator> const &);
template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::BSTArray(BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator> const &);
template unsigned int BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::Add<QueuedPromoteReferencesTask *>(QueuedPromoteReferencesTask *);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::ConstructItems<UnloadedRefData const &>(unsigned int, unsigned int, UnloadedRefData const &);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::ConstructItems<NiPointer<QueuedPromoteReferencesTask> const &>(unsigned int, unsigned int, NiPointer<QueuedPromoteReferencesTask> const &);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<QueuedPromoteReferencesTask> const &>(unsigned int, unsigned int, NiPointer<QueuedPromoteReferencesTask> const &);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::ConstructItems<QueuedPromoteReferencesTask *>(unsigned int, unsigned int, QueuedPromoteReferencesTask *);
template unsigned int Find<NiPointer<QueuedPromoteReferencesTask>, ArrayEqualFunctor<NiPointer<QueuedPromoteReferencesTask>, QueuedPromoteReferencesTask *>, BSTArrayHeapAllocator, QueuedPromoteReferencesTask *>(BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator> const &, QueuedPromoteReferencesTask *const &, unsigned int, ArrayEqualFunctor<NiPointer<QueuedPromoteReferencesTask>, QueuedPromoteReferencesTask *> const &);
template unsigned int Find<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator, QueuedPromoteReferencesTask *>(BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator> const &, QueuedPromoteReferencesTask *const &);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, unsigned int const &, unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned int const &, unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned int const &, unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template UnloadedRefData const *&& std::move<UnloadedRefData const *&>(UnloadedRefData const *&);
template BSScrapArray<NiPointer<QueuedPromoteReferencesTask>>::BSScrapArray(unsigned int);
template BSTArray<QueuedDemote, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<UnloadedRefData>::BSTArrayConstIterator(UnloadedRefData const *);
template BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>>::BSTArrayConstIterator(NiPointer<QueuedPromoteReferencesTask> const *);
template BSTArrayIterator<NiPointer<QueuedPromoteReferencesTask>>::BSTArrayIterator(NiPointer<QueuedPromoteReferencesTask> *);
template BSTBTree<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScrapSet<unsigned int>::BSTScrapSet();
template BSTSingletonExplicit<BGSDynamicPersistenceManager>::BSTSingletonExplicit();
template NiPointer<QueuedPromoteReferencesTask>::NiPointer(NiPointer<QueuedPromoteReferencesTask> const &);
template NiPointer<QueuedPromoteReferencesTask>::NiPointer(QueuedPromoteReferencesTask *);
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<unsigned int>::Entry::Entry(BSTScrapSet<unsigned int>::Entry const &);
template BSTScrapSet<unsigned int>::Entry::Entry();
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(UnloadedRefData const **, BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<QueuedDemote, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<UnloadedRefData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<QueuedPromoteReferencesTask>>::~BSTArrayIterator();
template BSTBTree<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScrapSet<unsigned int>::~BSTScrapSet();
template BSTSingletonExplicit<BGSDynamicPersistenceManager>::~BSTSingletonExplicit();
template NiPointer<QueuedPromoteReferencesTask>::~NiPointer();
template BSTScrapSet<unsigned int>::Entry::~Entry();
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(unsigned int const &);
template BSTScrapSet<unsigned int>::Entry const & BSTScrapSet<unsigned int>::Entry::operator=(BSTScrapSet<unsigned int>::Entry const &);
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(unsigned int const &);
template bool NiPointer<QueuedPromoteReferencesTask>::operator==(QueuedPromoteReferencesTask *) const;
template bool BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<UnloadedRefData>::operator!=(BSTArrayConstIterator<UnloadedRefData> const &) const;
template bool BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>>::operator!=(BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>> const &) const;
template bool BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template QueuedDemote & BSTArray<QueuedDemote, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<QueuedPromoteReferencesTask> & BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<QueuedPromoteReferencesTask> const & BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<QueuedPromoteReferencesTask>, QueuedPromoteReferencesTask *>;
template QueuedPromoteReferencesTask * NiPointer<QueuedPromoteReferencesTask>::operator->() const;
template UnloadedRefData const & BSTArrayConstIterator<UnloadedRefData>::operator*() const;
template NiPointer<QueuedPromoteReferencesTask> const & BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>>::operator*() const;
template NiPointer<QueuedPromoteReferencesTask> & BSTArrayIterator<NiPointer<QueuedPromoteReferencesTask>>::operator*() const;
template UnloadedRefData const *& BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<UnloadedRefData> & BSTArrayConstIterator<UnloadedRefData>::operator++();
template BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>> & BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>>::operator++();
template BSTArrayIterator<NiPointer<QueuedPromoteReferencesTask>> & BSTArrayIterator<NiPointer<QueuedPromoteReferencesTask>>::operator++();
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<NiPointer<QueuedPromoteReferencesTask>, QueuedPromoteReferencesTask *>::operator()(NiPointer<QueuedPromoteReferencesTask> const &, QueuedPromoteReferencesTask *const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned int const &, unsigned int const &);
template QueuedPromoteReferencesTask * NiPointer<QueuedPromoteReferencesTask>::Acquire(QueuedPromoteReferencesTask *);
template unsigned int BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::Add(UnloadedRefData const &);
template unsigned int BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::Add(NiPointer<QueuedPromoteReferencesTask> const &);
template unsigned int BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::Add(NiPointer<QueuedPromoteReferencesTask> const &);
template unsigned int BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Add(UnloadedRefData const *&&);
template bool BSTScrapSet<unsigned int>::AddElementUnique(unsigned int const &);
template unsigned int BSTArray<QueuedDemote, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<QueuedDemote, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTArray<QueuedDemote, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<QueuedPromoteReferencesTask> const & BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<QueuedDemote, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template char const * BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template UnloadedRefData const *const * BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int const & BSTScrapSet<unsigned int>::Entry::QKey() const;
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int const & BSTScrapSet<unsigned int>::Entry::QValue() const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::QWantsDelete>;
template void NiPointer<QueuedPromoteReferencesTask>::Release(QueuedPromoteReferencesTask *);
template void BSTArray<QueuedDemote, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTScrapSet<unsigned int>::Entry::Set(unsigned int const &, unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(unsigned int const &, unsigned int const &);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template struct Emit<void (TESDataHandler::*)(bool), &TESDataHandler::SetPromoteReferences>;
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<unsigned int>::Entry::SetValue(unsigned int const &);
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTArrayConstIterator<UnloadedRefData> BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<NiPointer<QueuedPromoteReferencesTask>> BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>> BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<UnloadedRefData> BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<NiPointer<QueuedPromoteReferencesTask>> BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<NiPointer<QueuedPromoteReferencesTask>> BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<UnloadedRefData const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(unsigned int const &, unsigned int const &);
#endif
