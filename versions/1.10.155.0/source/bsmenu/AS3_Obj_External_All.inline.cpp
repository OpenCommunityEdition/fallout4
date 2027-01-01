// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_External_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.h"
#include "scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> const &);
template Scaleform::GFx::Value * Scaleform::Construct<Scaleform::GFx::Value>(void *);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext, 1, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext, 0, 1, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext, 0, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext, 1, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 2, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 4, 1, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 4, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>);
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::Pickable(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::SPtr(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext *);
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>>::UnboxArgV0(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>, Scaleform::GFx::ASString const &>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::ASString const &> const &);
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>, Scaleform::GFx::ASString const &, Scaleform::GFx::ASString const &>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const &, Scaleform::GFx::ASString const &> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::~SPtr();
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>>::~UnboxArgV0();
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ExternalInterface>, Scaleform::GFx::ExternalInterface *>;
template Scaleform::GFx::ExternalInterface * Scaleform::Ptr<Scaleform::GFx::ExternalInterface>::operator->() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::AddRef() const;
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext, 3, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 1, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 3, Scaleform::GFx::ASString>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 0, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext, 1, Scaleform::GFx::ASString, Scaleform::GFx::ASString const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext, 1, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 2, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext, 2, Scaleform::GFx::AS3::Value, unsigned int, Scaleform::GFx::AS3::Value const *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface, 5, Scaleform::GFx::AS3::Value, unsigned int, Scaleform::GFx::AS3::Value const *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::GetPtr() const;
template Scaleform::GFx::ExternalInterface * Scaleform::Ptr<Scaleform::GFx::ExternalInterface>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::GetPtr() const;
template Scaleform::GFx::AS3::StringManager & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>>::GetStringManager() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>>::GetVM() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>::Release();
