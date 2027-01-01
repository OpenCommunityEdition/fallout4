// The inline functions and templates of headers that the original's compiler wrote out for GFx_Sprite.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memoryheap.h"

template int const Scaleform::Alg::Clamp<int>(int, int, int);
template int Scaleform::GFx::G_Get3WayFlag<26>(unsigned long);
template int Scaleform::GFx::G_Get3WayFlag<28>(unsigned long);
template bool Scaleform::GFx::G_Is3WayFlagTrue<26>(unsigned long);
template bool Scaleform::GFx::G_Is3WayFlagTrue<28>(unsigned long);
template int const Scaleform::Alg::Max<int>(int, int);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH_POD(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>();
template Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::ListAllocBase(void *);
template Scaleform::ListAllocDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, 2>::ListAllocDH(void *);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::~ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>();
template void Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::Clear();
template void Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::DestructArray(Scaleform::GFx::TimelineSnapshot::SnapshotElement **, unsigned __int64);
template Scaleform::GFx::TimelineSnapshot::SnapshotElement * Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::GetFirst();
template Scaleform::GFx::TimelineSnapshot::SnapshotElement * Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::GetNext(Scaleform::GFx::TimelineSnapshot::SnapshotElement *);
template bool Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement>::IsNull(Scaleform::GFx::TimelineSnapshot::SnapshotElement const *) const;
template void Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 2>>::freeMem();
