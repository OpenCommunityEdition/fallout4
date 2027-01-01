// The inline functions and templates of headers that the original's compiler wrote out for GFx_ButtonDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ButtonRecord; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ButtonDef; } }

#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_cxform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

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
template Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::ButtonRecord, 258, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>::~Ptr();
template Scaleform::GFx::ButtonRecord & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::Construct(void *, Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::Construct(void *, Scaleform::GFx::ButtonRecord const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::CopyArrayBackward(Scaleform::GFx::ButtonRecord *, Scaleform::GFx::ButtonRecord const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::Destruct(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> *);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::Destruct(Scaleform::GFx::ButtonRecord *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::DestructArray(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::DestructArray(Scaleform::GFx::ButtonRecord *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::GFx::ButtonRecord const &);
template bool Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::IsMovable();
template struct Emit<void (Scaleform::GFx::Stream::*)(const Scaleform::Render::Cxform &), &Scaleform::GFx::Stream::LogParseClass>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> const &);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord, Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord, 258>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(int), &Scaleform::GFx::LoadProcess::SetPosition>;
