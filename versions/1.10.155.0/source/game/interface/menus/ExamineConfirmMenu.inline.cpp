// The inline functions and templates of headers that the original's compiler wrote out for ExamineConfirmMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ThumbstickEvent;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobject.h"

template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESBoundObject *const &, unsigned int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESBoundObject *const &, unsigned int const &)>(void (&)(TESBoundObject *const &, unsigned int const &), bool);
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<TESBoundObject *, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<TESBoundObject *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, unsigned int, BSTDefaultScatterTable<TESBoundObject *, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template TMenuFactory<ExamineConfirmMenu, g_pExamineConfirmMenuNameA>::TMenuFactory(void (*)());
template BSTDefaultScatterTable<TESBoundObject *, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<TESBoundObject *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, unsigned int, BSTDefaultScatterTable<TESBoundObject *, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template IMenu * TMenuFactory<ExamineConfirmMenu, g_pExamineConfirmMenuNameA>::CreateMenu(UIMessage const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, unsigned int, BSTDefaultScatterTable<TESBoundObject *, unsigned int>>>::GetAt(TESBoundObject *const &, unsigned int &) const;
template BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESBoundObject *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESBoundObject *const &, unsigned int &) const;
template BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESBoundObject *const &, unsigned int const &);
template TESBoundObject *const & BSTScatterTableDefaultKVStorage<TESBoundObject *, unsigned int>::QKey() const;
template TESBoundObject *const & BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<TESBoundObject *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<TESBoundObject *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::end() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(ExamineConfirmMenu::InitData *p) { p->ExamineConfirmMenu::InitData::~InitData(); }
#pragma inline_depth()
