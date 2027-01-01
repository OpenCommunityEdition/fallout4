// The inline functions and templates of headers that the original's compiler wrote out for Render_PrimitiveProcessor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCacheItem; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQPrepareBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCache; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Primitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitivePrepareBuffer; } }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_primitiveprocessor.h"
#include "scaleform/render/render_queue.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::GetAlt<Scaleform::Render::MeshCacheItem::MeshContent>(Scaleform::Render::MeshCacheItem::MeshContent const &, Scaleform::Render::MeshCacheItem **) const;
template __int64 Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::findIndexAlt<Scaleform::Render::MeshCacheItem::MeshContent>(Scaleform::Render::MeshCacheItem::MeshContent const &) const;
template __int64 Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::findIndexCore<Scaleform::Render::MeshCacheItem::MeshContent>(Scaleform::Render::MeshCacheItem::MeshContent const &, unsigned __int64) const;
template Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *>::StrideArray(Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *> const &);
template Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *>::StrideArray(Scaleform::Render::MeshBase **, unsigned __int64, unsigned __int64);
template struct Emit<bool (Scaleform::Render::MeshCache::MeshResult::*)(Scaleform::Render::MeshCache::MeshResult::ResultType), &Scaleform::Render::MeshCache::MeshResult::operator!=>;
template struct Emit<unsigned __int64 (Scaleform::Render::MeshCacheItem::HashFunctor::*)(const Scaleform::Render::MeshCacheItem::MeshBaseContent &) const, &Scaleform::Render::MeshCacheItem::HashFunctor::operator()>;
template Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor> const & Scaleform::HashSetBase<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::AllocatorLH<Scaleform::Render::MeshCacheItem *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>>::E(unsigned __int64) const;
template unsigned __int64 Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::GetCachedHash(unsigned __int64) const;
template struct Emit<Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *> (Scaleform::Render::PrimitiveBatch::*)() const, &Scaleform::Render::PrimitiveBatch::GetMeshes_InstanceAdjusted>;
template bool Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor>::IsEmpty() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *> & a0) { ::new (p) Scaleform::Render::MeshCacheItem::MeshBaseContent(a0); }
void EmitCall2(void *p, Scaleform::Render::PrimitiveBatch * a0) { ::new (p) Scaleform::Render::MeshCacheItem::MeshContent(a0); }
#pragma inline_depth()
