// The inline functions and templates of headers that the original's compiler wrote out for Render_HAL.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) BeginDisplayData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleIterator; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveFill; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) PrimitiveFillData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProfileModifier; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueItem; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) StereoParams; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderEvent; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) HAL; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntry; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MaskPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StereoImplBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProfileViews; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueProcessor; } }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_events.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_profiler.h"
#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_types2d.h"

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

template Scaleform::Render::Matrix4x4<float> const Scaleform::Render::operator*<float>(Scaleform::Render::Matrix4x4<float> const &, Scaleform::Render::Matrix4x4<float> const &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::ArrayBase();
template Scaleform::ArrayConstPolicy<0, 8, 1>::ArrayConstPolicy();
template Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::UserDataState::Data const *, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::BlendStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::FilterStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::MaskStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::RenderTargetEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::Matrix3x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::Matrix4x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::ArrayLH();
template Scaleform::List<Scaleform::Render::HALNotify, Scaleform::Render::HALNotify>::List();
template Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::ListAllocBase();
template Scaleform::Render::Matrix4x4<float>::Matrix4x4(Scaleform::Render::Matrix4x4<float> const &, Scaleform::Render::Matrix4x4<float> const &);
template Scaleform::Render::Matrix4x4<float>::Matrix4x4(Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix4x4<float> const &);
template Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::Ptr(Scaleform::Ptr<Scaleform::Render::FilterPrimitive> const &);
template Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::Ptr(Scaleform::Render::FilterPrimitive *);
template Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::Ptr();
template Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::Ptr(Scaleform::Ptr<Scaleform::Render::MaskPrimitive> const &);
template Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::Ptr();
template Scaleform::Ptr<Scaleform::Render::MatrixState>::Ptr();
template Scaleform::Ptr<Scaleform::Render::StereoImplBase>::Ptr();
template Scaleform::RefCountBase<Scaleform::Render::HAL, 65>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::StereoImplBase, 2>::RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::PrimitiveFill, 71>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 71>::RefCountBaseStatImpl();
template Scaleform::RefCountBase<Scaleform::Render::StereoImplBase, 2>::~RefCountBase();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 71>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::Render::FilterPrimitive> const & Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::operator=(Scaleform::Ptr<Scaleform::Render::FilterPrimitive> const &);
template Scaleform::Ptr<Scaleform::Render::MaskPrimitive> const & Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::operator=(Scaleform::Render::MaskPrimitive *);
template Scaleform::Ptr<Scaleform::Render::MatrixState> const & Scaleform::Ptr<Scaleform::Render::MatrixState>::operator=(Scaleform::Render::MatrixState &);
template Scaleform::Ptr<Scaleform::Render::StereoImplBase> const & Scaleform::Ptr<Scaleform::Render::StereoImplBase>::operator=(Scaleform::Render::StereoImplBase &);
template bool Scaleform::Render::Rect<int>::operator!=(Scaleform::Render::Rect<int> const &) const;
template Scaleform::Render::HAL::MaskStackEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MaskPrimitive>, Scaleform::Render::MaskPrimitive *>;
template Scaleform::Render::Point<int> const Scaleform::Render::Point<int>::operator-(Scaleform::Render::Point<int> const &) const;
template Scaleform::Render::Point<float> const Scaleform::Render::Point<float>::operator-(Scaleform::Render::Point<float> const &) const;
template Scaleform::Render::BeginDisplayData * Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::Alloc(Scaleform::Render::BeginDisplayData const &);
template Scaleform::Render::UserDataState::Data const *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::At(unsigned __int64);
template Scaleform::Render::HAL::BlendStackEntry const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::At(unsigned __int64) const;
template Scaleform::Render::HAL::FilterStackEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::At(unsigned __int64);
template Scaleform::Render::Matrix3x4<float> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::At(unsigned __int64);
template Scaleform::Render::Matrix4x4<float> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::At(unsigned __int64);
template Scaleform::Render::UserDataState::Data const *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back();
template Scaleform::Render::HAL::BlendStackEntry const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back() const;
template Scaleform::Render::HAL::FilterStackEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back();
template Scaleform::Render::Matrix3x4<float> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back();
template Scaleform::Render::Matrix4x4<float> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back();
template Scaleform::Render::Point<int> Scaleform::Render::Rect<int>::Center() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Clear();
template struct Emit<void (Scaleform::Render::HAL::Stats::*)(), &Scaleform::Render::HAL::Stats::Clear>;
template void Scaleform::ConstructorMov<Scaleform::Render::UserDataState::Data const *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::UserDataState::Data const *>::Construct(void *, Scaleform::Render::UserDataState::Data const *const &);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::Construct(void *, Scaleform::Render::HAL::FilterStackEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::Construct(void *, Scaleform::Render::HAL::MaskStackEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix3x4<float>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix3x4<float>>::Construct(void *, Scaleform::Render::Matrix3x4<float> const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix4x4<float>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix4x4<float>>::Construct(void *, Scaleform::Render::Matrix4x4<float> const &);
template void Scaleform::ConstructorPOD<Scaleform::Render::BeginDisplayData>::Construct(void *, Scaleform::Render::BeginDisplayData const &);
template void Scaleform::ConstructorMov<Scaleform::Render::UserDataState::Data const *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix3x4<float>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix4x4<float>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::UserDataState::Data const *>::Destruct(Scaleform::Render::UserDataState::Data const **);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::Destruct(Scaleform::Render::HAL::FilterStackEntry *);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::Destruct(Scaleform::Render::HAL::MaskStackEntry *);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix3x4<float>>::Destruct(Scaleform::Render::Matrix3x4<float> *);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix4x4<float>>::Destruct(Scaleform::Render::Matrix4x4<float> *);
template void Scaleform::ConstructorPOD<Scaleform::Render::BeginDisplayData>::Destruct(Scaleform::Render::BeginDisplayData *);
template void Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::Free(Scaleform::Render::BeginDisplayData *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template int Scaleform::Render::Rect<int>::HCenter() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::UserDataState::Data const *>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::Matrix3x4<float>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::Matrix4x4<float>>::IsMovable();
template bool Scaleform::Render::Rect<int>::IsNull() const;
template Scaleform::Render::UserDataState::Data const * Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Pop();
template Scaleform::Render::HAL::FilterStackEntry Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Pop();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PushBack(Scaleform::Render::UserDataState::Data const *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PushBack(Scaleform::Render::HAL::FilterStackEntry const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PushBack(Scaleform::Render::Matrix3x4<float> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PushBack(Scaleform::Render::Matrix4x4<float> const &);
template void Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::PushBack(Scaleform::Render::UserDataState::Data const *const &);
template void Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::PushBack(Scaleform::Render::HAL::FilterStackEntry const &);
template void Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::PushBack(Scaleform::Render::Matrix3x4<float> const &);
template void Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::PushBack(Scaleform::Render::Matrix4x4<float> const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template Scaleform::Render::Matrix4x4<float> Scaleform::Render::Matrix4x4<float>::Scaling(float, float, float);
template Scaleform::Render::Matrix4x4<float> Scaleform::Render::Matrix4x4<float>::Translation(float, float, float);
template int Scaleform::Render::Rect<int>::VCenter() const;
template Scaleform::Render::BeginDisplayData * Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::allocate();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::Render::HAL::HALBlendState(); }
void EmitCall2(void *p) { ::new (p) Scaleform::Render::HAL::Stats(); }
#pragma inline_depth()
