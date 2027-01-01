// The inline functions and templates of headers that the original's compiler wrote out for Render_ShapeMeshProvider.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) BitSet; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshKeySetHandle; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ShapePosInfo; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshProvider; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshProvider_KeySupport; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TransformerBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshProvider_RCImpl; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) MeshGenerator; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ShapeDataInterface; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ShapeMeshProvider; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) Scale9GridTess; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) LinearHeap; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) VertexPath; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StrokeSorter; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImageFillMode; } }
namespace Scaleform { class __declspec(dllexport) Log; }
namespace Scaleform { namespace Render { class __declspec(dllexport) StrokerAA; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Stroker; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GradientData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Hairliner; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_boundbox.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_hairliner.h"
#include "scaleform/render/render_hittest.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_pathdatapacker.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_scale9grid.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapedatafloat.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_strokeraa.h"
#include "scaleform/render/render_tessdefs.h"
#include "scaleform/render/render_tessellator.h"
#include "scaleform/render/render_tessgen.h"
#include "scaleform/render/renderer2dimpl.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::Ptr(Scaleform::Ptr<Scaleform::Render::ShapeDataInterface> &);
template float Scaleform::Alg::Lerp<float>(float, float, float);
template void Scaleform::Alg::Swap<float>(float &, float &);
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::ArrayLH_POD<unsigned int, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::ArrayLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::ArrayStaticBuffPOD<unsigned int, 16, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill, 16, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::AtomicPtr<Scaleform::Render::MeshKeyManager>::AtomicPtr();
template Scaleform::AtomicValueBase<Scaleform::Render::MeshKeyManager *>::AtomicValueBase();
template Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::PathDataDecoder(Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> const &);
template Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::PathDataEncoder(Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> &);
template Scaleform::Ptr<Scaleform::Render::DashArray>::Ptr(Scaleform::Ptr<Scaleform::Render::DashArray> const &);
template Scaleform::Ptr<Scaleform::Render::DashArray>::Ptr();
template Scaleform::Ptr<Scaleform::Render::MorphShapeData>::Ptr(Scaleform::Render::MorphShapeData *);
template Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>::Ptr();
template Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::Ptr(Scaleform::Ptr<Scaleform::Render::ShapeDataInterface> const &);
template Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::Ptr(Scaleform::Render::ShapeDataInterface *);
template Scaleform::RefCountBase<Scaleform::Render::MorphShapeData, 71>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::MeshProvider_RCImpl, 2>::RefCountBase();
template Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ShapeDataFloatTempl(Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *, unsigned int);
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH_POD<unsigned int, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH_POD();
template Scaleform::ArrayLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH_POD();
template Scaleform::ArrayStaticBuffPOD<unsigned short, 72, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<unsigned int, 16, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill, 16, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::Ptr<Scaleform::Render::MorphShapeData>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::MorphShapeData, 71>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::MeshProvider_RCImpl, 2>::~RefCountBase();
template Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::~ShapeDataFloatTempl();
template Scaleform::Ptr<Scaleform::Render::MorphShapeData> const & Scaleform::Ptr<Scaleform::Render::MorphShapeData>::operator=(Scaleform::Render::MorphShapeData &);
template Scaleform::Ptr<Scaleform::Render::Scale9GridInfo> const & Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>::operator=(Scaleform::Render::Scale9GridInfo &);
template Scaleform::Ptr<Scaleform::Render::ShapeDataInterface> const & Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::operator=(Scaleform::Render::ShapeDataInterface *);
template unsigned int const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::ShapeMeshProvider::DrawLayerType & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::ShapeMeshProvider::DrawLayerType const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::StrokeSorter::PathType const & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::VertexBasic const & Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::StrokeSorter::VertexType const & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::operator[](unsigned __int64) const;
template unsigned short & Scaleform::ArrayStaticBuffPOD<unsigned short, 72, 2>::operator[](unsigned __int64);
template unsigned int & Scaleform::ArrayStaticBuffPOD<unsigned int, 16, 2>::operator[](unsigned __int64);
template Scaleform::Render::VertexOutput::Fill & Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill, 16, 2>::operator[](unsigned __int64);
template Scaleform::Render::ShapeMeshProvider::TmpPathInfoType & Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2>::operator[](unsigned __int64);
template Scaleform::Render::ShapeMeshProvider::TmpPathInfoType const & Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MorphShapeData>, Scaleform::Render::MorphShapeData *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Scale9GridData>, Scaleform::Render::Scale9GridData *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>, Scaleform::Render::Scale9GridInfo *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::GradientData>, Scaleform::Render::GradientData *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>, Scaleform::Render::ShapeDataInterface *>;
template Scaleform::Render::MorphShapeData * Scaleform::Ptr<Scaleform::Render::MorphShapeData>::operator->() const;
template Scaleform::Render::GradientData * Scaleform::Ptr<Scaleform::Render::GradientData>::operator->() const;
template Scaleform::Render::ShapeDataInterface * Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::operator->() const;
template Scaleform::Render::GradientData & Scaleform::Ptr<Scaleform::Render::GradientData>::operator*() const;
template Scaleform::Render::ShapeDataInterface & Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::operator*() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorLH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayStaticBuffPOD<unsigned short, 72, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<unsigned int, 16, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill, 16, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2>::Clear();
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::FillStyleType>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::Construct(void *, Scaleform::Render::StrokeStyleType const &);
template void Scaleform::ConstructorPOD<Scaleform::Render::ShapeMeshProvider::DrawLayerType>::Construct(void *, Scaleform::Render::ShapeMeshProvider::DrawLayerType const &);
template void Scaleform::ConstructorMov<Scaleform::Render::FillStyleType>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<unsigned int>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::Render::ShapeMeshProvider::DrawLayerType>::ConstructArray(void *, unsigned __int64);
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::CubicTo(float, float, float, float, float, float);
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2>::CutAt(unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::Destruct(Scaleform::Render::StrokeStyleType *);
template void Scaleform::ConstructorPOD<Scaleform::Render::ShapeMeshProvider::DrawLayerType>::Destruct(Scaleform::Render::ShapeMeshProvider::DrawLayerType *);
template void Scaleform::ConstructorPOD<Scaleform::Render::ShapeMeshProvider::DrawLayerType>::DestructArray(Scaleform::Render::ShapeMeshProvider::DrawLayerType *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
template unsigned int Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetFillStyleCount() const;
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::GetInverse() const;
template Scaleform::Render::ComplexFill * Scaleform::Ptr<Scaleform::Render::ComplexFill>::GetPtr() const;
template Scaleform::Render::DashArray * Scaleform::Ptr<Scaleform::Render::DashArray>::GetPtr() const;
template Scaleform::Render::MorphShapeData * Scaleform::Ptr<Scaleform::Render::MorphShapeData>::GetPtr() const;
template Scaleform::Render::GradientData * Scaleform::Ptr<Scaleform::Render::GradientData>::GetPtr() const;
template Scaleform::Render::Image * Scaleform::Ptr<Scaleform::Render::Image>::GetPtr() const;
template float Scaleform::Render::Matrix2x4<float>::GetScale() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<unsigned short, 72, 2>::GetSize() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill, 16, 2>::GetSize() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType, 32, 2>::GetSize() const;
template unsigned int Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStartingPos() const;
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
template unsigned int Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyleCount() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::Render::ShapeMeshProvider::DrawLayerType>::IsMovable();
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::LineTo(float, float);
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::MoveTo(float, float);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(unsigned char const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(unsigned int const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::ShapeMeshProvider::DrawLayerType const &);
template void Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(unsigned char const &);
template void Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(unsigned int const &);
template void Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::ShapeMeshProvider::DrawLayerType const &);
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::QuadTo(float, float, float, float);
template char Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadChar(unsigned int) const;
template Scaleform::Render::PathEdgeType Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
template float Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadFloat(unsigned int) const;
template Scaleform::Render::ShapePathType Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadUInt30(unsigned int, unsigned int *) const;
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::FillStyleType, Scaleform::AllocatorLH<Scaleform::Render::FillStyleType, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType, Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::Render::Matrix2x4<float>::SetLerp(Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix2x4<float> const &, float);
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::SetParlToParl(float const *, float const *);
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::SetRectToParl(float, float, float, float, float const *);
template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::StartPath(unsigned int, unsigned int, unsigned int);
template void Scaleform::Render::Matrix2x4<float>::Transform(float *, float *) const;
template unsigned char Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::ValueAt(unsigned __int64) const;
template void Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteChar(char);
template void Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::WriteFloat(float);
template float Scaleform::Render::Matrix2x4<float>::_abs(float);
