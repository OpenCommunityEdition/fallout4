// The inline functions and templates of headers that the original's compiler wrote out for D3D1x_MeshCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/render/d3d1x/d3d1x_meshcache.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_primitive.h"

template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayLH<Scaleform::Render::D3D1x::MeshBuffer *, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH<Scaleform::Render::D3D1x::MeshBuffer *, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>();
template Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::Render::D3D1x::MeshBuffer *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::MeshCacheItem *& Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::operator[](unsigned __int64);
template Scaleform::Render::MeshBase *const & Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *>::operator[](unsigned __int64) const;
template void Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::D3D1x::MeshBuffer *>::Construct(void *, Scaleform::Render::D3D1x::MeshBuffer *const &);
template void Scaleform::ConstructorMov<Scaleform::Render::D3D1x::MeshBuffer *>::Destruct(Scaleform::Render::D3D1x::MeshBuffer **);
template void Scaleform::ConstructorMov<Scaleform::Render::D3D1x::MeshBuffer *>::DestructArray(Scaleform::Render::D3D1x::MeshBuffer **, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::Render::MeshBuffer * Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::GetFirst();
template Scaleform::Render::MeshCacheItem * Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::GetFirst();
template Scaleform::Render::MeshBuffer * Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::GetLast();
template Scaleform::Render::MeshCacheItem * Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::GetNext(Scaleform::Render::MeshCacheItem *);
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *>::GetSize() const;
template bool Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::IsEmpty() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::D3D1x::MeshBuffer *>::IsMovable();
template bool Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::IsNull(Scaleform::Render::MeshBuffer const *) const;
template bool Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::IsNull(Scaleform::Render::MeshCacheItem const *) const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::D3D1x::MeshBuffer *const &);
template void Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::D3D1x::MeshBuffer *const &);
template void Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::PushBack(Scaleform::Render::MeshBuffer *);
template void Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::PushFront(Scaleform::Render::MeshBuffer *);
template void Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::PushListToFront(Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer> &);
template void Scaleform::ListNode<Scaleform::Render::MeshBuffer>::RemoveNode();
template void Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
