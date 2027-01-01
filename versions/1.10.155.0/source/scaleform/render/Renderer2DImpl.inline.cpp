// The inline functions and templates of headers that the original's compiler wrote out for Renderer2DImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) GlyphCacheParams; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) HALNotify; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveFillManager; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) RenderNotify; } } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ToleranceParams; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheRoot; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshKeyManager; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TessBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) HAL; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntryRange; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) VertexPath; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Viewport; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_glyphcache.h"
#include "scaleform/render/render_glyphcacheconfig.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_tessdefs.h"
#include "scaleform/render/render_toleranceparams.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_viewport.h"
#include "scaleform/render/renderer2dimpl.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::DepthUpdateArrayPOD(Scaleform::MemoryHeap *, Scaleform::Render::TreeCacheNode *);
template Scaleform::HashSet<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::HashSet();
template Scaleform::HashSet<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::HashSet();
template Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::HashSetBase();
template Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::HashSetBase();
template Scaleform::HashSetLH<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::HashSetLH();
template Scaleform::HashSetLH<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::HashSetLH();
template Scaleform::List<Scaleform::Render::ContextImpl::RenderNotify::ContextNode, Scaleform::Render::ContextImpl::RenderNotify::ContextNode>::List();
template Scaleform::List<Scaleform::Render::ComplexMesh::UpdateNode, Scaleform::Render::ComplexMesh::UpdateNode>::List();
template Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet>::List();
template Scaleform::Render::Point<int>::Point(int, int);
template Scaleform::Ptr<Scaleform::Render::GlyphCache>::Ptr();
template Scaleform::Ptr<Scaleform::Render::HAL>::Ptr(Scaleform::Render::HAL *);
template Scaleform::Ptr<Scaleform::Render::MeshKeyManager>::Ptr();
template Scaleform::RefCountBase<Scaleform::Render::MeshKeyManager, 65>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::PrimitiveFillManager, 71>::RefCountBase();
template Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::~DepthUpdateArrayPOD();
template Scaleform::HashSet<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::~HashSet();
template Scaleform::HashSet<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::~HashSet();
template Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::~HashSetBase();
template Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::~HashSetBase();
template Scaleform::HashSetLH<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::~HashSetLH();
template Scaleform::HashSetLH<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::~HashSetLH();
template Scaleform::Ptr<Scaleform::Render::GlyphCache>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::MeshKeyManager>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::MeshKeyManager, 65>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::PrimitiveFillManager, 71>::~RefCountBase();
template Scaleform::Ptr<Scaleform::Render::GlyphCache> const & Scaleform::Ptr<Scaleform::Render::GlyphCache>::operator=(Scaleform::Render::GlyphCache &);
template Scaleform::Ptr<Scaleform::Render::MeshKeyManager> const & Scaleform::Ptr<Scaleform::Render::MeshKeyManager>::operator=(Scaleform::Render::MeshKeyManager &);
template Scaleform::Render::GlyphCache * Scaleform::Ptr<Scaleform::Render::GlyphCache>::operator->() const;
template Scaleform::Render::MeshKeyManager * Scaleform::Ptr<Scaleform::Render::MeshKeyManager>::operator->() const;
template Scaleform::Render::VertexBasic const & Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::Back() const;
template void Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::Clear();
template void Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::Clear();
template void Scaleform::Render::Rect<int>::Clear();
template Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor> & Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::E(unsigned __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor> & Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::E(unsigned __int64);
template void Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::Free();
template void Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::Free();
template Scaleform::Render::ComplexMesh::UpdateNode * Scaleform::List<Scaleform::Render::ComplexMesh::UpdateNode, Scaleform::Render::ComplexMesh::UpdateNode>::GetFirst();
template struct Emit<Scaleform::Render::ComplexMesh * (Scaleform::Render::ComplexMesh::UpdateNode::*)(), &Scaleform::Render::ComplexMesh::UpdateNode::GetMesh>;
template struct Emit<bool (Scaleform::Render::TreeRoot::NodeData::*)() const, &Scaleform::Render::TreeRoot::NodeData::HasViewport>;
template bool Scaleform::Render::Rect<int>::IntersectRect(Scaleform::Render::Rect<int> *, Scaleform::Render::Rect<int> const &) const;
template bool Scaleform::Render::Rect<int>::Intersects(Scaleform::Render::Rect<int> const &) const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::IsEmpty() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::ComplexMesh::UpdateNode, Scaleform::Render::ComplexMesh::UpdateNode>::IsNull(Scaleform::Render::ComplexMesh::UpdateNode const *) const;
template void Scaleform::List<Scaleform::Render::ComplexMesh::UpdateNode, Scaleform::Render::ComplexMesh::UpdateNode>::PushBack(Scaleform::Render::ComplexMesh::UpdateNode *);
template void Scaleform::List<Scaleform::Render::HALNotify, Scaleform::Render::HALNotify>::PushBack(Scaleform::Render::HALNotify *);
template void Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::PushBack(Scaleform::Render::TreeCacheNode *);
template void Scaleform::ListNode<Scaleform::Render::HALNotify>::RemoveNode();
template void Scaleform::Render::Point<int>::SetPoint(int, int);
template void Scaleform::Render::Rect<int>::SetRect(Scaleform::Render::Point<int> const &, Scaleform::Render::Size<int> const &);
template void Scaleform::Render::Rect<int>::SetRect(int, int, Scaleform::Render::Size<int> const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::Render::ContextImpl::RenderNotify * a0) { ::new (p) Scaleform::Render::ContextImpl::RenderNotify::ServiceCommand(a0); }
void EmitCall2(Scaleform::Render::ContextImpl::RenderNotify::ServiceCommand *p) { p->Scaleform::Render::ContextImpl::RenderNotify::ServiceCommand::Execute(); }
#pragma inline_depth()
