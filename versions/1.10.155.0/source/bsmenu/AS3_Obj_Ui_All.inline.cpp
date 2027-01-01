// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_Ui_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui { class __declspec(dllexport) ContextMenuBuiltInItems; } } } } }

#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> const &);
template Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> &, char const *, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *, Scaleform::GFx::AS3::Value>(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *&, Scaleform::GFx::AS3::Value const &);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> const &);
template Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems * Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu, 1, 0, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl::Array * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu, 3, 0, Scaleform::GFx::AS3::Instances::fl::Array *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_ui::Mouse, 0, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch, 1, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>);
template void Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>(Scaleform::GFx::AS3::VM &, unsigned int, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *&, unsigned int, Scaleform::GFx::AS3::Value const *);
template Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>::Coerce(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *&, Scaleform::GFx::AS3::Value const &);
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>);
template Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>::DefArgs1(Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>::Pickable(Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::Pickable(Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>::Pickable(Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::SPtr(Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *);
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>>::UnboxArgV0(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::~SPtr();
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>>::~UnboxArgV0();
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>::~UnboxArgV1();
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::AddRef() const;
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu, 2, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu, 5, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard, 1, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard, 2, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard, 0, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse, 1, Scaleform::GFx::ASString>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse, 2, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse, 3, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch, 2, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch, 3, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch, 4, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch, 5, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch, 0, Scaleform::GFx::ASString>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu, 1, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu, 3, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl::Array *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_ui::Mouse, 0, Scaleform::GFx::AS3::Value const, Scaleform::GFx::ASString const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch, 1, Scaleform::GFx::AS3::Value const, Scaleform::GFx::ASString const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::GetPtr() const;
template Scaleform::GFx::AS3::StringManager & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>>::GetStringManager() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>>::GetVM() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>::Release();
