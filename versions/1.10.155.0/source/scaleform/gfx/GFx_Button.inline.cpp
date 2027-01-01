// The inline functions and templates of headers that the original's compiler wrote out for GFx_Button.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Button; } }

#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::Ptr<Scaleform::Render::TreeContainer>::Ptr(Scaleform::Ptr<Scaleform::Render::TreeContainer> &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Button::CharToRec, Scaleform::AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::Button::CharToRec, Scaleform::AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::Button::CharToRec, Scaleform::AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::Button::CharToRec, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Button::CharToRec, Scaleform::AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::Button::CharToRec, Scaleform::AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::Button::CharToRec, Scaleform::AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::Button::CharToRec, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::Button::CharToRec, Scaleform::AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template struct Emit<Scaleform::Render::Rect<float> (Scaleform::GFx::ButtonDef::*)() const, &Scaleform::GFx::ButtonDef::GetScale9Grid>;
