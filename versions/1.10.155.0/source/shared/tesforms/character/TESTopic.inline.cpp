// The inline functions and templates of headers that the original's compiler wrote out for TESTopic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) TESTopicInfo;
class __declspec(dllexport) DialogueItem;
class __declspec(dllexport) BGSDialogueBranch;
class __declspec(dllexport) DialogueResponse;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/dialogue/dialogueitem.h"
#include "game/dialogue/dialogueresponse.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void ArrayBuildHeap<TESForm *, int (TESForm *, TESForm *), BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, unsigned int, unsigned int, int (&)(TESForm *, TESForm *));
template unsigned int BSCRC32::CRC<TESTopic *>(TESTopic *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESTopic *>(TESTopic *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESTopic *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::ConstructItems<DialogueResponse *const &>(unsigned int, unsigned int, DialogueResponse *const &);
template void BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::ConstructItems<TESTopicInfo *const &>(unsigned int, unsigned int, TESTopicInfo *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESTopic *const &, unsigned int &) const;
template void HeapSort<TESForm *, int (TESForm *, TESForm *), BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, int (&)(TESForm *, TESForm *));
template void BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESTopic *const &, unsigned int const &)>(void (&)(TESTopic *const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESTopic const *const &, BGSScene *const &)>(void (&)(TESTopic const *const &, BGSScene *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESTopic *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESTopic *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template void TESDataHandler::SortForEachFormOfTypeWithFunctor<int (TESForm *, TESForm *)>(unsigned char, int (&)(TESForm *, TESForm *));
template DialogueItem && std::move<DialogueItem &>(DialogueItem &);
template BSSimpleList<TESTopic *>::BSSimpleList(TESTopic *const &);
template BSSimpleList<TESTopic *>::BSSimpleList();
template BSTDefaultScatterTable<TESTopic *, unsigned int>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESTopic const *, BGSScene *>::BSTDefaultScatterTable();
template BSTHashMap<TESTopic *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<TESTopic const *, BGSScene *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESTopic *, unsigned int, BSTDefaultScatterTable<TESTopic *, unsigned int>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESTopic const *, BGSScene *, BSTDefaultScatterTable<TESTopic const *, BGSScene *>>>::BSTHashMapBase();
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESTopic *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESTopic *, unsigned int>::BSTScatterTableDefaultKVStorage(TESTopic *const &, unsigned int const &);
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, TESTopic *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template ConcreteFormFactory<TESTopic, 78>::ConcreteFormFactory(char const *);
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(TESTopicInfo **, BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSSimpleList<TESTopic *>::~BSSimpleList();
template BSTDefaultScatterTable<TESTopic *, unsigned int>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESTopic const *, BGSScene *>::~BSTDefaultScatterTable();
template BSTHashMap<TESTopic *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<TESTopic const *, BGSScene *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESTopic *, unsigned int, BSTDefaultScatterTable<TESTopic *, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESTopic const *, BGSScene *, BSTDefaultScatterTable<TESTopic const *, BGSScene *>>>::~BSTHashMapBase();
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESTopic *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template ConcreteFormFactory<TESTopic, 78>::~ConcreteFormFactory();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template TESTopicInfo *& BSTArray<TESTopicInfo *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESTopicInfo *& BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESTopic *const &, unsigned int const &) const;
template unsigned int BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::Add(TESTopicInfo *const &);
template unsigned int BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Add(TESTopicInfo *const &);
template void BSSimpleList<TESTopic *>::AddHead(TESTopic *const &, BSSimpleList<TESTopic *> * (*)(TESTopic *, void *), void *);
template void BSSimpleList<TESTopic *>::AddTail(TESTopic *const &, BSSimpleList<TESTopic *> * (*)(TESTopic *, void *), void *);
template unsigned int BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, TESTopic *const &, unsigned int const &);
template TESForm * ConcreteFormFactory<TESTopic, 78>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<TESTopic *, unsigned int, BSTDefaultScatterTable<TESTopic *, unsigned int>>>::GetAt(TESTopic *const &, unsigned int &) const;
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESTopic *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESTopic *const &, unsigned int &) const;
template ENUM_FORM_ID ConcreteFormFactory<TESTopic, 78>::GetFormID() const;
template char const * ConcreteFormFactory<TESTopic, 78>::GetFormName() const;
template DialogueItem *const & BSSimpleList<DialogueItem *>::GetItem() const;
template TESTopic *const & BSSimpleList<TESTopic *>::GetItem() const;
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<DialogueItem *> * BSSimpleList<DialogueItem *>::GetNext() const;
template BSSimpleList<TESTopic *> * BSSimpleList<TESTopic *>::GetNext() const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESTopic *>::Hash(TESTopic *const &) const;
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::Insert(unsigned int, DialogueResponse *const &);
template bool BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<DialogueItem *>::IsEmpty() const;
template bool BSSimpleList<TESTopic *>::IsEmpty() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESTopic *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESTopic const *const &, BGSScene *const &);
template char const * BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template TESTopicInfo *const * BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template TESTopic *const & BSTScatterTableDefaultKVStorage<TESTopic *, unsigned int>::QKey() const;
template TESTopic *const & BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<TESTopic *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<unsigned int (*)(unsigned int, unsigned int), &RandomUnsignedInt>;
template void BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSSimpleList<TESTopic *>::Remove(TESTopic *const &, void (*)(BSSimpleList<TESTopic *> *, void *), void *);
template bool BSTHashMapBase<BSTHashMapTraits<TESTopic *, unsigned int, BSTDefaultScatterTable<TESTopic *, unsigned int>>>::Remove(TESTopic *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESTopic *const &);
template void BSSimpleList<TESTopic *>::RemoveAll(void (*)(BSSimpleList<TESTopic *> *, void *), void *);
template void BSSimpleList<TESTopic *>::RemoveHead(void (*)(BSSimpleList<TESTopic *> *, void *), void *);
template void BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESTopic *const &);
template void * BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTHashMapBase<BSTHashMapTraits<TESTopic *, unsigned int, BSTDefaultScatterTable<TESTopic *, unsigned int>>>::SetAt(TESTopic *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESTopic *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESTopic *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<TESTopic *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
