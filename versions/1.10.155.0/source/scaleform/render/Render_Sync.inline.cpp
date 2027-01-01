// The inline functions and templates of headers that the original's compiler wrote out for Render_Sync.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_sync.h"

template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>();
template Scaleform::ArrayConstPolicy<128, 64, 1>::ArrayConstPolicy<128, 64, 1>();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2, Scaleform::ArrayConstPolicy<128, 64, 1>>::ArrayLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2, Scaleform::ArrayConstPolicy<128, 64, 1>>();
template Scaleform::Ptr<Scaleform::Render::Fence>::Ptr(Scaleform::Render::Fence &);
template Scaleform::Ptr<Scaleform::Render::Fence>::Ptr(Scaleform::Ptr<Scaleform::Render::Fence> const &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator::Iterator(Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>> *, __int64);
template bool Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator::operator!=(Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator const &) const;
template Scaleform::Ptr<Scaleform::Render::Fence> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::Render::Fence> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator::operator*() const;
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator::operator++();
template Scaleform::Render::FenceImpl * Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::Alloc();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Begin();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Fence>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Fence>>::Construct(void *, Scaleform::Ptr<Scaleform::Render::Fence> const &);
template void Scaleform::ConstructorPOD<Scaleform::Render::FenceImpl>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Fence>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Fence>>::Destruct(Scaleform::Ptr<Scaleform::Render::Fence> *);
template void Scaleform::ConstructorMov<Scaleform::Render::Fence>::Destruct(Scaleform::Render::Fence *);
template void Scaleform::ConstructorMov<Scaleform::Render::FenceFrame>::Destruct(Scaleform::Render::FenceFrame *);
template void Scaleform::ConstructorPOD<Scaleform::Render::FenceImpl>::Destruct(Scaleform::Render::FenceImpl *);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::Iterator Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::End();
template void Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::Free(Scaleform::Render::Fence *);
template void Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::Free(Scaleform::Render::FenceFrame *);
template void Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::Free(Scaleform::Render::FenceImpl *);
template unsigned __int64 Scaleform::ArrayConstPolicy<128, 64, 1>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>::GetCapacity() const;
template Scaleform::Render::FenceFrame * Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::GetFirst();
template unsigned __int64 Scaleform::ArrayConstPolicy<128, 64, 1>::GetGranularity() const;
template Scaleform::Render::FenceFrame * Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::GetLast();
template unsigned __int64 Scaleform::ArrayConstPolicy<128, 64, 1>::GetMinCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::GetSize() const;
template bool Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::IsLast(Scaleform::Render::FenceFrame const *) const;
template bool Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Fence>>::IsMovable();
template bool Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::IsNull(Scaleform::Render::FenceFrame const *) const;
template bool Scaleform::ArrayConstPolicy<128, 64, 1>::NeverShrinking() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>>::PushBack(Scaleform::Ptr<Scaleform::Render::Fence> const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>::PushBack(Scaleform::Ptr<Scaleform::Render::Fence> const &);
template void Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::PushBack(Scaleform::Render::FenceFrame *);
template void Scaleform::ListNode<Scaleform::Render::FenceFrame>::RemoveNode();
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, Scaleform::ArrayConstPolicy<128, 64, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayConstPolicy<128, 64, 1>::SetCapacity(unsigned __int64);
template Scaleform::Render::Fence * Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::allocate();
template Scaleform::Render::FenceFrame * Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::allocate();
template Scaleform::Render::FenceImpl * Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::allocate();
