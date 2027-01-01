// The inline functions and templates of headers that the original's compiler wrote out for Render_MeshCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCacheConfig; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) VertexOutput; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCache; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCacheItem; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCacheListSet; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ComplexMesh; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveFillManager; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshStagingBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Mesh; } }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_meshcacheconfig.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_sync.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void Scaleform::HashSet<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::Add<Scaleform::Render::MeshCacheItem *>(Scaleform::Render::MeshCacheItem *const &);
template void Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::Add<Scaleform::Render::MeshCacheItem *>(void *, Scaleform::Render::MeshCacheItem *const &);
template Scaleform::Render::MeshCacheItem ** Scaleform::ConstructAlt<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem *>(void *, Scaleform::Render::MeshCacheItem *const &);
template void Scaleform::Destruct<Scaleform::Render::MeshCacheItem *>(Scaleform::Render::MeshCacheItem **);
template void Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::Remove<Scaleform::Render::MeshCacheItem *>(Scaleform::Render::MeshCacheItem *const &);
template void Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::RemoveAlt<Scaleform::Render::MeshCacheItem *>(Scaleform::Render::MeshCacheItem *const &);
template void Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::add<Scaleform::Render::MeshCacheItem *>(void *, Scaleform::Render::MeshCacheItem *const &, unsigned __int64);
template Scaleform::HashSet<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::HashSet();
template Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::HashSetBase();
template Scaleform::HashSetLH<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::HashSetLH();
template Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::HashsetCachedEntry(Scaleform::Render::MeshCacheItem *const &, __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor> const &);
template Scaleform::List<Scaleform::Render::MeshStagingNode, Scaleform::Render::MeshStagingNode>::List();
template Scaleform::HashSet<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::~HashSet();
template Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::~HashSetBase();
template Scaleform::HashSetLH<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::~HashSetLH();
template struct Emit<Scaleform::Render::MeshBase * (Scaleform::Render::MeshCacheItem::MeshBaseContent::*)(unsigned int) const, &Scaleform::Render::MeshCacheItem::MeshBaseContent::operator[]>;
template struct Emit<unsigned __int64 (Scaleform::Render::MeshCacheItem::HashFunctor::*)(Scaleform::Render::MeshCacheItem *) const, &Scaleform::Render::MeshCacheItem::HashFunctor::operator()>;
template void Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::CheckExpand(void *);
template void Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::Clear();
template void Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::Clear();
template void Scaleform::List<Scaleform::Render::MeshCacheItemUseNode, Scaleform::Render::MeshCacheItemUseNode>::Clear();
template void Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::Clear();
template Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor> & Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::E(unsigned __int64);
template void Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::Free();
template unsigned __int64 Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::GetAllocSize(unsigned __int64);
template Scaleform::Render::MeshCacheItemUseNode * Scaleform::List<Scaleform::Render::MeshCacheItemUseNode, Scaleform::Render::MeshCacheItemUseNode>::GetFirst();
template Scaleform::Render::MeshStagingNode * Scaleform::List<Scaleform::Render::MeshStagingNode, Scaleform::Render::MeshStagingNode>::GetFirst();
template Scaleform::Render::MeshStagingNode * Scaleform::List<Scaleform::Render::MeshStagingNode, Scaleform::Render::MeshStagingNode>::GetLast();
template Scaleform::Render::MeshCacheItem * Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::GetLast();
template bool Scaleform::List<Scaleform::Render::MeshStagingNode, Scaleform::Render::MeshStagingNode>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::IsEmpty() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::IsEndOfChain() const;
template struct Emit<bool (Scaleform::Render::MeshCache::MeshResult::*)() const, &Scaleform::Render::MeshCache::MeshResult::IsLargeMesh>;
template bool Scaleform::List<Scaleform::Render::MeshCacheItemUseNode, Scaleform::Render::MeshCacheItemUseNode>::IsNull(Scaleform::Render::MeshCacheItemUseNode const *) const;
template void Scaleform::Ptr<Scaleform::Render::Fence>::NullWithoutRelease();
template void Scaleform::List<Scaleform::Render::MeshCacheItemUseNode, Scaleform::Render::MeshCacheItemUseNode>::PushFront(Scaleform::Render::MeshCacheItemUseNode *);
template void Scaleform::List<Scaleform::Render::MeshStagingNode, Scaleform::Render::MeshStagingNode>::PushFront(Scaleform::Render::MeshStagingNode *);
template void Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::PushListToFront(Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem> &);
template void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::Remove(Scaleform::Render::MeshCacheItem *const &);
template void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::RemoveAt(unsigned __int64);
template void Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::SetCachedHash(unsigned __int64);
template Scaleform::Render::MeshCacheItem ** Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::allocInsertCopy(unsigned __int64, Scaleform::Render::MeshCacheItem **, unsigned __int64, unsigned __int64);
template void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::insertMemorySpot(unsigned __int64, Scaleform::Render::MeshCacheItem **, unsigned __int64);
template Scaleform::Render::MeshCacheItem ** Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::insertSpot(unsigned __int64);
template void Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::setRawCapacity(void *, unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::Render::MeshBase ** a0, unsigned int a1) { ::new (p) Scaleform::Render::MeshCacheItem::MeshBaseContent(a0, a1); }
void EmitCall2(void *p, const Scaleform::Render::MeshCache::MeshResult & a0) { ::new (p) Scaleform::Render::MeshCache::MeshResult(a0); }
void EmitCall3(void *p, Scaleform::Render::MeshCache::MeshResult::ResultType a0) { ::new (p) Scaleform::Render::MeshCache::MeshResult(a0); }
#pragma inline_depth()
