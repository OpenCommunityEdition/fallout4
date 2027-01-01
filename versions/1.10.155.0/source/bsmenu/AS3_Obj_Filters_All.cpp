#include <stddef.h>
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_shader.h"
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
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_filterparams.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_twips.h"

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_angleGet, double>
    TFunc_Instances_BevelFilter_angleGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_angleSet, const Value, double>
    TFunc_Instances_BevelFilter_angleSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_blurXGet, double>
    TFunc_Instances_BevelFilter_blurXGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_blurXSet, const Value, double>
    TFunc_Instances_BevelFilter_blurXSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_blurYGet, double>
    TFunc_Instances_BevelFilter_blurYGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_blurYSet, const Value, double>
    TFunc_Instances_BevelFilter_blurYSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_distanceGet, double>
    TFunc_Instances_BevelFilter_distanceGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_distanceSet, const Value, double>
    TFunc_Instances_BevelFilter_distanceSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_highlightAlphaGet, double>
    TFunc_Instances_BevelFilter_highlightAlphaGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_highlightAlphaSet, const Value, double>
    TFunc_Instances_BevelFilter_highlightAlphaSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_highlightColorGet, unsigned long>
    TFunc_Instances_BevelFilter_highlightColorGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_highlightColorSet, const Value,
                    unsigned long> TFunc_Instances_BevelFilter_highlightColorSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_knockoutGet, bool>
    TFunc_Instances_BevelFilter_knockoutGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_knockoutSet, const Value, bool>
    TFunc_Instances_BevelFilter_knockoutSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_qualityGet, long>
    TFunc_Instances_BevelFilter_qualityGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_qualitySet, const Value, long>
    TFunc_Instances_BevelFilter_qualitySet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_shadowAlphaGet, double>
    TFunc_Instances_BevelFilter_shadowAlphaGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_shadowAlphaSet, const Value, double>
    TFunc_Instances_BevelFilter_shadowAlphaSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_shadowColorGet, unsigned long>
    TFunc_Instances_BevelFilter_shadowColorGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_shadowColorSet, const Value,
                    unsigned long> TFunc_Instances_BevelFilter_shadowColorSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_strengthGet, double>
    TFunc_Instances_BevelFilter_strengthGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_strengthSet, const Value, double>
    TFunc_Instances_BevelFilter_strengthSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_typeGet, ASString>
    TFunc_Instances_BevelFilter_typeGet;
typedef ThunkFunc1<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_typeSet, const Value, const ASString &>
    TFunc_Instances_BevelFilter_typeSet;
typedef ThunkFunc0<Instances::fl_filters::BevelFilter, Instances::fl_filters::BevelFilter::mid_clone,
                    SPtr<Instances::fl_filters::BitmapFilter>> TFunc_Instances_BevelFilter_clone;

template <> const TFunc_Instances_BevelFilter_angleGet::TMethod TFunc_Instances_BevelFilter_angleGet::Method
    = &Instances::fl_filters::BevelFilter::angleGet;
template <> const TFunc_Instances_BevelFilter_angleSet::TMethod TFunc_Instances_BevelFilter_angleSet::Method
    = &Instances::fl_filters::BevelFilter::angleSet;
template <> const TFunc_Instances_BevelFilter_blurXGet::TMethod TFunc_Instances_BevelFilter_blurXGet::Method
    = &Instances::fl_filters::BevelFilter::blurXGet;
template <> const TFunc_Instances_BevelFilter_blurXSet::TMethod TFunc_Instances_BevelFilter_blurXSet::Method
    = &Instances::fl_filters::BevelFilter::blurXSet;
template <> const TFunc_Instances_BevelFilter_blurYGet::TMethod TFunc_Instances_BevelFilter_blurYGet::Method
    = &Instances::fl_filters::BevelFilter::blurYGet;
template <> const TFunc_Instances_BevelFilter_blurYSet::TMethod TFunc_Instances_BevelFilter_blurYSet::Method
    = &Instances::fl_filters::BevelFilter::blurYSet;
template <> const TFunc_Instances_BevelFilter_distanceGet::TMethod TFunc_Instances_BevelFilter_distanceGet::Method
    = &Instances::fl_filters::BevelFilter::distanceGet;
template <> const TFunc_Instances_BevelFilter_distanceSet::TMethod TFunc_Instances_BevelFilter_distanceSet::Method
    = &Instances::fl_filters::BevelFilter::distanceSet;
template <> const TFunc_Instances_BevelFilter_highlightAlphaGet::TMethod TFunc_Instances_BevelFilter_highlightAlphaGet::Method
    = &Instances::fl_filters::BevelFilter::highlightAlphaGet;
template <> const TFunc_Instances_BevelFilter_highlightAlphaSet::TMethod TFunc_Instances_BevelFilter_highlightAlphaSet::Method
    = &Instances::fl_filters::BevelFilter::highlightAlphaSet;
template <> const TFunc_Instances_BevelFilter_highlightColorGet::TMethod TFunc_Instances_BevelFilter_highlightColorGet::Method
    = &Instances::fl_filters::BevelFilter::highlightColorGet;
template <> const TFunc_Instances_BevelFilter_highlightColorSet::TMethod TFunc_Instances_BevelFilter_highlightColorSet::Method
    = &Instances::fl_filters::BevelFilter::highlightColorSet;
template <> const TFunc_Instances_BevelFilter_knockoutGet::TMethod TFunc_Instances_BevelFilter_knockoutGet::Method
    = &Instances::fl_filters::BevelFilter::knockoutGet;
template <> const TFunc_Instances_BevelFilter_knockoutSet::TMethod TFunc_Instances_BevelFilter_knockoutSet::Method
    = &Instances::fl_filters::BevelFilter::knockoutSet;
template <> const TFunc_Instances_BevelFilter_qualityGet::TMethod TFunc_Instances_BevelFilter_qualityGet::Method
    = &Instances::fl_filters::BevelFilter::qualityGet;
template <> const TFunc_Instances_BevelFilter_qualitySet::TMethod TFunc_Instances_BevelFilter_qualitySet::Method
    = &Instances::fl_filters::BevelFilter::qualitySet;
template <> const TFunc_Instances_BevelFilter_shadowAlphaGet::TMethod TFunc_Instances_BevelFilter_shadowAlphaGet::Method
    = &Instances::fl_filters::BevelFilter::shadowAlphaGet;
template <> const TFunc_Instances_BevelFilter_shadowAlphaSet::TMethod TFunc_Instances_BevelFilter_shadowAlphaSet::Method
    = &Instances::fl_filters::BevelFilter::shadowAlphaSet;
template <> const TFunc_Instances_BevelFilter_shadowColorGet::TMethod TFunc_Instances_BevelFilter_shadowColorGet::Method
    = &Instances::fl_filters::BevelFilter::shadowColorGet;
template <> const TFunc_Instances_BevelFilter_shadowColorSet::TMethod TFunc_Instances_BevelFilter_shadowColorSet::Method
    = &Instances::fl_filters::BevelFilter::shadowColorSet;
template <> const TFunc_Instances_BevelFilter_strengthGet::TMethod TFunc_Instances_BevelFilter_strengthGet::Method
    = &Instances::fl_filters::BevelFilter::strengthGet;
template <> const TFunc_Instances_BevelFilter_strengthSet::TMethod TFunc_Instances_BevelFilter_strengthSet::Method
    = &Instances::fl_filters::BevelFilter::strengthSet;
template <> const TFunc_Instances_BevelFilter_typeGet::TMethod TFunc_Instances_BevelFilter_typeGet::Method
    = &Instances::fl_filters::BevelFilter::typeGet;
template <> const TFunc_Instances_BevelFilter_typeSet::TMethod TFunc_Instances_BevelFilter_typeSet::Method
    = &Instances::fl_filters::BevelFilter::typeSet;
template <> const TFunc_Instances_BevelFilter_clone::TMethod TFunc_Instances_BevelFilter_clone::Method
    = &Instances::fl_filters::BevelFilter::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

BevelFilter::BevelFilter(InstanceTraits::Traits &t) : BitmapFilter(t) {
    FilterData = *SF_NEW Render::BevelFilter();
}

void BevelFilter::angleGet(double &result) {
    result = GetBevelFilterData()->GetAngle() * 180.0 / 3.14159265358979323846;
}

void BevelFilter::angleSet(const Value &result, double value) {
    const float distance = GetBevelFilterData()->GetDistance();
    GetBevelFilterData()->SetAngleDistance(static_cast<float>(static_cast<float>(value) * 3.14159265358979323846 / 180.0), distance);
}

void BevelFilter::blurXGet(double &result) {
    result = static_cast<double>(GetBevelFilterData()->GetParams().BlurX * 0.05f);
}

void BevelFilter::blurXSet(const Value &result, double value) {
    GetBevelFilterData()->GetParams().BlurX = static_cast<float>(value) * 20.0f;
}

void BevelFilter::blurYGet(double &result) {
    result = static_cast<double>(GetBevelFilterData()->GetParams().BlurY * 0.05f);
}

void BevelFilter::blurYSet(const Value &result, double value) {
    GetBevelFilterData()->GetParams().BlurY = static_cast<float>(value) * 20.0f;
}

void BevelFilter::distanceGet(double &result) {
    result = static_cast<double>(GetBevelFilterData()->GetDistance() * 0.05f);
}

void BevelFilter::distanceSet(const Value &result, double value) {
    const float angle = GetBevelFilterData()->GetAngle();
    GetBevelFilterData()->SetAngleDistance(angle, Render::PixelsToTwips(static_cast<float>(value)));
}

void BevelFilter::highlightAlphaGet(double &result) {
    result = static_cast<double>(GetBevelFilterData()->GetParams().Colors[1].Channels.Alpha) / 255.0;
}

void BevelFilter::highlightAlphaSet(const Value &result, double value) {
    GetBevelFilterData()->GetParams().Colors[1].Channels.Alpha = static_cast<unsigned char>(static_cast<__int64>(value * 255.0));
}

