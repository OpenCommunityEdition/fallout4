// The inline functions and templates of headers that the original's compiler wrote out for GFx_ButtonDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ButtonDef; } }

#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/jpeg_imagefile.h"
#include "scaleform/render/render_filters.h"

template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::ButtonRecord, 258, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>::Ptr(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> const &);
template Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>::Ptr(Scaleform::GFx::ButtonActionBase *);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::ButtonRecord, 258, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>::~Ptr();
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::Construct(void *, Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::Construct(void *, Scaleform::GFx::ButtonRecord const &);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::Destruct(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> *);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::Destruct(Scaleform::GFx::ButtonRecord *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::DestructArray(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template bool Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> const &);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
