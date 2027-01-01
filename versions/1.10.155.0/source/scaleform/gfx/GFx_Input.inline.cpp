// The inline functions and templates of headers that the original's compiler wrote out for GFx_Input.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) InputEventsQueueEntry; } }

#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>::WeakPtr(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> const &);
template Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>>::Construct(void *, Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> const &);
template void Scaleform::ConstructorMov<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>>::Destruct(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> *);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template struct Emit<bool (Scaleform::GFx::InputEventsQueueEntry::MouseEntry::*)() const, &Scaleform::GFx::InputEventsQueueEntry::MouseEntry::IsAnyButtonReleased>;
template bool Scaleform::ConstructorMov<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>>::IsMovable();
template void Scaleform::ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
