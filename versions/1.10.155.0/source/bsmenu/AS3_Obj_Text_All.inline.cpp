// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_Text_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_csmsettings.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_font.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_statictext.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textfield.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textformat.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textlinemetrics.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textsnapshot.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_statictext.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_range.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_twips.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::Font>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::Font>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::StaticText>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StaticText>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextField>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextField>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_text::Font>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font> const &);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> const &);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> const &);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> const &);
template Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> &, char const *, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *, Scaleform::GFx::AS3::Value>(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *&, Scaleform::GFx::AS3::Value const &);
template void Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, Scaleform::GFx::AS3::Value>(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *&, Scaleform::GFx::AS3::Value const &);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> const &);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> const &);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> const &);
template Scaleform::GFx::AS3::Instances::fl_text::StyleSheet * Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_text::TextFormat * Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Class * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_text::Font, 1, 0, Scaleform::GFx::AS3::Class *>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_text::Font, 0, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::Font, 3, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 2, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 3, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 4, 1, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 4, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 5, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 1, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 3, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 5, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 7, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 9, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 17, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_text::TextFormat * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 20, 0, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 22, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 24, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 26, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 28, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 31, 0, long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 35, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 37, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 40, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 42, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 44, 0, long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 46, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 50, 0, double>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_text::StyleSheet * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 52, 0, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 54, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 56, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 60, 0, double>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 62, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 64, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 66, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 67, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 68, 0, long>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 69, 1, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 69, 0, double>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 70, 0, long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 71, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 72, 1, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 72, 0, double>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 73, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 74, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 75, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 76, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 77, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 78, 0, long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 80, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 81, 1, long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 81, 2, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 81, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 82, 1, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 82, 0, long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_text::TextFormat * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 83, 0, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 11, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextField, 13, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 1, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 3, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 5, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 7, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 9, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 17, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 19, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 21, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 23, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 25, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 27, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl::Array * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 29, 0, Scaleform::GFx::AS3::Instances::fl::Array *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 31, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 33, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 35, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 11, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 13, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Value Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 15, 0, Scaleform::GFx::AS3::Value const &>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 1, 1, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 1, 2, bool>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 1, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 2, 1, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 2, 0, long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 3, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 4, 1, long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 4, 2, bool>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 4, 0, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 5, 1, long>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 5, 0, long>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 6, 1, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 6, 0, double>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 8, 1, long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 8, 2, bool>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 8, 0, long>(Scaleform::GFx::AS3::StringManager &);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::Font>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::Font>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::StaticText>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StaticText>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextField>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextField>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>);
template void Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>(Scaleform::GFx::AS3::VM &, unsigned int, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *&, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>(Scaleform::GFx::AS3::VM &, unsigned int, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *&, unsigned int, Scaleform::GFx::AS3::Value const *);
template int Scaleform::Render::TwipsToPixels<int>(int);
template unsigned int Scaleform::Render::TwipsToPixels<unsigned int>(unsigned int);
template Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>::Coerce(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *&, Scaleform::GFx::AS3::Value const &);
template Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>::Coerce(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *&, Scaleform::GFx::AS3::Value const &);
template Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::ConstPtr();
template Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::ConstPtr();
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>);
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>);
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>);
template Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Class *>::DefArgs1(Scaleform::GFx::AS3::Class *);
template Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>::DefArgs1(Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *);
template Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>::DefArgs1(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *);
template Scaleform::GFx::AS3::DefArgs2<long, Scaleform::GFx::ASString const &>::DefArgs2(long, Scaleform::GFx::ASString const &);
template Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long>::DefArgs2(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long);
template Scaleform::GFx::AS3::DefArgs3<long, Scaleform::GFx::ASString const &, bool>::DefArgs3(long, Scaleform::GFx::ASString const &, bool);
template Scaleform::GFx::AS3::DefArgs3<long, long, Scaleform::GFx::ASString const &>::DefArgs3(long, long, Scaleform::GFx::ASString const &);
template Scaleform::GFx::AS3::DefArgs3<long, long, bool>::DefArgs3(long, long, bool);
template Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long, long>::DefArgs3(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long, long);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::CSMSettings *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::Font>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::Font *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StaticText>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::StaticText *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextField>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>::Pickable(Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font>::SPtr(Scaleform::GFx::AS3::Instances::fl_text::Font *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::SPtr(Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::SPtr(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::SPtr(Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics *);
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>>::UnboxArgV0(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &);
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>>::UnboxArgV0(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &);
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>>::UnboxArgV0(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Class *>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Class *> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>, bool>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<bool> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>, long>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<long> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>, Scaleform::GFx::AS3::Value const &>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<Scaleform::GFx::AS3::Value const &> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>, long>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<long> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>, long>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<long> const &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::ASString, bool>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<bool> const &);
template Scaleform::GFx::AS3::UnboxArgV1<bool, long>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<long> const &);
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long> const &);
template Scaleform::GFx::AS3::UnboxArgV2<long, double, double>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<double, double> const &);
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>, long, long>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<long, long> const &);
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::ASString, long, long>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<long, long> const &);
template Scaleform::GFx::AS3::UnboxArgV2<bool, long, long>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<long, long> const &);
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const, long, long, bool>::UnboxArgV3(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs3<long, long, bool> const &);
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long, long>::UnboxArgV3(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long, long> const &);
template Scaleform::GFx::AS3::UnboxArgV3<long, long, Scaleform::GFx::ASString const &, bool>::UnboxArgV3(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs3<long, Scaleform::GFx::ASString const &, bool> const &);
template Scaleform::GFx::AS3::UnboxArgV3<double, double, double, double>::UnboxArgV3(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs3<double, double, double> const &);
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::ASString, long, long, bool>::UnboxArgV3(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs3<long, long, bool> const &);
template Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>::~Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::GFx::AS3::DefArgs2<long, Scaleform::GFx::ASString const &>::~DefArgs2();
template Scaleform::GFx::AS3::DefArgs3<long, Scaleform::GFx::ASString const &, bool>::~DefArgs3();
template Scaleform::GFx::AS3::DefArgs3<long, long, Scaleform::GFx::ASString const &>::~DefArgs3();
template Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::~RangeDataArray();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font>::~SPtr();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::~SPtr();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::~SPtr();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::~SPtr();
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>>::~UnboxArgV0();
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>>::~UnboxArgV0();
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>>::~UnboxArgV0();
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Class *>::~UnboxArgV1();
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>::~UnboxArgV1();
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>::~UnboxArgV1();
template Scaleform::GFx::AS3::UnboxArgV1<bool, long>::~UnboxArgV1();
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long>::~UnboxArgV2();
template Scaleform::GFx::AS3::UnboxArgV2<long, long, Scaleform::GFx::ASString const &>::~UnboxArgV2();
template Scaleform::GFx::AS3::UnboxArgV2<long, double, double>::~UnboxArgV2();
template Scaleform::GFx::AS3::UnboxArgV2<bool, long, long>::~UnboxArgV2();
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const, long, long, Scaleform::GFx::ASString const &>::~UnboxArgV3();
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const, long, long, bool>::~UnboxArgV3();
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long, long>::~UnboxArgV3();
template Scaleform::GFx::AS3::UnboxArgV3<long, long, Scaleform::GFx::ASString const &, bool>::~UnboxArgV3();
template Scaleform::GFx::AS3::UnboxArgV3<double, double, double, double>::~UnboxArgV3();
template void * Scaleform::NewOverrideBase<323>::operator new(unsigned __int64);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::operator=(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::operator=(Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::operator=(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> const &);
template Scaleform::GFx::AS3::Instances::fl_text::Font * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_text::TextFormat * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::operator->() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font>::AddRef() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::AddRef() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::AddRef() const;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::AddRef() const;
template void Scaleform::AllocatorBaseLH<325>::Free(void *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font, 1, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font, 2, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font, 0, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 1, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField, 19, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField, 51, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 2, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 4, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 6, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 8, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 16, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 18, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 20, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 22, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 24, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 26, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 28, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 32, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 12, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 14, Scaleform::GFx::AS3::Value>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_text::Font, 1, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Class *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_text::Font, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet, 5, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 1, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 7, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 9, Scaleform::GFx::AS3::Value const, unsigned long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 17, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 20, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 22, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 24, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 31, Scaleform::GFx::AS3::Value const, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 35, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 37, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 42, Scaleform::GFx::AS3::Value const, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 44, Scaleform::GFx::AS3::Value const, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 46, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 50, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 52, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 56, Scaleform::GFx::AS3::Value const, unsigned long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 60, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 64, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 66, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 68, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 75, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 11, Scaleform::GFx::AS3::Value const, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField, 13, Scaleform::GFx::AS3::Value const, unsigned long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 3, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 5, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 7, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 9, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 17, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 19, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 21, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 23, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 25, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 27, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 29, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl::Array *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 33, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 13, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat, 15, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Value const &>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextField, 82, Scaleform::GFx::AS3::Value const, long, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 5, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>, long, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot, 8, Scaleform::GFx::AS3::Value const, long, long, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template struct Emit<const Scaleform::Render::Color & (Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::*)(), &Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::GetColor>;
template struct Emit<const Scaleform::Render::Rect<float> & (Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::*)(), &Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::GetCorners>;
template struct Emit<const char * (Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::*)(), &Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::GetFontName>;
template struct Emit<float (Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::*)(), &Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::GetHeight>;
template struct Emit<const Scaleform::Render::Matrix2x4<float> & (Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::*)(), &Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::GetMatrix>;
template Scaleform::GFx::AS3::Instances::fl_text::CSMSettings * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::Font * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::Font>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::StaticText * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StaticText>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::StyleSheet * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::TextField * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextField>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::TextFormat * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::Font * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::StyleSheet * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::TextFormat * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::GetPtr() const;
template struct Emit<unsigned __int64 (Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::*)(), &Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::GetRunIndex>;
template Scaleform::GFx::AS3::StringManager & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>>::GetStringManager() const;
template Scaleform::GFx::AS3::StringManager & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>>::GetStringManager() const;
template Scaleform::GFx::AS3::StringManager & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>>::GetStringManager() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>>::GetVM() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>>::GetVM() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>>::GetVM() const;
template struct Emit<bool (Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::*)(), &Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::IsSelected>;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font>::Release();
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::Release();
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::Release();
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>::Release();
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::Set(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::Set(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::SetPtr(Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *);
