// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MaskNodeState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlurFilterImpl; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Entry; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlendState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FilterState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) OrigNodeBoundsState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProjectionMatrix3DState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Scale9State; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) UserDataState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ViewMatrix3DState; } }

#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_scale9grid.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::List();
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
template Scaleform::Ptr<Scaleform::Render::UserDataState::Data> const & Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator=(Scaleform::Render::UserDataState::Data &);
template Scaleform::Ptr<Scaleform::Render::UserDataState::Data> const & Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator=(Scaleform::Render::UserDataState::Data *);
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
template struct Emit<Scaleform::Render::StateType (Scaleform::Render::StateData::Interface::*)() const, &Scaleform::Render::StateData::Interface::GetType>;
template struct Emit<const Scaleform::Render::Matrix3x4Ref<float> * (Scaleform::Render::ViewMatrix3DState::*)() const, &Scaleform::Render::ViewMatrix3DState::GetViewMatrix3D>;
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::HExpand(float, float);
template struct Emit<bool (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::IsVisible>;
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::VExpand(float, float);
