// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) TransformArgs; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntry; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) EntryRef; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeRoot; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Entry; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) OrigScale9ParentState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheRoot; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheMeshBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshBase; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treeshape.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/renderer2dimpl.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::Bundle>::Ptr(Scaleform::Ptr<Scaleform::Render::Bundle> &);
template Scaleform::Render::TreeShape::NodeData * Scaleform::ConstructAlt<Scaleform::Render::TreeShape::NodeData, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData>>(void *, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData> const &);
template Scaleform::Render::OrigScale9ParentState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::OrigScale9ParentState>() const;
template Scaleform::Render::OrigScale9ParentState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::OrigScale9ParentState>() const;
template Scaleform::Render::Scale9State const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::Scale9State>() const;
template Scaleform::Render::Scale9State const * Scaleform::Render::StateBag::GetState<Scaleform::Render::Scale9State>() const;
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData, Scaleform::Render::TreeNode::NodeData>>);
template Scaleform::Render::Matrix3x4<float>::Matrix3x4(Scaleform::Render::Matrix3x4<float>::NoInitType);
template Scaleform::Render::Matrix4x4<float>::Matrix4x4(Scaleform::Render::Matrix4x4<float>::NoInitType);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData, Scaleform::Render::TreeNode::NodeData>>::NonlocalCloneArg(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData>::NonlocalCloneArg(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData> const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData>::NonlocalCloneArg(Scaleform::Render::TreeShape::NodeData const &);
template Scaleform::Ptr<Scaleform::Render::Scale9GridData>::Ptr(Scaleform::Render::Scale9GridData &);
template Scaleform::Ptr<Scaleform::Render::MeshBase>::Ptr();
template Scaleform::Ptr<Scaleform::Render::MeshKey>::Ptr();
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::Ptr(Scaleform::Render::PrimitiveFill &);
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2>::RefCountBase(Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2> const &);
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2>::RefCountBase();
template Scaleform::Ptr<Scaleform::Render::Scale9GridData>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Bundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::MeshBase>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::MeshKey>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2>::~RefCountBase();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 68>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template Scaleform::Ptr<Scaleform::Render::Scale9GridData> const & Scaleform::Ptr<Scaleform::Render::Scale9GridData>::operator=(Scaleform::Render::Scale9GridData *);
template Scaleform::Ptr<Scaleform::Render::MeshBase> const & Scaleform::Ptr<Scaleform::Render::MeshBase>::operator=(Scaleform::Render::MeshBase &);
template Scaleform::Ptr<Scaleform::Render::MeshKey> const & Scaleform::Ptr<Scaleform::Render::MeshKey>::operator=(Scaleform::Render::MeshKey &);
template Scaleform::Ptr<Scaleform::Render::MeshKey> const & Scaleform::Ptr<Scaleform::Render::MeshKey>::operator=(Scaleform::Render::MeshKey *);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Bundle>, Scaleform::Render::Bundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MeshBase>, Scaleform::Render::MeshBase *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MeshKey>, Scaleform::Render::MeshKey *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MeshKeyManager>, Scaleform::Render::MeshKeyManager *>;
template Scaleform::Render::TreeShape::NodeData const * Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData>::operator->() const;
template Scaleform::Render::Bundle * Scaleform::Ptr<Scaleform::Render::Bundle>::operator->() const;
template Scaleform::Render::MeshBase * Scaleform::Ptr<Scaleform::Render::MeshBase>::operator->() const;
template Scaleform::Render::MeshKey * Scaleform::Ptr<Scaleform::Render::MeshKey>::operator->() const;
template void Scaleform::Ptr<Scaleform::Render::Bundle>::Clear();
template void Scaleform::Ptr<Scaleform::Render::MeshKey>::Clear();
template struct Emit<const Scaleform::Render::RectRef<float> * (Scaleform::Render::OrigNodeBoundsState::*)() const, &Scaleform::Render::OrigNodeBoundsState::GetBounds>;
template float Scaleform::Render::Matrix2x4<float>::GetDeterminant() const;
template Scaleform::Render::TreeCacheNode * Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::GetFirst();
template struct Emit<const Scaleform::Render::Matrix3x4<float> & (Scaleform::Render::TransformArgs::*)() const, &Scaleform::Render::TransformArgs::GetMat3DDirect>;
template Scaleform::Render::Bundle * Scaleform::Ptr<Scaleform::Render::Bundle>::GetPtr() const;
template Scaleform::Render::MeshBase * Scaleform::Ptr<Scaleform::Render::MeshBase>::GetPtr() const;
template Scaleform::Render::PrimitiveFill * Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::GetPtr() const;
template bool Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::IsNull(Scaleform::Render::TreeCacheNode const *) const;
template void Scaleform::ListNode<Scaleform::Render::TreeCacheNode>::RemoveNode();
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::Scaling(float);