void BevelFilter::highlightColorGet(unsigned long &result) {
    result = GetBevelFilterData()->GetParams().Colors[1].Raw & 0xFFFFFF;
}

void BevelFilter::highlightColorSet(const Value &result, unsigned long value) {
    Render::BevelFilter *pBevelFilterData = GetBevelFilterData();
    unsigned char ucAlpha = pBevelFilterData->GetParams().Colors[1].Channels.Alpha;
    pBevelFilterData->GetParams().Colors[1].Raw = value;
    pBevelFilterData->GetParams().Colors[1].Channels.Alpha = ucAlpha;
}

void BevelFilter::knockoutGet(bool &result) {
    result = (GetBevelFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_Knockout) ? true : false;
}

void BevelFilter::knockoutSet(const Value &result, bool value) {
    GetBevelFilterData()->GetParams().Mode |= value ? 16 : 0;
}

void BevelFilter::qualityGet(long &result) {
    result = GetBevelFilterData()->GetParams().Passes;
}

void BevelFilter::qualitySet(const Value &result, long value) {
    GetBevelFilterData()->GetParams().Passes = Alg::Min<unsigned>(value, 15);
}

void BevelFilter::shadowAlphaGet(double &result) {
    result = static_cast<double>(GetBevelFilterData()->GetParams().Colors[0].Channels.Alpha) / 255.0;
}

void BevelFilter::shadowAlphaSet(const Value &result, double value) {
    GetBevelFilterData()->GetParams().Colors[0].Channels.Alpha = static_cast<unsigned char>(static_cast<__int64>(value * 255.0));
}

void BevelFilter::shadowColorGet(unsigned long &result) {
    result = GetBevelFilterData()->GetParams().Colors[0].Raw & 0xFFFFFF;
}

void BevelFilter::shadowColorSet(const Value &result, unsigned long value) {
    Render::BevelFilter *pBevelFilterData = GetBevelFilterData();
    unsigned char ucAlpha = pBevelFilterData->GetParams().Colors[0].Channels.Alpha;
    pBevelFilterData->GetParams().Colors[0].Raw = value;
    pBevelFilterData->GetParams().Colors[0].Channels.Alpha = ucAlpha;
}

void BevelFilter::strengthGet(double &result) {
    result = static_cast<double>(GetBevelFilterData()->GetParams().Strength);
}

void BevelFilter::strengthSet(const Value &result, double value) {
    GetBevelFilterData()->GetParams().Strength = static_cast<float>(value);
}

void BevelFilter::typeGet(ASString &result) {
    if (GetBevelFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_Inner)
        result = "inner";
    else
        result = "outer";
}

void BevelFilter::typeSet(const Value &result, const ASString &value) {
    if (value == "inner")
        GetBevelFilterData()->GetParams().Mode |= Render::BlurFilterParams::Mode_Inner;
    else if (value == "outer")
        GetBevelFilterData()->GetParams().Mode &= ~Render::BlurFilterParams::Mode_Inner;
    else if (value == "full")
        GetVM().GetUI().Output(FlashUI::Output_Warning, "The method instance::BevelFilter::typeSet() - full is not implemented\n");
}

void BevelFilter::clone(SPtr<BitmapFilter> &result) {
    InstanceTraits::fl_filters::BevelFilter &tr = static_cast<InstanceTraits::fl_filters::BevelFilter &>(GetTraits());
    Pickable<BevelFilter> filter = tr.MakeInstance(tr);

    ASString type = GetStringManager().CreateEmptyString();
    double distance, angle, highlightAlpha, shadowAlpha, blurX, blurY, strength;
    unsigned long highlightColor, shadowColor;
    long quality;
    bool knockout;
    distanceGet(distance);
    angleGet(angle);
    highlightColorGet(highlightColor);
    highlightAlphaGet(highlightAlpha);
    shadowColorGet(shadowColor);
    shadowAlphaGet(shadowAlpha);
    blurXGet(blurX);
    blurYGet(blurY);
    strengthGet(strength);
    qualityGet(quality);
    typeGet(type);
    knockoutGet(knockout);

    Value unused;
    filter->distanceSet(unused, distance);
    filter->angleSet(unused, angle);
    filter->highlightColorSet(unused, highlightColor);
    filter->highlightAlphaSet(unused, highlightAlpha);
    filter->shadowColorSet(unused, shadowColor);
    filter->shadowAlphaSet(unused, shadowAlpha);
    filter->blurXSet(unused, blurX);
    filter->blurYSet(unused, blurY);
    filter->strengthSet(unused, strength);
    filter->qualitySet(unused, quality);
    filter->typeSet(unused, type);
    filter->knockoutSet(unused, knockout);
    result = filter;
}

SPtr<BitmapFilter> BevelFilter::clone() {
    SPtr<BitmapFilter> result;
    clone(result);
    return result;
}

