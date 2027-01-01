// The inline functions and templates of headers that the original's compiler wrote out for GFx_DrawingContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) DrawingContext; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ShapeMeshProvider; } }

#include <new>
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_pathdatapacker.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapedatapacked.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_treeshape.h"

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

template Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::PathDataDecoder(Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> const &);
template Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::PathDataEncoder(Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> &);
template Scaleform::Ptr<Scaleform::Render::ComplexFill>::Ptr(Scaleform::Render::ComplexFill &);
template Scaleform::Ptr<Scaleform::GFx::ImageCreator>::Ptr(Scaleform::GFx::ImageCreator *);
template Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::Ptr();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawingContext, 322>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 322>::RefCountBaseStatImpl();
template Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ShapeDataPacked(Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *, unsigned int, float);
template Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ShapeDataPackedDecoder(Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> const *, float);
template Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ShapeDataPackedEncoder(Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *, float);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>::~ArrayDH();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::~Ptr();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawingContext, 322>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 322>::~RefCountBaseStatImpl();
template Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::~ShapeDataPacked();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 322>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::ComplexFill> const & Scaleform::Ptr<Scaleform::Render::ComplexFill>::operator=(Scaleform::Render::ComplexFill *);
template Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape> const & Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::operator=(Scaleform::GFx::DrawingContext::PackedShape &);
template Scaleform::Render::FillStyleType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorLH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::StrokeStyleType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>, Scaleform::GFx::DrawingContext::PackedShape *>;
template Scaleform::GFx::DrawingContext::PackedShape * Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::operator->() const;
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::AddFillStyle(Scaleform::Render::FillStyleType const &);
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::AddStrokeStyle(Scaleform::Render::StrokeStyleType const &);
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::EndPath();
template void Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::EndPath();
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::EndShape();
template void Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::EndShape();
template unsigned __int64 Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetFillStyleCount() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStartingPos() const;
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyleCount() const;
template bool Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::IsEmpty() const;
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::LineTo(Scaleform::Render::ShapePosInfo *, float, float);
template void Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::LineTo(Scaleform::Render::ShapePosInfo *, float, float);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::StrokeStyleType const &);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(unsigned char const &);
template void Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::StrokeStyleType const &);
template void Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(unsigned char const &);
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::QuadTo(Scaleform::Render::ShapePosInfo *, float, float, float, float);
template void Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::QuadTo(Scaleform::Render::ShapePosInfo *, float, float, float, float);
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadEdge(unsigned int, int *) const;
template Scaleform::Render::PathEdgeType Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
template Scaleform::Render::ShapePathType Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
template Scaleform::Render::ShapePathType Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadRawEdge(unsigned int, unsigned char *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadSInt30(unsigned int, int *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadUInt15(unsigned int, unsigned int *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadUInt30(unsigned int, unsigned int *) const;
template void Scaleform::ListNode<Scaleform::GFx::DrawingContext>::RemoveNode();
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::StartPath(Scaleform::Render::ShapePosInfo *, Scaleform::Render::ShapePathType, unsigned int, unsigned int, unsigned int, float, float);
template void Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::StartPath(Scaleform::Render::ShapePosInfo *, Scaleform::Render::ShapePathType, unsigned int, unsigned int, unsigned int, float, float);
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::UpdateFillStyle(unsigned int, Scaleform::Render::FillStyleType const &);
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::UpdateStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType const &);
template unsigned char Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::ValueAt(unsigned __int64) const;
template unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteEndPath();
template unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteHLine(int);
template unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteLine(int, int);
template unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteSInt30(int);
template unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteUInt15(unsigned int);
template unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteUInt30(unsigned int);
template unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteVLine(int);
template struct Emit<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> * (Scaleform::GFx::DrawingContext::PackedShape::*)(), &Scaleform::GFx::DrawingContext::PackedShape::getContainerPtr>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::MemoryHeap * a0) { ::new (p) Scaleform::GFx::DrawingContext::PackedShape(a0); }
#pragma inline_depth()
