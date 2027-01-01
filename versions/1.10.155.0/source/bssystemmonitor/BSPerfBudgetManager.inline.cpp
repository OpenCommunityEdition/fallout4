// The inline functions and templates of headers that the original's compiler wrote out for BSPerfBudgetManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSPerfBudget { class __declspec(dllexport) CatInfo; }
namespace BSPerfBudget { class __declspec(dllexport) FrameCaptured; }
namespace BSPerfBudget { class __declspec(dllexport) FrameInfo; }
namespace BSPerfBudget { class __declspec(dllexport) ThreadInfo; }
#endif

#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template void BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSPerfBudget::FrameCaptured> *const &>(unsigned int, unsigned int, BSTEventSink<BSPerfBudget::FrameCaptured> *const &);
#ifndef BETAVERSION
template void BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::ConstructItems<BSPerfBudget::Manager *const &>(unsigned int, unsigned int, BSPerfBudget::Manager *const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<BSTEventSink<BSPerfBudget::FrameCaptured> *, ArrayEqualFunctor<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTEventSink<BSPerfBudget::FrameCaptured> *>, BSTArrayHeapAllocator, BSTEventSink<BSPerfBudget::FrameCaptured> *>(BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPerfBudget::FrameCaptured> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTEventSink<BSPerfBudget::FrameCaptured> *> const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator, BSTEventSink<BSPerfBudget::FrameCaptured> *>(BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPerfBudget::FrameCaptured> *const &);
#endif
#ifndef BETAVERSION
template void BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::ForEach<BSPerfBudget::DataCollection::SubCatFunctor>(BSPerfBudget::DataCollection::SubCatFunctor &) const;
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSPerfBudget::DataCollection::SubCatFunctor>(BSPerfBudget::DataCollection::SubCatFunctor &) const;
#endif
#ifndef BETAVERSION
template void BSPerfBudget::Category::ForEachSubCategory<BSPerfBudget::DataCollection::SubCatFunctor>(BSPerfBudget::DataCollection::SubCatFunctor) const;
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSPerfBudget::Category *>(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void const *const &, BSPerfBudget::Category *&) const;
#endif
template bool IsInArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, ArrayEqualFunctor<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTEventSink<BSPerfBudget::FrameCaptured> *>, BSTArrayHeapAllocator, BSTEventSink<BSPerfBudget::FrameCaptured> *>(BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPerfBudget::FrameCaptured> *const &, ArrayEqualFunctor<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTEventSink<BSPerfBudget::FrameCaptured> *> const &);
template bool IsInArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator, BSTEventSink<BSPerfBudget::FrameCaptured> *>(BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSPerfBudget::FrameCaptured> *const &);
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (void const *const &, BSPerfBudget::Category *const &)>(void (&)(void const *const &, BSPerfBudget::Category *const &), bool);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &, BSPerfBudget::Category *const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(void const *const &, BSPerfBudget::Category *const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
template BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::BSTArray();
#ifndef BETAVERSION
template BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::BSTArray();
#endif
template BSTArrayConstIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *>::BSTArrayConstIterator(BSTEventSink<BSPerfBudget::FrameCaptured> *const *);
#ifndef BETAVERSION
template BSTArrayConstIterator<BSPerfBudget::Manager *>::BSTArrayConstIterator(BSPerfBudget::Manager *const *);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSPerfBudget::Manager *>::BSTArrayConstIterator(BSTArrayConstIterator<BSPerfBudget::Manager *> const &);
#endif
template BSTArrayIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *>::BSTArrayIterator(BSTEventSink<BSPerfBudget::FrameCaptured> **);
#ifndef BETAVERSION
template BSTArrayIterator<BSPerfBudget::Manager *>::BSTArrayIterator(BSPerfBudget::Manager **);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSPerfBudget::Manager *>::BSTArrayIterator(BSTArrayIterator<BSPerfBudget::Manager *> const &);
#endif
#ifndef BETAVERSION
template BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>::BSTDefaultScatterTable();
#endif
template BSTEventSource<BSPerfBudget::FrameCaptured>::BSTEventSource();
#ifndef BETAVERSION
template BSTHashMap<void const *, BSPerfBudget::Category *, ::BSTDefaultScatterTable>::BSTHashMap();
#endif
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::BSTHashMapBase();
#endif
#ifndef BETAVERSION
template BSTScatterTable<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
#endif
#ifndef BETAVERSION
template BSTScatterTableDefaultKVStorage<void const *, BSPerfBudget::Category *>::BSTScatterTableDefaultKVStorage(void const *const &, BSPerfBudget::Category *const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, void const *const &, BSPerfBudget::Category *const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
#endif
#ifndef BETAVERSION
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<BSPerfBudget::ThreadSink, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BSPerfBudget::ThreadSink, BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPerfBudget::Manager *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *>::~BSTArrayIterator();
template BSTArrayIterator<BSPerfBudget::Manager *>::~BSTArrayIterator();
template BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>::~BSTDefaultScatterTable();
template BSTHashMap<void const *, BSPerfBudget::Category *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::~BSTHashMapBase();
template BSTScatterTable<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<BSPerfBudget::ThreadSink, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSPerfBudget::ThreadSink, BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>::~BSTSingletonSDMOpStaticBuffer();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSTArrayIterator<BSPerfBudget::Manager *> const & BSTArrayIterator<BSPerfBudget::Manager *>::operator=(BSTArrayIterator<BSPerfBudget::Manager *> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSPerfBudget::Category *const &);
template bool BSTArrayConstIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *> const &) const;
template bool BSTArrayConstIterator<BSPerfBudget::Manager *>::operator!=(BSTArrayConstIterator<BSPerfBudget::Manager *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTEventSink<BSPerfBudget::FrameCaptured> *const & BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSPerfBudget::FrameCaptured> *& BSTArrayIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *>::operator*() const;
template BSPerfBudget::Manager *& BSTArrayIterator<BSPerfBudget::Manager *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *> & BSTArrayIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *>::operator++();
template BSTArrayIterator<BSPerfBudget::Manager *> & BSTArrayIterator<BSPerfBudget::Manager *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTEventSink<BSPerfBudget::FrameCaptured> *>::operator()(BSTEventSink<BSPerfBudget::FrameCaptured> *const &, BSTEventSink<BSPerfBudget::FrameCaptured> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSPerfBudget::FrameCaptured> *const &);
template unsigned int BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::Add(BSPerfBudget::Manager *const &);
template unsigned int BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template struct Emit<int (*)(int &, int), &BSAtomicAssign>;
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScatterTable<BSFixedString, float>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, void const *const &, BSPerfBudget::Category *const &);
template BSPerfBudget::ThreadSink * BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>::Destroy(BSPerfBudget::ThreadSink *);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::GetAt(void const *const &, BSPerfBudget::Category *&) const;
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(void const *const &, BSPerfBudget::Category *&) const;
template unsigned int BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSPerfBudget::Manager *>);
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const *);
template void BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSPerfBudget::Category *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSPerfBudget::Category *&) const;
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<BSPerfBudget::ThreadSink, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPerfBudget::ThreadSink, BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>>>::InitSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTSingletonSDM<BSPerfBudget::ThreadSink, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPerfBudget::ThreadSink, BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>>>::KillSDM();
template void BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(void const *const &, BSPerfBudget::Category *const &);
template void BSTEventSource<BSPerfBudget::FrameCaptured>::Notify(BSPerfBudget::FrameCaptured const &);
template void * BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>::QBuffer();
template BSPerfBudget::ThreadSink *& BSTSingletonSDMBase<BSTSDMTraits<BSPerfBudget::ThreadSink, BSTSingletonSDMOpStaticBuffer<BSPerfBudget::ThreadSink>>>::QInstancePtr();
template void const *const & BSTScatterTableDefaultKVStorage<void const *, BSPerfBudget::Category *>::QKey() const;
template void const *const & BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSPerfBudget::Category *const & BSTScatterTableDefaultKVStorage<void const *, BSPerfBudget::Category *>::QValue() const;
template BSPerfBudget::Category *const & BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<BSPerfBudget::FrameCaptured>::RegisterSink(BSTEventSink<BSPerfBudget::FrameCaptured> *);
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSPerfBudget::Manager *> BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPerfBudget::Manager *>);
template void BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSPerfBudget::Manager *> BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSPerfBudget::Manager *>);
template void BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::SetAt(void const *const &, BSPerfBudget::Category *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(void const *const &, BSPerfBudget::Category *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<void const *, BSPerfBudget::Category *>::SetValue(BSPerfBudget::Category *const &);
template void BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSPerfBudget::Category *const &);
template void BSTEventSource<BSPerfBudget::FrameCaptured>::UnregisterSink(BSTEventSink<BSPerfBudget::FrameCaptured> *);
template BSTArrayIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *> BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPerfBudget::Manager *> BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::begin();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::begin();
template BSTArrayIterator<BSTEventSink<BSPerfBudget::FrameCaptured> *> BSTArray<BSTEventSink<BSPerfBudget::FrameCaptured> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSPerfBudget::Manager *> BSTArray<BSPerfBudget::Manager *, BSTArrayHeapAllocator>::end();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSPerfBudget::Category *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<void const *, BSPerfBudget::Category *, BSTDefaultScatterTable<void const *, BSPerfBudget::Category *>>>::end();
#endif
