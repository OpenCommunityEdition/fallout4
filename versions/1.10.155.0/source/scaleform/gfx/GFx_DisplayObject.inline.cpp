// The inline functions and templates of headers that the original's compiler wrote out for GFx_DisplayObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) RefCountWeakSupportImpl; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObjectBase; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObject; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeNode; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) CharacterHandle; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ScreenToWorld; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Viewport; } }

#include <new>
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_point3.h"
#include "scaleform/render/render_screentoworld.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_viewport.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::Ptr<Scaleform::Render::TreeNode> const & Scaleform::Ptr<Scaleform::Render::TreeNode>::operator=<Scaleform::Render::TreeContainer>(Scaleform::Ptr<Scaleform::Render::TreeContainer> const &);
template double const Scaleform::Alg::Abs<double>(double);
template bool Scaleform::GFx::G_IsFlagSet<8192>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<64>(unsigned long);
template Scaleform::GFx::LogBase<Scaleform::GFx::DisplayObjectBase>::LogBase();
template Scaleform::Render::Matrix3x4<float>::Matrix3x4(Scaleform::Render::Matrix3x4<float> const &, Scaleform::Render::Matrix3x4<float> const &);
template Scaleform::Render::Matrix3x4<float>::Matrix3x4(Scaleform::Render::Matrix2x4<float> const &);
template Scaleform::Render::Point3<float>::Point3(Scaleform::Render::Point3<float> const &);
template Scaleform::Ptr<Scaleform::Render::TreeContainer>::Ptr(Scaleform::Render::TreeContainer &);
template Scaleform::Render::Rect<float>::Rect(Scaleform::Render::Point<float> const &, Scaleform::Render::Size<float> const &);
template Scaleform::Render::Rect<double>::Rect();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountWeakSupportImpl, 322>::RefCountBaseStatImpl();
template Scaleform::RefCountBaseWeakSupport<Scaleform::GFx::DisplayObjectBase, 322>::RefCountBaseWeakSupport();
template Scaleform::GFx::LogBase<Scaleform::GFx::DisplayObjectBase>::~LogBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountWeakSupportImpl, 322>::~RefCountBaseStatImpl();
template Scaleform::RefCountBaseWeakSupport<Scaleform::GFx::DisplayObjectBase, 322>::~RefCountBaseWeakSupport();
template void * Scaleform::NewOverrideBase<322>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::NewOverrideBase<322>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountWeakSupportImpl, 322>::operator delete(void *);
template Scaleform::Render::Rect<double> const & Scaleform::Render::Rect<double>::operator=(Scaleform::Render::Rect<double> const &);
template bool Scaleform::Render::Point<float>::operator!=(Scaleform::Render::Point<float> const &) const;
template Scaleform::Render::FilterSet * Scaleform::Ptr<Scaleform::Render::FilterSet>::operator->() const;
template Scaleform::Render::Point<float> const & Scaleform::Render::Point<float>::operator+=(Scaleform::Render::Point<float> const &);
template Scaleform::Render::Point3<float> const & Scaleform::Render::Point3<float>::operator/=(float);
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::AppendRotation(float);
template Scaleform::Render::Point3<float> & Scaleform::Render::Point3<float>::Div(float);
template Scaleform::Render::Point3<float> & Scaleform::Render::Point3<float>::Div(float, float, float);
template Scaleform::Render::TreeContainer * Scaleform::Ptr<Scaleform::Render::TreeContainer>::GetPtr() const;
template struct Emit<const Scaleform::Render::Rect<float> & (Scaleform::GFx::MovieImpl::*)() const, &Scaleform::GFx::MovieImpl::GetVisibleFrameRectInTwips>;
template struct Emit<bool (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::HasProjectionMatrix3D>;
template struct Emit<bool (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::HasViewMatrix3D>;
template double Scaleform::Render::Rect<double>::Height() const;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::DisplayObjectBase>::IsVerboseActionErrors() const;
template struct Emit<Scaleform::Render::Point<float> (Scaleform::GFx::DisplayObjectBase::*)(const Scaleform::Render::Point<float> &) const, &Scaleform::GFx::DisplayObjectBase::LocalToGlobal>;
template Scaleform::Render::Point<float> & Scaleform::Render::Point<float>::Offset(Scaleform::Render::Point<float> const &);
template Scaleform::Render::Point<float> & Scaleform::Render::Point<float>::Offset(float, float);
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::Rotation(float);
template Scaleform::Render::Matrix3x4<float> Scaleform::Render::Matrix3x4<float>::RotationX(float);
template Scaleform::Render::Matrix3x4<float> Scaleform::Render::Matrix3x4<float>::RotationY(float);
template Scaleform::Render::Matrix3x4<float> Scaleform::Render::Matrix3x4<float>::RotationZ(float);
template Scaleform::Render::Matrix3x4<float> Scaleform::Render::Matrix3x4<float>::Scaling(float, float, float);
template void Scaleform::Render::Point3<float>::SetPoint(Scaleform::Render::Point3<float> const &);
template float & Scaleform::Render::Matrix2x4<float>::Shx();
template float & Scaleform::Render::Matrix2x4<float>::Shy();
template float & Scaleform::Render::Matrix2x4<float>::Sx();
template float & Scaleform::Render::Matrix2x4<float>::Sy();
template Scaleform::Render::Point3<float> Scaleform::Render::Matrix4x4<float>::TransformHomogeneous(Scaleform::Render::Point3<float> const &) const;
template Scaleform::Render::Matrix3x4<float> Scaleform::Render::Matrix3x4<float>::Translation(float, float, float);
template struct Emit<bool (Scaleform::GFx::DisplayObjectBase::PerspectiveDataType::*)() const, &Scaleform::GFx::DisplayObjectBase::PerspectiveDataType::UpdateViewAndPerspectiveFromData>;
template double Scaleform::Render::Rect<double>::Width() const;
template float Scaleform::Render::Matrix2x4<float>::_cos(float);
template float Scaleform::Render::Matrix2x4<float>::_sin(float);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::GFx::DisplayObjectBase::PerspectiveDataType(); }
#pragma inline_depth()
