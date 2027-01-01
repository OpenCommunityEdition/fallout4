// The inline functions and templates of headers that the original's compiler wrote out for GFx_MorphCharacter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ConstShapeWithStyles; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MorphCharacterDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Stream; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ShapeDataBase; } }

#include "scaleform/gfx/gfx_morphcharacter.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_shapedatadefs.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::Array<Scaleform::Render::FillStyleType, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::Array<Scaleform::Render::StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>::Ptr();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles> const & Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>::operator=(Scaleform::GFx::ConstShapeWithStyles &);
template Scaleform::Render::StrokeStyleType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::Render::FillStyleType * Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::GetDataPtr();
template Scaleform::Render::StrokeStyleType * Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::GetDataPtr();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::FillStyleType const &);
template void Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::FillStyleType const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);

#ifndef SF_BUILD_SHIPPING
template struct Emit<unsigned int (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::ReadVariableCount>;
#endif
