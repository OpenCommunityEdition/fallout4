// The inline functions and templates of headers that the original's compiler wrote out for GFx_ShapeSwf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) ComplexFill; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ShapeBaseCharacterDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ShapeDataBase; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ImageShapeCharacterDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) SwfShapeCharacterDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceId; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GradientData; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) StreamContext; } }

#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_streamcontext.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_scale9grid.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapemeshprovider.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void Scaleform::HashSet<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>>::Add<unsigned int>(unsigned int const &);
template void Scaleform::HashSetBase<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>>::Add<unsigned int>(void *, unsigned int const &);
template Scaleform::Render::FillStyleType * Scaleform::Construct<Scaleform::Render::FillStyleType>(void *, Scaleform::Render::FillStyleType const &);
template Scaleform::Render::StrokeStyleType * Scaleform::Construct<Scaleform::Render::StrokeStyleType>(void *, Scaleform::Render::StrokeStyleType const &);
template void Scaleform::HashSetBase<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>>::add<unsigned int>(void *, unsigned int const &, unsigned __int64);
template Scaleform::Array<Scaleform::Render::FillStyleType, 259, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::Array<Scaleform::Render::StrokeStyleType, 259, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>::HashsetCachedEntry(unsigned int const &, __int64);
template Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>> const &);
template Scaleform::Ptr<Scaleform::Render::GradientData>::Ptr(Scaleform::Ptr<Scaleform::Render::GradientData> const &);
template Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::Ptr(Scaleform::GFx::ShapeDataBase &);
template Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::Ptr(Scaleform::GFx::ShapeDataBase *);
template Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::Ptr();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider> const & Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>::operator=(Scaleform::Render::ShapeMeshProvider &);
template Scaleform::Render::FillStyleType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::FillStyleType const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::StrokeStyleType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::StrokeStyleType const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::Scale9GridInfo * Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>::operator->() const;
template Scaleform::GFx::ShapeDataBase * Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::operator->() const;
template Scaleform::Render::ComplexFill & Scaleform::Ptr<Scaleform::Render::ComplexFill>::operator*() const;
template void * Scaleform::AllocatorBaseGH<259>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::HashSetBase<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>>::CheckExpand(void *);
template void Scaleform::HashSetBase<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, Scaleform::AllocatorLH<unsigned int, 2>, Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>>::Clear();
template void Scaleform::AllocatorBaseGH<259>::Free(void *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template struct Emit<Scaleform::GFx::ParseControl * (Scaleform::GFx::Stream::*)() const, &Scaleform::GFx::Stream::GetParseControl>;
template struct Emit<Scaleform::GFx::PathAllocator * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetPathAllocator>;
template struct Emit<Scaleform::GFx::PathAllocator * (Scaleform::GFx::MovieDataDef::LoadTaskData::*)(), &Scaleform::GFx::MovieDataDef::LoadTaskData::GetPathAllocator>;
template Scaleform::Render::Scale9GridInfo * Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>::GetPtr() const;
template Scaleform::Render::ShapeDataInterface * Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::GetPtr() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template struct Emit<Scaleform::GFx::TempBindData * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetTempBindData>;
template struct Emit<void (Scaleform::GFx::Stream::*)(Scaleform::Render::Color), &Scaleform::GFx::Stream::LogParseClass>;
template void Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::LogParseShape(char const *, ...) const;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::P_IsVerboseParseShape() const;
template struct Emit<short (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::ReadS16>;
template void * Scaleform::AllocatorBaseGH<259>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType, Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType, 259>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::Stream *), &Scaleform::GFx::LoadProcess::SetAltStream>;
template void Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int>>::SetCachedHash(unsigned __int64);
