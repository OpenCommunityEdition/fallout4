// The inline functions and templates of headers that the original's compiler wrote out for SF_ThreadsWinAPI.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { struct __declspec(dllexport) AtomicOpsRaw_4ByteImpl; }
namespace Scaleform { class __declspec(dllexport) Thread; }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/kernel/sf_threadswinapi.local.h"

template void Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::Remove<Scaleform::Thread *>(Scaleform::Thread *const &);
template void Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::add<Scaleform::Thread *>(void *, Scaleform::Thread *const &, unsigned __int64);
template Scaleform::AtomicInt<unsigned long>::AtomicInt<unsigned long>();
template Scaleform::AtomicValueBase<unsigned long>::AtomicValueBase<unsigned long>();
template Scaleform::HashSet<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::HashSet<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>();
template Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>();
template Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::HashsetCachedEntry(Scaleform::Thread *const &, __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp> const &);
template Scaleform::HashSet<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::~HashSet<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>();
template Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::~HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>();
template long Scaleform::AtomicInt<long>::operator=(long);
template unsigned long Scaleform::AtomicInt<unsigned long>::operator=(unsigned long);
template unsigned long Scaleform::AtomicInt<unsigned long>::operator&=(unsigned long);
template unsigned long Scaleform::AtomicInt<unsigned long>::operator|=(unsigned long);
template void Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::CheckExpand(void *);
template void Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::Clear();
template void Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::Clear();
template bool Scaleform::AtomicOps<unsigned long>::CompareAndSet_Sync(unsigned long volatile *, unsigned long, unsigned long);
template bool Scaleform::AtomicOpsRaw_DefImpl<Scaleform::AtomicOpsRaw_4ByteImpl>::CompareAndSet_Sync(long volatile *, long, long);
template bool Scaleform::AtomicValueBase<unsigned long>::CompareAndSet_Sync(unsigned long, unsigned long);
template Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp> & Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::E(unsigned __int64);
template long Scaleform::AtomicInt<long>::ExchangeAdd_Acquire(long);
template long Scaleform::AtomicOps<long>::ExchangeAdd_Acquire(long volatile *, long);
template long Scaleform::AtomicOpsRaw_DefImpl<Scaleform::AtomicOpsRaw_4ByteImpl>::ExchangeAdd_Acquire(long volatile *, long);
template void Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::Free();
template unsigned __int64 Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::GetCachedHash(unsigned __int64) const;
template unsigned __int64 Scaleform::HashSetBase<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp, Scaleform::ThreadList::ThreadHashOp, Scaleform::AllocatorGH<Scaleform::Thread *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>>::GetSize() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::IsEmpty() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::IsEndOfChain() const;
template void Scaleform::HashsetCachedEntry<Scaleform::Thread *, Scaleform::ThreadList::ThreadHashOp>::SetCachedHash(unsigned __int64);
template void Scaleform::AtomicOps<long>::Store_Release(long volatile *, long);
template void Scaleform::AtomicOps<unsigned long>::Store_Release(unsigned long volatile *, unsigned long);
template void Scaleform::AtomicOpsRaw_DefImpl<Scaleform::AtomicOpsRaw_4ByteImpl>::Store_Release(long volatile *, long);
template void Scaleform::AtomicValueBase<long>::Store_Release(long);
template void Scaleform::AtomicValueBase<unsigned long>::Store_Release(unsigned long);
