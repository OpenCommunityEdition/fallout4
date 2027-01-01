// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_System_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieImpl; } }

#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_ime.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_loadercontext.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_securitydomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_system.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> const &);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>>(Scaleform::GFx::AS3::StringManager &);
template void Scaleform::GFx::G_SetFlag<2097152>(unsigned long &, bool);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain, 1, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain, 2, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_system::IME, 3, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_system::IME, 5, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_system::IME, 0, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_system::System, 2, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_system::System, 6, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>);
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>::Pickable(Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::Pickable(Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::SPtr(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::SPtr(Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain *);
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>>::UnboxArgV0(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::~SPtr();
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>>::~UnboxArgV0();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::operator=(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::operator=(Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain *);
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::AddRef() const;
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME, 4, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System, 3, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System, 4, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System, 5, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System, 0, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::IME, 3, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::System, 2, Scaleform::GFx::AS3::Value const, unsigned long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template Scaleform::GFx::AS3::Instances::fl_system::LoaderContext * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::GetPtr() const;
template Scaleform::GFx::AS3::StringManager & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>>::GetStringManager() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>>::GetVM() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>::Release();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::Set(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::SetPtr(Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain *);
