// The inline functions and templates of headers that the original's compiler wrote out for AS3_IMEManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ASIMEManager; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) URLBuilder; } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) IMEManager; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) IMEManagerBase; } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class __declspec(dllexport) IMEEventEx; } } } } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) LoadQueueEntry; } } }

#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/ime/as3_imemanager.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.h"
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/ime/gfx_imemanager.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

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

template bool Scaleform::GFx::AS3::ASVM::ConstructInstance<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx> &, Scaleform::GFx::AS3::Object *, unsigned int, Scaleform::GFx::AS3::Value const *);
template Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::AS3::IMEManager>::Ptr(Scaleform::GFx::AS3::IMEManager *);
template Scaleform::Ptr<Scaleform::GFx::AS3::NotifyLoadInitC>::Ptr(Scaleform::GFx::AS3::NotifyLoadInitC &);
template Scaleform::Ptr<Scaleform::GFx::URLBuilder>::Ptr(Scaleform::GFx::URLBuilder &);
template Scaleform::RefCountBase<Scaleform::GFx::ASIMEManager, 513>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::AS3::NotifyLoadInitC, 2>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 513>::RefCountBaseStatImpl();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::SPtr(Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx *);
template Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::AS3::IMEManager>::~Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::ASIMEManager, 513>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::AS3::NotifyLoadInitC, 2>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 513>::~RefCountBaseStatImpl();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::~SPtr();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 513>::operator delete(void *);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler>, Scaleform::GFx::ASIMEManager::IMEFuncHandler *>;
template struct EmitConversion<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>, Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx *>;
template Scaleform::GFx::AS3::IMEManager * Scaleform::Ptr<Scaleform::GFx::AS3::IMEManager>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::operator->() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::AddRef() const;
template struct Emit<Scaleform::Ptr<Scaleform::GFx::URLBuilder> (Scaleform::GFx::StateBag::*)() const, &Scaleform::GFx::StateBag::GetURLBuilder>;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::Release();
