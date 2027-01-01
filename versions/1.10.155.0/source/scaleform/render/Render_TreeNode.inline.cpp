// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntryRange; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) EntryData; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheContainer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Viewport; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeNodeArray; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlendState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) State; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MaskNodeState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlurFilterImpl; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Entry; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StateBag; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FilterState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) OrigNodeBoundsState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProjectionMatrix3DState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Scale9State; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) UserDataState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ViewMatrix3DState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeContainer; } }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_scale9grid.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_viewport.h"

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

template Scaleform::Render::TreeContainer::NodeData * Scaleform::ConstructAlt<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData>>(void *, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData> const &);
template Scaleform::Render::BlendState const * Scaleform::Render::TreeNode::GetState<Scaleform::Render::BlendState>() const;
template Scaleform::Render::FilterState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::FilterState>() const;
template Scaleform::Render::FilterState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::FilterState>() const;
template Scaleform::Render::MaskNodeState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::MaskNodeState>() const;
template Scaleform::Render::MaskNodeState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::MaskNodeState>() const;
template Scaleform::Render::OrigNodeBoundsState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::OrigNodeBoundsState>() const;
template Scaleform::Render::OrigNodeBoundsState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::OrigNodeBoundsState>() const;
template Scaleform::Render::ProjectionMatrix3DState const * Scaleform::Render::TreeNode::GetState<Scaleform::Render::ProjectionMatrix3DState>() const;
template Scaleform::Render::Scale9State const * Scaleform::Render::TreeNode::GetState<Scaleform::Render::Scale9State>() const;
template Scaleform::Render::UserDataState const * Scaleform::Render::TreeNode::GetState<Scaleform::Render::UserDataState>() const;
template Scaleform::Render::ViewMatrix3DState const * Scaleform::Render::TreeNode::GetState<Scaleform::Render::ViewMatrix3DState>() const;
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>>);
template Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::List();
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>>::NonlocalCloneArg(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::EntryData>::NonlocalCloneArg(Scaleform::Render::ContextImpl::EntryData const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData>::NonlocalCloneArg(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData> const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData>::NonlocalCloneArg(Scaleform::Render::TreeContainer::NodeData const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeNode::NodeData>::NonlocalCloneArg(Scaleform::Render::TreeNode::NodeData const &);
template Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::Ptr(Scaleform::Render::UserDataState::Data *);
template Scaleform::Ptr<Scaleform::Render::Scale9GridRect>::Ptr(Scaleform::Render::Scale9GridRect &);
template Scaleform::Ptr<Scaleform::Render::Matrix3x4Ref<float>>::Ptr(Scaleform::Render::Matrix3x4Ref<float> &);
template Scaleform::Ptr<Scaleform::Render::Matrix4x4Ref<float>>::Ptr(Scaleform::Render::Matrix4x4Ref<float> &);
template Scaleform::Ptr<Scaleform::Render::RectRef<float>>::Ptr(Scaleform::Render::RectRef<float> &);
template Scaleform::Ptr<Scaleform::Render::FilterSet>::Ptr(Scaleform::Render::FilterSet &);
template Scaleform::Ptr<Scaleform::Render::TreeNode>::Ptr(Scaleform::Render::TreeNode &);
template Scaleform::RefCountBase<Scaleform::Render::UserDataState::Data, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridRect, 71>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Matrix3x4<float>, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Matrix4x4<float>, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Rect<float>, 2>::RefCountBase();
template Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Scale9GridRect>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Matrix3x4Ref<float>>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Matrix4x4Ref<float>>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::RectRef<float>>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::UserDataState::Data, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridRect, 71>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Matrix3x4<float>, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Matrix4x4<float>, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Rect<float>, 2>::~RefCountBase();
template void * Scaleform::NewOverrideBase<71>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 71>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void Scaleform::NewOverrideBase<71>::operator delete(void *);
template void Scaleform::Render::Matrix3x4Ref<float>::operator=(Scaleform::Render::Matrix3x4<float> const &);
template void Scaleform::Render::Matrix4x4Ref<float>::operator=(Scaleform::Render::Matrix4x4<float> const &);
template Scaleform::Ptr<Scaleform::Render::UserDataState::Data> const & Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator=(Scaleform::Render::UserDataState::Data &);
template Scaleform::Ptr<Scaleform::Render::UserDataState::Data> const & Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator=(Scaleform::Render::UserDataState::Data *);
template void Scaleform::Render::RectRef<float>::operator=(Scaleform::Render::Rect<float> const &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Scale9GridRect>, Scaleform::Render::Scale9GridRect *>;
template Scaleform::Render::ContextImpl::EntryData const * Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::EntryData>::operator->() const;
template Scaleform::Render::TreeNode::NodeData const * Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeNode::NodeData>::operator->() const;
template Scaleform::Render::UserDataState::Data * Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator->() const;
template Scaleform::Render::Scale9GridRect * Scaleform::Ptr<Scaleform::Render::Scale9GridRect>::operator->() const;
template Scaleform::Render::Matrix3x4Ref<float> & Scaleform::Ptr<Scaleform::Render::Matrix3x4Ref<float>>::operator*() const;
template Scaleform::Render::Matrix4x4Ref<float> & Scaleform::Ptr<Scaleform::Render::Matrix4x4Ref<float>>::operator*() const;
template Scaleform::Render::RectRef<float> & Scaleform::Ptr<Scaleform::Render::RectRef<float>>::operator*() const;
template struct Emit<void (Scaleform::Render::TreeNodeArray::ArrayData::*)(), &Scaleform::Render::TreeNodeArray::ArrayData::AddRef>;
template struct Emit<void (Scaleform::Render::TreeNode::NodeData::*)(), &Scaleform::Render::TreeNode::NodeData::Clear3D>;
template struct Emit<Scaleform::Render::EdgeAAMode (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::GetEdgeAAMode>;
template struct Emit<const Scaleform::Render::Matrix4x4Ref<float> * (Scaleform::Render::ProjectionMatrix3DState::*)() const, &Scaleform::Render::ProjectionMatrix3DState::GetProjectionMatrix3D>;
template Scaleform::Render::UserDataState::Data * Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::GetPtr() const;
template Scaleform::Render::Scale9GridRect * Scaleform::Ptr<Scaleform::Render::Scale9GridRect>::GetPtr() const;
template Scaleform::Render::Matrix3x4Ref<float> * Scaleform::Ptr<Scaleform::Render::Matrix3x4Ref<float>>::GetPtr() const;
template Scaleform::Render::Matrix4x4Ref<float> * Scaleform::Ptr<Scaleform::Render::Matrix4x4Ref<float>>::GetPtr() const;
template Scaleform::Render::RectRef<float> * Scaleform::Ptr<Scaleform::Render::RectRef<float>>::GetPtr() const;
template struct Emit<Scaleform::Render::Rect<float> (Scaleform::Render::Scale9State::*)() const, &Scaleform::Render::Scale9State::GetRect>;
template struct Emit<Scaleform::Render::Rect<float> (Scaleform::Render::TreeNode::*)() const, &Scaleform::Render::TreeNode::GetScale9Grid>;
template struct Emit<Scaleform::Render::StateType (Scaleform::Render::StateData::Interface::*)() const, &Scaleform::Render::StateData::Interface::GetType>;
template struct Emit<const Scaleform::Render::Matrix3x4Ref<float> * (Scaleform::Render::ViewMatrix3DState::*)() const, &Scaleform::Render::ViewMatrix3DState::GetViewMatrix3D>;
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::HExpand(float, float);
template struct Emit<bool (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::HasFilter>;
template struct Emit<bool (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::HasMask>;
template struct Emit<bool (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::IsVisible>;
template struct Emit<void (Scaleform::Render::TreeNode::NodeData::*)(Scaleform::Render::EdgeAAMode), &Scaleform::Render::TreeNode::NodeData::SetEdgeAAMode>;
template struct Emit<void (Scaleform::Render::TreeNode::NodeData::*)(const Scaleform::Render::Matrix3x4<float> &), &Scaleform::Render::TreeNode::NodeData::SetMatrix3D>;
template struct Emit<void (Scaleform::Render::TreeNode::NodeData::*)(const Scaleform::Render::Matrix2x4<float> &), &Scaleform::Render::TreeNode::NodeData::SetMatrix>;
template struct Emit<void (Scaleform::Render::TreeNode::NodeData::*)(bool), &Scaleform::Render::TreeNode::NodeData::SetVisible>;
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::VExpand(float, float);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::Render::UserDataState::Data(); }
void EmitCall2(void *p, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData> a0) { ::new (p) Scaleform::Render::TreeContainer::NodeData(a0); }
#pragma inline_depth()
