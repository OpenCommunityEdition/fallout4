// The inline functions and templates of headers that the original's compiler wrote out for Render_PrimitiveBundle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) BlendPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Bundle; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FilterPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MaskPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProjectionMatrix3DPrimitive; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) SortKeyInterface; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) SortKeyInterface_RefCountImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) UserDataPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ViewMatrix3DPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RQCacheInterface; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Primitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueProcessor; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQPrepareBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntry; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_primitivebundle.h"
#include "scaleform/render/render_queue.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::BundleEntry *, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Ptr<Scaleform::Render::BlendModeBundle>::Ptr(Scaleform::Render::BlendModeBundle &);
template Scaleform::Ptr<Scaleform::Render::ComplexMesh>::Ptr(Scaleform::Ptr<Scaleform::Render::ComplexMesh> const &);
template Scaleform::Ptr<Scaleform::Render::ComplexMesh>::Ptr(Scaleform::Render::ComplexMesh *);
template Scaleform::Ptr<Scaleform::Render::ComplexMesh>::Ptr();
template Scaleform::Ptr<Scaleform::Render::ComplexPrimitiveBundle>::Ptr(Scaleform::Render::ComplexPrimitiveBundle &);
template Scaleform::Ptr<Scaleform::Render::DrawableBundle>::Ptr(Scaleform::Render::DrawableBundle &);
template Scaleform::Ptr<Scaleform::Render::FilterBundle>::Ptr(Scaleform::Render::FilterBundle &);
template Scaleform::Ptr<Scaleform::Render::FilterSet>::Ptr(Scaleform::Render::FilterSet *);
template Scaleform::Ptr<Scaleform::Render::MaskBundle>::Ptr(Scaleform::Render::MaskBundle &);
template Scaleform::Ptr<Scaleform::Render::ProjectionMatrix3DBundle>::Ptr(Scaleform::Render::ProjectionMatrix3DBundle &);
template Scaleform::Ptr<Scaleform::Render::UserDataBundle>::Ptr(Scaleform::Render::UserDataBundle &);
template Scaleform::Ptr<Scaleform::Render::ViewMatrix3DBundle>::Ptr(Scaleform::Render::ViewMatrix3DBundle &);
template Scaleform::RefCountBase<Scaleform::Render::MaskPrimitive, 67>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ProjectionMatrix3DPrimitive, 67>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::UserDataPrimitive, 67>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ViewMatrix3DPrimitive, 67>::RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::Bundle, 67>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 67>::RefCountBaseStatImpl();
template Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix>::StrideArray(Scaleform::Render::MatrixPoolImpl::HMatrix *, unsigned __int64, unsigned __int64);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::BundleEntry *, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Ptr<Scaleform::Render::BlendModeBundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::ComplexMesh>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::ComplexPrimitiveBundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::DrawableBundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::FilterBundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::MaskBundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::ProjectionMatrix3DBundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::UserDataBundle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::ViewMatrix3DBundle>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::MaskPrimitive, 67>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ProjectionMatrix3DPrimitive, 67>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::UserDataPrimitive, 67>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ViewMatrix3DPrimitive, 67>::~RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::Bundle, 67>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 67>::~RefCountBaseStatImpl();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 67>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 67>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::Bundle> const & Scaleform::Ptr<Scaleform::Render::Bundle>::operator=(Scaleform::Render::Bundle *);
template Scaleform::Ptr<Scaleform::Render::ComplexMesh> const & Scaleform::Ptr<Scaleform::Render::ComplexMesh>::operator=(Scaleform::Render::ComplexMesh *);
template bool Scaleform::Ptr<Scaleform::Render::ComplexMesh>::operator==(Scaleform::Render::ComplexMesh *) const;
template bool Scaleform::Ptr<Scaleform::Render::Bundle>::operator!=(Scaleform::Render::Bundle *) const;
template Scaleform::Render::BundleEntry *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::BlendModeBundle>, Scaleform::Render::BlendModeBundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ComplexMesh>, Scaleform::Render::ComplexMesh *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ComplexPrimitiveBundle>, Scaleform::Render::ComplexPrimitiveBundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::DrawableBundle>, Scaleform::Render::DrawableBundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::FilterBundle>, Scaleform::Render::FilterBundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MaskBundle>, Scaleform::Render::MaskBundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ProjectionMatrix3DBundle>, Scaleform::Render::ProjectionMatrix3DBundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::UserDataBundle>, Scaleform::Render::UserDataBundle *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ViewMatrix3DBundle>, Scaleform::Render::ViewMatrix3DBundle *>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::Construct(void *, Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::CopyArrayBackward(Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry *, Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::CopyArrayForward(Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry *, Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::Destruct(Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry *);
template void Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::DestructArray(Scaleform::Render::BundleEntry **, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::DestructArray(Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry const &);
template bool Scaleform::ConstructorMov<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveMultipleAt(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, Scaleform::AllocatorLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
