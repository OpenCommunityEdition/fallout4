// The inline functions and templates of headers that the original's compiler wrote out for Render_Bundle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Bundle; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"

template bool Scaleform::Ptr<Scaleform::Render::Bundle>::operator==(Scaleform::Render::Bundle *) const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::Construct(void *, Scaleform::Render::BundleEntry *const &);
template void Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::CopyArrayBackward(Scaleform::Render::BundleEntry **, Scaleform::Render::BundleEntry *const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::CopyArrayForward(Scaleform::Render::BundleEntry **, Scaleform::Render::BundleEntry *const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::Destruct(Scaleform::Render::BundleEntry **);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Render::BundleEntry *const &);
template bool Scaleform::ConstructorMov<Scaleform::Render::BundleEntry *>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveMultipleAt(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
