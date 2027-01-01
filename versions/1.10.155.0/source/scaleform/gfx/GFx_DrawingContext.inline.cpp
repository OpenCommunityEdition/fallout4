// The inline functions and templates of headers that the original's compiler wrote out for GFx_DrawingContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) ShapeMeshProvider; } }

#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_treenode.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::Render::ComplexFill>::Ptr(Scaleform::Render::ComplexFill &);
template Scaleform::Ptr<Scaleform::GFx::ImageCreator>::Ptr(Scaleform::GFx::ImageCreator *);
template Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::Ptr();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawingContext, 322>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 322>::RefCountBaseStatImpl();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::~Ptr();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawingContext, 322>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 322>::~RefCountBaseStatImpl();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 322>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::ComplexFill> const & Scaleform::Ptr<Scaleform::Render::ComplexFill>::operator=(Scaleform::Render::ComplexFill *);
template Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape> const & Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::operator=(Scaleform::GFx::DrawingContext::PackedShape &);
template Scaleform::Render::FillStyleType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorLH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::StrokeStyleType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::DrawingContext::PackedShape * Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::operator->() const;
template unsigned __int64 Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::StrokeStyleType const &);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(unsigned char const &);
template void Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::StrokeStyleType const &);
template void Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(unsigned char const &);
template void Scaleform::ListNode<Scaleform::GFx::DrawingContext>::RemoveNode();
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template unsigned char Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::ValueAt(unsigned __int64) const;
template struct Emit<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> * (Scaleform::GFx::DrawingContext::PackedShape::*)(), &Scaleform::GFx::DrawingContext::PackedShape::getContainerPtr>;
