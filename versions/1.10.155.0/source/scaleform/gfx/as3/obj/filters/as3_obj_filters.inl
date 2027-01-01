#pragma once
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/render/render_filters.h"

// What the combined source of the package fl_filters has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_filters::BitmapFilter::BitmapFilter(InstanceTraits::Traits &t) : Object(t) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
