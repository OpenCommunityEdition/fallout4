// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_Filters_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) BlurFilterImpl; } }

#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filters.h"

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 1, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 3, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 5, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 7, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 9, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 17, 0, double>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 19, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 21, 0, double>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 23, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 11, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 13, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter, 15, 0, long>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter, 1, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter, 3, 0, double>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter, 5, 0, long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl::Array * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter, 1, 0, Scaleform::GFx::AS3::Instances::fl::Array *>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 1, 0, double>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 3, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 5, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 7, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_display::BitmapData * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 9, 0, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 17, 0, double>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_geom::Point * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 11, 0, Scaleform::GFx::AS3::Instances::fl_geom::Point *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::ASString Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 13, 0, Scaleform::GFx::ASString const &>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter, 15, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 1, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 3, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 5, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 7, 0, double>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 9, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 17, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 19, 0, long>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 21, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 11, 0, double>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 13, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 15, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 1, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 3, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 5, 0, double>(Scaleform::GFx::AS3::StringManager &);
template unsigned long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 7, 0, unsigned long>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 9, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template bool Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 11, 0, bool>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 13, 0, long>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter, 15, 0, double>(Scaleform::GFx::AS3::StringManager &);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>);
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>::Pickable(Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::Pickable(Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>::Pickable(Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>::Pickable(Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>::Pickable(Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>::Pickable(Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>::Pickable(Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> const &);
template Scaleform::Ptr<Scaleform::Render::Filter> const & Scaleform::Ptr<Scaleform::Render::Filter>::operator=(Scaleform::Render::Filter &);
template Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_geom::Point * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>::operator->() const;
template Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>::GetPtr() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>>::GetVM() const;
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> & Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::Pick(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>);
