// The inline functions and templates of headers that the original's compiler wrote out for AS3_IMEManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ASIMEManager; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) IMEManagerBase; } }
namespace Scaleform { namespace GFx { namespace AS3 { class __declspec(dllexport) IMEManager; } } }

#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/ime/as3_imemanager.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loader.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h"
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/gfx/ime/gfx_imemanager.h"
#include "scaleform/kernel/sf_refcount.h"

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
template Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler>::operator Scaleform::GFx::ASIMEManager::IMEFuncHandler *() const;
template Scaleform::GFx::AS3::IMEManager * Scaleform::Ptr<Scaleform::GFx::AS3::IMEManager>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::operator->() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::AddRef() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>::Release();
