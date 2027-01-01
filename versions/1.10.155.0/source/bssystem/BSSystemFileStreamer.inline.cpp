// The inline functions and templates of headers that the original's compiler wrote out for BSSystemFileStreamer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSSystemFileStreamer { struct __declspec(dllexport) AsyncParams; }
namespace BSSystemFileStreamer { struct __declspec(dllexport) ID; }
class __declspec(dllexport) BSSystemFile;

#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bssystemfilestreamer.local.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<BSSystemFileStreamer::ControlRequest *>(BSSystemFileStreamer::ControlRequest *&, BSSystemFileStreamer::ControlRequest *&);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, unsigned int const &)>(void (&)(BSFixedString const &, unsigned int const &), bool);
template int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresent<unsigned int>(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, unsigned int const &, unsigned int &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresentImpl<unsigned int>(BSFixedString const &, unsigned int const &, unsigned int &);
template BSSystemFileStreamer::ControlRequest *&& std::move<BSSystemFileStreamer::ControlRequest *&>(BSSystemFileStreamer::ControlRequest *&);
template BSTDefaultScatterTable<BSFixedString, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::BSTScatterTableDefaultKVStorage(BSFixedString const &, unsigned int const &);
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSSystemFileStreamer::Streamer>::BSTSingletonImplicit();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>, BSSystemFileStreamer::ControlRequest, 8192, 0>::ObjQueueBase();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>, BSSystemFileStreamer::PhysicalRequest, 4, 0>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>::PtrMultiProdCons();
template BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192>::PtrSingleProdCons();
template BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>::PtrSingleProdCons();
template BSTDefaultScatterTable<BSFixedString, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSSystemFileStreamer::Streamer>::~BSTSingletonImplicit();
template BSTAtomicValue<unsigned __int64> & BSTAtomicValue<unsigned __int64>::operator=(unsigned __int64);
template unsigned __int64 & BSTArray<unsigned __int64, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned __int64 BSTAtomicValue<unsigned __int64>::operator++();
template unsigned __int64 BSTAtomicValue<unsigned __int64>::operator+=(unsigned __int64);
template unsigned __int64 BSTAtomicValue<unsigned __int64>::Add(unsigned __int64);
template void BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>::Add(BSSystemFileStreamer::ControlRequest *);
template void BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192>::Add(BSSystemFileStreamer::Entry *);
template void BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>::Add(BSSystemFileStreamer::PhysicalRequest *);
template BSSystemFileStreamer::ControlRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>, BSSystemFileStreamer::ControlRequest, 8192, 0>::AllocObject();
template BSSystemFileStreamer::PhysicalRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>, BSSystemFileStreamer::PhysicalRequest, 4, 0>::AllocObject();
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template struct Emit<unsigned __int64 (*)(unsigned __int64 *, unsigned __int64), &BSAtomicAdd>;
template struct Emit<unsigned __int64 (*)(unsigned __int64 &), &BSAtomicIncrement>;
template struct Emit<unsigned __int64 (*)(volatile unsigned __int64 &), &BSAtomicIncrement>;
template struct Emit<unsigned int (*)(unsigned int *, unsigned int), &BSAtomicSubtract>;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>::Clear();
template void BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192>::Clear();
template void BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>::Clear();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<unsigned __int64, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, unsigned int const &);
template BSSystemFileStreamer::ControlRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>, BSSystemFileStreamer::ControlRequest, 8192, 0>::Consume();
template BSSystemFileStreamer::PhysicalRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>, BSSystemFileStreamer::PhysicalRequest, 4, 0>::Consume();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>, BSSystemFileStreamer::ControlRequest, 8192, 0>::FreeObject(BSSystemFileStreamer::ControlRequest *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>, BSSystemFileStreamer::PhysicalRequest, 4, 0>::FreeObject(BSSystemFileStreamer::PhysicalRequest *);
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSSystemFileStreamer::ControlRequest * BSTIntrusiveRBTree<BSSystemFileStreamer::ControlRequest, BSSystemFileStreamer::ControlRequestTree::FileKey, BSSystemFileStreamer::ControlRequestTree::FileAccess>::GetSuccessor(BSSystemFileStreamer::ControlRequest *);
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned __int64 BSTAtomicValue<unsigned __int64>::Increment();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSSystemFileStreamer::ControlRequest * BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>::Next();
template BSSystemFileStreamer::Entry * BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::Entry, 8192>::Next();
template BSSystemFileStreamer::PhysicalRequest * BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>::Next();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, unsigned int const &);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>, BSSystemFileStreamer::ControlRequest, 8192, 0>::Produce(BSSystemFileStreamer::ControlRequest *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>, BSSystemFileStreamer::PhysicalRequest, 4, 0>::Produce(BSSystemFileStreamer::PhysicalRequest *);
template BSSystemFileStreamer::Streamer & BSTSingletonImplicit<BSSystemFileStreamer::Streamer>::QInstance();
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::SetAtIfNotPresent(BSFixedString const &, unsigned int const &, unsigned int &);
template bool BSTArray<unsigned __int64, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template unsigned int BSTAtomicValue<unsigned int>::Sub(unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>::Sync(BSIntToType<0>);

#ifdef BETAVERSION
template BSSystemFileStreamer::ControlRequest * BSTIntrusiveRBTree<BSSystemFileStreamer::ControlRequest, unsigned __int64, BSSystemFileStreamer::ControlRequestTree::PrioAccess>::GetSuccessor(BSSystemFileStreamer::ControlRequest *);
#endif
