// The inline functions and templates of headers that the original's compiler wrote out for Render_Primitive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) GradientKey; } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) HMatrix; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshBase; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) MeshStagingNode; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) PrimitiveFillData; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImageFillMode; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) VertexElement; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) VertexFormat; } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) DataHeader; } } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { struct __declspec(dllexport) EntryHandle; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveBatch; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) MeshCacheItemUseNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveFill; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueProcessor; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ComplexMesh; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GradientImage; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GradientData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProjectionMatrix3DPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ViewMatrix3DPrimitive; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQEmitBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Mesh; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) CacheablePrimitive; } }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_vertex.h"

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

template void Scaleform::HashSet<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::Add<Scaleform::Render::GradientImage *>(Scaleform::Render::GradientImage *const &);
template void Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::Add<Scaleform::Render::GradientImage *>(void *, Scaleform::Render::GradientImage *const &);
template void Scaleform::DestructArray<Scaleform::Render::MeshCacheItem *>(Scaleform::Render::MeshCacheItem **, unsigned __int64);
template bool Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::GetAlt<Scaleform::Render::GradientKey>(Scaleform::Render::GradientKey const &, Scaleform::Render::GradientImage **) const;
template void Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::Remove<Scaleform::Render::GradientImage *>(Scaleform::Render::GradientImage *const &);
template void Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::Remove<Scaleform::Render::PrimitiveFill *>(Scaleform::Render::PrimitiveFill *const &);
template void Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::RemoveAlt<Scaleform::Render::GradientImage *>(Scaleform::Render::GradientImage *const &);
template void Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::add<Scaleform::Render::GradientImage *>(void *, Scaleform::Render::GradientImage *const &, unsigned __int64);
template void Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::add<Scaleform::Render::PrimitiveFill *>(void *, Scaleform::Render::PrimitiveFill *const &, unsigned __int64);
template __int64 Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::findIndexAlt<Scaleform::Render::GradientKey>(Scaleform::Render::GradientKey const &) const;
template __int64 Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::findIndexCore<Scaleform::Render::GradientKey>(Scaleform::Render::GradientKey const &, unsigned __int64) const;
template __int64 Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::findIndexCore<Scaleform::Render::PrimitiveFillData>(Scaleform::Render::PrimitiveFillData const &, unsigned __int64) const;
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::ComplexMesh::FillRecord, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::Primitive::MeshEntry, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::Matrix2x4<float>, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::Render::Image>, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::ArrayReserveLH_Mov();
template Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::HashsetCachedEntry(Scaleform::Render::GradientImage *const &, __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor> const &);
template Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::HashsetCachedEntry(Scaleform::Render::PrimitiveFill *const &, __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor> const &);
template Scaleform::List<Scaleform::Render::PrimitiveBatch, Scaleform::Render::PrimitiveBatch>::List();
template Scaleform::Ptr<Scaleform::Render::Scale9GridData>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Mesh>::Ptr(Scaleform::Ptr<Scaleform::Render::Mesh> const &);
template Scaleform::Ptr<Scaleform::Render::Mesh>::Ptr(Scaleform::Render::Mesh *);
template Scaleform::Ptr<Scaleform::Render::Mesh>::Ptr();
template Scaleform::Ptr<Scaleform::Render::MeshProvider>::Ptr(Scaleform::Render::MeshProvider *);
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::Ptr(Scaleform::Ptr<Scaleform::Render::PrimitiveFill> const &);
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::Ptr(Scaleform::Render::PrimitiveFill *);
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::Ptr();
template Scaleform::RefCountBase<Scaleform::Render::CacheablePrimitive, 67>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::MeshBase, 68>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Primitive, 67>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 67>::RefCountBaseStatImpl();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 68>::RefCountBaseStatImpl();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::ComplexMesh::FillRecord, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::Matrix2x4<float>, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::Render::Image>, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::~ArrayReserveLH_Mov();
template Scaleform::Ptr<Scaleform::Render::Mesh>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::MeshProvider>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::CacheablePrimitive, 67>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::MeshBase, 68>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::Primitive, 67>::~RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::PrimitiveFill, 71>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 67>::~RefCountBaseStatImpl();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 68>::~RefCountBaseStatImpl();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 71>::~RefCountBaseStatImpl();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 67>::operator delete(void *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 68>::operator delete(void *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 71>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::Mesh> const & Scaleform::Ptr<Scaleform::Render::Mesh>::operator=(Scaleform::Render::Mesh *);
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill> const & Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::operator=(Scaleform::Render::PrimitiveFill &);
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill> const & Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::operator=(Scaleform::Ptr<Scaleform::Render::PrimitiveFill> const &);
template bool Scaleform::Ptr<Scaleform::Render::Mesh>::operator==(Scaleform::Render::Mesh *) const;
template bool Scaleform::Ptr<Scaleform::Render::Texture>::operator==(Scaleform::Ptr<Scaleform::Render::Texture> const &) const;
template bool Scaleform::Ptr<Scaleform::Render::Mesh>::operator!=(Scaleform::Render::Mesh *) const;
template Scaleform::Render::ComplexMesh::FillRecord & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::Matrix2x4<float> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::MatrixPoolImpl::HMatrix & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::UserDataState::Data>, Scaleform::Render::UserDataState::Data *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Mesh>, Scaleform::Render::Mesh *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MeshProvider>, Scaleform::Render::MeshProvider *>;
template Scaleform::Render::MeshProvider * Scaleform::Ptr<Scaleform::Render::MeshProvider>::operator->() const;
template struct Emit<unsigned __int64 (Scaleform::Render::GradientImage::PtrHashFunctor::*)(const Scaleform::Render::GradientKey &) const, &Scaleform::Render::GradientImage::PtrHashFunctor::operator()>;
template struct Emit<unsigned __int64 (Scaleform::Render::GradientImage::PtrHashFunctor::*)(const Scaleform::Render::GradientImage *) const, &Scaleform::Render::GradientImage::PtrHashFunctor::operator()>;
template void Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::CheckExpand(void *);
template void Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::CheckExpand(void *);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::Clear();
template void Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::Construct(void *, Scaleform::Render::ComplexMesh::FillRecord const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::Construct(void *, Scaleform::Render::Primitive::MeshEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix2x4<float>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix2x4<float>>::Construct(void *, Scaleform::Render::Matrix2x4<float> const &);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Image>>::Construct(void *, Scaleform::Ptr<Scaleform::Render::Image> const &);
template void Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::Construct(void *, Scaleform::Render::MatrixPoolImpl::HMatrix const &);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix2x4<float>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::CopyArrayBackward(Scaleform::Render::Primitive::MeshEntry *, Scaleform::Render::Primitive::MeshEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::CopyArrayBackward(Scaleform::Render::MatrixPoolImpl::HMatrix *, Scaleform::Render::MatrixPoolImpl::HMatrix const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::CopyArrayForward(Scaleform::Render::Primitive::MeshEntry *, Scaleform::Render::Primitive::MeshEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::CopyArrayForward(Scaleform::Render::MatrixPoolImpl::HMatrix *, Scaleform::Render::MatrixPoolImpl::HMatrix const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::Destruct(Scaleform::Render::ComplexMesh::FillRecord *);
template void Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::Destruct(Scaleform::Render::Primitive::MeshEntry *);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix2x4<float>>::Destruct(Scaleform::Render::Matrix2x4<float> *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Image>>::Destruct(Scaleform::Ptr<Scaleform::Render::Image> *);
template void Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::Destruct(Scaleform::Render::MatrixPoolImpl::HMatrix *);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::DestructArray(Scaleform::Render::ComplexMesh::FillRecord *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::DestructArray(Scaleform::Render::Primitive::MeshEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix2x4<float>>::DestructArray(Scaleform::Render::Matrix2x4<float> *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Image>>::DestructArray(Scaleform::Ptr<Scaleform::Render::Image> *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::DestructArray(Scaleform::Render::MatrixPoolImpl::HMatrix *, unsigned __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor> const & Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::E(unsigned __int64) const;
template Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor> const & Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::E(unsigned __int64) const;
template Scaleform::Render::MeshCacheItem ** Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::GetBuffer();
template Scaleform::Render::MeshCacheItem *const * Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::GetBuffer() const;
template unsigned __int64 Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::GetCachedHash(unsigned __int64) const;
template unsigned __int64 Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::GetCachedHash(unsigned __int64) const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::Render::PrimitiveBatch * Scaleform::List<Scaleform::Render::PrimitiveBatch, Scaleform::Render::PrimitiveBatch>::GetLast();
template Scaleform::Render::Texture * Scaleform::Ptr<Scaleform::Render::Texture>::GetPtr() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Render::Primitive::MeshEntry const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Render::MatrixPoolImpl::HMatrix const &);
template void Scaleform::ListNode<Scaleform::Render::PrimitiveBatch>::InsertNodeBefore(Scaleform::Render::PrimitiveBatch *);
template bool Scaleform::List<Scaleform::Render::PrimitiveBatch, Scaleform::Render::PrimitiveBatch>::IsEmpty() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::IsEndOfChain() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::IsEndOfChain() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::Matrix2x4<float>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Image>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::IsMovable();
template bool Scaleform::List<Scaleform::Render::PrimitiveBatch, Scaleform::Render::PrimitiveBatch>::IsNull(Scaleform::Render::PrimitiveBatch const *) const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Ptr<Scaleform::Render::Image> const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Ptr<Scaleform::Render::Image> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveMultipleAt(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveMultipleAt(unsigned __int64, unsigned __int64);
template void Scaleform::ListNode<Scaleform::Render::MeshCacheItemUseNode>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::MeshStagingNode>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::ComplexMesh::UpdateNode>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::PrimitiveBatch>::RemoveNode();
template void Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>::SetCachedHash(unsigned __int64);
template void Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>::SetCachedHash(unsigned __int64);
template void Scaleform::Render::Matrix2x4<float>::SetZero();
template void Scaleform::HashSetBase<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::GradientImage *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor>>::setRawCapacity(void *, unsigned __int64);
template void Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Render::PrimitiveFill *, 2>, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor>>::setRawCapacity(void *, unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::Render::ComplexMesh::UpdateNode(); }
void EmitCall2(Scaleform::Render::RenderQueueItem::Interface *p) { p->Scaleform::Render::RenderQueueItem::Interface::~Interface(); }
void EmitCall3(Scaleform::Render::RenderQueueItem::Interface *p, Scaleform::Render::RenderQueueItem & a0, Scaleform::Render::RenderQueueProcessor & a1) { p->Scaleform::Render::RenderQueueItem::Interface::EmitToHAL(a0, a1); }
void EmitCall4(Scaleform::Render::RenderQueueItem::Interface *p, Scaleform::Render::RenderQueueItem & a0, Scaleform::Render::RenderQueueProcessor & a1, bool a2) { p->Scaleform::Render::RenderQueueItem::Interface::Prepare(a0, a1, a2); }
#pragma inline_depth()
