#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilterquality.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfiltertype.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_convolutionfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfiltermode.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_gradientbevelfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_gradientglowfilter.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_shaderfilter.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_filterparams.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters {

BitmapFilterQuality::BitmapFilterQuality(ClassTraits::Traits &arTraits) : Class(arTraits), HIGH(3), LOW(1), MEDIUM(2) {}

BitmapFilterType::BitmapFilterType(ClassTraits::Traits &arTraits) : Class(arTraits), FULL("full"), INNER("inner"), OUTER("outer") {}

DisplacementMapFilterMode::DisplacementMapFilterMode(ClassTraits::Traits &arTraits) : Class(arTraits), CLAMP("clamp"), COLOR("color"),
                                                     IGNORE("ignore"), WRAP("wrap") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

BitmapFilter::BitmapFilter(InstanceTraits::Traits &arTraits) : fl::Object(arTraits) {
    FilterData = 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

BitmapFilterQuality::BitmapFilterQuality(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

BitmapFilterType::BitmapFilterType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

DisplacementMapFilterMode::DisplacementMapFilterMode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

ShaderFilter::ShaderFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

BitmapFilter::BitmapFilter(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

ConvolutionFilter::ConvolutionFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

BitmapFilter::BitmapFilter(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

GradientBevelFilter::GradientBevelFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

GradientGlowFilter::GradientGlowFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

void BevelFilter::blurXGet(double &arValue) {
    arValue = static_cast<double>(GetBevelFilterData()->GetParams().BlurX * 0.05f);
}

void BevelFilter::blurXSet(const Value &arValue, double adValue) {
    GetBevelFilterData()->GetParams().BlurX = static_cast<float>(adValue) * 20.0f;
}

void DisplacementMapFilter::componentXGet(unsigned long &arValue) {
    arValue = FilterData[1].GetFilterType();
}

void BevelFilter::blurYGet(double &arValue) {
    arValue = static_cast<double>(GetBevelFilterData()->GetParams().BlurY * 0.05f);
}

void BevelFilter::blurYSet(const Value &arValue, double adValue) {
    GetBevelFilterData()->GetParams().BlurY = static_cast<float>(adValue) * 20.0f;
}

void BevelFilter::distanceGet(double &arValue) {
    arValue = static_cast<double>(GetBevelFilterData()->GetDistance() * 0.05f);
}

void BevelFilter::highlightAlphaGet(double &arValue) {
    arValue = static_cast<double>(GetBevelFilterData()->GetParams().Colors[1].Channels.Alpha) / 255.0;
}

void BevelFilter::highlightAlphaSet(const Value &arValue, double adValue) {
    GetBevelFilterData()->GetParams().Colors[1].Channels.Alpha = static_cast<unsigned char>(static_cast<__int64>(adValue * 255.0));
}

void BevelFilter::highlightColorGet(unsigned long &arValue) {
    arValue = GetBevelFilterData()->GetParams().Colors[1].Raw & 0xFFFFFF;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

BlurFilter::BlurFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

void BevelFilter::highlightColorSet(const Value &arValue, unsigned long aiValue) {
    Render::BevelFilter *pBevelFilterData = GetBevelFilterData();
    unsigned char ucAlpha = pBevelFilterData->GetParams().Colors[1].Channels.Alpha;
    pBevelFilterData->GetParams().Colors[1].Raw = aiValue;
    pBevelFilterData->GetParams().Colors[1].Channels.Alpha = ucAlpha;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

ColorMatrixFilter::ColorMatrixFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

void BevelFilter::knockoutGet(bool &arValue) {
    arValue = (GetBevelFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_Knockout) ? true : false;
}

void BevelFilter::knockoutSet(const Value &arValue, bool abValue) {
    GetBevelFilterData()->GetParams().Mode |= abValue ? 16 : 0;
}

void BevelFilter::qualityGet(long &arValue) {
    arValue = GetBevelFilterData()->GetParams().Passes;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

BlurFilter::BlurFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

ColorMatrixFilter::ColorMatrixFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

void BevelFilter::shadowAlphaGet(double &arValue) {
    arValue = static_cast<double>(GetBevelFilterData()->GetParams().Colors[0].Channels.Alpha) / 255.0;
}

void BevelFilter::shadowAlphaSet(const Value &arValue, double adValue) {
    GetBevelFilterData()->GetParams().Colors[0].Channels.Alpha = static_cast<unsigned char>(static_cast<__int64>(adValue * 255.0));
}

void BevelFilter::shadowColorGet(unsigned long &arValue) {
    arValue = GetBevelFilterData()->GetParams().Colors[0].Raw & 0xFFFFFF;
}

void BevelFilter::shadowColorSet(const Value &arValue, unsigned long aiValue) {
    Render::BevelFilter *pBevelFilterData = GetBevelFilterData();
    unsigned char ucAlpha = pBevelFilterData->GetParams().Colors[0].Channels.Alpha;
    pBevelFilterData->GetParams().Colors[0].Raw = aiValue;
    pBevelFilterData->GetParams().Colors[0].Channels.Alpha = ucAlpha;
}

void BevelFilter::strengthGet(double &arValue) {
    arValue = static_cast<double>(GetBevelFilterData()->GetParams().Strength);
}

void BevelFilter::strengthSet(const Value &arValue, double adValue) {
    GetBevelFilterData()->GetParams().Strength = static_cast<float>(adValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

GlowFilter::GlowFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

GlowFilter::GlowFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

DropShadowFilter::DropShadowFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

DropShadowFilter::DropShadowFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

DisplacementMapFilter::DisplacementMapFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

BevelFilter::BevelFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

DisplacementMapFilter::DisplacementMapFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

BevelFilter::BevelFilter(VM &arVM, const ClassInfo &arClassInfo) : BitmapFilter(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters
