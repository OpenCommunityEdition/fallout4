// The inline functions and templates of headers that the original's compiler wrote out for D3D1x_MeshCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) IndexBuffer; } } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) MeshBuffer; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshBuffer; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) MeshBufferSet; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCacheListSet; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) MeshCacheParams; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) VertexBuffer; } } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) MeshCache; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RQCacheInterface; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) MeshCacheItem; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshStagingBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCache; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveBatch; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Primitive; } }

#include <d3d11.h>
#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/d3d1x/d3d1x_meshcache.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_meshcacheconfig.h"
#include "scaleform/render/render_primitive.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::D3D1x::MeshBuffer *, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::List();
template Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::List();
template Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::IndexBuffer>::MeshBufferImpl(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int);
template Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::VertexBuffer>::MeshBufferImpl(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int);
template Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::IndexBuffer>::MeshBufferSetImpl(Scaleform::MemoryHeap *, unsigned __int64);
template Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::VertexBuffer>::MeshBufferSetImpl(Scaleform::MemoryHeap *, unsigned __int64);
template Scaleform::Ptr<ID3D11Buffer>::Ptr();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::D3D1x::MeshBuffer *, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::IndexBuffer>::~MeshBufferImpl();
template Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::VertexBuffer>::~MeshBufferImpl();
template Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::IndexBuffer>::~MeshBufferSetImpl();
template Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::VertexBuffer>::~MeshBufferSetImpl();
template Scaleform::Ptr<ID3D11Buffer>::~Ptr();
template struct Emit<bool (Scaleform::Render::MeshCache::MeshResult::*)(Scaleform::Render::MeshCache::MeshResult::ResultType), &Scaleform::Render::MeshCache::MeshResult::operator==>;
template Scaleform::Render::D3D1x::MeshBuffer *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::MeshCacheItem *& Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::operator[](unsigned __int64);
template Scaleform::Render::MeshBase *const & Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *>::operator[](unsigned __int64) const;
template struct Emit<Scaleform::Render::Mesh * (Scaleform::Render::MeshCacheItem::MeshContent::*)(unsigned int) const, &Scaleform::Render::MeshCacheItem::MeshContent::operator[]>;
template struct Emit<void (Scaleform::Render::D3D1x::MeshBuffer::LockList::*)(Scaleform::Render::D3D1x::MeshBuffer *), &Scaleform::Render::D3D1x::MeshBuffer::LockList::Add>;
template void Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::Clear();
template void Scaleform::Ptr<ID3D11Buffer>::Clear();
template void Scaleform::Ptr<ID3D11Device>::Clear();
template void Scaleform::Ptr<ID3D11DeviceContext>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::D3D1x::MeshBuffer *>::Construct(void *, Scaleform::Render::D3D1x::MeshBuffer *const &);
template Scaleform::Render::D3D1x::IndexBuffer * Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::IndexBuffer>::Create(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int, Scaleform::MemoryHeap *, ID3D11Device *, Scaleform::Render::D3D1x::MeshBufferSet &);
template Scaleform::Render::D3D1x::VertexBuffer * Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::VertexBuffer>::Create(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int, Scaleform::MemoryHeap *, ID3D11Device *, Scaleform::Render::D3D1x::MeshBufferSet &);
template Scaleform::Render::D3D1x::MeshBuffer * Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::IndexBuffer>::CreateBuffer(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int, Scaleform::MemoryHeap *, ID3D11Device *);
template Scaleform::Render::D3D1x::MeshBuffer * Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::VertexBuffer>::CreateBuffer(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int, Scaleform::MemoryHeap *, ID3D11Device *);
template void Scaleform::ConstructorMov<Scaleform::Render::D3D1x::MeshBuffer *>::Destruct(Scaleform::Render::D3D1x::MeshBuffer **);
template void Scaleform::ConstructorMov<Scaleform::Render::D3D1x::MeshBuffer *>::DestructArray(Scaleform::Render::D3D1x::MeshBuffer **, unsigned __int64);
template bool Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::IndexBuffer>::DoLock(ID3D11DeviceContext *);
template bool Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::VertexBuffer>::DoLock(ID3D11DeviceContext *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *, Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::Render::MeshBuffer * Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::GetFirst();
template Scaleform::Render::MeshCacheItem * Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::GetFirst();
template Scaleform::Render::MeshBuffer * Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer>::GetLast();
template struct Emit<unsigned int (Scaleform::Render::MeshCacheItem::MeshBaseContent::*)() const, &Scaleform::Render::MeshCacheItem::MeshBaseContent::GetMeshCount>;
template Scaleform::Render::MeshCacheItem * Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::GetNext(Scaleform::Render::MeshCacheItem *);
template ID3D11Buffer *& Scaleform::Ptr<ID3D11Buffer>::GetRawRef();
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
template struct Emit<bool (Scaleform::Render::MeshCache::MeshResult::*)() const, &Scaleform::Render::MeshCache::MeshResult::Succeded>;
template void Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::IndexBuffer>::Unlock(ID3D11DeviceContext *);
template void Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::VertexBuffer>::Unlock(ID3D11DeviceContext *);
template struct Emit<void (Scaleform::Render::D3D1x::MeshBuffer::LockList::*)(ID3D11DeviceContext *), &Scaleform::Render::D3D1x::MeshBuffer::LockList::UnlockAll>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::Render::MeshCacheListSet::ListSlot(); }
void EmitCall2(void *p) { ::new (p) Scaleform::Render::D3D1x::MeshBuffer::LockList(); }
void EmitCall3(void *p) { ::new (p) Scaleform::Render::MeshCache::Stats(); }
#pragma inline_depth()