void BevelFilter::AS3Constructor(unsigned argc, const Value *argv) {
    double distance = 4.0;
    double angle = 45.0;
    unsigned long highlightColor = 0xFFFFFF;
    double highlightAlpha = 1.0;
    unsigned long shadowColor = 0;
    double shadowAlpha = 1.0;
    double blurX = 4.0;
    double blurY = 4.0;
    double strength = 1.0;
    long quality = 1;
    ASString type = GetStringManager().CreateConstString("inner");
    bool knockout = false;

    if (argc >= 1 && !argv[0].Convert2Number(distance))
        return;
    if (argc >= 2 && !argv[1].Convert2Number(angle))
        return;
    if (argc >= 3 && !argv[2].Convert2UInt32(highlightColor))
        return;
    if (argc >= 4 && !argv[3].Convert2Number(highlightAlpha))
        return;
    if (argc >= 5 && !argv[4].Convert2UInt32(shadowColor))
        return;
    if (argc >= 6 && !argv[5].Convert2Number(shadowAlpha))
        return;
    if (argc >= 7 && !argv[6].Convert2Number(blurX))
        return;
    if (argc >= 8 && !argv[7].Convert2Number(blurY))
        return;
    if (argc >= 9 && !argv[8].Convert2Number(strength))
        return;
    if (argc >= 10 && !argv[9].Convert2Int32(quality))
        return;
    if (argc >= 11 && !argv[10].Convert2String(type))
        return;
    if (argc >= 12)
        knockout = argv[11].Convert2Boolean();

    Value unused;
    distanceSet(unused, distance);
    angleSet(unused, angle);
    highlightColorSet(unused, highlightColor);
    highlightAlphaSet(unused, highlightAlpha);
    shadowColorSet(unused, shadowColor);
    shadowAlphaSet(unused, shadowAlpha);
    blurXSet(unused, blurX);
    blurYSet(unused, blurY);
    strengthSet(unused, strength);
    qualitySet(unused, quality);
    typeSet(unused, type);
    knockoutSet(unused, knockout);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *BevelFilter::tit[37] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo BevelFilter::ti[25] = {
    {TFunc_Instances_BevelFilter_angleGet::Func, &BevelFilter::tit[0], "angle", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_angleSet::Func, &BevelFilter::tit[1], "angle", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_blurXGet::Func, &BevelFilter::tit[3], "blurX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_blurXSet::Func, &BevelFilter::tit[4], "blurX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_blurYGet::Func, &BevelFilter::tit[6], "blurY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_blurYSet::Func, &BevelFilter::tit[7], "blurY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_distanceGet::Func, &BevelFilter::tit[9], "distance", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_distanceSet::Func, &BevelFilter::tit[10], "distance", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_highlightAlphaGet::Func, &BevelFilter::tit[12], "highlightAlpha", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_BevelFilter_highlightAlphaSet::Func, &BevelFilter::tit[13], "highlightAlpha", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_BevelFilter_highlightColorGet::Func, &BevelFilter::tit[15], "highlightColor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_BevelFilter_highlightColorSet::Func, &BevelFilter::tit[16], "highlightColor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_BevelFilter_knockoutGet::Func, &BevelFilter::tit[18], "knockout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_knockoutSet::Func, &BevelFilter::tit[19], "knockout", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_qualityGet::Func, &BevelFilter::tit[21], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_qualitySet::Func, &BevelFilter::tit[22], "quality", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_shadowAlphaGet::Func, &BevelFilter::tit[24], "shadowAlpha", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_BevelFilter_shadowAlphaSet::Func, &BevelFilter::tit[25], "shadowAlpha", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_BevelFilter_shadowColorGet::Func, &BevelFilter::tit[27], "shadowColor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_BevelFilter_shadowColorSet::Func, &BevelFilter::tit[28], "shadowColor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_BevelFilter_strengthGet::Func, &BevelFilter::tit[30], "strength", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_strengthSet::Func, &BevelFilter::tit[31], "strength", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_typeGet::Func, &BevelFilter::tit[33], "type", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_typeSet::Func, &BevelFilter::tit[34], "type", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BevelFilter_clone::Func, &BevelFilter::tit[36], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

BevelFilter::BevelFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

void BevelFilter::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<BevelFilter &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

BevelFilter::BevelFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> BevelFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BevelFilter(vm, AS3::fl_filters::BevelFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::BevelFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo BevelFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::BevelFilter::InstanceType),
    0, 0, 25, 0,
    "BevelFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo BevelFilterCI = {
    &BevelFilterTI,
    ClassTraits::fl_filters::BevelFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::BevelFilter::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_filters::BitmapFilter, Instances::fl_filters::BitmapFilter::mid_clone,
                    SPtr<Instances::fl_filters::BitmapFilter>> TFunc_Instances_BitmapFilter_clone;

template <> const TFunc_Instances_BitmapFilter_clone::TMethod TFunc_Instances_BitmapFilter_clone::Method
    = &Instances::fl_filters::BitmapFilter::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

BitmapFilter::BitmapFilter(InstanceTraits::Traits &t) : Object(t) {}

void BitmapFilter::clone(SPtr<BitmapFilter> &) {
    WARN_NOT_IMPLEMENTED("instance::BitmapFilter::clone");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *BitmapFilter::tit[1] = {
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo BitmapFilter::ti[1] = {
    {TFunc_Instances_BitmapFilter_clone::Func, &BitmapFilter::tit[0], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

BitmapFilter::BitmapFilter(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void BitmapFilter::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<BitmapFilter &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

BitmapFilter::BitmapFilter(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> BitmapFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BitmapFilter(vm, AS3::fl_filters::BitmapFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::BitmapFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo BitmapFilterTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_filters::BitmapFilter::InstanceType),
    0, 0, 1, 0,
    "BitmapFilter", "flash.filters", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo BitmapFilterCI = {
    &BitmapFilterTI,
    ClassTraits::fl_filters::BitmapFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::BitmapFilter::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters {

BitmapFilterQuality::BitmapFilterQuality(ClassTraits::Traits &t) :
    Class(t), HIGH(3), LOW(1), MEDIUM(2) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

const MemberInfo BitmapFilterQuality::mi[3] = {
    {"HIGH", NULL, offsetof(Classes::fl_filters::BitmapFilterQuality, HIGH), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"LOW", NULL, offsetof(Classes::fl_filters::BitmapFilterQuality, LOW), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"MEDIUM", NULL, offsetof(Classes::fl_filters::BitmapFilterQuality, MEDIUM), Abc::NS_Public, SlotInfo::BT_Int, 1},
};

BitmapFilterQuality::BitmapFilterQuality(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> BitmapFilterQuality::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BitmapFilterQuality(vm, AS3::fl_filters::BitmapFilterQualityCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::BitmapFilterQualityCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo BitmapFilterQualityTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::BitmapFilterQuality::InstanceType),
    0, 3, 0, 0,
    "BitmapFilterQuality", "flash.filters", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo BitmapFilterQualityCI = {
    &BitmapFilterQualityTI,
    ClassTraits::fl_filters::BitmapFilterQuality::MakeClassTraits,
    NULL,
    ClassTraits::fl_filters::BitmapFilterQuality::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters {

BitmapFilterType::BitmapFilterType(ClassTraits::Traits &t) :
    Class(t), FULL("full"), INNER("inner"), OUTER("outer") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

const MemberInfo BitmapFilterType::mi[3] = {
    {"FULL", NULL, offsetof(Classes::fl_filters::BitmapFilterType, FULL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"INNER", NULL, offsetof(Classes::fl_filters::BitmapFilterType, INNER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"OUTER", NULL, offsetof(Classes::fl_filters::BitmapFilterType, OUTER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

BitmapFilterType::BitmapFilterType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> BitmapFilterType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BitmapFilterType(vm, AS3::fl_filters::BitmapFilterTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::BitmapFilterTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo BitmapFilterTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::BitmapFilterType::InstanceType),
    0, 3, 0, 0,
    "BitmapFilterType", "flash.filters", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo BitmapFilterTypeCI = {
    &BitmapFilterTypeTI,
    ClassTraits::fl_filters::BitmapFilterType::MakeClassTraits,
    NULL,
    ClassTraits::fl_filters::BitmapFilterType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_filters::BlurFilter, Instances::fl_filters::BlurFilter::mid_blurXGet, double>
    TFunc_Instances_BlurFilter_blurXGet;
typedef ThunkFunc1<Instances::fl_filters::BlurFilter, Instances::fl_filters::BlurFilter::mid_blurXSet, const Value, double>
    TFunc_Instances_BlurFilter_blurXSet;
typedef ThunkFunc0<Instances::fl_filters::BlurFilter, Instances::fl_filters::BlurFilter::mid_blurYGet, double>
    TFunc_Instances_BlurFilter_blurYGet;
typedef ThunkFunc1<Instances::fl_filters::BlurFilter, Instances::fl_filters::BlurFilter::mid_blurYSet, const Value, double>
    TFunc_Instances_BlurFilter_blurYSet;
typedef ThunkFunc0<Instances::fl_filters::BlurFilter, Instances::fl_filters::BlurFilter::mid_qualityGet, long>
    TFunc_Instances_BlurFilter_qualityGet;
typedef ThunkFunc1<Instances::fl_filters::BlurFilter, Instances::fl_filters::BlurFilter::mid_qualitySet, const Value, long>
    TFunc_Instances_BlurFilter_qualitySet;
typedef ThunkFunc0<Instances::fl_filters::BlurFilter, Instances::fl_filters::BlurFilter::mid_clone,
                    SPtr<Instances::fl_filters::BitmapFilter>> TFunc_Instances_BlurFilter_clone;

template <> const TFunc_Instances_BlurFilter_blurXGet::TMethod TFunc_Instances_BlurFilter_blurXGet::Method
    = &Instances::fl_filters::BlurFilter::blurXGet;
template <> const TFunc_Instances_BlurFilter_blurXSet::TMethod TFunc_Instances_BlurFilter_blurXSet::Method
    = &Instances::fl_filters::BlurFilter::blurXSet;
template <> const TFunc_Instances_BlurFilter_blurYGet::TMethod TFunc_Instances_BlurFilter_blurYGet::Method
    = &Instances::fl_filters::BlurFilter::blurYGet;
template <> const TFunc_Instances_BlurFilter_blurYSet::TMethod TFunc_Instances_BlurFilter_blurYSet::Method
    = &Instances::fl_filters::BlurFilter::blurYSet;
template <> const TFunc_Instances_BlurFilter_qualityGet::TMethod TFunc_Instances_BlurFilter_qualityGet::Method
    = &Instances::fl_filters::BlurFilter::qualityGet;
template <> const TFunc_Instances_BlurFilter_qualitySet::TMethod TFunc_Instances_BlurFilter_qualitySet::Method
    = &Instances::fl_filters::BlurFilter::qualitySet;
template <> const TFunc_Instances_BlurFilter_clone::TMethod TFunc_Instances_BlurFilter_clone::Method
    = &Instances::fl_filters::BlurFilter::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

BlurFilter::BlurFilter(InstanceTraits::Traits &t) : BitmapFilter(t) {
    FilterData = *SF_NEW Render::BlurFilter();
}

void BlurFilter::blurXGet(double &result) {
    result = Render::TwipsToPixels(GetBlurFilterData()->GetParams().BlurX);
}

void BlurFilter::blurXSet(const Value &result, double value) {
    GetBlurFilterData()->GetParams().BlurX = Render::PixelsToTwips(static_cast<float>(value));
}

void BlurFilter::blurYGet(double &result) {
    result = Render::TwipsToPixels(GetBlurFilterData()->GetParams().BlurY);
}

void BlurFilter::blurYSet(const Value &result, double value) {
    GetBlurFilterData()->GetParams().BlurY = Render::PixelsToTwips(static_cast<float>(value));
}

void BlurFilter::qualityGet(long &result) {
    result = GetBlurFilterData()->GetParams().Passes;
}

void BlurFilter::qualitySet(const Value &result, long value) {
    GetBlurFilterData()->GetParams().Passes = Alg::Min<unsigned>(value, 15);
}

void BlurFilter::clone(SPtr<BitmapFilter> &result) {
    InstanceTraits::fl_filters::BlurFilter &tr = static_cast<InstanceTraits::fl_filters::BlurFilter &>(GetTraits());
    Pickable<BlurFilter> filter = tr.MakeInstance(tr);

    double blurX, blurY;
    long quality;
    blurXGet(blurX);
    blurYGet(blurY);
    qualityGet(quality);

    Value unused;
    filter->blurXSet(unused, blurX);
    filter->blurYSet(unused, blurY);
    filter->qualitySet(unused, quality);
    result = filter;
}

SPtr<BitmapFilter> BlurFilter::clone() {
    SPtr<BitmapFilter> result;
    clone(result);
    return result;
}

void BlurFilter::AS3Constructor(unsigned argc, const Value *argv) {
    Value unused;
    double blurX = 4.0;
    double blurY = 4.0;
    long quality = 1;

    if (argc >= 1 && !argv[0].Convert2Number(blurX))
        return;
    if (argc >= 2 && !argv[1].Convert2Number(blurY))
        return;
    if (argc >= 3 && !argv[2].Convert2Int32(quality))
        return;

    blurXSet(unused, blurX);
    blurYSet(unused, blurY);
    qualitySet(unused, static_cast<SInt16>(quality));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *BlurFilter::tit[10] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo BlurFilter::ti[7] = {
    {TFunc_Instances_BlurFilter_blurXGet::Func, &BlurFilter::tit[0], "blurX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BlurFilter_blurXSet::Func, &BlurFilter::tit[1], "blurX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BlurFilter_blurYGet::Func, &BlurFilter::tit[3], "blurY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BlurFilter_blurYSet::Func, &BlurFilter::tit[4], "blurY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BlurFilter_qualityGet::Func, &BlurFilter::tit[6], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BlurFilter_qualitySet::Func, &BlurFilter::tit[7], "quality", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BlurFilter_clone::Func, &BlurFilter::tit[9], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

BlurFilter::BlurFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

void BlurFilter::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<BlurFilter &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

BlurFilter::BlurFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> BlurFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BlurFilter(vm, AS3::fl_filters::BlurFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::BlurFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo BlurFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::BlurFilter::InstanceType),
    0, 0, 7, 0,
    "BlurFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo BlurFilterCI = {
    &BlurFilterTI,
    ClassTraits::fl_filters::BlurFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::BlurFilter::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_filters::ColorMatrixFilter, Instances::fl_filters::ColorMatrixFilter::mid_matrixGet,
                    SPtr<Instances::fl::Array>> TFunc_Instances_ColorMatrixFilter_matrixGet;
typedef ThunkFunc1<Instances::fl_filters::ColorMatrixFilter, Instances::fl_filters::ColorMatrixFilter::mid_matrixSet, const Value,
                    Instances::fl::Array *> TFunc_Instances_ColorMatrixFilter_matrixSet;
typedef ThunkFunc0<Instances::fl_filters::ColorMatrixFilter, Instances::fl_filters::ColorMatrixFilter::mid_clone,
                    SPtr<Instances::fl_filters::BitmapFilter>> TFunc_Instances_ColorMatrixFilter_clone;

template <> const TFunc_Instances_ColorMatrixFilter_matrixGet::TMethod TFunc_Instances_ColorMatrixFilter_matrixGet::Method
    = &Instances::fl_filters::ColorMatrixFilter::matrixGet;
template <> const TFunc_Instances_ColorMatrixFilter_matrixSet::TMethod TFunc_Instances_ColorMatrixFilter_matrixSet::Method
    = &Instances::fl_filters::ColorMatrixFilter::matrixSet;
template <> const TFunc_Instances_ColorMatrixFilter_clone::TMethod TFunc_Instances_ColorMatrixFilter_clone::Method
    = &Instances::fl_filters::ColorMatrixFilter::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

ColorMatrixFilter::ColorMatrixFilter(InstanceTraits::Traits &t) : BitmapFilter(t) {
    FilterData = *SF_NEW Render::ColorMatrixFilter();
}

void ColorMatrixFilter::matrixGet(SPtr<fl::Array> &result) {
    SPtr<fl::Array> matrix = GetVM().MakeArray();
    matrix->Resize(20);
    const Render::ColorMatrixFilter &data = *GetColorMatrixFilterData();
    for (unsigned i = 0; i < 20; ++i) {
        // The last column of the matrix stands behind the others.
        Value value;
        if (i % 5 == 0 && i != 0)
            value.SetNumber(data[i / 5 + 16]);
        else
            value.SetNumber(data[i - i / 5]);
        matrix->Set(i, value);
    }
    result = matrix;
}

void ColorMatrixFilter::matrixSet(const Value &result, fl::Array *value) {
    if (!value)
        return;

    Render::ColorMatrixFilter &data = *GetColorMatrixFilterData();
    for (unsigned i = 0; i < value->GetSize(); ++i) {
        double number;
        if (!value->At(i).Convert2Number(number))
            return;
        if (i >= 20)
            continue;
        if (i % 5 == 4)
            data[i / 5 + 16] = static_cast<float>(number) / 255.0f;
        else
            data[i - i / 5] = static_cast<float>(number);
    }
}

void ColorMatrixFilter::clone(SPtr<BitmapFilter> &result) {
    InstanceTraits::fl_filters::ColorMatrixFilter &tr = static_cast<InstanceTraits::fl_filters::ColorMatrixFilter &>(GetTraits());
    Pickable<ColorMatrixFilter> filter = tr.MakeInstance(tr);

    SPtr<fl::Array> matrix;
    Value unused;
    matrixGet(matrix);
    filter->matrixSet(unused, matrix);
    result = filter;
}

SPtr<fl::Array> ColorMatrixFilter::matrixGet() {
    SPtr<fl::Array> result;
    matrixGet(result);
    return result;
}

SPtr<BitmapFilter> ColorMatrixFilter::clone() {
    SPtr<BitmapFilter> result;
    clone(result);
    return result;
}

void ColorMatrixFilter::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc > 0 && IsValidArrayObject(argv[0])) {
        Value unused;
        matrixSet(unused, static_cast<fl::Array *>(argv[0].GetObject()));
    }
}

bool ColorMatrixFilter::IsValidArrayObject(const Value &value) const {
    bool valid = false;
    if (value.IsObject() && value.GetObject()) {
        const Traits &tr = value.GetObject()->GetTraits();
        if (tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits())
            valid = true;
    }
    return valid;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *ColorMatrixFilter::tit[4] = {
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo ColorMatrixFilter::ti[3] = {
    {TFunc_Instances_ColorMatrixFilter_matrixGet::Func, &ColorMatrixFilter::tit[0], "matrix", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_ColorMatrixFilter_matrixSet::Func, &ColorMatrixFilter::tit[1], "matrix", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_ColorMatrixFilter_clone::Func, &ColorMatrixFilter::tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

ColorMatrixFilter::ColorMatrixFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

void ColorMatrixFilter::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ColorMatrixFilter &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

ColorMatrixFilter::ColorMatrixFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> ColorMatrixFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ColorMatrixFilter(vm, AS3::fl_filters::ColorMatrixFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::ColorMatrixFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo ColorMatrixFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::ColorMatrixFilter::InstanceType),
    0, 0, 3, 0,
    "ColorMatrixFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo ColorMatrixFilterCI = {
    &ColorMatrixFilterTI,
    ClassTraits::fl_filters::ColorMatrixFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::ColorMatrixFilter::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

ConvolutionFilter::ConvolutionFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> ConvolutionFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ConvolutionFilter(vm, AS3::fl_filters::ConvolutionFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::ConvolutionFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *ConvolutionFilter_tit[28] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo ConvolutionFilter_ti[19] = {
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[0], "alpha", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[1], "alpha", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[3], "bias", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[4], "bias", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[6], "clamp", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[7], "clamp", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[9], "color", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[10], "color", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[12], "divisor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[13], "divisor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[15], "matrix", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[16], "matrix", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[18], "matrixX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[19], "matrixX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[21], "matrixY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[22], "matrixY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[24], "preserveAlpha", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[25], "preserveAlpha", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ConvolutionFilter_tit[27], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo ConvolutionFilterTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_filters::ConvolutionFilter::InstanceType),
    0, 0, 19, 0,
    "ConvolutionFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo ConvolutionFilterCI = {
    &ConvolutionFilterTI,
    ClassTraits::fl_filters::ConvolutionFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::ConvolutionFilter_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_alphaGet, double>
    TFunc_Instances_DisplacementMapFilter_alphaGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_alphaSet,
                    const Value, double> TFunc_Instances_DisplacementMapFilter_alphaSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_colorGet,
                    unsigned long> TFunc_Instances_DisplacementMapFilter_colorGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_colorSet,
                    const Value, unsigned long> TFunc_Instances_DisplacementMapFilter_colorSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_componentXGet,
                    unsigned long> TFunc_Instances_DisplacementMapFilter_componentXGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_componentXSet,
                    const Value, unsigned long> TFunc_Instances_DisplacementMapFilter_componentXSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_componentYGet,
                    unsigned long> TFunc_Instances_DisplacementMapFilter_componentYGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_componentYSet,
                    const Value, unsigned long> TFunc_Instances_DisplacementMapFilter_componentYSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_mapBitmapGet,
                    SPtr<Instances::fl_display::BitmapData>> TFunc_Instances_DisplacementMapFilter_mapBitmapGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_mapBitmapSet,
                    const Value, Instances::fl_display::BitmapData *> TFunc_Instances_DisplacementMapFilter_mapBitmapSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_mapPointGet,
                    SPtr<Instances::fl_geom::Point>> TFunc_Instances_DisplacementMapFilter_mapPointGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_mapPointSet,
                    const Value, Instances::fl_geom::Point *> TFunc_Instances_DisplacementMapFilter_mapPointSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_modeGet, ASString>
    TFunc_Instances_DisplacementMapFilter_modeGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_modeSet, const Value,
                    const ASString &> TFunc_Instances_DisplacementMapFilter_modeSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_scaleXGet, double>
    TFunc_Instances_DisplacementMapFilter_scaleXGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_scaleXSet,
                    const Value, double> TFunc_Instances_DisplacementMapFilter_scaleXSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_scaleYGet, double>
    TFunc_Instances_DisplacementMapFilter_scaleYGet;
typedef ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_scaleYSet,
                    const Value, double> TFunc_Instances_DisplacementMapFilter_scaleYSet;
typedef ThunkFunc0<Instances::fl_filters::DisplacementMapFilter, Instances::fl_filters::DisplacementMapFilter::mid_clone,
                    SPtr<Instances::fl_filters::BitmapFilter>> TFunc_Instances_DisplacementMapFilter_clone;

template <> const TFunc_Instances_DisplacementMapFilter_alphaGet::TMethod TFunc_Instances_DisplacementMapFilter_alphaGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::alphaGet;
template <> const TFunc_Instances_DisplacementMapFilter_alphaSet::TMethod TFunc_Instances_DisplacementMapFilter_alphaSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::alphaSet;
template <> const TFunc_Instances_DisplacementMapFilter_colorGet::TMethod TFunc_Instances_DisplacementMapFilter_colorGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::colorGet;
template <> const TFunc_Instances_DisplacementMapFilter_colorSet::TMethod TFunc_Instances_DisplacementMapFilter_colorSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::colorSet;
template <> const TFunc_Instances_DisplacementMapFilter_componentXGet::TMethod TFunc_Instances_DisplacementMapFilter_componentXGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::componentXGet;
template <> const TFunc_Instances_DisplacementMapFilter_componentXSet::TMethod TFunc_Instances_DisplacementMapFilter_componentXSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::componentXSet;
template <> const TFunc_Instances_DisplacementMapFilter_componentYGet::TMethod TFunc_Instances_DisplacementMapFilter_componentYGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::componentYGet;
template <> const TFunc_Instances_DisplacementMapFilter_componentYSet::TMethod TFunc_Instances_DisplacementMapFilter_componentYSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::componentYSet;
template <> const TFunc_Instances_DisplacementMapFilter_mapBitmapGet::TMethod TFunc_Instances_DisplacementMapFilter_mapBitmapGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::mapBitmapGet;
template <> const TFunc_Instances_DisplacementMapFilter_mapBitmapSet::TMethod TFunc_Instances_DisplacementMapFilter_mapBitmapSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::mapBitmapSet;
template <> const TFunc_Instances_DisplacementMapFilter_mapPointGet::TMethod TFunc_Instances_DisplacementMapFilter_mapPointGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::mapPointGet;
template <> const TFunc_Instances_DisplacementMapFilter_mapPointSet::TMethod TFunc_Instances_DisplacementMapFilter_mapPointSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::mapPointSet;
template <> const TFunc_Instances_DisplacementMapFilter_modeGet::TMethod TFunc_Instances_DisplacementMapFilter_modeGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::modeGet;
template <> const TFunc_Instances_DisplacementMapFilter_modeSet::TMethod TFunc_Instances_DisplacementMapFilter_modeSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::modeSet;
template <> const TFunc_Instances_DisplacementMapFilter_scaleXGet::TMethod TFunc_Instances_DisplacementMapFilter_scaleXGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::scaleXGet;
template <> const TFunc_Instances_DisplacementMapFilter_scaleXSet::TMethod TFunc_Instances_DisplacementMapFilter_scaleXSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::scaleXSet;
template <> const TFunc_Instances_DisplacementMapFilter_scaleYGet::TMethod TFunc_Instances_DisplacementMapFilter_scaleYGet::Method
    = &Instances::fl_filters::DisplacementMapFilter::scaleYGet;
template <> const TFunc_Instances_DisplacementMapFilter_scaleYSet::TMethod TFunc_Instances_DisplacementMapFilter_scaleYSet::Method
    = &Instances::fl_filters::DisplacementMapFilter::scaleYSet;
template <> const TFunc_Instances_DisplacementMapFilter_clone::TMethod TFunc_Instances_DisplacementMapFilter_clone::Method
    = &Instances::fl_filters::DisplacementMapFilter::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

DisplacementMapFilter::DisplacementMapFilter(InstanceTraits::Traits &t) : BitmapFilter(t) {
    FilterData = *SF_NEW Render::DisplacementMapFilter();
}

void DisplacementMapFilter::alphaGet(double &result) {
    float alpha;
    GetDisplacementMapFilterData()->ColorValue.GetAlphaFloat(&alpha);
    result = alpha;
}

void DisplacementMapFilter::alphaSet(const Value &result, double value) {
    GetDisplacementMapFilterData()->ColorValue.SetAlphaFloat(static_cast<float>(value));
}

void DisplacementMapFilter::colorGet(unsigned long &result) {
    Render::Color color = GetDisplacementMapFilterData()->ColorValue;
    color.SetAlpha(0);
    result = color.ToColor32();
}

void DisplacementMapFilter::colorSet(const Value &result, unsigned long value) {
    const Render::Color color(value);
    GetDisplacementMapFilterData()->ColorValue.SetRGB(color.GetRed(), color.GetGreen(), color.GetBlue());
}

void DisplacementMapFilter::componentXGet(unsigned long &result) {
    result = FilterData[1].GetFilterType();
}

void DisplacementMapFilter::componentXSet(const Value &result, unsigned long value) {
    GetDisplacementMapFilterData()->ComponentX = static_cast<Render::DrawableImage::ChannelBits>(value);
}

void DisplacementMapFilter::componentYGet(unsigned long &result) {
    result = GetDisplacementMapFilterData()->ComponentY;
}

void DisplacementMapFilter::componentYSet(const Value &result, unsigned long value) {
    GetDisplacementMapFilterData()->ComponentY = static_cast<Render::DrawableImage::ChannelBits>(value);
}

void DisplacementMapFilter::mapBitmapGet(SPtr<fl_display::BitmapData> &result) {
    result = MapBitmap;
}

void DisplacementMapFilter::mapBitmapSet(const Value &result, fl_display::BitmapData *value) {
    MapBitmap = value;

    Render::DrawableImage *image = NULL;
    if (MapBitmap)
        image = value->getDrawableImageFromBitmapData(value);

    GetDisplacementMapFilterData()->DisplacementMap = image;
}

void DisplacementMapFilter::mapPointGet(SPtr<fl_geom::Point> &result) {
    const Render::DisplacementMapFilter &filter = *GetDisplacementMapFilterData();
    fl_geom::Point &point = *result;
    point.x = filter.MapPoint.x;
    point.y = filter.MapPoint.y;
}

void DisplacementMapFilter::mapPointSet(const Value &result, fl_geom::Point *value) {
    Render::DisplacementMapFilter *filter = GetDisplacementMapFilterData();
    if (value)
        filter->MapPoint = Render::Point<float>(static_cast<float>(value->x), static_cast<float>(value->y));
    else
        filter->MapPoint = Render::Point<float>(0);
}

void DisplacementMapFilter::scaleXGet(double &result) {
    result = GetDisplacementMapFilterData()->ScaleX;
}

void DisplacementMapFilter::scaleXSet(const Value &result, double value) {
    GetDisplacementMapFilterData()->ScaleX = static_cast<float>(value);
}

void DisplacementMapFilter::scaleYGet(double &result) {
    result = GetDisplacementMapFilterData()->ScaleY;
}

void DisplacementMapFilter::scaleYSet(const Value &result, double value) {
    GetDisplacementMapFilterData()->ScaleY = static_cast<float>(value);
}

SPtr<fl_display::BitmapData> DisplacementMapFilter::mapBitmapGet() {
    SPtr<fl_display::BitmapData> result;
    mapBitmapGet(result);
    return result;
}

SPtr<fl_geom::Point> DisplacementMapFilter::mapPointGet() {
    SPtr<fl_geom::Point> result;
    mapPointGet(result);
    return result;
}

SPtr<BitmapFilter> DisplacementMapFilter::clone() {
    SPtr<BitmapFilter> result;
    clone(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *DisplacementMapFilter::tit[28] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl_display::BitmapDataTI,
    NULL, &AS3::fl_display::BitmapDataTI,
    &AS3::fl_geom::PointTI,
    NULL, &AS3::fl_geom::PointTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo DisplacementMapFilter::ti[19] = {
    {TFunc_Instances_DisplacementMapFilter_alphaGet::Func, &DisplacementMapFilter::tit[0], "alpha", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_alphaSet::Func, &DisplacementMapFilter::tit[1], "alpha", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_colorGet::Func, &DisplacementMapFilter::tit[3], "color", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_colorSet::Func, &DisplacementMapFilter::tit[4], "color", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_componentXGet::Func, &DisplacementMapFilter::tit[6], "componentX", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_componentXSet::Func, &DisplacementMapFilter::tit[7], "componentX", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_componentYGet::Func, &DisplacementMapFilter::tit[9], "componentY", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_componentYSet::Func, &DisplacementMapFilter::tit[10], "componentY", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_mapBitmapGet::Func, &DisplacementMapFilter::tit[12], "mapBitmap", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_mapBitmapSet::Func, &DisplacementMapFilter::tit[13], "mapBitmap", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_mapPointGet::Func, &DisplacementMapFilter::tit[15], "mapPoint", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_mapPointSet::Func, &DisplacementMapFilter::tit[16], "mapPoint", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_modeGet::Func, &DisplacementMapFilter::tit[18], "mode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_DisplacementMapFilter_modeSet::Func, &DisplacementMapFilter::tit[19], "mode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_DisplacementMapFilter_scaleXGet::Func, &DisplacementMapFilter::tit[21], "scaleX", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_scaleXSet::Func, &DisplacementMapFilter::tit[22], "scaleX", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_scaleYGet::Func, &DisplacementMapFilter::tit[24], "scaleY", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_scaleYSet::Func, &DisplacementMapFilter::tit[25], "scaleY", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_DisplacementMapFilter_clone::Func, &DisplacementMapFilter::tit[27], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

DisplacementMapFilter::DisplacementMapFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

void DisplacementMapFilter::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<DisplacementMapFilter &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

DisplacementMapFilter::DisplacementMapFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> DisplacementMapFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DisplacementMapFilter(vm, AS3::fl_filters::DisplacementMapFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::DisplacementMapFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo DisplacementMapFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::DisplacementMapFilter::InstanceType),
    0, 0, 19, 0,
    "DisplacementMapFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo DisplacementMapFilterCI = {
    &DisplacementMapFilterTI,
    ClassTraits::fl_filters::DisplacementMapFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::DisplacementMapFilter::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters {

DisplacementMapFilterMode::DisplacementMapFilterMode(ClassTraits::Traits &t) :
    Class(t), CLAMP("clamp"), COLOR("color"), IGNORE("ignore"), WRAP("wrap") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

const MemberInfo DisplacementMapFilterMode::mi[4] = {
    {"CLAMP", NULL, offsetof(Classes::fl_filters::DisplacementMapFilterMode, CLAMP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"COLOR", NULL, offsetof(Classes::fl_filters::DisplacementMapFilterMode, COLOR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"IGNORE", NULL, offsetof(Classes::fl_filters::DisplacementMapFilterMode, IGNORE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"WRAP", NULL, offsetof(Classes::fl_filters::DisplacementMapFilterMode, WRAP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

DisplacementMapFilterMode::DisplacementMapFilterMode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> DisplacementMapFilterMode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DisplacementMapFilterMode(vm, AS3::fl_filters::DisplacementMapFilterModeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::DisplacementMapFilterModeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo DisplacementMapFilterModeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::DisplacementMapFilterMode::InstanceType),
    0, 4, 0, 0,
    "DisplacementMapFilterMode", "flash.filters", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo DisplacementMapFilterModeCI = {
    &DisplacementMapFilterModeTI,
    ClassTraits::fl_filters::DisplacementMapFilterMode::MakeClassTraits,
    NULL,
    ClassTraits::fl_filters::DisplacementMapFilterMode::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_alphaGet, double>
    TFunc_Instances_DropShadowFilter_alphaGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_alphaSet, const Value, double>
    TFunc_Instances_DropShadowFilter_alphaSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_angleGet, double>
    TFunc_Instances_DropShadowFilter_angleGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_angleSet, const Value, double>
    TFunc_Instances_DropShadowFilter_angleSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_blurXGet, double>
    TFunc_Instances_DropShadowFilter_blurXGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_blurXSet, const Value, double>
    TFunc_Instances_DropShadowFilter_blurXSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_blurYGet, double>
    TFunc_Instances_DropShadowFilter_blurYGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_blurYSet, const Value, double>
    TFunc_Instances_DropShadowFilter_blurYSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_colorGet, unsigned long>
    TFunc_Instances_DropShadowFilter_colorGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_colorSet, const Value,
                    unsigned long> TFunc_Instances_DropShadowFilter_colorSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_distanceGet, double>
    TFunc_Instances_DropShadowFilter_distanceGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_distanceSet, const Value,
                    double> TFunc_Instances_DropShadowFilter_distanceSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_hideObjectGet, bool>
    TFunc_Instances_DropShadowFilter_hideObjectGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_hideObjectSet, const Value,
                    bool> TFunc_Instances_DropShadowFilter_hideObjectSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_innerGet, bool>
    TFunc_Instances_DropShadowFilter_innerGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_innerSet, const Value, bool>
    TFunc_Instances_DropShadowFilter_innerSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_knockoutGet, bool>
    TFunc_Instances_DropShadowFilter_knockoutGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_knockoutSet, const Value, bool>
    TFunc_Instances_DropShadowFilter_knockoutSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_qualityGet, long>
    TFunc_Instances_DropShadowFilter_qualityGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_qualitySet, const Value, long>
    TFunc_Instances_DropShadowFilter_qualitySet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_strengthGet, double>
    TFunc_Instances_DropShadowFilter_strengthGet;
typedef ThunkFunc1<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_strengthSet, const Value,
                    double> TFunc_Instances_DropShadowFilter_strengthSet;
typedef ThunkFunc0<Instances::fl_filters::DropShadowFilter, Instances::fl_filters::DropShadowFilter::mid_clone,
                    SPtr<Instances::fl_filters::BitmapFilter>> TFunc_Instances_DropShadowFilter_clone;

template <> const TFunc_Instances_DropShadowFilter_alphaGet::TMethod TFunc_Instances_DropShadowFilter_alphaGet::Method
    = &Instances::fl_filters::DropShadowFilter::alphaGet;
template <> const TFunc_Instances_DropShadowFilter_alphaSet::TMethod TFunc_Instances_DropShadowFilter_alphaSet::Method
    = &Instances::fl_filters::DropShadowFilter::alphaSet;
template <> const TFunc_Instances_DropShadowFilter_angleGet::TMethod TFunc_Instances_DropShadowFilter_angleGet::Method
    = &Instances::fl_filters::DropShadowFilter::angleGet;
template <> const TFunc_Instances_DropShadowFilter_angleSet::TMethod TFunc_Instances_DropShadowFilter_angleSet::Method
    = &Instances::fl_filters::DropShadowFilter::angleSet;
template <> const TFunc_Instances_DropShadowFilter_blurXGet::TMethod TFunc_Instances_DropShadowFilter_blurXGet::Method
    = &Instances::fl_filters::DropShadowFilter::blurXGet;
template <> const TFunc_Instances_DropShadowFilter_blurXSet::TMethod TFunc_Instances_DropShadowFilter_blurXSet::Method
    = &Instances::fl_filters::DropShadowFilter::blurXSet;
template <> const TFunc_Instances_DropShadowFilter_blurYGet::TMethod TFunc_Instances_DropShadowFilter_blurYGet::Method
    = &Instances::fl_filters::DropShadowFilter::blurYGet;
template <> const TFunc_Instances_DropShadowFilter_blurYSet::TMethod TFunc_Instances_DropShadowFilter_blurYSet::Method
    = &Instances::fl_filters::DropShadowFilter::blurYSet;
template <> const TFunc_Instances_DropShadowFilter_colorGet::TMethod TFunc_Instances_DropShadowFilter_colorGet::Method
    = &Instances::fl_filters::DropShadowFilter::colorGet;
template <> const TFunc_Instances_DropShadowFilter_colorSet::TMethod TFunc_Instances_DropShadowFilter_colorSet::Method
    = &Instances::fl_filters::DropShadowFilter::colorSet;
template <> const TFunc_Instances_DropShadowFilter_distanceGet::TMethod TFunc_Instances_DropShadowFilter_distanceGet::Method
    = &Instances::fl_filters::DropShadowFilter::distanceGet;
template <> const TFunc_Instances_DropShadowFilter_distanceSet::TMethod TFunc_Instances_DropShadowFilter_distanceSet::Method
    = &Instances::fl_filters::DropShadowFilter::distanceSet;
template <> const TFunc_Instances_DropShadowFilter_hideObjectGet::TMethod TFunc_Instances_DropShadowFilter_hideObjectGet::Method
    = &Instances::fl_filters::DropShadowFilter::hideObjectGet;
template <> const TFunc_Instances_DropShadowFilter_hideObjectSet::TMethod TFunc_Instances_DropShadowFilter_hideObjectSet::Method
    = &Instances::fl_filters::DropShadowFilter::hideObjectSet;
template <> const TFunc_Instances_DropShadowFilter_innerGet::TMethod TFunc_Instances_DropShadowFilter_innerGet::Method
    = &Instances::fl_filters::DropShadowFilter::innerGet;
template <> const TFunc_Instances_DropShadowFilter_innerSet::TMethod TFunc_Instances_DropShadowFilter_innerSet::Method
    = &Instances::fl_filters::DropShadowFilter::innerSet;
template <> const TFunc_Instances_DropShadowFilter_knockoutGet::TMethod TFunc_Instances_DropShadowFilter_knockoutGet::Method
    = &Instances::fl_filters::DropShadowFilter::knockoutGet;
template <> const TFunc_Instances_DropShadowFilter_knockoutSet::TMethod TFunc_Instances_DropShadowFilter_knockoutSet::Method
    = &Instances::fl_filters::DropShadowFilter::knockoutSet;
template <> const TFunc_Instances_DropShadowFilter_qualityGet::TMethod TFunc_Instances_DropShadowFilter_qualityGet::Method
    = &Instances::fl_filters::DropShadowFilter::qualityGet;
template <> const TFunc_Instances_DropShadowFilter_qualitySet::TMethod TFunc_Instances_DropShadowFilter_qualitySet::Method
    = &Instances::fl_filters::DropShadowFilter::qualitySet;
template <> const TFunc_Instances_DropShadowFilter_strengthGet::TMethod TFunc_Instances_DropShadowFilter_strengthGet::Method
    = &Instances::fl_filters::DropShadowFilter::strengthGet;
template <> const TFunc_Instances_DropShadowFilter_strengthSet::TMethod TFunc_Instances_DropShadowFilter_strengthSet::Method
    = &Instances::fl_filters::DropShadowFilter::strengthSet;
template <> const TFunc_Instances_DropShadowFilter_clone::TMethod TFunc_Instances_DropShadowFilter_clone::Method
    = &Instances::fl_filters::DropShadowFilter::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

DropShadowFilter::DropShadowFilter(InstanceTraits::Traits &t) : BitmapFilter(t) {
    FilterData = *SF_NEW Render::ShadowFilter();
}

void DropShadowFilter::alphaGet(double &result) {
    result = GetShadowFilterData()->GetParams().Colors[0].GetAlpha() / 255.0;
}

void DropShadowFilter::alphaSet(const Value &result, double value) {
    GetShadowFilterData()->GetParams().Colors[0].SetAlpha(static_cast<UByte>(value * 255.0));
}

void DropShadowFilter::angleGet(double &result) {
    result = GetShadowFilterData()->GetAngle() * 180.0 / 3.14159265358979323846;
}

void DropShadowFilter::angleSet(const Value &result, double value) {
    const float distance = GetShadowFilterData()->GetDistance();
    GetShadowFilterData()->SetAngleDistance(static_cast<float>(static_cast<float>(value) * 3.14159265358979323846 / 180.0), distance);
}

void DropShadowFilter::blurXGet(double &result) {
    result = Render::TwipsToPixels(GetShadowFilterData()->GetParams().BlurX);
}

void DropShadowFilter::blurXSet(const Value &result, double value) {
    GetShadowFilterData()->GetParams().BlurX = Render::PixelsToTwips(static_cast<float>(value));
}

void DropShadowFilter::blurYGet(double &result) {
    result = Render::TwipsToPixels(GetShadowFilterData()->GetParams().BlurY);
}

void DropShadowFilter::blurYSet(const Value &result, double value) {
    GetShadowFilterData()->GetParams().BlurY = Render::PixelsToTwips(static_cast<float>(value));
}

void DropShadowFilter::colorGet(unsigned long &result) {
    result = GetShadowFilterData()->GetParams().Colors[0].Raw & 0xFFFFFF;
}

void DropShadowFilter::colorSet(const Value &result, unsigned long value) {
    Render::Color &color = GetShadowFilterData()->GetParams().Colors[0];
    const UByte alpha = color.GetAlpha();
    color.Raw = value;
    color.SetAlpha(alpha);
}

void DropShadowFilter::distanceGet(double &result) {
    result = Render::TwipsToPixels(GetShadowFilterData()->GetDistance());
}

void DropShadowFilter::distanceSet(const Value &result, double value) {
    const float angle = GetShadowFilterData()->GetAngle();
    GetShadowFilterData()->SetAngleDistance(angle, Render::PixelsToTwips(static_cast<float>(value)));
}

void DropShadowFilter::hideObjectGet(bool &result) {
    result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_HideObject) ? true : false;
}

void DropShadowFilter::hideObjectSet(const Value &result, bool value) {
    GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams::Mode_HideObject : 0;
}

void DropShadowFilter::innerGet(bool &result) {
    result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_Inner) ? true : false;
}

void DropShadowFilter::innerSet(const Value &result, bool value) {
    GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams::Mode_Inner : 0;
}

void DropShadowFilter::knockoutGet(bool &result) {
    result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_Knockout) ? true : false;
}

void DropShadowFilter::knockoutSet(const Value &result, bool value) {
    GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams::Mode_Knockout : 0;
}

void DropShadowFilter::qualityGet(long &result) {
    result = GetShadowFilterData()->GetParams().Passes;
}

void DropShadowFilter::qualitySet(const Value &result, long value) {
    GetShadowFilterData()->GetParams().Passes = Alg::Min<unsigned>(value, 15);
}

void DropShadowFilter::strengthGet(double &result) {
    result = GetShadowFilterData()->GetParams().Strength;
}

void DropShadowFilter::strengthSet(const Value &result, double value) {
    GetShadowFilterData()->GetParams().Strength = static_cast<float>(value);
}

void DropShadowFilter::clone(SPtr<BitmapFilter> &result) {
    InstanceTraits::fl_filters::DropShadowFilter &tr = static_cast<InstanceTraits::fl_filters::DropShadowFilter &>(GetTraits());
    Pickable<DropShadowFilter> filter = tr.MakeInstance(tr);

    double distance, angle, alpha, blurX, blurY, strength;
    unsigned long color;
    long quality;
    bool inner, knockout, hideObject;
    distanceGet(distance);
    angleGet(angle);
    colorGet(color);
    alphaGet(alpha);
    blurXGet(blurX);
    blurYGet(blurY);
    strengthGet(strength);
    qualityGet(quality);
    innerGet(inner);
    knockoutGet(knockout);
    hideObjectGet(hideObject);

    Value unused;
    filter->distanceSet(unused, distance);
    filter->angleSet(unused, angle);
    filter->colorSet(unused, color);
    filter->alphaSet(unused, alpha);
    filter->blurXSet(unused, blurX);
    filter->blurYSet(unused, blurY);
    filter->strengthSet(unused, strength);
    filter->qualitySet(unused, quality);
    filter->innerSet(unused, inner);
    filter->knockoutSet(unused, knockout);
    filter->hideObjectSet(unused, hideObject);
    result = filter;
}

SPtr<BitmapFilter> DropShadowFilter::clone() {
    SPtr<BitmapFilter> result;
    clone(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *DropShadowFilter::tit[34] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo DropShadowFilter::ti[23] = {
    {TFunc_Instances_DropShadowFilter_alphaGet::Func, &DropShadowFilter::tit[0], "alpha", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_alphaSet::Func, &DropShadowFilter::tit[1], "alpha", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_angleGet::Func, &DropShadowFilter::tit[3], "angle", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_angleSet::Func, &DropShadowFilter::tit[4], "angle", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_blurXGet::Func, &DropShadowFilter::tit[6], "blurX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_blurXSet::Func, &DropShadowFilter::tit[7], "blurX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_blurYGet::Func, &DropShadowFilter::tit[9], "blurY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_blurYSet::Func, &DropShadowFilter::tit[10], "blurY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_colorGet::Func, &DropShadowFilter::tit[12], "color", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_colorSet::Func, &DropShadowFilter::tit[13], "color", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_distanceGet::Func, &DropShadowFilter::tit[15], "distance", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_DropShadowFilter_distanceSet::Func, &DropShadowFilter::tit[16], "distance", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_DropShadowFilter_hideObjectGet::Func, &DropShadowFilter::tit[18], "hideObject", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_hideObjectSet::Func, &DropShadowFilter::tit[19], "hideObject", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_innerGet::Func, &DropShadowFilter::tit[21], "inner", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_innerSet::Func, &DropShadowFilter::tit[22], "inner", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DropShadowFilter_knockoutGet::Func, &DropShadowFilter::tit[24], "knockout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_DropShadowFilter_knockoutSet::Func, &DropShadowFilter::tit[25], "knockout", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_DropShadowFilter_qualityGet::Func, &DropShadowFilter::tit[27], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DropShadowFilter_qualitySet::Func, &DropShadowFilter::tit[28], "quality", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DropShadowFilter_strengthGet::Func, &DropShadowFilter::tit[30], "strength", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_DropShadowFilter_strengthSet::Func, &DropShadowFilter::tit[31], "strength", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_DropShadowFilter_clone::Func, &DropShadowFilter::tit[33], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

DropShadowFilter::DropShadowFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

void DropShadowFilter::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<DropShadowFilter &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

DropShadowFilter::DropShadowFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> DropShadowFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DropShadowFilter(vm, AS3::fl_filters::DropShadowFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::DropShadowFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo DropShadowFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::DropShadowFilter::InstanceType),
    0, 0, 23, 0,
    "DropShadowFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo DropShadowFilterCI = {
    &DropShadowFilterTI,
    ClassTraits::fl_filters::DropShadowFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::DropShadowFilter::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_alphaGet, double>
    TFunc_Instances_GlowFilter_alphaGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_alphaSet, const Value, double>
    TFunc_Instances_GlowFilter_alphaSet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_blurXGet, double>
    TFunc_Instances_GlowFilter_blurXGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_blurXSet, const Value, double>
    TFunc_Instances_GlowFilter_blurXSet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_blurYGet, double>
    TFunc_Instances_GlowFilter_blurYGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_blurYSet, const Value, double>
    TFunc_Instances_GlowFilter_blurYSet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_colorGet, unsigned long>
    TFunc_Instances_GlowFilter_colorGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_colorSet, const Value, unsigned long>
    TFunc_Instances_GlowFilter_colorSet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_innerGet, bool>
    TFunc_Instances_GlowFilter_innerGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_innerSet, const Value, bool>
    TFunc_Instances_GlowFilter_innerSet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_knockoutGet, bool>
    TFunc_Instances_GlowFilter_knockoutGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_knockoutSet, const Value, bool>
    TFunc_Instances_GlowFilter_knockoutSet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_qualityGet, long>
    TFunc_Instances_GlowFilter_qualityGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_qualitySet, const Value, long>
    TFunc_Instances_GlowFilter_qualitySet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_strengthGet, double>
    TFunc_Instances_GlowFilter_strengthGet;
typedef ThunkFunc1<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_strengthSet, const Value, double>
    TFunc_Instances_GlowFilter_strengthSet;
typedef ThunkFunc0<Instances::fl_filters::GlowFilter, Instances::fl_filters::GlowFilter::mid_clone,
                    SPtr<Instances::fl_filters::BitmapFilter>> TFunc_Instances_GlowFilter_clone;

template <> const TFunc_Instances_GlowFilter_alphaGet::TMethod TFunc_Instances_GlowFilter_alphaGet::Method
    = &Instances::fl_filters::GlowFilter::alphaGet;
template <> const TFunc_Instances_GlowFilter_alphaSet::TMethod TFunc_Instances_GlowFilter_alphaSet::Method
    = &Instances::fl_filters::GlowFilter::alphaSet;
template <> const TFunc_Instances_GlowFilter_blurXGet::TMethod TFunc_Instances_GlowFilter_blurXGet::Method
    = &Instances::fl_filters::GlowFilter::blurXGet;
template <> const TFunc_Instances_GlowFilter_blurXSet::TMethod TFunc_Instances_GlowFilter_blurXSet::Method
    = &Instances::fl_filters::GlowFilter::blurXSet;
template <> const TFunc_Instances_GlowFilter_blurYGet::TMethod TFunc_Instances_GlowFilter_blurYGet::Method
    = &Instances::fl_filters::GlowFilter::blurYGet;
template <> const TFunc_Instances_GlowFilter_blurYSet::TMethod TFunc_Instances_GlowFilter_blurYSet::Method
    = &Instances::fl_filters::GlowFilter::blurYSet;
template <> const TFunc_Instances_GlowFilter_colorGet::TMethod TFunc_Instances_GlowFilter_colorGet::Method
    = &Instances::fl_filters::GlowFilter::colorGet;
template <> const TFunc_Instances_GlowFilter_colorSet::TMethod TFunc_Instances_GlowFilter_colorSet::Method
    = &Instances::fl_filters::GlowFilter::colorSet;
template <> const TFunc_Instances_GlowFilter_innerGet::TMethod TFunc_Instances_GlowFilter_innerGet::Method
    = &Instances::fl_filters::GlowFilter::innerGet;
template <> const TFunc_Instances_GlowFilter_innerSet::TMethod TFunc_Instances_GlowFilter_innerSet::Method
    = &Instances::fl_filters::GlowFilter::innerSet;
template <> const TFunc_Instances_GlowFilter_knockoutGet::TMethod TFunc_Instances_GlowFilter_knockoutGet::Method
    = &Instances::fl_filters::GlowFilter::knockoutGet;
template <> const TFunc_Instances_GlowFilter_knockoutSet::TMethod TFunc_Instances_GlowFilter_knockoutSet::Method
    = &Instances::fl_filters::GlowFilter::knockoutSet;
template <> const TFunc_Instances_GlowFilter_qualityGet::TMethod TFunc_Instances_GlowFilter_qualityGet::Method
    = &Instances::fl_filters::GlowFilter::qualityGet;
template <> const TFunc_Instances_GlowFilter_qualitySet::TMethod TFunc_Instances_GlowFilter_qualitySet::Method
    = &Instances::fl_filters::GlowFilter::qualitySet;
template <> const TFunc_Instances_GlowFilter_strengthGet::TMethod TFunc_Instances_GlowFilter_strengthGet::Method
    = &Instances::fl_filters::GlowFilter::strengthGet;
template <> const TFunc_Instances_GlowFilter_strengthSet::TMethod TFunc_Instances_GlowFilter_strengthSet::Method
    = &Instances::fl_filters::GlowFilter::strengthSet;
template <> const TFunc_Instances_GlowFilter_clone::TMethod TFunc_Instances_GlowFilter_clone::Method
    = &Instances::fl_filters::GlowFilter::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {

GlowFilter::GlowFilter(InstanceTraits::Traits &t) : BitmapFilter(t) {
    FilterData = *SF_NEW Render::GlowFilter();
}

void GlowFilter::alphaGet(double &result) {
    result = GetGlowFilterData()->GetParams().Colors[0].GetAlpha() / 255.0;
}

void GlowFilter::alphaSet(const Value &result, double value) {
    GetGlowFilterData()->GetParams().Colors[0].SetAlpha(static_cast<UByte>(value * 255.0));
}

void GlowFilter::blurXGet(double &result) {
    result = Render::TwipsToPixels(GetGlowFilterData()->GetParams().BlurX);
}

void GlowFilter::blurXSet(const Value &result, double value) {
    GetGlowFilterData()->GetParams().BlurX = Render::PixelsToTwips(static_cast<float>(value));
}

void GlowFilter::blurYGet(double &result) {
    result = Render::TwipsToPixels(GetGlowFilterData()->GetParams().BlurY);
}

void GlowFilter::blurYSet(const Value &result, double value) {
    GetGlowFilterData()->GetParams().BlurY = Render::PixelsToTwips(static_cast<float>(value));
}

void GlowFilter::colorGet(unsigned long &result) {
    result = GetGlowFilterData()->GetParams().Colors[0].Raw & 0xFFFFFF;
}

void GlowFilter::colorSet(const Value &result, unsigned long value) {
    Render::Color &color = GetGlowFilterData()->GetParams().Colors[0];
    const UByte alpha = color.GetAlpha();
    color.Raw = value;
    color.SetAlpha(alpha);
}

void GlowFilter::innerGet(bool &result) {
    result = (GetGlowFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_Inner) ? true : false;
}

void GlowFilter::innerSet(const Value &result, bool value) {
    GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams::Mode_Inner : 0;
}

void GlowFilter::knockoutGet(bool &result) {
    result = (GetGlowFilterData()->GetParams().Mode & Render::BlurFilterParams::Mode_Knockout) ? true : false;
}

void GlowFilter::knockoutSet(const Value &result, bool value) {
    GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams::Mode_Knockout : 0;
}

void GlowFilter::qualityGet(long &result) {
    result = GetGlowFilterData()->GetParams().Passes;
}

void GlowFilter::qualitySet(const Value &result, long value) {
    GetGlowFilterData()->GetParams().Passes = Alg::Min<unsigned>(value, 15);
}

void GlowFilter::strengthGet(double &result) {
    result = GetGlowFilterData()->GetParams().Strength;
}

void GlowFilter::strengthSet(const Value &result, double value) {
    GetGlowFilterData()->GetParams().Strength = static_cast<float>(value);
}

void GlowFilter::clone(SPtr<BitmapFilter> &result) {
    InstanceTraits::fl_filters::GlowFilter &tr = static_cast<InstanceTraits::fl_filters::GlowFilter &>(GetTraits());
    Pickable<GlowFilter> filter = tr.MakeInstance(tr);

    unsigned long color;
    double alpha, blurX, blurY, strength;
    long quality;
    bool inner, knockout;
    colorGet(color);
    alphaGet(alpha);
    blurXGet(blurX);
    blurYGet(blurY);
    strengthGet(strength);
    qualityGet(quality);
    innerGet(inner);
    knockoutGet(knockout);

    Value unused;
    filter->colorSet(unused, color);
    filter->alphaSet(unused, alpha);
    filter->blurXSet(unused, blurX);
    filter->blurYSet(unused, blurY);
    filter->strengthSet(unused, strength);
    filter->qualitySet(unused, quality);
    filter->innerSet(unused, inner);
    filter->knockoutSet(unused, knockout);
    result = filter;
}

SPtr<BitmapFilter> GlowFilter::clone() {
    SPtr<BitmapFilter> result;
    clone(result);
    return result;
}

void GlowFilter::AS3Constructor(unsigned argc, const Value *argv) {
    unsigned long color = 0xFF0000;
    double alpha = 1.0;
    double blurX = 6.0;
    double blurY = 6.0;
    double strength = 2.0;
    long quality = 1;
    bool inner = false;
    bool knockout = false;

    if (argc >= 1 && !argv[0].Convert2UInt32(color))
        return;
    if (argc >= 2 && !argv[1].Convert2Number(alpha))
        return;
    if (argc >= 3 && !argv[2].Convert2Number(blurX))
        return;
    if (argc >= 4 && !argv[3].Convert2Number(blurY))
        return;
    if (argc >= 5 && !argv[4].Convert2Number(strength))
        return;
    if (argc >= 6 && !argv[5].Convert2Int32(quality))
        return;
    if (argc >= 7)
        inner = argv[6].Convert2Boolean();
    if (argc >= 8)
        knockout = argv[7].Convert2Boolean();

    Value unused;
    colorSet(unused, color);
    alphaSet(unused, alpha);
    blurXSet(unused, blurX);
    blurYSet(unused, blurY);
    strengthSet(unused, strength);
    qualitySet(unused, quality);
    innerSet(unused, inner);
    knockoutSet(unused, knockout);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *GlowFilter::tit[25] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo GlowFilter::ti[17] = {
    {TFunc_Instances_GlowFilter_alphaGet::Func, &GlowFilter::tit[0], "alpha", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_alphaSet::Func, &GlowFilter::tit[1], "alpha", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_blurXGet::Func, &GlowFilter::tit[3], "blurX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_blurXSet::Func, &GlowFilter::tit[4], "blurX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_blurYGet::Func, &GlowFilter::tit[6], "blurY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_blurYSet::Func, &GlowFilter::tit[7], "blurY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_colorGet::Func, &GlowFilter::tit[9], "color", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_colorSet::Func, &GlowFilter::tit[10], "color", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_innerGet::Func, &GlowFilter::tit[12], "inner", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_innerSet::Func, &GlowFilter::tit[13], "inner", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_knockoutGet::Func, &GlowFilter::tit[15], "knockout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_knockoutSet::Func, &GlowFilter::tit[16], "knockout", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_qualityGet::Func, &GlowFilter::tit[18], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_qualitySet::Func, &GlowFilter::tit[19], "quality", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_strengthGet::Func, &GlowFilter::tit[21], "strength", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_strengthSet::Func, &GlowFilter::tit[22], "strength", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GlowFilter_clone::Func, &GlowFilter::tit[24], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

GlowFilter::GlowFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

void GlowFilter::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<GlowFilter &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

GlowFilter::GlowFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> GlowFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GlowFilter(vm, AS3::fl_filters::GlowFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::GlowFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo GlowFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_filters::GlowFilter::InstanceType),
    0, 0, 17, 0,
    "GlowFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo GlowFilterCI = {
    &GlowFilterTI,
    ClassTraits::fl_filters::GlowFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::GlowFilter::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

GradientBevelFilter::GradientBevelFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> GradientBevelFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GradientBevelFilter(vm, AS3::fl_filters::GradientBevelFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::GradientBevelFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *GradientBevelFilter_tit[34] = {
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo GradientBevelFilter_ti[23] = {
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[0], "alphas", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[1], "alphas", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[3], "angle", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[4], "angle", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[6], "blurX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[7], "blurX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[9], "blurY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[10], "blurY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[12], "colors", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[13], "colors", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[15], "distance", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[16], "distance", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[18], "knockout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[19], "knockout", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[21], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[22], "quality", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[24], "ratios", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[25], "ratios", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[27], "strength", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[28], "strength", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[30], "type", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[31], "type", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientBevelFilter_tit[33], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo GradientBevelFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_filters::GradientBevelFilter::InstanceType),
    0, 0, 23, 0,
    "GradientBevelFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo GradientBevelFilterCI = {
    &GradientBevelFilterTI,
    ClassTraits::fl_filters::GradientBevelFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::GradientBevelFilter_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

GradientGlowFilter::GradientGlowFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> GradientGlowFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GradientGlowFilter(vm, AS3::fl_filters::GradientGlowFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::GradientGlowFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *GradientGlowFilter_tit[34] = {
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_filters::BitmapFilterTI,
};

const ThunkInfo GradientGlowFilter_ti[23] = {
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[0], "alphas", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[1], "alphas", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[3], "angle", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[4], "angle", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[6], "blurX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[7], "blurX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[9], "blurY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[10], "blurY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[12], "colors", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[13], "colors", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[15], "distance", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[16], "distance", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[18], "knockout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[19], "knockout", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[21], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[22], "quality", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[24], "ratios", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[25], "ratios", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[27], "strength", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[28], "strength", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[30], "type", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[31], "type", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &GradientGlowFilter_tit[33], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo GradientGlowFilterTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_filters::GradientGlowFilter::InstanceType),
    0, 0, 23, 0,
    "GradientGlowFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo GradientGlowFilterCI = {
    &GradientGlowFilterTI,
    ClassTraits::fl_filters::GradientGlowFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::GradientGlowFilter_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters {

ShaderFilter::ShaderFilter(VM &vm, const ClassInfo &ci) : fl_filters::BitmapFilter(vm, ci) {}

Pickable<Traits> ShaderFilter::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ShaderFilter(vm, AS3::fl_filters::ShaderFilterCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_filters::ShaderFilterCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters {

const TypeInfo *ShaderFilter_tit[15] = {
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl_display::ShaderTI,
    NULL, &AS3::fl_display::ShaderTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
};

const ThunkInfo ShaderFilter_ti[10] = {
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[0], "bottomExtension", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[1], "bottomExtension", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[3], "leftExtension", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[4], "leftExtension", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[6], "rightExtension", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[7], "rightExtension", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[9], "shader", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[10], "shader", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[12], "topExtension", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ShaderFilter_tit[13], "topExtension", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_filters

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_filters {

const TypeInfo ShaderFilterTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_filters::ShaderFilter::InstanceType),
    0, 0, 10, 0,
    "ShaderFilter", "flash.filters", &AS3::fl_filters::BitmapFilterTI,
    TypeInfo::None
};

const ClassInfo ShaderFilterCI = {
    &ShaderFilterTI,
    ClassTraits::fl_filters::ShaderFilter::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_filters::ShaderFilter_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_filters
