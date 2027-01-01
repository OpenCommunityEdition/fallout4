#include <stddef.h>
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_avmbitmap.h"
#include "scaleform/gfx/as3/as3_avmbutton.h"
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
#include "scaleform/gfx/as3/as3_avmloader.h"
#include "scaleform/gfx/as3/as3_avmsprite.h"
#include "scaleform/gfx/as3/as3_avmstage.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_accessibilityproperties.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_actionscriptversion.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_avm1movie.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.local.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdatachannel.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_blendmode.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_capsstyle.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_gradienttype.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_graphics.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathcommand.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathwinding.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_ibitmapdrawable.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_igraphicsdata.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_igraphicspath.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interpolationmethod.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_jointstyle.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_linescalemode.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loader.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_morphshape.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_pixelsnapping.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_scene.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_shader.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_shaderdata.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_shape.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_spreadmethod.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_stage.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_stagealign.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_stagedisplaystate.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_stagequality.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_stagescalemode.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_swfversion.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_colortransform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_loadercontext.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textsnapshot.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_std.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_types2d.h"

#undef RGB
#define GetSprite() static_cast<GFx::Sprite *>(pDispObj.GetPtr())
#define GetContainer() static_cast<DisplayObjContainer *>(pDispObj.GetPtr())

unsigned long Scaleform::GFx::AS3::AS3Vectoruint_DIPixelProvider::ReadNextPixel() {
    Value v;
    reinterpret_cast<AS3::Instances::fl_vec::Vector_uint *>(&PixelVector)->Get(Location++, v);
    return v.AsUInt();
}

unsigned __int64 Scaleform::GFx::AS3::AS3Vectoruint_DIPixelProvider::GetLength() const {
    unsigned long uiValue;
    PixelVector.lengthGet(uiValue);
    return uiValue;
}

void Scaleform::GFx::AS3::Instances::fl_display::Graphics::beginBitmapFill(const Scaleform::GFx::AS3::Value &result,
    Scaleform::GFx::AS3::Instances::fl_display::BitmapData *bitmap, Scaleform::GFx::AS3::Instances::fl_geom::Matrix *matrix,
    bool repeat, bool smooth) {
    if (bitmap) {
        ImageResource *pimgRes = bitmap->GetImageResource();
        if (pimgRes) {
            Scaleform::Render::Matrix2x4<float> mtxF;
            if (matrix)
                mtxF = matrix->GetMatrixF();
            int fillType;
            if (smooth)
                fillType = repeat ? 64 : 65;
            else
                fillType = repeat ? 66 : 67;
            (*pDrawing).AcquirePath(true);
            (*pDrawing).BeginBitmapFill(static_cast<FillType>(fillType), pimgRes, mtxF);
        }
    }
}

void Scaleform::GFx::AS3::Instances::fl_display::Sprite::startTouchDrag(const Scaleform::GFx::AS3::Value &, long _, bool __,
    Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *___) {
    GetTraits().GetVM().GetUI().Output(FlashUI::Output_Warning,
        "The method Sprite::startTouchDrag() - multitouch support is OFF is not implemented\n");
}

void Scaleform::GFx::AS3::Instances::fl_display::Sprite::stopTouchDrag(const Scaleform::GFx::AS3::Value &, long _) {
    GetTraits().GetVM().GetUI().Output(FlashUI::Output_Warning,
        "The method Sprite::stopTouchDrag() - multitouch support is OFF is not implemented\n");
}

void Scaleform::GFx::AS3::Instances::fl_display::BitmapData::colorTransform(const Scaleform::GFx::AS3::Value &,
    Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *rect, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *transform) {
    if (!rect) {
        GetTraits().GetVM().ThrowArgumentError(VM::Error(VM::eIllegalOperationError, GetTraits().GetVM()));
        return;
    }
    if (!transform) {
        GetTraits().GetVM().ThrowArgumentError(VM::Error(VM::eIllegalOperationError, GetTraits().GetVM()));
        return;
    }
    Scaleform::Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetTraits().GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetTraits().GetVM()));
    } else {
        Scaleform::Render::Cxform cxform = AS3::ClassTraits::fl_geom::ColorTransform::GetCxformFromColorTransform(transform);
        Scaleform::Render::Rect<long> area(static_cast<long>(rect->x), static_cast<long>(rect->y),
            static_cast<long>(rect->x + rect->width), static_cast<long>(rect->y + rect->height));
        image->ColorTransform(area, cxform);
    }
}

void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::nameGet(Scaleform::GFx::ASString &result) {
    ASString name = (*pDispObj).GetName();
    if (name.IsEmpty() && (*pDispObj).IsInstanceBasedNameFlagSet())
        result.SetNull();
    else
        result = name;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Stage::~Stage() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

Scaleform::GFx::DisplayObject *Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::CreateStageObject() {
    return pDispObj;
}

bool Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::HasLoaderInfo() const {
    return pLoaderInfo != 0;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

ActionScriptVersion::ActionScriptVersion(ClassTraits::Traits &t) :
    Class(t), ACTIONSCRIPT2(2), ACTIONSCRIPT3(3) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo ActionScriptVersion::mi[2] = {
    {"ACTIONSCRIPT2", NULL, offsetof(Classes::fl_display::ActionScriptVersion, ACTIONSCRIPT2), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"ACTIONSCRIPT3", NULL, offsetof(Classes::fl_display::ActionScriptVersion, ACTIONSCRIPT3), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

ActionScriptVersion::ActionScriptVersion(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ActionScriptVersion::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ActionScriptVersion(vm, AS3::fl_display::ActionScriptVersionCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::ActionScriptVersionCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo ActionScriptVersionTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::ActionScriptVersion::InstanceType),
    0, 2, 0, 0,
    "ActionScriptVersion", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ActionScriptVersionCI = {
    &ActionScriptVersionTI,
    ClassTraits::fl_display::ActionScriptVersion::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::ActionScriptVersion::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

AVM1Movie::AVM1Movie(InstanceTraits::Traits &t) : DisplayObject(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

AVM1Movie::AVM1Movie(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_AVM1Movie);
}

void AVM1Movie::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<AVM1Movie &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

AVM1Movie::AVM1Movie(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_AVM1Movie);
}

Pickable<Traits> AVM1Movie::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) AVM1Movie(vm, AS3::fl_display::AVM1MovieCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::AVM1MovieCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo AVM1MovieTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::AVM1Movie::InstanceType),
    0, 0, 0, 0,
    "AVM1Movie", "flash.display", &AS3::fl_display::DisplayObjectTI,
    TypeInfo::None
};

const ClassInfo AVM1MovieCI = {
    &AVM1MovieTI,
    ClassTraits::fl_display::AVM1Movie::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::Bitmap, Instances::fl_display::Bitmap::mid_bitmapDataGet,
                    SPtr<Instances::fl_display::BitmapData>> TFunc_Instances_Bitmap_bitmapDataGet;
typedef ThunkFunc1<Instances::fl_display::Bitmap, Instances::fl_display::Bitmap::mid_bitmapDataSet, const Value,
                    Instances::fl_display::BitmapData *> TFunc_Instances_Bitmap_bitmapDataSet;
typedef ThunkFunc0<Instances::fl_display::Bitmap, Instances::fl_display::Bitmap::mid_pixelSnappingGet, ASString>
    TFunc_Instances_Bitmap_pixelSnappingGet;
typedef ThunkFunc1<Instances::fl_display::Bitmap, Instances::fl_display::Bitmap::mid_pixelSnappingSet, const Value, const ASString &>
    TFunc_Instances_Bitmap_pixelSnappingSet;
typedef ThunkFunc0<Instances::fl_display::Bitmap, Instances::fl_display::Bitmap::mid_smoothingGet, bool>
    TFunc_Instances_Bitmap_smoothingGet;
typedef ThunkFunc1<Instances::fl_display::Bitmap, Instances::fl_display::Bitmap::mid_smoothingSet, const Value, bool>
    TFunc_Instances_Bitmap_smoothingSet;

template <> const TFunc_Instances_Bitmap_bitmapDataGet::TMethod TFunc_Instances_Bitmap_bitmapDataGet::Method
    = &Instances::fl_display::Bitmap::bitmapDataGet;
template <> const TFunc_Instances_Bitmap_bitmapDataSet::TMethod TFunc_Instances_Bitmap_bitmapDataSet::Method
    = &Instances::fl_display::Bitmap::bitmapDataSet;
template <> const TFunc_Instances_Bitmap_pixelSnappingGet::TMethod TFunc_Instances_Bitmap_pixelSnappingGet::Method
    = &Instances::fl_display::Bitmap::pixelSnappingGet;
template <> const TFunc_Instances_Bitmap_pixelSnappingSet::TMethod TFunc_Instances_Bitmap_pixelSnappingSet::Method
    = &Instances::fl_display::Bitmap::pixelSnappingSet;
template <> const TFunc_Instances_Bitmap_smoothingGet::TMethod TFunc_Instances_Bitmap_smoothingGet::Method
    = &Instances::fl_display::Bitmap::smoothingGet;
template <> const TFunc_Instances_Bitmap_smoothingSet::TMethod TFunc_Instances_Bitmap_smoothingSet::Method
    = &Instances::fl_display::Bitmap::smoothingSet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Bitmap::Bitmap(InstanceTraits::Traits &t) : DisplayObject(t), PixelSnapping(Never), Smoothing(true) {}

void Bitmap::bitmapDataGet(SPtr<BitmapData> &result) {
    result = pBitmapData;
}

void Bitmap::pixelSnappingGet(ASString &result) {
    switch (PixelSnapping) {
    case Auto:
        result = "auto";
        break;
    case Always:
        result = "always";
        break;
    case Never:
        result = "never";
        break;
    }
}

void Bitmap::pixelSnappingSet(const Value &result, const ASString &value) {
    PixelSnapping = String2PixelSnapping(value.ToCStr());
    if (pDispObj)
        GetAvmBitmap()->RecreateRenderNode();
}

void Bitmap::smoothingGet(bool &result) {
    result = Smoothing;
}

void Bitmap::smoothingSet(const Value &result, bool value) {
    Smoothing = value;
    if (pDispObj)
        GetAvmBitmap()->RecreateRenderNode();
}

SPtr<BitmapData> Bitmap::bitmapDataGet() {
    SPtr<BitmapData> result;
    bitmapDataGet(result);
    return result;
}

void Bitmap::NotifyBitmapDataChanged() {
    if (pDispObj)
        GetAvmBitmap()->RecreateRenderNode();
}

ImageResource *Bitmap::GetImageResource() const {
    if (pBitmapData)
        return pBitmapData->GetImageResource();
    return 0;
}

void Bitmap::ForEachChild_GC(Collector *prcc, GcOp op) const {
    fl_events::EventDispatcher::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, pLoaderInfo, op);
    AS3::ForEachChild_GC(prcc, pBitmapData, op);
}

void Bitmap::InitInstance(bool abValue) {
    if (!abValue)
        Bitmap::CreateStageObject();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Bitmap::tit[9] = {
    &AS3::fl_display::BitmapDataTI,
    NULL, &AS3::fl_display::BitmapDataTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
};

const ThunkInfo Bitmap::ti[6] = {
    {TFunc_Instances_Bitmap_bitmapDataGet::Func, &Bitmap::tit[0], "bitmapData", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Bitmap_bitmapDataSet::Func, &Bitmap::tit[1], "bitmapData", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Bitmap_pixelSnappingGet::Func, &Bitmap::tit[3], "pixelSnapping", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Bitmap_pixelSnappingSet::Func, &Bitmap::tit[4], "pixelSnapping", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Bitmap_smoothingGet::Func, &Bitmap::tit[6], "smoothing", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Bitmap_smoothingSet::Func, &Bitmap::tit[7], "smoothing", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

Bitmap::Bitmap(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_Bitmap);
}

void Bitmap::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Bitmap &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Bitmap::Bitmap(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_Bitmap);
}

Pickable<Traits> Bitmap::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Bitmap(vm, AS3::fl_display::BitmapCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::BitmapCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo BitmapTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::Bitmap::InstanceType),
    0, 0, 6, 0,
    "Bitmap", "flash.display", &AS3::fl_display::DisplayObjectTI,
    TypeInfo::None
};

const ClassInfo BitmapCI = {
    &BitmapTI,
    ClassTraits::fl_display::Bitmap::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::Bitmap::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

AS3ByteArray_DIPixelProvider::AS3ByteArray_DIPixelProvider(Instances::fl_utils::ByteArray &arByteArray) : PixelArray(arByteArray) {}

unsigned long AS3ByteArray_DIPixelProvider::ReadNextPixel() {
    unsigned long ulValue;
    PixelArray.readUnsignedInt(ulValue);
    return ulValue;
}

unsigned __int64 AS3ByteArray_DIPixelProvider::GetLength() const {
    return PixelArray.GetLength();
}

AS3Vectoruint_DIPixelProvider::AS3Vectoruint_DIPixelProvider(Instances::fl_vec::Vector_uint &arVector_uint) : Location(0),
                                                             PixelVector(arVector_uint) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_display::BitmapData, 11, 3, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
bool GetMethodDefArg<Instances::fl_display::BitmapData, 15, 2, bool>(StringManager &) {
    return true;
}

template <>
unsigned long GetMethodDefArg<Instances::fl_display::BitmapData, 20, 4, unsigned long>(StringManager &) {
    return 1;
}

template <>
unsigned long GetMethodDefArg<Instances::fl_display::BitmapData, 24, 2, unsigned long>(StringManager &) {
    return 0xFF;
}

template <>
unsigned long GetMethodDefArg<Instances::fl_display::BitmapData, 24, 3, unsigned long>(StringManager &) {
    return 7;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_heightGet, long>
    TFunc_Instances_BitmapData_heightGet;
typedef ThunkFunc0<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_rectGet,
                    SPtr<Instances::fl_geom::Rectangle>> TFunc_Instances_BitmapData_rectGet;
typedef ThunkFunc0<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_transparentGet, bool>
    TFunc_Instances_BitmapData_transparentGet;
typedef ThunkFunc0<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_widthGet, long>
    TFunc_Instances_BitmapData_widthGet;
typedef ThunkFunc4<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_applyFilter, const Value,
                    Instances::fl_display::BitmapData *, Instances::fl_geom::Rectangle *, Instances::fl_geom::Point *,
                    Instances::fl_filters::BitmapFilter *> TFunc_Instances_BitmapData_applyFilter;
typedef ThunkFunc0<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_clone,
                    SPtr<Instances::fl_display::BitmapData>> TFunc_Instances_BitmapData_clone;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_colorTransform, const Value,
                    Instances::fl_geom::Rectangle *, Instances::fl_geom::ColorTransform *> TFunc_Instances_BitmapData_colorTransform;
typedef ThunkFunc1<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_compare, Value,
                    Instances::fl_display::BitmapData *> TFunc_Instances_BitmapData_compare;
typedef ThunkFunc5<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_copyChannel, const Value,
                    Instances::fl_display::BitmapData *, Instances::fl_geom::Rectangle *, Instances::fl_geom::Point *, unsigned long,
                    unsigned long> TFunc_Instances_BitmapData_copyChannel;
typedef ThunkFunc6<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_copyPixels, const Value,
                    Instances::fl_display::BitmapData *, Instances::fl_geom::Rectangle *, Instances::fl_geom::Point *,
                    Instances::fl_display::BitmapData *, Instances::fl_geom::Point *, bool> TFunc_Instances_BitmapData_copyPixels;
typedef ThunkFunc0<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_dispose, const Value>
    TFunc_Instances_BitmapData_dispose;
typedef ThunkFunc6<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_draw, const Value, Instances::fl::Object *,
                    Instances::fl_geom::Matrix *, Instances::fl_geom::ColorTransform *, const ASString &,
                    Instances::fl_geom::Rectangle *, bool> TFunc_Instances_BitmapData_draw;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_fillRect, const Value,
                    Instances::fl_geom::Rectangle *, unsigned long> TFunc_Instances_BitmapData_fillRect;
typedef ThunkFunc3<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_floodFill, const Value, long, long,
                    unsigned long> TFunc_Instances_BitmapData_floodFill;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_generateFilterRect,
                    SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle *, Instances::fl_filters::BitmapFilter *>
    TFunc_Instances_BitmapData_generateFilterRect;
typedef ThunkFunc3<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_getColorBoundsRect,
                    SPtr<Instances::fl_geom::Rectangle>, unsigned long, unsigned long, bool> TFunc_Instances_BitmapData_getColorBoundsRect;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_getPixel, unsigned long, long, long>
    TFunc_Instances_BitmapData_getPixel;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_getPixel32, unsigned long, long, long>
    TFunc_Instances_BitmapData_getPixel32;
typedef ThunkFunc1<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_getPixels,
                    SPtr<Instances::fl_utils::ByteArray>, Instances::fl_geom::Rectangle *> TFunc_Instances_BitmapData_getPixels;
typedef ThunkFunc1<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_getVector,
                    SPtr<Instances::fl_vec::Vector_uint>, Instances::fl_geom::Rectangle *> TFunc_Instances_BitmapData_getVector;
typedef ThunkFunc5<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_hitTest, bool, Instances::fl_geom::Point *,
                    unsigned long, const Value &, Instances::fl_geom::Point *, unsigned long> TFunc_Instances_BitmapData_hitTest;
typedef ThunkFunc1<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_histogram, SPtr<Instances::fl::Object>,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_BitmapData_histogram;
typedef ThunkFunc0<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_lock, const Value>
    TFunc_Instances_BitmapData_lock;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_merge, Value, unsigned int, const Value *>
    TFunc_Instances_BitmapData_merge;
typedef ThunkFunc5<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_noise, const Value, long, unsigned long,
                    unsigned long, unsigned long, bool> TFunc_Instances_BitmapData_noise;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_paletteMap, Value, unsigned int,
                    const Value *> TFunc_Instances_BitmapData_paletteMap;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_perlinNoise, Value, unsigned int,
                    const Value *> TFunc_Instances_BitmapData_perlinNoise;
typedef ThunkFunc6<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_pixelDissolve, long,
                    Instances::fl_display::BitmapData *, Instances::fl_geom::Rectangle *, Instances::fl_geom::Point *, long, long,
                    unsigned long> TFunc_Instances_BitmapData_pixelDissolve;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_scroll, const Value, long, long>
    TFunc_Instances_BitmapData_scroll;
typedef ThunkFunc3<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_setPixel, const Value, long, long,
                    unsigned long> TFunc_Instances_BitmapData_setPixel;
typedef ThunkFunc3<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_setPixel32, const Value, long, long,
                    unsigned long> TFunc_Instances_BitmapData_setPixel32;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_setPixels, const Value,
                    Instances::fl_geom::Rectangle *, Instances::fl_utils::ByteArray *> TFunc_Instances_BitmapData_setPixels;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_setVector, const Value,
                    Instances::fl_geom::Rectangle *, Instances::fl_vec::Vector_uint *> TFunc_Instances_BitmapData_setVector;
typedef ThunkFunc2<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_threshold, Value, unsigned int,
                    const Value *> TFunc_Instances_BitmapData_threshold;
typedef ThunkFunc1<Instances::fl_display::BitmapData, Instances::fl_display::BitmapData::mid_unlock, const Value,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_BitmapData_unlock;

template <> const TFunc_Instances_BitmapData_heightGet::TMethod TFunc_Instances_BitmapData_heightGet::Method
    = &Instances::fl_display::BitmapData::heightGet;
template <> const TFunc_Instances_BitmapData_rectGet::TMethod TFunc_Instances_BitmapData_rectGet::Method
    = &Instances::fl_display::BitmapData::rectGet;
template <> const TFunc_Instances_BitmapData_transparentGet::TMethod TFunc_Instances_BitmapData_transparentGet::Method
    = &Instances::fl_display::BitmapData::transparentGet;
template <> const TFunc_Instances_BitmapData_widthGet::TMethod TFunc_Instances_BitmapData_widthGet::Method
    = &Instances::fl_display::BitmapData::widthGet;
template <> const TFunc_Instances_BitmapData_applyFilter::TMethod TFunc_Instances_BitmapData_applyFilter::Method
    = &Instances::fl_display::BitmapData::applyFilter;
template <> const TFunc_Instances_BitmapData_clone::TMethod TFunc_Instances_BitmapData_clone::Method
    = &Instances::fl_display::BitmapData::clone;
template <> const TFunc_Instances_BitmapData_colorTransform::TMethod TFunc_Instances_BitmapData_colorTransform::Method
    = &Instances::fl_display::BitmapData::colorTransform;
template <> const TFunc_Instances_BitmapData_compare::TMethod TFunc_Instances_BitmapData_compare::Method
    = &Instances::fl_display::BitmapData::compare;
template <> const TFunc_Instances_BitmapData_copyChannel::TMethod TFunc_Instances_BitmapData_copyChannel::Method
    = &Instances::fl_display::BitmapData::copyChannel;
template <> const TFunc_Instances_BitmapData_copyPixels::TMethod TFunc_Instances_BitmapData_copyPixels::Method
    = &Instances::fl_display::BitmapData::copyPixels;
template <> const TFunc_Instances_BitmapData_dispose::TMethod TFunc_Instances_BitmapData_dispose::Method
    = &Instances::fl_display::BitmapData::dispose;
template <> const TFunc_Instances_BitmapData_draw::TMethod TFunc_Instances_BitmapData_draw::Method
    = &Instances::fl_display::BitmapData::draw;
template <> const TFunc_Instances_BitmapData_fillRect::TMethod TFunc_Instances_BitmapData_fillRect::Method
    = &Instances::fl_display::BitmapData::fillRect;
template <> const TFunc_Instances_BitmapData_floodFill::TMethod TFunc_Instances_BitmapData_floodFill::Method
    = &Instances::fl_display::BitmapData::floodFill;
template <> const TFunc_Instances_BitmapData_generateFilterRect::TMethod TFunc_Instances_BitmapData_generateFilterRect::Method
    = &Instances::fl_display::BitmapData::generateFilterRect;
template <> const TFunc_Instances_BitmapData_getColorBoundsRect::TMethod TFunc_Instances_BitmapData_getColorBoundsRect::Method
    = &Instances::fl_display::BitmapData::getColorBoundsRect;
template <> const TFunc_Instances_BitmapData_getPixel::TMethod TFunc_Instances_BitmapData_getPixel::Method
    = &Instances::fl_display::BitmapData::getPixel;
template <> const TFunc_Instances_BitmapData_getPixel32::TMethod TFunc_Instances_BitmapData_getPixel32::Method
    = &Instances::fl_display::BitmapData::getPixel32;
template <> const TFunc_Instances_BitmapData_getPixels::TMethod TFunc_Instances_BitmapData_getPixels::Method
    = &Instances::fl_display::BitmapData::getPixels;
template <> const TFunc_Instances_BitmapData_getVector::TMethod TFunc_Instances_BitmapData_getVector::Method
    = &Instances::fl_display::BitmapData::getVector;
template <> const TFunc_Instances_BitmapData_hitTest::TMethod TFunc_Instances_BitmapData_hitTest::Method
    = &Instances::fl_display::BitmapData::hitTest;
template <> const TFunc_Instances_BitmapData_histogram::TMethod TFunc_Instances_BitmapData_histogram::Method
    = &Instances::fl_display::BitmapData::histogram;
template <> const TFunc_Instances_BitmapData_lock::TMethod TFunc_Instances_BitmapData_lock::Method
    = &Instances::fl_display::BitmapData::lock;
template <> const TFunc_Instances_BitmapData_merge::TMethod TFunc_Instances_BitmapData_merge::Method
    = &Instances::fl_display::BitmapData::merge;
template <> const TFunc_Instances_BitmapData_noise::TMethod TFunc_Instances_BitmapData_noise::Method
    = &Instances::fl_display::BitmapData::noise;
template <> const TFunc_Instances_BitmapData_paletteMap::TMethod TFunc_Instances_BitmapData_paletteMap::Method
    = &Instances::fl_display::BitmapData::paletteMap;
template <> const TFunc_Instances_BitmapData_perlinNoise::TMethod TFunc_Instances_BitmapData_perlinNoise::Method
    = &Instances::fl_display::BitmapData::perlinNoise;
template <> const TFunc_Instances_BitmapData_pixelDissolve::TMethod TFunc_Instances_BitmapData_pixelDissolve::Method
    = &Instances::fl_display::BitmapData::pixelDissolve;
template <> const TFunc_Instances_BitmapData_scroll::TMethod TFunc_Instances_BitmapData_scroll::Method
    = &Instances::fl_display::BitmapData::scroll;
template <> const TFunc_Instances_BitmapData_setPixel::TMethod TFunc_Instances_BitmapData_setPixel::Method
    = &Instances::fl_display::BitmapData::setPixel;
template <> const TFunc_Instances_BitmapData_setPixel32::TMethod TFunc_Instances_BitmapData_setPixel32::Method
    = &Instances::fl_display::BitmapData::setPixel32;
template <> const TFunc_Instances_BitmapData_setPixels::TMethod TFunc_Instances_BitmapData_setPixels::Method
    = &Instances::fl_display::BitmapData::setPixels;
template <> const TFunc_Instances_BitmapData_setVector::TMethod TFunc_Instances_BitmapData_setVector::Method
    = &Instances::fl_display::BitmapData::setVector;
template <> const TFunc_Instances_BitmapData_threshold::TMethod TFunc_Instances_BitmapData_threshold::Method
    = &Instances::fl_display::BitmapData::threshold;
template <> const TFunc_Instances_BitmapData_unlock::TMethod TFunc_Instances_BitmapData_unlock::Method
    = &Instances::fl_display::BitmapData::unlock;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

BitmapData::BitmapData(InstanceTraits::Traits &t) :
    Object(t), Width(0), Height(0), Transparent(true), ClearColor(0) {
}

void BitmapData::heightGet(long &result) {
    if (pImage)
        result = pImage->GetRect().Height();
    else
        result = Height;
}

void BitmapData::transparentGet(bool &result) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    result = image->IsTransparent();
}

void BitmapData::widthGet(long &result) {
    if (pImage)
        result = pImage->GetRect().Width();
    else
        result = Width;
}

void BitmapData::clone(SPtr<BitmapData> &result) {
    InstanceTraits::fl_display::BitmapData &tr = static_cast<InstanceTraits::fl_display::BitmapData &>(GetTraits());
    result = tr.MakeInstance(tr);

    result->Width = Width;
    result->Height = Height;
    result->Transparent = Transparent;
    result->ClearColor = ClearColor;
}

void BitmapData::dispose(const Value &result) {
    pImage = 0;
    Width = 0;
    Height = 0;
}

void BitmapData::floodFill(const Value &result, long x, long y, unsigned long color) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    image->FloodFill(Render::Point<long>(x, y), Render::Color(color));
}

void BitmapData::getPixel(unsigned long &result, long x, long y) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    result = image->GetPixel(x, y).ToColor32();
}

void BitmapData::getPixel32(unsigned long &result, long x, long y) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    result = image->GetPixel32(x, y).ToColor32();
}

void BitmapData::lock(const Value &result) {}

void BitmapData::noise(const Value &result, long randomSeed, unsigned long low, unsigned long high, unsigned long channelOptions,
                       bool grayScale) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    image->Noise(randomSeed, low, high, channelOptions, grayScale);
}

void BitmapData::scroll(const Value &result, long x, long y) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    image->Scroll(x, y);
}

void BitmapData::setPixel(const Value &result, long x, long y, unsigned long color) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    image->SetPixel(x, y, Render::Color(color));
}

void BitmapData::setPixel32(const Value &result, long x, long y, unsigned long color) {
    Render::DrawableImage *image = getDrawableImageFromBitmapData(this);
    if (!image) {
        GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
        return;
    }
    image->SetPixel32(x, y, Render::Color(color));
}

void BitmapData::unlock(const Value &result, fl_geom::Rectangle *apRectangle) {}

SPtr<fl_geom::Rectangle> BitmapData::rectGet() {
    SPtr<fl_geom::Rectangle> result;
    rectGet(result);
    return result;
}

SPtr<fl_geom::Rectangle> BitmapData::generateFilterRect(fl_geom::Rectangle *a1, fl_filters::BitmapFilter *a2) {
    SPtr<fl_geom::Rectangle> result;
    generateFilterRect(result, a1, a2);
    return result;
}

SPtr<fl_geom::Rectangle> BitmapData::getColorBoundsRect(unsigned long a1, unsigned long a2, bool a3) {
    SPtr<fl_geom::Rectangle> result;
    getColorBoundsRect(result, a1, a2, a3);
    return result;
}

SPtr<fl_utils::ByteArray> BitmapData::getPixels(fl_geom::Rectangle *value) {
    SPtr<fl_utils::ByteArray> result;
    getPixels(result, value);
    return result;
}

SPtr<fl_vec::Vector_uint> BitmapData::getVector(fl_geom::Rectangle *value) {
    SPtr<fl_vec::Vector_uint> result;
    getVector(result, value);
    return result;
}

BitmapData::~BitmapData() {}

void BitmapData::InitInstance(bool abValue) {
    if (!abValue)
        CreateLibraryObject(0, 0);
}

void BitmapData::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc < 2) {
        GetVM().ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
        return;
    }

    SInt32 size;
    if (!argv[0].Convert2Int32(size))
        return;
    Width = size;
    if (!argv[1].Convert2Int32(size))
        return;
    Height = size;

    UInt32 color = 0xFFFFFFFF;
    if (argc >= 3)
        Transparent = argv[2].Convert2Boolean();
    if (argc >= 4)
        argv[3].Convert2UInt32(color);
    ClearColor = color;
}

Render::Rect<long> BitmapData::RectangleToRect(const fl_geom::Rectangle &arRectangle) {
    return Render::Rect<long>(static_cast<int>(arRectangle.x), static_cast<int>(arRectangle.y),
        static_cast<int>(arRectangle.x + arRectangle.width), static_cast<int>(arRectangle.y + arRectangle.height));
}

Render::Point<long> BitmapData::PointToPoint(const fl_geom::Point &arPoint) {
    return Render::Point<long>(static_cast<int>(arPoint.x), static_cast<int>(arPoint.y));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *BitmapData::tit[136] = {
    &AS3::fl::int_TI,
    &AS3::fl_geom::RectangleTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::PointTI, &AS3::fl_filters::BitmapFilterTI,
    &AS3::fl_display::BitmapDataTI,
    NULL, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::ColorTransformTI,
    NULL, &AS3::fl_display::BitmapDataTI,
    NULL, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::PointTI, &AS3::fl::uintTI, &AS3::fl::uintTI,
    NULL, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::PointTI, &AS3::fl_display::BitmapDataTI,
    &AS3::fl_geom::PointTI, &AS3::fl::BooleanTI,
    NULL,
    NULL, &AS3::fl_display::IBitmapDrawableTI, &AS3::fl_geom::MatrixTI, &AS3::fl_geom::ColorTransformTI, &AS3::fl::StringTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_geom::RectangleTI, &AS3::fl::uintTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::uintTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl_geom::RectangleTI, &AS3::fl_filters::BitmapFilterTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl::uintTI, &AS3::fl::uintTI, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::uintTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl_utils::ByteArrayTI, &AS3::fl_geom::RectangleTI,
    NULL, &AS3::fl_geom::RectangleTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::PointTI, &AS3::fl::uintTI, &AS3::fl::ObjectTI, &AS3::fl_geom::PointTI, &AS3::fl::uintTI,
    &AS3::fl::ObjectTI, &AS3::fl_geom::RectangleTI,
    NULL,
    NULL, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::PointTI, &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl::uintTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::uintTI, &AS3::fl::uintTI, &AS3::fl::uintTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::PointTI, &AS3::fl::ArrayTI, &AS3::fl::ArrayTI,
    &AS3::fl::ArrayTI, &AS3::fl::ArrayTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::uintTI, &AS3::fl::int_TI, &AS3::fl::BooleanTI, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI, &AS3::fl::BooleanTI, &AS3::fl::ArrayTI,
    &AS3::fl::int_TI, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::PointTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::uintTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::uintTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::uintTI,
    NULL, &AS3::fl_geom::RectangleTI, &AS3::fl_utils::ByteArrayTI,
    NULL, &AS3::fl_geom::RectangleTI, NULL,
    &AS3::fl::uintTI, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::RectangleTI, &AS3::fl_geom::PointTI, &AS3::fl::StringTI,
    &AS3::fl::uintTI, &AS3::fl::uintTI, &AS3::fl::uintTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_geom::RectangleTI,
};

const Abc::ConstValue BitmapData::dva[15] = {
    {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_False, 0}, {Abc::CONSTANT_True, 0}, {Abc::CONSTANT_UInt, 2},
    {Abc::CONSTANT_UInt, 3}, {Abc::CONSTANT_UInt, 4}, {Abc::CONSTANT_False, 0}, {Abc::CONSTANT_UInt, 4}, {Abc::CONSTANT_False, 0},
    {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Undefined, 0}, {Abc::CONSTANT_UInt, 5}, {Abc::CONSTANT_False, 0}, {Abc::CONSTANT_Undefined, 0},
};

const ThunkInfo BitmapData::ti[35] = {
    {TFunc_Instances_BitmapData_heightGet::Func, &BitmapData::tit[0], "height", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BitmapData_rectGet::Func, &BitmapData::tit[1], "rect", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BitmapData_transparentGet::Func, &BitmapData::tit[2], "transparent", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BitmapData_widthGet::Func, &BitmapData::tit[3], "width", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BitmapData_applyFilter::Func, &BitmapData::tit[4], "applyFilter", NULL, Abc::NS_Public, CT_Method, 4, 4, 0, 0, NULL},
    {TFunc_Instances_BitmapData_clone::Func, &BitmapData::tit[9], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BitmapData_colorTransform::Func, &BitmapData::tit[10], "colorTransform", NULL, Abc::NS_Public, CT_Method, 2, 2, 0,
     0, NULL},
    {TFunc_Instances_BitmapData_compare::Func, &BitmapData::tit[13], "compare", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BitmapData_copyChannel::Func, &BitmapData::tit[15], "copyChannel", NULL, Abc::NS_Public, CT_Method, 5, 5, 0, 0, NULL},
    {TFunc_Instances_BitmapData_copyPixels::Func, &BitmapData::tit[21], "copyPixels", NULL, Abc::NS_Public, CT_Method, 3, 6, 0, 0, NULL},
    {TFunc_Instances_BitmapData_dispose::Func, &BitmapData::tit[28], "dispose", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BitmapData_draw::Func, &BitmapData::tit[29], "draw", NULL, Abc::NS_Public, CT_Method, 1, 6, 0, 3, &BitmapData::dva[0]},
    {TFunc_Instances_BitmapData_fillRect::Func, &BitmapData::tit[36], "fillRect", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_BitmapData_floodFill::Func, &BitmapData::tit[39], "floodFill", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_BitmapData_generateFilterRect::Func, &BitmapData::tit[43], "generateFilterRect", NULL, Abc::NS_Public, CT_Method, 2,
     2, 0, 0, NULL},
    {TFunc_Instances_BitmapData_getColorBoundsRect::Func, &BitmapData::tit[46], "getColorBoundsRect", NULL, Abc::NS_Public, CT_Method, 2,
     3, 0, 1, &BitmapData::dva[3]},
    {TFunc_Instances_BitmapData_getPixel::Func, &BitmapData::tit[50], "getPixel", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_BitmapData_getPixel32::Func, &BitmapData::tit[53], "getPixel32", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_BitmapData_getPixels::Func, &BitmapData::tit[56], "getPixels", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BitmapData_getVector::Func, &BitmapData::tit[58], "getVector", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_BitmapData_hitTest::Func, &BitmapData::tit[60], "hitTest", NULL, Abc::NS_Public, CT_Method, 3, 5, 0, 1,
     &BitmapData::dva[4]},
    {TFunc_Instances_BitmapData_histogram::Func, &BitmapData::tit[66], "histogram", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {TFunc_Instances_BitmapData_lock::Func, &BitmapData::tit[68], "lock", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_BitmapData_merge::Func, &BitmapData::tit[69], "merge", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0,
     NULL},
    {TFunc_Instances_BitmapData_noise::Func, &BitmapData::tit[77], "noise", NULL, Abc::NS_Public, CT_Method, 1, 5, 0, 3,
     &BitmapData::dva[5]},
    {TFunc_Instances_BitmapData_paletteMap::Func, &BitmapData::tit[83], "paletteMap", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_BitmapData_perlinNoise::Func, &BitmapData::tit[91], "perlinNoise", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 4, &BitmapData::dva[8]},
    {TFunc_Instances_BitmapData_pixelDissolve::Func, &BitmapData::tit[101], "pixelDissolve", NULL, Abc::NS_Public, CT_Method, 3, 6, 0, 0,
     NULL},
    {TFunc_Instances_BitmapData_scroll::Func, &BitmapData::tit[108], "scroll", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_BitmapData_setPixel::Func, &BitmapData::tit[111], "setPixel", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_BitmapData_setPixel32::Func, &BitmapData::tit[115], "setPixel32", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_BitmapData_setPixels::Func, &BitmapData::tit[119], "setPixels", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_BitmapData_setVector::Func, &BitmapData::tit[122], "setVector", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_BitmapData_threshold::Func, &BitmapData::tit[125], "threshold", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 3, &BitmapData::dva[12]},
    {TFunc_Instances_BitmapData_unlock::Func, &BitmapData::tit[134], "unlock", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
};

BitmapData::BitmapData(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void BitmapData::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<BitmapData &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

BitmapData::BitmapData(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> BitmapData::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BitmapData(vm, AS3::fl_display::BitmapDataCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::BitmapDataCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

static const TypeInfo *BitmapDataImplements[2] = {&AS3::fl_display::IBitmapDrawableTI, NULL};

const TypeInfo BitmapDataTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::BitmapData::InstanceType),
    0, 0, 35, 0,
    "BitmapData", "flash.display", &AS3::fl::ObjectTI,
    BitmapDataImplements
};

const ClassInfo BitmapDataCI = {
    &BitmapDataTI,
    ClassTraits::fl_display::BitmapData::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::BitmapData::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

BitmapDataChannel::BitmapDataChannel(ClassTraits::Traits &t) :
    Class(t), ALPHA(8), BLUE(4), GREEN(2), RED(1) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo BitmapDataChannel::mi[4] = {
    {"ALPHA", NULL, offsetof(Classes::fl_display::BitmapDataChannel, ALPHA), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"BLUE", NULL, offsetof(Classes::fl_display::BitmapDataChannel, BLUE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"GREEN", NULL, offsetof(Classes::fl_display::BitmapDataChannel, GREEN), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"RED", NULL, offsetof(Classes::fl_display::BitmapDataChannel, RED), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

BitmapDataChannel::BitmapDataChannel(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> BitmapDataChannel::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BitmapDataChannel(vm, AS3::fl_display::BitmapDataChannelCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::BitmapDataChannelCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo BitmapDataChannelTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::BitmapDataChannel::InstanceType),
    0, 4, 0, 0,
    "BitmapDataChannel", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo BitmapDataChannelCI = {
    &BitmapDataChannelTI,
    ClassTraits::fl_display::BitmapDataChannel::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::BitmapDataChannel::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

BlendMode::BlendMode(ClassTraits::Traits &t) :
    Class(t), ADD("add"), ALPHA("alpha"), DARKEN("darken"), DIFFERENCE("difference"), ERASE("erase"), HARDLIGHT("hardlight"),
    INVERT("invert"), LAYER("layer"), LIGHTEN("lighten"), MULTIPLY("multiply"), NORMAL("normal"), OVERLAY("overlay"), SCREEN("screen"),
    SUBTRACT("subtract") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo BlendMode::mi[14] = {
    {"ADD", NULL, offsetof(Classes::fl_display::BlendMode, ADD), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ALPHA", NULL, offsetof(Classes::fl_display::BlendMode, ALPHA), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DARKEN", NULL, offsetof(Classes::fl_display::BlendMode, DARKEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DIFFERENCE", NULL, offsetof(Classes::fl_display::BlendMode, DIFFERENCE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ERASE", NULL, offsetof(Classes::fl_display::BlendMode, ERASE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HARDLIGHT", NULL, offsetof(Classes::fl_display::BlendMode, HARDLIGHT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"INVERT", NULL, offsetof(Classes::fl_display::BlendMode, INVERT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LAYER", NULL, offsetof(Classes::fl_display::BlendMode, LAYER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LIGHTEN", NULL, offsetof(Classes::fl_display::BlendMode, LIGHTEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MULTIPLY", NULL, offsetof(Classes::fl_display::BlendMode, MULTIPLY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NORMAL", NULL, offsetof(Classes::fl_display::BlendMode, NORMAL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"OVERLAY", NULL, offsetof(Classes::fl_display::BlendMode, OVERLAY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SCREEN", NULL, offsetof(Classes::fl_display::BlendMode, SCREEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SUBTRACT", NULL, offsetof(Classes::fl_display::BlendMode, SUBTRACT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

BlendMode::BlendMode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> BlendMode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) BlendMode(vm, AS3::fl_display::BlendModeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::BlendModeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo BlendModeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::BlendMode::InstanceType),
    0, 14, 0, 0,
    "BlendMode", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo BlendModeCI = {
    &BlendModeTI,
    ClassTraits::fl_display::BlendMode::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::BlendMode::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

CapsStyle::CapsStyle(ClassTraits::Traits &t) :
    Class(t), NONE("none"), ROUND("round"), SQUARE("square") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo CapsStyle::mi[3] = {
    {"NONE", NULL, offsetof(Classes::fl_display::CapsStyle, NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ROUND", NULL, offsetof(Classes::fl_display::CapsStyle, ROUND), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SQUARE", NULL, offsetof(Classes::fl_display::CapsStyle, SQUARE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

CapsStyle::CapsStyle(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> CapsStyle::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) CapsStyle(vm, AS3::fl_display::CapsStyleCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::CapsStyleCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo CapsStyleTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::CapsStyle::InstanceType),
    0, 3, 0, 0,
    "CapsStyle", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo CapsStyleCI = {
    &CapsStyleTI,
    ClassTraits::fl_display::CapsStyle::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::CapsStyle::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_accessibilityPropertiesGet,
                    SPtr<Instances::fl_accessibility::AccessibilityProperties>> TFunc_Instances_DisplayObject_accessibilityPropertiesGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_accessibilityPropertiesSet,
                    const Value, Instances::fl_accessibility::AccessibilityProperties *>
    TFunc_Instances_DisplayObject_accessibilityPropertiesSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_alphaGet, double>
    TFunc_Instances_DisplayObject_alphaGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_alphaSet, const Value, double>
    TFunc_Instances_DisplayObject_alphaSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_blendModeGet, ASString>
    TFunc_Instances_DisplayObject_blendModeGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_blendModeSet, const Value,
                    const ASString &> TFunc_Instances_DisplayObject_blendModeSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_cacheAsBitmapGet, bool>
    TFunc_Instances_DisplayObject_cacheAsBitmapGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_cacheAsBitmapSet, const Value, bool>
    TFunc_Instances_DisplayObject_cacheAsBitmapSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_filtersGet,
                    SPtr<Instances::fl::Array>> TFunc_Instances_DisplayObject_filtersGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_filtersSet, const Value,
                    Instances::fl::Array *> TFunc_Instances_DisplayObject_filtersSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_heightGet, double>
    TFunc_Instances_DisplayObject_heightGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_heightSet, const Value, double>
    TFunc_Instances_DisplayObject_heightSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_loaderInfoGet,
                    SPtr<Instances::fl_display::LoaderInfo>> TFunc_Instances_DisplayObject_loaderInfoGet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_maskGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_DisplayObject_maskGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_maskSet, const Value,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_DisplayObject_maskSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_mouseXGet, double>
    TFunc_Instances_DisplayObject_mouseXGet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_mouseYGet, double>
    TFunc_Instances_DisplayObject_mouseYGet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_nameGet, ASString>
    TFunc_Instances_DisplayObject_nameGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_nameSet, const Value,
                    const ASString &> TFunc_Instances_DisplayObject_nameSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_opaqueBackgroundGet,
                    SPtr<Instances::fl::Object>> TFunc_Instances_DisplayObject_opaqueBackgroundGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_opaqueBackgroundSet, const Value,
                    const Value &> TFunc_Instances_DisplayObject_opaqueBackgroundSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_parentGet,
                    SPtr<Instances::fl_display::DisplayObjectContainer>> TFunc_Instances_DisplayObject_parentGet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rootGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_DisplayObject_rootGet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationGet, double>
    TFunc_Instances_DisplayObject_rotationGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationSet, const Value, double>
    TFunc_Instances_DisplayObject_rotationSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationXGet, double>
    TFunc_Instances_DisplayObject_rotationXGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationXSet, const Value, double>
    TFunc_Instances_DisplayObject_rotationXSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationYGet, double>
    TFunc_Instances_DisplayObject_rotationYGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationYSet, const Value, double>
    TFunc_Instances_DisplayObject_rotationYSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationZGet, double>
    TFunc_Instances_DisplayObject_rotationZGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_rotationZSet, const Value, double>
    TFunc_Instances_DisplayObject_rotationZSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scale9GridGet,
                    SPtr<Instances::fl_geom::Rectangle>> TFunc_Instances_DisplayObject_scale9GridGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scale9GridSet, const Value,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_DisplayObject_scale9GridSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scaleXGet, double>
    TFunc_Instances_DisplayObject_scaleXGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scaleXSet, const Value, double>
    TFunc_Instances_DisplayObject_scaleXSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scaleYGet, double>
    TFunc_Instances_DisplayObject_scaleYGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scaleYSet, const Value, double>
    TFunc_Instances_DisplayObject_scaleYSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scaleZGet, double>
    TFunc_Instances_DisplayObject_scaleZGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scaleZSet, const Value, double>
    TFunc_Instances_DisplayObject_scaleZSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scrollRectGet,
                    SPtr<Instances::fl_geom::Rectangle>> TFunc_Instances_DisplayObject_scrollRectGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_scrollRectSet, const Value,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_DisplayObject_scrollRectSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_stageGet,
                    SPtr<Instances::fl_display::Stage>> TFunc_Instances_DisplayObject_stageGet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_transformGet,
                    SPtr<Instances::fl_geom::Transform>> TFunc_Instances_DisplayObject_transformGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_transformSet, const Value,
                    Instances::fl_geom::Transform *> TFunc_Instances_DisplayObject_transformSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_visibleGet, bool>
    TFunc_Instances_DisplayObject_visibleGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_visibleSet, const Value, bool>
    TFunc_Instances_DisplayObject_visibleSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_widthGet, double>
    TFunc_Instances_DisplayObject_widthGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_widthSet, const Value, double>
    TFunc_Instances_DisplayObject_widthSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_xGet, double>
    TFunc_Instances_DisplayObject_xGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_xSet, const Value, double>
    TFunc_Instances_DisplayObject_xSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_yGet, double>
    TFunc_Instances_DisplayObject_yGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_ySet, const Value, double>
    TFunc_Instances_DisplayObject_ySet;
typedef ThunkFunc0<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_zGet, double>
    TFunc_Instances_DisplayObject_zGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_zSet, const Value, double>
    TFunc_Instances_DisplayObject_zSet;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_getBounds,
                    SPtr<Instances::fl_geom::Rectangle>, Instances::fl_display::DisplayObject *> TFunc_Instances_DisplayObject_getBounds;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_getRect,
                    SPtr<Instances::fl_geom::Rectangle>, Instances::fl_display::DisplayObject *> TFunc_Instances_DisplayObject_getRect;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_globalToLocal,
                    SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point *> TFunc_Instances_DisplayObject_globalToLocal;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_globalToLocal3D,
                    SPtr<Instances::fl_geom::Vector3D>, Instances::fl_geom::Point *> TFunc_Instances_DisplayObject_globalToLocal3D;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_hitTestObject, bool,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_DisplayObject_hitTestObject;
typedef ThunkFunc3<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_hitTestPoint, bool, double, double,
                    bool> TFunc_Instances_DisplayObject_hitTestPoint;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_localToGlobal,
                    SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point *> TFunc_Instances_DisplayObject_localToGlobal;
typedef ThunkFunc1<Instances::fl_display::DisplayObject, Instances::fl_display::DisplayObject::mid_local3DToGlobal,
                    SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Vector3D *> TFunc_Instances_DisplayObject_local3DToGlobal;

template <> const TFunc_Instances_DisplayObject_accessibilityPropertiesGet::TMethod TFunc_Instances_DisplayObject_accessibilityPropertiesGet::Method
    = &Instances::fl_display::DisplayObject::accessibilityPropertiesGet;
template <> const TFunc_Instances_DisplayObject_accessibilityPropertiesSet::TMethod TFunc_Instances_DisplayObject_accessibilityPropertiesSet::Method
    = &Instances::fl_display::DisplayObject::accessibilityPropertiesSet;
template <> const TFunc_Instances_DisplayObject_alphaGet::TMethod TFunc_Instances_DisplayObject_alphaGet::Method
    = &Instances::fl_display::DisplayObject::alphaGet;
template <> const TFunc_Instances_DisplayObject_alphaSet::TMethod TFunc_Instances_DisplayObject_alphaSet::Method
    = &Instances::fl_display::DisplayObject::alphaSet;
template <> const TFunc_Instances_DisplayObject_blendModeGet::TMethod TFunc_Instances_DisplayObject_blendModeGet::Method
    = &Instances::fl_display::DisplayObject::blendModeGet;
template <> const TFunc_Instances_DisplayObject_blendModeSet::TMethod TFunc_Instances_DisplayObject_blendModeSet::Method
    = &Instances::fl_display::DisplayObject::blendModeSet;
template <> const TFunc_Instances_DisplayObject_cacheAsBitmapGet::TMethod TFunc_Instances_DisplayObject_cacheAsBitmapGet::Method
    = &Instances::fl_display::DisplayObject::cacheAsBitmapGet;
template <> const TFunc_Instances_DisplayObject_cacheAsBitmapSet::TMethod TFunc_Instances_DisplayObject_cacheAsBitmapSet::Method
    = &Instances::fl_display::DisplayObject::cacheAsBitmapSet;
template <> const TFunc_Instances_DisplayObject_filtersGet::TMethod TFunc_Instances_DisplayObject_filtersGet::Method
    = &Instances::fl_display::DisplayObject::filtersGet;
template <> const TFunc_Instances_DisplayObject_filtersSet::TMethod TFunc_Instances_DisplayObject_filtersSet::Method
    = &Instances::fl_display::DisplayObject::filtersSet;
template <> const TFunc_Instances_DisplayObject_heightGet::TMethod TFunc_Instances_DisplayObject_heightGet::Method
    = &Instances::fl_display::DisplayObject::heightGet;
template <> const TFunc_Instances_DisplayObject_heightSet::TMethod TFunc_Instances_DisplayObject_heightSet::Method
    = &Instances::fl_display::DisplayObject::heightSet;
template <> const TFunc_Instances_DisplayObject_loaderInfoGet::TMethod TFunc_Instances_DisplayObject_loaderInfoGet::Method
    = &Instances::fl_display::DisplayObject::loaderInfoGet;
template <> const TFunc_Instances_DisplayObject_maskGet::TMethod TFunc_Instances_DisplayObject_maskGet::Method
    = &Instances::fl_display::DisplayObject::maskGet;
template <> const TFunc_Instances_DisplayObject_maskSet::TMethod TFunc_Instances_DisplayObject_maskSet::Method
    = &Instances::fl_display::DisplayObject::maskSet;
template <> const TFunc_Instances_DisplayObject_mouseXGet::TMethod TFunc_Instances_DisplayObject_mouseXGet::Method
    = &Instances::fl_display::DisplayObject::mouseXGet;
template <> const TFunc_Instances_DisplayObject_mouseYGet::TMethod TFunc_Instances_DisplayObject_mouseYGet::Method
    = &Instances::fl_display::DisplayObject::mouseYGet;
template <> const TFunc_Instances_DisplayObject_nameGet::TMethod TFunc_Instances_DisplayObject_nameGet::Method
    = &Instances::fl_display::DisplayObject::nameGet;
template <> const TFunc_Instances_DisplayObject_nameSet::TMethod TFunc_Instances_DisplayObject_nameSet::Method
    = &Instances::fl_display::DisplayObject::nameSet;
template <> const TFunc_Instances_DisplayObject_opaqueBackgroundGet::TMethod TFunc_Instances_DisplayObject_opaqueBackgroundGet::Method
    = &Instances::fl_display::DisplayObject::opaqueBackgroundGet;
template <> const TFunc_Instances_DisplayObject_opaqueBackgroundSet::TMethod TFunc_Instances_DisplayObject_opaqueBackgroundSet::Method
    = &Instances::fl_display::DisplayObject::opaqueBackgroundSet;
template <> const TFunc_Instances_DisplayObject_parentGet::TMethod TFunc_Instances_DisplayObject_parentGet::Method
    = &Instances::fl_display::DisplayObject::parentGet;
template <> const TFunc_Instances_DisplayObject_rootGet::TMethod TFunc_Instances_DisplayObject_rootGet::Method
    = &Instances::fl_display::DisplayObject::rootGet;
template <> const TFunc_Instances_DisplayObject_rotationGet::TMethod TFunc_Instances_DisplayObject_rotationGet::Method
    = &Instances::fl_display::DisplayObject::rotationGet;
template <> const TFunc_Instances_DisplayObject_rotationSet::TMethod TFunc_Instances_DisplayObject_rotationSet::Method
    = &Instances::fl_display::DisplayObject::rotationSet;
template <> const TFunc_Instances_DisplayObject_rotationXGet::TMethod TFunc_Instances_DisplayObject_rotationXGet::Method
    = &Instances::fl_display::DisplayObject::rotationXGet;
template <> const TFunc_Instances_DisplayObject_rotationXSet::TMethod TFunc_Instances_DisplayObject_rotationXSet::Method
    = &Instances::fl_display::DisplayObject::rotationXSet;
template <> const TFunc_Instances_DisplayObject_rotationYGet::TMethod TFunc_Instances_DisplayObject_rotationYGet::Method
    = &Instances::fl_display::DisplayObject::rotationYGet;
template <> const TFunc_Instances_DisplayObject_rotationYSet::TMethod TFunc_Instances_DisplayObject_rotationYSet::Method
    = &Instances::fl_display::DisplayObject::rotationYSet;
template <> const TFunc_Instances_DisplayObject_rotationZGet::TMethod TFunc_Instances_DisplayObject_rotationZGet::Method
    = &Instances::fl_display::DisplayObject::rotationZGet;
template <> const TFunc_Instances_DisplayObject_rotationZSet::TMethod TFunc_Instances_DisplayObject_rotationZSet::Method
    = &Instances::fl_display::DisplayObject::rotationZSet;
template <> const TFunc_Instances_DisplayObject_scale9GridGet::TMethod TFunc_Instances_DisplayObject_scale9GridGet::Method
    = &Instances::fl_display::DisplayObject::scale9GridGet;
template <> const TFunc_Instances_DisplayObject_scale9GridSet::TMethod TFunc_Instances_DisplayObject_scale9GridSet::Method
    = &Instances::fl_display::DisplayObject::scale9GridSet;
template <> const TFunc_Instances_DisplayObject_scaleXGet::TMethod TFunc_Instances_DisplayObject_scaleXGet::Method
    = &Instances::fl_display::DisplayObject::scaleXGet;
template <> const TFunc_Instances_DisplayObject_scaleXSet::TMethod TFunc_Instances_DisplayObject_scaleXSet::Method
    = &Instances::fl_display::DisplayObject::scaleXSet;
template <> const TFunc_Instances_DisplayObject_scaleYGet::TMethod TFunc_Instances_DisplayObject_scaleYGet::Method
    = &Instances::fl_display::DisplayObject::scaleYGet;
template <> const TFunc_Instances_DisplayObject_scaleYSet::TMethod TFunc_Instances_DisplayObject_scaleYSet::Method
    = &Instances::fl_display::DisplayObject::scaleYSet;
template <> const TFunc_Instances_DisplayObject_scaleZGet::TMethod TFunc_Instances_DisplayObject_scaleZGet::Method
    = &Instances::fl_display::DisplayObject::scaleZGet;
template <> const TFunc_Instances_DisplayObject_scaleZSet::TMethod TFunc_Instances_DisplayObject_scaleZSet::Method
    = &Instances::fl_display::DisplayObject::scaleZSet;
template <> const TFunc_Instances_DisplayObject_scrollRectGet::TMethod TFunc_Instances_DisplayObject_scrollRectGet::Method
    = &Instances::fl_display::DisplayObject::scrollRectGet;
template <> const TFunc_Instances_DisplayObject_scrollRectSet::TMethod TFunc_Instances_DisplayObject_scrollRectSet::Method
    = &Instances::fl_display::DisplayObject::scrollRectSet;
template <> const TFunc_Instances_DisplayObject_stageGet::TMethod TFunc_Instances_DisplayObject_stageGet::Method
    = &Instances::fl_display::DisplayObject::stageGet;
template <> const TFunc_Instances_DisplayObject_transformGet::TMethod TFunc_Instances_DisplayObject_transformGet::Method
    = &Instances::fl_display::DisplayObject::transformGet;
template <> const TFunc_Instances_DisplayObject_transformSet::TMethod TFunc_Instances_DisplayObject_transformSet::Method
    = &Instances::fl_display::DisplayObject::transformSet;
template <> const TFunc_Instances_DisplayObject_visibleGet::TMethod TFunc_Instances_DisplayObject_visibleGet::Method
    = &Instances::fl_display::DisplayObject::visibleGet;
template <> const TFunc_Instances_DisplayObject_visibleSet::TMethod TFunc_Instances_DisplayObject_visibleSet::Method
    = &Instances::fl_display::DisplayObject::visibleSet;
template <> const TFunc_Instances_DisplayObject_widthGet::TMethod TFunc_Instances_DisplayObject_widthGet::Method
    = &Instances::fl_display::DisplayObject::widthGet;
template <> const TFunc_Instances_DisplayObject_widthSet::TMethod TFunc_Instances_DisplayObject_widthSet::Method
    = &Instances::fl_display::DisplayObject::widthSet;
template <> const TFunc_Instances_DisplayObject_xGet::TMethod TFunc_Instances_DisplayObject_xGet::Method
    = &Instances::fl_display::DisplayObject::xGet;
template <> const TFunc_Instances_DisplayObject_xSet::TMethod TFunc_Instances_DisplayObject_xSet::Method
    = &Instances::fl_display::DisplayObject::xSet;
template <> const TFunc_Instances_DisplayObject_yGet::TMethod TFunc_Instances_DisplayObject_yGet::Method
    = &Instances::fl_display::DisplayObject::yGet;
template <> const TFunc_Instances_DisplayObject_ySet::TMethod TFunc_Instances_DisplayObject_ySet::Method
    = &Instances::fl_display::DisplayObject::ySet;
template <> const TFunc_Instances_DisplayObject_zGet::TMethod TFunc_Instances_DisplayObject_zGet::Method
    = &Instances::fl_display::DisplayObject::zGet;
template <> const TFunc_Instances_DisplayObject_zSet::TMethod TFunc_Instances_DisplayObject_zSet::Method
    = &Instances::fl_display::DisplayObject::zSet;
template <> const TFunc_Instances_DisplayObject_getBounds::TMethod TFunc_Instances_DisplayObject_getBounds::Method
    = &Instances::fl_display::DisplayObject::getBounds;
template <> const TFunc_Instances_DisplayObject_getRect::TMethod TFunc_Instances_DisplayObject_getRect::Method
    = &Instances::fl_display::DisplayObject::getRect;
template <> const TFunc_Instances_DisplayObject_globalToLocal::TMethod TFunc_Instances_DisplayObject_globalToLocal::Method
    = &Instances::fl_display::DisplayObject::globalToLocal;
template <> const TFunc_Instances_DisplayObject_globalToLocal3D::TMethod TFunc_Instances_DisplayObject_globalToLocal3D::Method
    = &Instances::fl_display::DisplayObject::globalToLocal3D;
template <> const TFunc_Instances_DisplayObject_hitTestObject::TMethod TFunc_Instances_DisplayObject_hitTestObject::Method
    = &Instances::fl_display::DisplayObject::hitTestObject;
template <> const TFunc_Instances_DisplayObject_hitTestPoint::TMethod TFunc_Instances_DisplayObject_hitTestPoint::Method
    = &Instances::fl_display::DisplayObject::hitTestPoint;
template <> const TFunc_Instances_DisplayObject_localToGlobal::TMethod TFunc_Instances_DisplayObject_localToGlobal::Method
    = &Instances::fl_display::DisplayObject::localToGlobal;
template <> const TFunc_Instances_DisplayObject_local3DToGlobal::TMethod TFunc_Instances_DisplayObject_local3DToGlobal::Method
    = &Instances::fl_display::DisplayObject::local3DToGlobal;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void DisplayObject::accessibilityPropertiesGet(SPtr<fl_accessibility::AccessibilityProperties> &) {
    WARN_NOT_IMPLEMENTED("instance::DisplayObject::accessibilityPropertiesGet");
}

void DisplayObject::accessibilityPropertiesSet(const Value &, fl_accessibility::AccessibilityProperties *) {
    WARN_NOT_IMPLEMENTED("instance::DisplayObject::accessibilityPropertiesSet");
}

void DisplayObject::alphaGet(double &result) {
    result = pDispObj->GetAlpha() / 100.0;
}

void DisplayObject::alphaSet(const Value &result, double value) {
    pDispObj->SetAlpha(value * 100.0);
}

void DisplayObject::cacheAsBitmapGet(bool &result) {
    result = pDispObj->GetFilters() != 0;
}

void DisplayObject::cacheAsBitmapSet(const Value &result, bool value) {
    pDispObj->SetCacheAsBitmap(value);
}

void DisplayObject::heightGet(double &result) {
    result = pDispObj->GetHeight();
}

void DisplayObject::heightSet(const Value &result, double value) {
    pDispObj->SetHeight(value);
}

void DisplayObject::maskGet(SPtr<DisplayObject> &result) {
    result = NULL;
    if (pDispObj) {
        if (pDispObj->GetMask())
            result = ToAvmDisplayObj(pDispObj->GetMask())->GetAS3Obj();
    }
}

void DisplayObject::maskSet(const Value &result, DisplayObject *value) {
    if (!value) {
        pDispObj->SetMask(0);
    } else {
        if (!value->pDispObj)
            value->CreateStageObject();
        pDispObj->SetMask(value->pDispObj);
    }
}

void DisplayObject::mouseXGet(double &result) {
    result = pDispObj->GetMouseX();
}

void DisplayObject::mouseYGet(double &result) {
    result = pDispObj->GetMouseY();
}

void DisplayObject::opaqueBackgroundGet(SPtr<fl::Object> &) {
    WARN_NOT_IMPLEMENTED("DisplayObject::opaqueBackgroundGet");
}

void DisplayObject::rotationGet(double &result) {
    result = pDispObj->GetRotation();
}

void DisplayObject::rotationSet(const Value &result, double value) {
    pDispObj->SetRotation(value);
}

void DisplayObject::rotationXGet(double &result) {
    result = pDispObj->GetXRotation();
}

void DisplayObject::rotationXSet(const Value &result, double value) {
    pDispObj->SetXRotation(value);
}

void DisplayObject::rotationYGet(double &result) {
    result = pDispObj->GetYRotation();
}

void DisplayObject::rotationYSet(const Value &result, double value) {
    pDispObj->SetYRotation(value);
}

void DisplayObject::rotationZGet(double &result) {
    result = pDispObj->GetRotation();
}

void DisplayObject::rotationZSet(const Value &result, double value) {
    pDispObj->SetRotation(value);
}

void DisplayObject::scaleXGet(double &result) {
    result = pDispObj->GetXScale() / 100.0;
}

void DisplayObject::scaleXSet(const Value &result, double value) {
    pDispObj->SetXScale(value * 100.0);
}

void DisplayObject::scaleYGet(double &result) {
    result = pDispObj->GetYScale() / 100.0;
}

void DisplayObject::scaleYSet(const Value &result, double value) {
    pDispObj->SetYScale(value * 100.0);
}

void DisplayObject::scaleZGet(double &result) {
    result = pDispObj->GetZScale() / 100.0;
}

void DisplayObject::scaleZSet(const Value &result, double value) {
    pDispObj->SetZScale(value * 100.0);
}

void DisplayObject::visibleGet(bool &result) {
    result = pDispObj->GetVisible();
}

void DisplayObject::visibleSet(const Value &result, bool value) {
    pDispObj->SetVisible(value);
}

void DisplayObject::widthGet(double &result) {
    result = pDispObj->GetWidth();
}

void DisplayObject::widthSet(const Value &result, double value) {
    pDispObj->SetWidth(value);
}

void DisplayObject::xGet(double &result) {
    result = pDispObj->GetX();
}

void DisplayObject::xSet(const Value &result, double value) {
    pDispObj->SetX(value);
}

void DisplayObject::yGet(double &result) {
    result = pDispObj->GetY();
}

void DisplayObject::ySet(const Value &result, double value) {
    pDispObj->SetY(value);
}

void DisplayObject::zGet(double &result) {
    result = pDispObj->GetZ() * 0.05;
}

void DisplayObject::zSet(const Value &result, double value) {
    pDispObj->SetZ(value * 20.0);
}

SPtr<fl_accessibility::AccessibilityProperties> DisplayObject::accessibilityPropertiesGet() {
    SPtr<fl_accessibility::AccessibilityProperties> result;
    WARN_NOT_IMPLEMENTED("instance::DisplayObject::accessibilityPropertiesGet");
    return result;
}

SPtr<fl::Array> DisplayObject::filtersGet() {
    SPtr<fl::Array> result;
    filtersGet(result);
    return result;
}

SPtr<LoaderInfo> DisplayObject::loaderInfoGet() {
    SPtr<LoaderInfo> result;
    loaderInfoGet(result);
    return result;
}

SPtr<DisplayObjectContainer> DisplayObject::parentGet() {
    SPtr<DisplayObjectContainer> result;
    parentGet(result);
    return result;
}

SPtr<fl_geom::Rectangle> DisplayObject::scale9GridGet() {
    SPtr<fl_geom::Rectangle> result;
    scale9GridGet(result);
    return result;
}

SPtr<fl_geom::Rectangle> DisplayObject::scrollRectGet() {
    SPtr<fl_geom::Rectangle> result;
    scrollRectGet(result);
    return result;
}

SPtr<Stage> DisplayObject::stageGet() {
    SPtr<Stage> result;
    stageGet(result);
    return result;
}

SPtr<fl_geom::Transform> DisplayObject::transformGet() {
    SPtr<fl_geom::Transform> result;
    transformGet(result);
    return result;
}

SPtr<fl_geom::Rectangle> DisplayObject::getBounds(DisplayObject *value) {
    SPtr<fl_geom::Rectangle> result;
    getBounds(result, value);
    return result;
}

SPtr<fl_geom::Rectangle> DisplayObject::getRect(DisplayObject *value) {
    SPtr<fl_geom::Rectangle> result;
    getRect(result, value);
    return result;
}

SPtr<fl_geom::Point> DisplayObject::globalToLocal(fl_geom::Point *value) {
    SPtr<fl_geom::Point> result;
    globalToLocal(result, value);
    return result;
}

SPtr<fl_geom::Vector3D> DisplayObject::globalToLocal3D(fl_geom::Point *value) {
    SPtr<fl_geom::Vector3D> result;
    globalToLocal3D(result, value);
    return result;
}

SPtr<fl_geom::Point> DisplayObject::localToGlobal(fl_geom::Point *value) {
    SPtr<fl_geom::Point> result;
    localToGlobal(result, value);
    return result;
}

SPtr<fl_geom::Point> DisplayObject::local3DToGlobal(fl_geom::Vector3D *value) {
    SPtr<fl_geom::Point> result;
    local3DToGlobal(result, value);
    return result;
}

void DisplayObject::SetLoaderInfo(const Loader &arLoader) {
    pLoaderInfo.SetPtr(arLoader.GetContentLoaderInfo());
}

void DisplayObject::ForEachChild_GC(Collector *prcc, GcOp op) const {
    fl_events::EventDispatcher::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, pLoaderInfo, op);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *DisplayObject::tit[96] = {
    &AS3::fl_accessibility::AccessibilityPropertiesTI,
    NULL, &AS3::fl_accessibility::AccessibilityPropertiesTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_display::LoaderInfoTI,
    &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl_display::DisplayObjectContainerTI,
    &AS3::fl_display::DisplayObjectTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::RectangleTI,
    NULL, &AS3::fl_geom::RectangleTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::RectangleTI,
    NULL, &AS3::fl_geom::RectangleTI,
    &AS3::fl_display::StageTI,
    &AS3::fl_geom::TransformTI,
    NULL, &AS3::fl_geom::TransformTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI,
    &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::PointTI,
    &AS3::fl::BooleanTI, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl::BooleanTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::BooleanTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::Vector3DTI,
};

const ThunkInfo DisplayObject::ti[62] = {
    {TFunc_Instances_DisplayObject_accessibilityPropertiesGet::Func, &DisplayObject::tit[0], "accessibilityProperties", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_accessibilityPropertiesSet::Func, &DisplayObject::tit[1], "accessibilityProperties", NULL,
     Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_alphaGet::Func, &DisplayObject::tit[3], "alpha", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_alphaSet::Func, &DisplayObject::tit[4], "alpha", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_blendModeGet::Func, &DisplayObject::tit[6], "blendMode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_blendModeSet::Func, &DisplayObject::tit[7], "blendMode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_cacheAsBitmapGet::Func, &DisplayObject::tit[9], "cacheAsBitmap", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_DisplayObject_cacheAsBitmapSet::Func, &DisplayObject::tit[10], "cacheAsBitmap", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_DisplayObject_filtersGet::Func, &DisplayObject::tit[12], "filters", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_filtersSet::Func, &DisplayObject::tit[13], "filters", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_heightGet::Func, &DisplayObject::tit[15], "height", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_heightSet::Func, &DisplayObject::tit[16], "height", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_loaderInfoGet::Func, &DisplayObject::tit[18], "loaderInfo", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_maskGet::Func, &DisplayObject::tit[19], "mask", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_maskSet::Func, &DisplayObject::tit[20], "mask", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_mouseXGet::Func, &DisplayObject::tit[22], "mouseX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_mouseYGet::Func, &DisplayObject::tit[23], "mouseY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_nameGet::Func, &DisplayObject::tit[24], "name", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_nameSet::Func, &DisplayObject::tit[25], "name", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_opaqueBackgroundGet::Func, &DisplayObject::tit[27], "opaqueBackground", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_opaqueBackgroundSet::Func, &DisplayObject::tit[28], "opaqueBackground", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_parentGet::Func, &DisplayObject::tit[30], "parent", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_rootGet::Func, &DisplayObject::tit[31], "root", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_rotationGet::Func, &DisplayObject::tit[32], "rotation", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_rotationSet::Func, &DisplayObject::tit[33], "rotation", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_rotationXGet::Func, &DisplayObject::tit[35], "rotationX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_rotationXSet::Func, &DisplayObject::tit[36], "rotationX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_rotationYGet::Func, &DisplayObject::tit[38], "rotationY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_rotationYSet::Func, &DisplayObject::tit[39], "rotationY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_rotationZGet::Func, &DisplayObject::tit[41], "rotationZ", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_rotationZSet::Func, &DisplayObject::tit[42], "rotationZ", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_scale9GridGet::Func, &DisplayObject::tit[44], "scale9Grid", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_scale9GridSet::Func, &DisplayObject::tit[45], "scale9Grid", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_scaleXGet::Func, &DisplayObject::tit[47], "scaleX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_scaleXSet::Func, &DisplayObject::tit[48], "scaleX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_scaleYGet::Func, &DisplayObject::tit[50], "scaleY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_scaleYSet::Func, &DisplayObject::tit[51], "scaleY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_scaleZGet::Func, &DisplayObject::tit[53], "scaleZ", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_scaleZSet::Func, &DisplayObject::tit[54], "scaleZ", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_scrollRectGet::Func, &DisplayObject::tit[56], "scrollRect", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_scrollRectSet::Func, &DisplayObject::tit[57], "scrollRect", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_stageGet::Func, &DisplayObject::tit[59], "stage", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_transformGet::Func, &DisplayObject::tit[60], "transform", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_transformSet::Func, &DisplayObject::tit[61], "transform", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_visibleGet::Func, &DisplayObject::tit[63], "visible", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_visibleSet::Func, &DisplayObject::tit[64], "visible", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_widthGet::Func, &DisplayObject::tit[66], "width", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_widthSet::Func, &DisplayObject::tit[67], "width", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_xGet::Func, &DisplayObject::tit[69], "x", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_xSet::Func, &DisplayObject::tit[70], "x", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_yGet::Func, &DisplayObject::tit[72], "y", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_ySet::Func, &DisplayObject::tit[73], "y", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_zGet::Func, &DisplayObject::tit[75], "z", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_zSet::Func, &DisplayObject::tit[76], "z", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_getBounds::Func, &DisplayObject::tit[78], "getBounds", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_DisplayObject_getRect::Func, &DisplayObject::tit[80], "getRect", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_globalToLocal::Func, &DisplayObject::tit[82], "globalToLocal", NULL, Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_DisplayObject_globalToLocal3D::Func, &DisplayObject::tit[84], "globalToLocal3D", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_DisplayObject_hitTestObject::Func, &DisplayObject::tit[86], "hitTestObject", NULL, Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_DisplayObject_hitTestPoint::Func, &DisplayObject::tit[88], "hitTestPoint", NULL, Abc::NS_Public, CT_Method, 2, 3, 0,
     0, NULL},
    {TFunc_Instances_DisplayObject_localToGlobal::Func, &DisplayObject::tit[92], "localToGlobal", NULL, Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_DisplayObject_local3DToGlobal::Func, &DisplayObject::tit[94], "local3DToGlobal", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
};

DisplayObject::DisplayObject(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {
    SetTraitsType(Traits_DisplayObject);
}

void DisplayObject::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<DisplayObject &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

DisplayObject::DisplayObject(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {
    SetTraitsType(Traits_DisplayObject);
}

Pickable<Traits> DisplayObject::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DisplayObject(vm, AS3::fl_display::DisplayObjectCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::DisplayObjectCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

static const TypeInfo *DisplayObjectImplements[2] = {&AS3::fl_display::IBitmapDrawableTI, NULL};

const TypeInfo DisplayObjectTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::DisplayObject::InstanceType),
    0, 0, 62, 0,
    "DisplayObject", "flash.display", &AS3::fl_events::EventDispatcherTI,
    DisplayObjectImplements
};

const ClassInfo DisplayObjectCI = {
    &DisplayObjectTI,
    ClassTraits::fl_display::DisplayObject::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::DisplayObject::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
long GetMethodDefArg<Instances::fl_display::DisplayObjectContainer, 16, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_mouseChildrenGet,
                    bool> TFunc_Instances_DisplayObjectContainer_mouseChildrenGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_mouseChildrenSet,
                    const Value, bool> TFunc_Instances_DisplayObjectContainer_mouseChildrenSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_numChildrenGet,
                    long> TFunc_Instances_DisplayObjectContainer_numChildrenGet;
typedef ThunkFunc0<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_tabChildrenGet,
                    bool> TFunc_Instances_DisplayObjectContainer_tabChildrenGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_tabChildrenSet,
                    const Value, bool> TFunc_Instances_DisplayObjectContainer_tabChildrenSet;
typedef ThunkFunc0<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_textSnapshotGet,
                    SPtr<Instances::fl_text::TextSnapshot>> TFunc_Instances_DisplayObjectContainer_textSnapshotGet;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_addChild,
                    SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject *>
    TFunc_Instances_DisplayObjectContainer_addChild;
typedef ThunkFunc2<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_addChildAt,
                    SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject *, long>
    TFunc_Instances_DisplayObjectContainer_addChildAt;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer,
                    Instances::fl_display::DisplayObjectContainer::mid_areInaccessibleObjectsUnderPoint, bool,
                    Instances::fl_geom::Point *> TFunc_Instances_DisplayObjectContainer_areInaccessibleObjectsUnderPoint;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_contains, bool,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_DisplayObjectContainer_contains;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_getChildAt,
                    SPtr<Instances::fl_display::DisplayObject>, long> TFunc_Instances_DisplayObjectContainer_getChildAt;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_getChildByName,
                    SPtr<Instances::fl_display::DisplayObject>, const ASString &> TFunc_Instances_DisplayObjectContainer_getChildByName;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_getChildIndex,
                    long, Instances::fl_display::DisplayObject *> TFunc_Instances_DisplayObjectContainer_getChildIndex;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer,
                    Instances::fl_display::DisplayObjectContainer::mid_getObjectsUnderPoint, SPtr<Instances::fl::Array>,
                    Instances::fl_geom::Point *> TFunc_Instances_DisplayObjectContainer_getObjectsUnderPoint;
typedef ThunkFunc2<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_removeChild, Value,
                    unsigned int, const Value *> TFunc_Instances_DisplayObjectContainer_removeChild;
typedef ThunkFunc1<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_removeChildAt,
                    SPtr<Instances::fl_display::DisplayObject>, long> TFunc_Instances_DisplayObjectContainer_removeChildAt;
typedef ThunkFunc2<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_removeChildren,
                    const Value, long, long> TFunc_Instances_DisplayObjectContainer_removeChildren;
typedef ThunkFunc2<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_setChildIndex,
                    const Value, Instances::fl_display::DisplayObject *, long> TFunc_Instances_DisplayObjectContainer_setChildIndex;
typedef ThunkFunc2<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_swapChildren,
                    const Value, Instances::fl_display::DisplayObject *, Instances::fl_display::DisplayObject *>
    TFunc_Instances_DisplayObjectContainer_swapChildren;
typedef ThunkFunc2<Instances::fl_display::DisplayObjectContainer, Instances::fl_display::DisplayObjectContainer::mid_swapChildrenAt,
                    const Value, long, long> TFunc_Instances_DisplayObjectContainer_swapChildrenAt;

template <> const TFunc_Instances_DisplayObjectContainer_mouseChildrenGet::TMethod TFunc_Instances_DisplayObjectContainer_mouseChildrenGet::Method
    = &Instances::fl_display::DisplayObjectContainer::mouseChildrenGet;
template <> const TFunc_Instances_DisplayObjectContainer_mouseChildrenSet::TMethod TFunc_Instances_DisplayObjectContainer_mouseChildrenSet::Method
    = &Instances::fl_display::DisplayObjectContainer::mouseChildrenSet;
template <> const TFunc_Instances_DisplayObjectContainer_numChildrenGet::TMethod TFunc_Instances_DisplayObjectContainer_numChildrenGet::Method
    = &Instances::fl_display::DisplayObjectContainer::numChildrenGet;
template <> const TFunc_Instances_DisplayObjectContainer_tabChildrenGet::TMethod TFunc_Instances_DisplayObjectContainer_tabChildrenGet::Method
    = &Instances::fl_display::DisplayObjectContainer::tabChildrenGet;
template <> const TFunc_Instances_DisplayObjectContainer_tabChildrenSet::TMethod TFunc_Instances_DisplayObjectContainer_tabChildrenSet::Method
    = &Instances::fl_display::DisplayObjectContainer::tabChildrenSet;
template <> const TFunc_Instances_DisplayObjectContainer_textSnapshotGet::TMethod TFunc_Instances_DisplayObjectContainer_textSnapshotGet::Method
    = &Instances::fl_display::DisplayObjectContainer::textSnapshotGet;
template <> const TFunc_Instances_DisplayObjectContainer_addChild::TMethod TFunc_Instances_DisplayObjectContainer_addChild::Method
    = &Instances::fl_display::DisplayObjectContainer::addChild;
template <> const TFunc_Instances_DisplayObjectContainer_addChildAt::TMethod TFunc_Instances_DisplayObjectContainer_addChildAt::Method
    = &Instances::fl_display::DisplayObjectContainer::addChildAt;
template <> const TFunc_Instances_DisplayObjectContainer_areInaccessibleObjectsUnderPoint::TMethod TFunc_Instances_DisplayObjectContainer_areInaccessibleObjectsUnderPoint::Method
    = &Instances::fl_display::DisplayObjectContainer::areInaccessibleObjectsUnderPoint;
template <> const TFunc_Instances_DisplayObjectContainer_contains::TMethod TFunc_Instances_DisplayObjectContainer_contains::Method
    = &Instances::fl_display::DisplayObjectContainer::contains;
template <> const TFunc_Instances_DisplayObjectContainer_getChildAt::TMethod TFunc_Instances_DisplayObjectContainer_getChildAt::Method
    = &Instances::fl_display::DisplayObjectContainer::getChildAt;
template <> const TFunc_Instances_DisplayObjectContainer_getChildByName::TMethod TFunc_Instances_DisplayObjectContainer_getChildByName::Method
    = &Instances::fl_display::DisplayObjectContainer::getChildByName;
template <> const TFunc_Instances_DisplayObjectContainer_getChildIndex::TMethod TFunc_Instances_DisplayObjectContainer_getChildIndex::Method
    = &Instances::fl_display::DisplayObjectContainer::getChildIndex;
template <> const TFunc_Instances_DisplayObjectContainer_getObjectsUnderPoint::TMethod TFunc_Instances_DisplayObjectContainer_getObjectsUnderPoint::Method
    = &Instances::fl_display::DisplayObjectContainer::getObjectsUnderPoint;
template <> const TFunc_Instances_DisplayObjectContainer_removeChild::TMethod TFunc_Instances_DisplayObjectContainer_removeChild::Method
    = &Instances::fl_display::DisplayObjectContainer::removeChild;
template <> const TFunc_Instances_DisplayObjectContainer_removeChildAt::TMethod TFunc_Instances_DisplayObjectContainer_removeChildAt::Method
    = &Instances::fl_display::DisplayObjectContainer::removeChildAt;
template <> const TFunc_Instances_DisplayObjectContainer_removeChildren::TMethod TFunc_Instances_DisplayObjectContainer_removeChildren::Method
    = &Instances::fl_display::DisplayObjectContainer::removeChildren;
template <> const TFunc_Instances_DisplayObjectContainer_setChildIndex::TMethod TFunc_Instances_DisplayObjectContainer_setChildIndex::Method
    = &Instances::fl_display::DisplayObjectContainer::setChildIndex;
template <> const TFunc_Instances_DisplayObjectContainer_swapChildren::TMethod TFunc_Instances_DisplayObjectContainer_swapChildren::Method
    = &Instances::fl_display::DisplayObjectContainer::swapChildren;
template <> const TFunc_Instances_DisplayObjectContainer_swapChildrenAt::TMethod TFunc_Instances_DisplayObjectContainer_swapChildrenAt::Method
    = &Instances::fl_display::DisplayObjectContainer::swapChildrenAt;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

DisplayObjectContainer::DisplayObjectContainer(InstanceTraits::Traits &t) : InteractiveObject(t) {}

void DisplayObjectContainer::mouseChildrenGet(bool &result) {
    result = !GetIntObj()->IsMouseChildrenDisabledFlagSet();
}

void DisplayObjectContainer::mouseChildrenSet(const Value &result, bool value) {
    GetIntObj()->SetMouseChildrenDisabledFlag(!value);
}

void DisplayObjectContainer::numChildrenGet(long &result) {
    result = static_cast<long>(GetContainer()->GetNumChildren());
}

void DisplayObjectContainer::tabChildrenGet(bool &result) {
    result = !GetIntObj()->IsTabChildrenDisabledFlagSet();
}

void DisplayObjectContainer::tabChildrenSet(const Value &result, bool value) {
    GetIntObj()->SetTabChildrenDisabledFlag(!value);

    SPtr<fl_events::Event> event = CreateEventObject(GetStringManager().CreateConstString("tabChildrenChange"), true, false);
    Dispatch(event, pDispObj);
}

void DisplayObjectContainer::addChild(SPtr<DisplayObject> &result, DisplayObject *child) {
    if (!child) {
        GetVM().ThrowTypeError(VM::Error(VM::eNullPointerError, GetVM()));
        return;
    }
    if (child == this) {
        GetVM().ThrowArgumentError(VM::Error(VM::eAddObjectItselfError, GetVM()));
        return;
    }

    DisplayObjContainer *container = GetContainer();
    if (!child->pDispObj)
        child->CreateStageObject();

    GFx::DisplayObject *childObj = child->pDispObj;
    ToAvmDisplayObjContainer(container)->AddChild(childObj);
    result = child;
}

void DisplayObjectContainer::areInaccessibleObjectsUnderPoint(bool &, fl_geom::Point *) {
    WARN_NOT_IMPLEMENTED("DisplayObjectContainer::areInaccessibleObjectsUnderPoint");
}

void DisplayObjectContainer::contains(bool &result, DisplayObject *child) {
    if (!child) {
        GetVM().ThrowTypeError(VM::Error(VM::eNullPointerError, GetVM()));
        return;
    }
    result = GetContainer()->Contains(child->pDispObj);
}

void DisplayObjectContainer::getChildAt(SPtr<DisplayObject> &result, long index) {
    DisplayObjContainer *container = GetContainer();
    SPtr<DisplayObject> child = ToAvmDisplayObjContainer(container)->GetAS3ChildAt(index);
    if (!child)
        GetVM().ThrowRangeError(VM::Error(VM::eParamRangeError, GetVM()));
    else
        result = child;
}

void DisplayObjectContainer::getChildByName(SPtr<DisplayObject> &result, const ASString &name) {
    DisplayObjContainer *container = GetContainer();
    SPtr<DisplayObject> child = ToAvmDisplayObjContainer(container)->GetAS3ChildByName(name);
    if (!child)
        result = NULL;
    else
        result = child;
}

void DisplayObjectContainer::getChildIndex(long &result, DisplayObject *child) {
    if (!child) {
        GetVM().ThrowTypeError(VM::Error(VM::eNullPointerError, GetVM()));
        return;
    }

    DisplayObjContainer *container = GetContainer();
    const SPInt index = container->GetChildIndex(child->pDispObj);
    if (index < 0) {
        GetVM().ThrowArgumentError(VM::Error(VM::eMustBeChildError, GetVM()));
        return;
    }
    result = static_cast<long>(index);
}

void DisplayObjectContainer::removeChildren(const Value &result, long beginIndex, long endIndex) {
    DisplayObjContainer *container = GetContainer();
    const long count = container->GetNumChildren();
    if (beginIndex < 0 || beginIndex >= count || endIndex < 0) {
        GetVM().ThrowRangeError(VM::Error(VM::eParamRangeError, GetVM()));
        return;
    }

    AvmDisplayObjContainer *avmContainer = ToAvmDisplayObjContainer(container);
    for (long i = beginIndex; i < endIndex && i < count; ++i)
        avmContainer->RemoveChildAt(beginIndex);
    GetVM().GetUI().Output(FlashUI::Output_Warning, "The method instance::DisplayObjectContainer::removeChildren() is not implemented\n");
}

SPtr<fl_text::TextSnapshot> DisplayObjectContainer::textSnapshotGet() {
    SPtr<fl_text::TextSnapshot> result;
    textSnapshotGet(result);
    return result;
}

SPtr<DisplayObject> DisplayObjectContainer::addChild(DisplayObject *value) {
    SPtr<DisplayObject> result;
    addChild(result, value);
    return result;
}

SPtr<DisplayObject> DisplayObjectContainer::addChildAt(DisplayObject *a1, long a2) {
    SPtr<DisplayObject> result;
    addChildAt(result, a1, a2);
    return result;
}

SPtr<DisplayObject> DisplayObjectContainer::getChildAt(long value) {
    SPtr<DisplayObject> result;
    getChildAt(result, value);
    return result;
}

SPtr<DisplayObject> DisplayObjectContainer::getChildByName(const ASString &value) {
    SPtr<DisplayObject> result;
    getChildByName(result, value);
    return result;
}

SPtr<fl::Array> DisplayObjectContainer::getObjectsUnderPoint(fl_geom::Point *value) {
    SPtr<fl::Array> result;
    getObjectsUnderPoint(result, value);
    return result;
}

SPtr<DisplayObject> DisplayObjectContainer::removeChildAt(long value) {
    SPtr<DisplayObject> result;
    removeChildAt(result, value);
    return result;
}

DisplayObjectContainer::~DisplayObjectContainer() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *DisplayObjectContainer::tit[40] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_text::TextSnapshotTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl_display::DisplayObjectTI, &AS3::fl::int_TI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::PointTI,
    &AS3::fl::BooleanTI, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl::int_TI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl::StringTI,
    &AS3::fl::int_TI, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl::ArrayTI, &AS3::fl_geom::PointTI,
    &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI,
    NULL, &AS3::fl_display::DisplayObjectTI, &AS3::fl::int_TI,
    NULL, &AS3::fl_display::DisplayObjectTI, &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI,
};

const Abc::ConstValue DisplayObjectContainer::dva[1] = {
    {Abc::CONSTANT_Int, 1},
};

const ThunkInfo DisplayObjectContainer::ti[20] = {
    {TFunc_Instances_DisplayObjectContainer_mouseChildrenGet::Func, &DisplayObjectContainer::tit[0], "mouseChildren", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_mouseChildrenSet::Func, &DisplayObjectContainer::tit[1], "mouseChildren", NULL,
     Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_numChildrenGet::Func, &DisplayObjectContainer::tit[3], "numChildren", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_tabChildrenGet::Func, &DisplayObjectContainer::tit[4], "tabChildren", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_tabChildrenSet::Func, &DisplayObjectContainer::tit[5], "tabChildren", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_textSnapshotGet::Func, &DisplayObjectContainer::tit[7], "textSnapshot", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_addChild::Func, &DisplayObjectContainer::tit[8], "addChild", NULL, Abc::NS_Public, CT_Method,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_addChildAt::Func, &DisplayObjectContainer::tit[10], "addChildAt", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_areInaccessibleObjectsUnderPoint::Func, &DisplayObjectContainer::tit[13],
     "areInaccessibleObjectsUnderPoint", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_contains::Func, &DisplayObjectContainer::tit[15], "contains", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_getChildAt::Func, &DisplayObjectContainer::tit[17], "getChildAt", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_getChildByName::Func, &DisplayObjectContainer::tit[19], "getChildByName", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_getChildIndex::Func, &DisplayObjectContainer::tit[21], "getChildIndex", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_getObjectsUnderPoint::Func, &DisplayObjectContainer::tit[23], "getObjectsUnderPoint", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_removeChild::Func, &DisplayObjectContainer::tit[25], "removeChild", NULL, Abc::NS_Public,
     CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_removeChildAt::Func, &DisplayObjectContainer::tit[26], "removeChildAt", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_removeChildren::Func, &DisplayObjectContainer::tit[28], "removeChildren", NULL,
     Abc::NS_Public, CT_Method, 0, 2, 0, 1, &DisplayObjectContainer::dva[0]},
    {TFunc_Instances_DisplayObjectContainer_setChildIndex::Func, &DisplayObjectContainer::tit[31], "setChildIndex", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_swapChildren::Func, &DisplayObjectContainer::tit[34], "swapChildren", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_DisplayObjectContainer_swapChildrenAt::Func, &DisplayObjectContainer::tit[37], "swapChildrenAt", NULL,
     Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
};

DisplayObjectContainer::DisplayObjectContainer(VM &vm, const ClassInfo &ci) : fl_display::InteractiveObject(vm, ci) {
    SetTraitsType(Traits_DisplayObjectContainer);
}

void DisplayObjectContainer::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<DisplayObjectContainer &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

DisplayObjectContainer::DisplayObjectContainer(VM &vm, const ClassInfo &ci) : fl_display::InteractiveObject(vm, ci) {
    SetTraitsType(Traits_DisplayObjectContainer);
}

Pickable<Traits> DisplayObjectContainer::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DisplayObjectContainer(vm, AS3::fl_display::DisplayObjectContainerCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::DisplayObjectContainerCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo DisplayObjectContainerTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::DisplayObjectContainer::InstanceType),
    0, 0, 20, 0,
    "DisplayObjectContainer", "flash.display", &AS3::fl_display::InteractiveObjectTI,
    TypeInfo::None
};

const ClassInfo DisplayObjectContainerCI = {
    &DisplayObjectContainerTI,
    ClassTraits::fl_display::DisplayObjectContainer::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::DisplayObjectContainer::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::FrameLabel, Instances::fl_display::FrameLabel::mid_frameGet, long>
    TFunc_Instances_FrameLabel_frameGet;
typedef ThunkFunc0<Instances::fl_display::FrameLabel, Instances::fl_display::FrameLabel::mid_nameGet, ASString>
    TFunc_Instances_FrameLabel_nameGet;

template <> const TFunc_Instances_FrameLabel_frameGet::TMethod TFunc_Instances_FrameLabel_frameGet::Method
    = &Instances::fl_display::FrameLabel::frameGet;
template <> const TFunc_Instances_FrameLabel_nameGet::TMethod TFunc_Instances_FrameLabel_nameGet::Method
    = &Instances::fl_display::FrameLabel::nameGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

FrameLabel::FrameLabel(InstanceTraits::Traits &t) :
    Object(t), FrameNumber(~0u), FrameName(GetVM().GetStringManager().CreateEmptyString()) {
}

void FrameLabel::frameGet(long &result) {
    result = FrameNumber;
}

void FrameLabel::nameGet(ASString &result) {
    result = FrameName;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *FrameLabel::tit[2] = {
    &AS3::fl::int_TI,
    &AS3::fl::StringTI,
};

const ThunkInfo FrameLabel::ti[2] = {
    {TFunc_Instances_FrameLabel_frameGet::Func, &FrameLabel::tit[0], "frame", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_FrameLabel_nameGet::Func, &FrameLabel::tit[1], "name", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

FrameLabel::FrameLabel(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void FrameLabel::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<FrameLabel &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

FrameLabel::FrameLabel(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> FrameLabel::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FrameLabel(vm, AS3::fl_display::FrameLabelCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::FrameLabelCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo FrameLabelTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::FrameLabel::InstanceType),
    0, 0, 2, 0,
    "FrameLabel", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo FrameLabelCI = {
    &FrameLabelTI,
    ClassTraits::fl_display::FrameLabel::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::FrameLabel::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

GradientType::GradientType(ClassTraits::Traits &t) :
    Class(t), LINEAR("linear"), RADIAL("radial") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo GradientType::mi[2] = {
    {"LINEAR", NULL, offsetof(Classes::fl_display::GradientType, LINEAR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RADIAL", NULL, offsetof(Classes::fl_display::GradientType, RADIAL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

GradientType::GradientType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> GradientType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GradientType(vm, AS3::fl_display::GradientTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::GradientTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo GradientTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::GradientType::InstanceType),
    0, 2, 0, 0,
    "GradientType", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo GradientTypeCI = {
    &GradientTypeTI,
    ClassTraits::fl_display::GradientType::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::GradientType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
bool GetMethodDefArg<Instances::fl_display::Graphics, 0, 2, bool>(StringManager &) {
    return true;
}

template <>
double GetMethodDefArg<Instances::fl_display::Graphics, 1, 1, double>(StringManager &) {
    return 1;
}

template <>
ASString GetMethodDefArg<Instances::fl_display::Graphics, 8, 2, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("evenOdd", 7);
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc4<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_beginBitmapFill, const Value,
                    Instances::fl_display::BitmapData *, Instances::fl_geom::Matrix *, bool, bool> TFunc_Instances_Graphics_beginBitmapFill;
typedef ThunkFunc2<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_beginFill, const Value, unsigned long, double>
    TFunc_Instances_Graphics_beginFill;
typedef ThunkFunc2<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_beginGradientFill, Value, unsigned int,
                    const Value *> TFunc_Instances_Graphics_beginGradientFill;
typedef ThunkFunc0<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_clear, const Value> TFunc_Instances_Graphics_clear;
typedef ThunkFunc4<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_curveTo, const Value, double, double, double,
                    double> TFunc_Instances_Graphics_curveTo;
typedef ThunkFunc3<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_drawCircle, const Value, double, double, double>
    TFunc_Instances_Graphics_drawCircle;
typedef ThunkFunc4<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_drawEllipse, const Value, double, double,
                    double, double> TFunc_Instances_Graphics_drawEllipse;
typedef ThunkFunc1<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_drawGraphicsData, const Value,
                    Instances::fl_vec::Vector_object *> TFunc_Instances_Graphics_drawGraphicsData;
typedef ThunkFunc3<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_drawPath, const Value,
                    Instances::fl_vec::Vector_int *, Instances::fl_vec::Vector_double *, const ASString &>
    TFunc_Instances_Graphics_drawPath;
typedef ThunkFunc4<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_drawRect, const Value, double, double, double,
                    double> TFunc_Instances_Graphics_drawRect;
typedef ThunkFunc6<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_drawRoundRect, const Value, double, double,
                    double, double, double, double> TFunc_Instances_Graphics_drawRoundRect;
typedef ThunkFunc2<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_drawRoundRectComplex, Value, unsigned int,
                    const Value *> TFunc_Instances_Graphics_drawRoundRectComplex;
typedef ThunkFunc0<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_endFill, const Value>
    TFunc_Instances_Graphics_endFill;
typedef ThunkFunc2<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_lineGradientStyle, Value, unsigned int,
                    const Value *> TFunc_Instances_Graphics_lineGradientStyle;
typedef ThunkFunc2<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_lineStyle, Value, unsigned int, const Value *>
    TFunc_Instances_Graphics_lineStyle;
typedef ThunkFunc2<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_lineTo, const Value, double, double>
    TFunc_Instances_Graphics_lineTo;
typedef ThunkFunc2<Instances::fl_display::Graphics, Instances::fl_display::Graphics::mid_moveTo, const Value, double, double>
    TFunc_Instances_Graphics_moveTo;

template <> const TFunc_Instances_Graphics_beginBitmapFill::TMethod TFunc_Instances_Graphics_beginBitmapFill::Method
    = &Instances::fl_display::Graphics::beginBitmapFill;
template <> const TFunc_Instances_Graphics_beginFill::TMethod TFunc_Instances_Graphics_beginFill::Method
    = &Instances::fl_display::Graphics::beginFill;
template <> const TFunc_Instances_Graphics_beginGradientFill::TMethod TFunc_Instances_Graphics_beginGradientFill::Method
    = &Instances::fl_display::Graphics::beginGradientFill;
template <> const TFunc_Instances_Graphics_clear::TMethod TFunc_Instances_Graphics_clear::Method = &Instances::fl_display::Graphics::clear;
template <> const TFunc_Instances_Graphics_curveTo::TMethod TFunc_Instances_Graphics_curveTo::Method
    = &Instances::fl_display::Graphics::curveTo;
template <> const TFunc_Instances_Graphics_drawCircle::TMethod TFunc_Instances_Graphics_drawCircle::Method
    = &Instances::fl_display::Graphics::drawCircle;
template <> const TFunc_Instances_Graphics_drawEllipse::TMethod TFunc_Instances_Graphics_drawEllipse::Method
    = &Instances::fl_display::Graphics::drawEllipse;
template <> const TFunc_Instances_Graphics_drawGraphicsData::TMethod TFunc_Instances_Graphics_drawGraphicsData::Method
    = &Instances::fl_display::Graphics::drawGraphicsData;
template <> const TFunc_Instances_Graphics_drawPath::TMethod TFunc_Instances_Graphics_drawPath::Method
    = &Instances::fl_display::Graphics::drawPath;
template <> const TFunc_Instances_Graphics_drawRect::TMethod TFunc_Instances_Graphics_drawRect::Method
    = &Instances::fl_display::Graphics::drawRect;
template <> const TFunc_Instances_Graphics_drawRoundRect::TMethod TFunc_Instances_Graphics_drawRoundRect::Method
    = &Instances::fl_display::Graphics::drawRoundRect;
template <> const TFunc_Instances_Graphics_drawRoundRectComplex::TMethod TFunc_Instances_Graphics_drawRoundRectComplex::Method
    = &Instances::fl_display::Graphics::drawRoundRectComplex;
template <> const TFunc_Instances_Graphics_endFill::TMethod TFunc_Instances_Graphics_endFill::Method
    = &Instances::fl_display::Graphics::endFill;
template <> const TFunc_Instances_Graphics_lineGradientStyle::TMethod TFunc_Instances_Graphics_lineGradientStyle::Method
    = &Instances::fl_display::Graphics::lineGradientStyle;
template <> const TFunc_Instances_Graphics_lineStyle::TMethod TFunc_Instances_Graphics_lineStyle::Method
    = &Instances::fl_display::Graphics::lineStyle;
template <> const TFunc_Instances_Graphics_lineTo::TMethod TFunc_Instances_Graphics_lineTo::Method
    = &Instances::fl_display::Graphics::lineTo;
template <> const TFunc_Instances_Graphics_moveTo::TMethod TFunc_Instances_Graphics_moveTo::Method
    = &Instances::fl_display::Graphics::moveTo;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Graphics::Graphics(InstanceTraits::Traits &t) : Object(t), pDispObj(NULL) {}

void Graphics::beginFill(const Value &result, unsigned long aiValue, double adValue) {
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(true);
    pDrawing->BeginSolidFill(static_cast<unsigned int>(static_cast<__int64>(adValue * 255.0)) << 24 | aiValue);
}

void Graphics::beginGradientFill(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    CreateGradientHelper(auiValue, aValueconstconst, pDrawing->CreateNewComplexFill());
    pDrawing->BeginFill();
}

void Graphics::clear(const Value &result) {
    pDrawing->Clear();
    pDispObj->InvalidateHitResult();
    pDispObj->SetDirtyFlag();
}

void Graphics::curveTo(const Value &result, double adValue, double adValue2, double adValue3, double adValue4) {
    pDrawing->CurveTo(static_cast<float>(adValue) * 20.0f, static_cast<float>(adValue2) * 20.0f, static_cast<float>(adValue3) * 20.0f,
        static_cast<float>(adValue4) * 20.0f);
    pDispObj->InvalidateHitResult();
}

void Graphics::drawGraphicsData(const Value &, fl_vec::Vector_object *) {
    WARN_NOT_IMPLEMENTED("instance::Graphics::drawGraphicsData");
}

void Graphics::endFill(const Value &result) {
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(true);
    pDrawing->EndFill();
}

void Graphics::lineGradientStyle(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    CreateGradientHelper(auiValue, aValueconstconst, pDrawing->CreateLineComplexFill());
}

void Graphics::lineTo(const Value &result, double adValue, double adValue2) {
    pDrawing->LineTo(static_cast<float>(adValue * 20.0), static_cast<float>(adValue2 * 20.0));
    pDispObj->InvalidateHitResult();
}

void Graphics::moveTo(const Value &result, double adValue, double adValue2) {
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(false);
    pDrawing->MoveTo(static_cast<float>(adValue * 20.0), static_cast<float>(adValue2 * 20.0));
    pDispObj->InvalidateHitResult();
}

void Graphics::AcquirePath(bool abValue) {
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(abValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Graphics::tit[84] = {
    NULL, &AS3::fl_display::BitmapDataTI, &AS3::fl_geom::MatrixTI, &AS3::fl::BooleanTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::uintTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::ArrayTI, &AS3::fl::ArrayTI, &AS3::fl::ArrayTI, &AS3::fl_geom::MatrixTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::NumberTI,
    NULL,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, NULL,
    NULL, NULL, NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL,
    NULL, &AS3::fl::StringTI, &AS3::fl::ArrayTI, &AS3::fl::ArrayTI, &AS3::fl::ArrayTI, &AS3::fl_geom::MatrixTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::uintTI, &AS3::fl::NumberTI, &AS3::fl::BooleanTI, &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
};

const Abc::ConstValue Graphics::dva[19] = {
    {Abc::CONSTANT_True, 0}, {Abc::CONSTANT_False, 0}, {Abc::CONSTANT_Double, 7}, {Abc::CONSTANT_Utf8, 5}, {Abc::CONSTANT_Utf8, 6},
    {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Undefined, 0}, {Abc::CONSTANT_Utf8, 7}, {Abc::CONSTANT_Utf8, 5}, {Abc::CONSTANT_Utf8, 6},
    {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Undefined, 0}, {Abc::CONSTANT_Double, 7}, {Abc::CONSTANT_False, 0}, {Abc::CONSTANT_Utf8, 8},
    {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Double, 8}, {Abc::CONSTANT_Undefined, 0},
};

const ThunkInfo Graphics::ti[17] = {
    {TFunc_Instances_Graphics_beginBitmapFill::Func, &Graphics::tit[0], "beginBitmapFill", NULL, Abc::NS_Public, CT_Method, 1, 4, 0, 2,
     &Graphics::dva[0]},
    {TFunc_Instances_Graphics_beginFill::Func, &Graphics::tit[5], "beginFill", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 1,
     &Graphics::dva[2]},
    {TFunc_Instances_Graphics_beginGradientFill::Func, &Graphics::tit[8], "beginGradientFill", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 4, &Graphics::dva[3]},
    {TFunc_Instances_Graphics_clear::Func, &Graphics::tit[17], "clear", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Graphics_curveTo::Func, &Graphics::tit[18], "curveTo", NULL, Abc::NS_Public, CT_Method, 4, 4, 0, 0, NULL},
    {TFunc_Instances_Graphics_drawCircle::Func, &Graphics::tit[23], "drawCircle", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_Graphics_drawEllipse::Func, &Graphics::tit[27], "drawEllipse", NULL, Abc::NS_Public, CT_Method, 4, 4, 0, 0, NULL},
    {TFunc_Instances_Graphics_drawGraphicsData::Func, &Graphics::tit[32], "drawGraphicsData", NULL, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_Graphics_drawPath::Func, &Graphics::tit[34], "drawPath", NULL, Abc::NS_Public, CT_Method, 2, 3, 0, 1,
     &Graphics::dva[7]},
    {TFunc_Instances_Graphics_drawRect::Func, &Graphics::tit[38], "drawRect", NULL, Abc::NS_Public, CT_Method, 4, 4, 0, 0, NULL},
    {TFunc_Instances_Graphics_drawRoundRect::Func, &Graphics::tit[43], "drawRoundRect", NULL, Abc::NS_Public, CT_Method, 5, 6, 0, 0, NULL},
    {TFunc_Instances_Graphics_drawRoundRectComplex::Func, &Graphics::tit[50], "drawRoundRectComplex", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Graphics_endFill::Func, &Graphics::tit[59], "endFill", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Graphics_lineGradientStyle::Func, &Graphics::tit[60], "lineGradientStyle", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 4, &Graphics::dva[8]},
    {TFunc_Instances_Graphics_lineStyle::Func, &Graphics::tit[69], "lineStyle", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1,
     7, &Graphics::dva[12]},
    {TFunc_Instances_Graphics_lineTo::Func, &Graphics::tit[78], "lineTo", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Graphics_moveTo::Func, &Graphics::tit[81], "moveTo", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
};

Graphics::Graphics(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Graphics::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Graphics &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Graphics::Graphics(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Graphics::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Graphics(vm, AS3::fl_display::GraphicsCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::GraphicsCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo GraphicsTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::Graphics::InstanceType),
    0, 0, 17, 0,
    "Graphics", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo GraphicsCI = {
    &GraphicsTI,
    ClassTraits::fl_display::Graphics::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::Graphics::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_windingGet, ASString>
    TFunc_Instances_GraphicsPath_windingGet;
typedef ThunkFunc1<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_windingSet, const Value,
                    const ASString &> TFunc_Instances_GraphicsPath_windingSet;
typedef ThunkFunc6<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_cubicCurveTo, const Value, double,
                    double, double, double, double, double> TFunc_Instances_GraphicsPath_cubicCurveTo;
typedef ThunkFunc4<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_curveTo, const Value, double, double,
                    double, double> TFunc_Instances_GraphicsPath_curveTo;
typedef ThunkFunc2<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_lineTo, const Value, double, double>
    TFunc_Instances_GraphicsPath_lineTo;
typedef ThunkFunc2<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_moveTo, const Value, double, double>
    TFunc_Instances_GraphicsPath_moveTo;
typedef ThunkFunc2<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_wideLineTo, const Value, double, double>
    TFunc_Instances_GraphicsPath_wideLineTo;
typedef ThunkFunc2<Instances::fl_display::GraphicsPath, Instances::fl_display::GraphicsPath::mid_wideMoveTo, const Value, double, double>
    TFunc_Instances_GraphicsPath_wideMoveTo;

template <> const TFunc_Instances_GraphicsPath_windingGet::TMethod TFunc_Instances_GraphicsPath_windingGet::Method
    = &Instances::fl_display::GraphicsPath::windingGet;
template <> const TFunc_Instances_GraphicsPath_windingSet::TMethod TFunc_Instances_GraphicsPath_windingSet::Method
    = &Instances::fl_display::GraphicsPath::windingSet;
template <> const TFunc_Instances_GraphicsPath_cubicCurveTo::TMethod TFunc_Instances_GraphicsPath_cubicCurveTo::Method
    = &Instances::fl_display::GraphicsPath::cubicCurveTo;
template <> const TFunc_Instances_GraphicsPath_curveTo::TMethod TFunc_Instances_GraphicsPath_curveTo::Method
    = &Instances::fl_display::GraphicsPath::curveTo;
template <> const TFunc_Instances_GraphicsPath_lineTo::TMethod TFunc_Instances_GraphicsPath_lineTo::Method
    = &Instances::fl_display::GraphicsPath::lineTo;
template <> const TFunc_Instances_GraphicsPath_moveTo::TMethod TFunc_Instances_GraphicsPath_moveTo::Method
    = &Instances::fl_display::GraphicsPath::moveTo;
template <> const TFunc_Instances_GraphicsPath_wideLineTo::TMethod TFunc_Instances_GraphicsPath_wideLineTo::Method
    = &Instances::fl_display::GraphicsPath::wideLineTo;
template <> const TFunc_Instances_GraphicsPath_wideMoveTo::TMethod TFunc_Instances_GraphicsPath_wideMoveTo::Method
    = &Instances::fl_display::GraphicsPath::wideMoveTo;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

GraphicsPath::GraphicsPath(InstanceTraits::Traits &t) :
    Object(t), Winding(GetVM().GetStringManager().CreateString("evenOdd")) {
}

void GraphicsPath::windingGet(ASString &result) {
    result = Winding;
}

void GraphicsPath::cubicCurveTo(const Value &result, double adValue, double adValue2, double adValue3, double adValue4, double adValue5,
                                double adValue6) {
    commands->PushBack(6);
    data->PushBack(adValue);
    data->PushBack(adValue3);
    data->PushBack(adValue2);
    data->PushBack(adValue4);
    data->PushBack(adValue5);
    data->PushBack(adValue6);
}

void GraphicsPath::curveTo(const Value &result, double adValue, double adValue2, double adValue3, double adValue4) {
    commands->PushBack(3);
    data->PushBack(adValue);
    data->PushBack(adValue2);
    data->PushBack(adValue3);
    data->PushBack(adValue4);
}

void GraphicsPath::lineTo(const Value &result, double adValue, double adValue2) {
    commands->PushBack(2);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

void GraphicsPath::moveTo(const Value &result, double adValue, double adValue2) {
    commands->PushBack(2);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

void GraphicsPath::wideLineTo(const Value &result, double adValue, double adValue2) {
    commands->PushBack(5);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

void GraphicsPath::wideMoveTo(const Value &result, double adValue, double adValue2) {
    commands->PushBack(4);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *GraphicsPath::tit[27] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
};

const ThunkInfo GraphicsPath::ti[8] = {
    {TFunc_Instances_GraphicsPath_windingGet::Func, &GraphicsPath::tit[0], "winding", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GraphicsPath_windingSet::Func, &GraphicsPath::tit[1], "winding", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GraphicsPath_cubicCurveTo::Func, &GraphicsPath::tit[3], "cubicCurveTo", NULL, Abc::NS_Public, CT_Method, 6, 6, 0, 0,
     NULL},
    {TFunc_Instances_GraphicsPath_curveTo::Func, &GraphicsPath::tit[10], "curveTo", NULL, Abc::NS_Public, CT_Method, 4, 4, 0, 0, NULL},
    {TFunc_Instances_GraphicsPath_lineTo::Func, &GraphicsPath::tit[15], "lineTo", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_GraphicsPath_moveTo::Func, &GraphicsPath::tit[18], "moveTo", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_GraphicsPath_wideLineTo::Func, &GraphicsPath::tit[21], "wideLineTo", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
    {TFunc_Instances_GraphicsPath_wideMoveTo::Func, &GraphicsPath::tit[24], "wideMoveTo", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
};

const MemberInfo GraphicsPath::mi[2] = {
    {"commands", NULL, offsetof(Instances::fl_display::GraphicsPath, commands), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"data", NULL, offsetof(Instances::fl_display::GraphicsPath, data), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
};

GraphicsPath::GraphicsPath(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void GraphicsPath::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<GraphicsPath &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

GraphicsPath::GraphicsPath(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> GraphicsPath::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GraphicsPath(vm, AS3::fl_display::GraphicsPathCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::GraphicsPathCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

static const TypeInfo *GraphicsPathImplements[3] = {&AS3::fl_display::IGraphicsPathTI, &AS3::fl_display::IGraphicsDataTI, NULL};

const TypeInfo GraphicsPathTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::GraphicsPath::InstanceType),
    0, 0, 8, 2,
    "GraphicsPath", "flash.display", &AS3::fl::ObjectTI,
    GraphicsPathImplements
};

const ClassInfo GraphicsPathCI = {
    &GraphicsPathTI,
    ClassTraits::fl_display::GraphicsPath::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::GraphicsPath::ti,
    InstanceTraits::fl_display::GraphicsPath::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

GraphicsPathCommand::GraphicsPathCommand(ClassTraits::Traits &arTraits) : Class(arTraits), CUBIC_CURVE_TO(6), CURVE_TO(3), LINE_TO(2),
                                         MOVE_TO(1), NO_OP(0), WIDE_LINE_TO(5), WIDE_MOVE_TO(4) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo GraphicsPathCommand::mi[7] = {
    {"CUBIC_CURVE_TO", NULL, offsetof(Classes::fl_display::GraphicsPathCommand, CUBIC_CURVE_TO), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"CURVE_TO", NULL, offsetof(Classes::fl_display::GraphicsPathCommand, CURVE_TO), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"LINE_TO", NULL, offsetof(Classes::fl_display::GraphicsPathCommand, LINE_TO), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"MOVE_TO", NULL, offsetof(Classes::fl_display::GraphicsPathCommand, MOVE_TO), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"NO_OP", NULL, offsetof(Classes::fl_display::GraphicsPathCommand, NO_OP), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"WIDE_LINE_TO", NULL, offsetof(Classes::fl_display::GraphicsPathCommand, WIDE_LINE_TO), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"WIDE_MOVE_TO", NULL, offsetof(Classes::fl_display::GraphicsPathCommand, WIDE_MOVE_TO), Abc::NS_Public, SlotInfo::BT_Int, 1},
};

GraphicsPathCommand::GraphicsPathCommand(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> GraphicsPathCommand::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GraphicsPathCommand(vm, AS3::fl_display::GraphicsPathCommandCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::GraphicsPathCommandCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo GraphicsPathCommandTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::GraphicsPathCommand::InstanceType),
    0, 7, 0, 0,
    "GraphicsPathCommand", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo GraphicsPathCommandCI = {
    &GraphicsPathCommandTI,
    ClassTraits::fl_display::GraphicsPathCommand::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::GraphicsPathCommand::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

GraphicsPathWinding::GraphicsPathWinding(ClassTraits::Traits &t) :
    Class(t), EVEN_ODD("evenOdd"), NON_ZERO("nonZero") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo GraphicsPathWinding::mi[2] = {
    {"EVEN_ODD", NULL, offsetof(Classes::fl_display::GraphicsPathWinding, EVEN_ODD), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NON_ZERO", NULL, offsetof(Classes::fl_display::GraphicsPathWinding, NON_ZERO), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

GraphicsPathWinding::GraphicsPathWinding(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> GraphicsPathWinding::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GraphicsPathWinding(vm, AS3::fl_display::GraphicsPathWindingCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::GraphicsPathWindingCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo GraphicsPathWindingTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::GraphicsPathWinding::InstanceType),
    0, 2, 0, 0,
    "GraphicsPathWinding", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo GraphicsPathWindingCI = {
    &GraphicsPathWindingTI,
    ClassTraits::fl_display::GraphicsPathWinding::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::GraphicsPathWinding::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

IBitmapDrawable::IBitmapDrawable(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IBitmapDrawable::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IBitmapDrawable(vm, AS3::fl_display::IBitmapDrawableCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::IBitmapDrawableCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo IBitmapDrawableTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_display::IBitmapDrawable::InstanceType),
    0, 0, 0, 0,
    "IBitmapDrawable", "flash.display", NULL,
    TypeInfo::None
};

const ClassInfo IBitmapDrawableCI = {
    &IBitmapDrawableTI,
    ClassTraits::fl_display::IBitmapDrawable::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

IGraphicsData::IGraphicsData(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IGraphicsData::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IGraphicsData(vm, AS3::fl_display::IGraphicsDataCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::IGraphicsDataCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo IGraphicsDataTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_display::IGraphicsData::InstanceType),
    0, 0, 0, 0,
    "IGraphicsData", "flash.display", NULL,
    TypeInfo::None
};

const ClassInfo IGraphicsDataCI = {
    &IGraphicsDataTI,
    ClassTraits::fl_display::IGraphicsData::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

IGraphicsPath::IGraphicsPath(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IGraphicsPath::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IGraphicsPath(vm, AS3::fl_display::IGraphicsPathCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::IGraphicsPathCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo IGraphicsPathTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_display::IGraphicsPath::InstanceType),
    0, 0, 0, 0,
    "IGraphicsPath", "flash.display", NULL,
    TypeInfo::None
};

const ClassInfo IGraphicsPathCI = {
    &IGraphicsPathTI,
    ClassTraits::fl_display::IGraphicsPath::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_contextMenuGet,
                    SPtr<Instances::fl::Object>> TFunc_Instances_InteractiveObject_contextMenuGet;
typedef ThunkFunc1<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_contextMenuSet, const Value,
                    const Value &> TFunc_Instances_InteractiveObject_contextMenuSet;
typedef ThunkFunc0<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_doubleClickEnabledGet, bool>
    TFunc_Instances_InteractiveObject_doubleClickEnabledGet;
typedef ThunkFunc1<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_doubleClickEnabledSet,
                    const Value, bool> TFunc_Instances_InteractiveObject_doubleClickEnabledSet;
typedef ThunkFunc0<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_focusRectGet, Value>
    TFunc_Instances_InteractiveObject_focusRectGet;
typedef ThunkFunc1<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_focusRectSet, const Value,
                    const Value &> TFunc_Instances_InteractiveObject_focusRectSet;
typedef ThunkFunc0<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_mouseEnabledGet, bool>
    TFunc_Instances_InteractiveObject_mouseEnabledGet;
typedef ThunkFunc1<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_mouseEnabledSet, const Value,
                    bool> TFunc_Instances_InteractiveObject_mouseEnabledSet;
typedef ThunkFunc0<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_tabEnabledGet, bool>
    TFunc_Instances_InteractiveObject_tabEnabledGet;
typedef ThunkFunc1<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_tabEnabledSet, const Value,
                    bool> TFunc_Instances_InteractiveObject_tabEnabledSet;
typedef ThunkFunc0<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_tabIndexGet, long>
    TFunc_Instances_InteractiveObject_tabIndexGet;
typedef ThunkFunc1<Instances::fl_display::InteractiveObject, Instances::fl_display::InteractiveObject::mid_tabIndexSet, const Value,
                    long> TFunc_Instances_InteractiveObject_tabIndexSet;

template <> const TFunc_Instances_InteractiveObject_contextMenuGet::TMethod TFunc_Instances_InteractiveObject_contextMenuGet::Method
    = &Instances::fl_display::InteractiveObject::contextMenuGet;
template <> const TFunc_Instances_InteractiveObject_contextMenuSet::TMethod TFunc_Instances_InteractiveObject_contextMenuSet::Method
    = &Instances::fl_display::InteractiveObject::contextMenuSet;
template <> const TFunc_Instances_InteractiveObject_doubleClickEnabledGet::TMethod TFunc_Instances_InteractiveObject_doubleClickEnabledGet::Method
    = &Instances::fl_display::InteractiveObject::doubleClickEnabledGet;
template <> const TFunc_Instances_InteractiveObject_doubleClickEnabledSet::TMethod TFunc_Instances_InteractiveObject_doubleClickEnabledSet::Method
    = &Instances::fl_display::InteractiveObject::doubleClickEnabledSet;
template <> const TFunc_Instances_InteractiveObject_focusRectGet::TMethod TFunc_Instances_InteractiveObject_focusRectGet::Method
    = &Instances::fl_display::InteractiveObject::focusRectGet;
template <> const TFunc_Instances_InteractiveObject_focusRectSet::TMethod TFunc_Instances_InteractiveObject_focusRectSet::Method
    = &Instances::fl_display::InteractiveObject::focusRectSet;
template <> const TFunc_Instances_InteractiveObject_mouseEnabledGet::TMethod TFunc_Instances_InteractiveObject_mouseEnabledGet::Method
    = &Instances::fl_display::InteractiveObject::mouseEnabledGet;
template <> const TFunc_Instances_InteractiveObject_mouseEnabledSet::TMethod TFunc_Instances_InteractiveObject_mouseEnabledSet::Method
    = &Instances::fl_display::InteractiveObject::mouseEnabledSet;
template <> const TFunc_Instances_InteractiveObject_tabEnabledGet::TMethod TFunc_Instances_InteractiveObject_tabEnabledGet::Method
    = &Instances::fl_display::InteractiveObject::tabEnabledGet;
template <> const TFunc_Instances_InteractiveObject_tabEnabledSet::TMethod TFunc_Instances_InteractiveObject_tabEnabledSet::Method
    = &Instances::fl_display::InteractiveObject::tabEnabledSet;
template <> const TFunc_Instances_InteractiveObject_tabIndexGet::TMethod TFunc_Instances_InteractiveObject_tabIndexGet::Method
    = &Instances::fl_display::InteractiveObject::tabIndexGet;
template <> const TFunc_Instances_InteractiveObject_tabIndexSet::TMethod TFunc_Instances_InteractiveObject_tabIndexSet::Method
    = &Instances::fl_display::InteractiveObject::tabIndexSet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

InteractiveObject::InteractiveObject(InstanceTraits::Traits &t) : DisplayObject(t) {}

void InteractiveObject::contextMenuGet(SPtr<fl::Object> &result) {
    result = pContextMenu;
}

void InteractiveObject::contextMenuSet(const Value &result, const Value &value) {
    if (value.IsObject() && GetVM().GetValueTraits(value).IsInstanceTraits())
        pContextMenu = static_cast<fl::Object *>(value.GetObject());
    else
        GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
}

void InteractiveObject::focusRectGet(Value &result) {
    GFx::InteractiveObject *obj = GetIntObj();
    if (obj->IsTabEnabledFlagDefined())
        result.SetBool(obj->IsTabEnabledFlagTrue());
    else
        result.SetNull();
}

void InteractiveObject::focusRectSet(const Value &result, const Value &value) {
    if (!value.IsUndefined())
        GetIntObj()->SetFocusRectFlag(value.Convert2Boolean());
    else
        GetIntObj()->UndefineTabEnabledFlag();
}

void InteractiveObject::tabEnabledGet(bool &result) {
    result = GetIntObj()->IsTabEnabledFlagTrue();
}

void InteractiveObject::tabEnabledSet(const Value &result, bool value) {
    GetIntObj()->SetTabEnabledFlag(value);

    SPtr<fl_events::Event> event = CreateEventObject(GetStringManager().CreateConstString("tabEnabledChange"), true, false);
    Dispatch(event, pDispObj);
}

void InteractiveObject::tabIndexGet(long &result) {
    result = GetIntObj()->GetTabIndex();
}

void InteractiveObject::tabIndexSet(const Value &result, long value) {
    GetIntObj()->SetTabIndex(value);

    SPtr<fl_events::Event> event = CreateEventObject(GetStringManager().CreateConstString("tabIndexChange"), true, false);
    Dispatch(event, pDispObj);
}

void InteractiveObject::ForEachChild_GC(Collector *prcc, GcOp op) const {
    fl_events::EventDispatcher::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, pLoaderInfo, op);
    AS3::ForEachChild_GC(prcc, pContextMenu, op);
}

InteractiveObject::~InteractiveObject() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *InteractiveObject::tit[18] = {
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    NULL,
    NULL, NULL,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
};

const ThunkInfo InteractiveObject::ti[12] = {
    {TFunc_Instances_InteractiveObject_contextMenuGet::Func, &InteractiveObject::tit[0], "contextMenu", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_contextMenuSet::Func, &InteractiveObject::tit[1], "contextMenu", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_doubleClickEnabledGet::Func, &InteractiveObject::tit[3], "doubleClickEnabled", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_doubleClickEnabledSet::Func, &InteractiveObject::tit[4], "doubleClickEnabled", NULL,
     Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_focusRectGet::Func, &InteractiveObject::tit[6], "focusRect", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_InteractiveObject_focusRectSet::Func, &InteractiveObject::tit[7], "focusRect", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_InteractiveObject_mouseEnabledGet::Func, &InteractiveObject::tit[9], "mouseEnabled", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_mouseEnabledSet::Func, &InteractiveObject::tit[10], "mouseEnabled", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_tabEnabledGet::Func, &InteractiveObject::tit[12], "tabEnabled", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_tabEnabledSet::Func, &InteractiveObject::tit[13], "tabEnabled", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_InteractiveObject_tabIndexGet::Func, &InteractiveObject::tit[15], "tabIndex", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_InteractiveObject_tabIndexSet::Func, &InteractiveObject::tit[16], "tabIndex", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
};

InteractiveObject::InteractiveObject(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_InteractiveObject);
}

void InteractiveObject::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<InteractiveObject &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

InteractiveObject::InteractiveObject(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_InteractiveObject);
}

Pickable<Traits> InteractiveObject::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) InteractiveObject(vm, AS3::fl_display::InteractiveObjectCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::InteractiveObjectCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo InteractiveObjectTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::InteractiveObject::InstanceType),
    0, 0, 12, 0,
    "InteractiveObject", "flash.display", &AS3::fl_display::DisplayObjectTI,
    TypeInfo::None
};

const ClassInfo InteractiveObjectCI = {
    &InteractiveObjectTI,
    ClassTraits::fl_display::InteractiveObject::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::InteractiveObject::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

InterpolationMethod::InterpolationMethod(ClassTraits::Traits &t) :
    Class(t), LINEAR_RGB("linearRGB"), RGB("rgb") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo InterpolationMethod::mi[2] = {
    {"LINEAR_RGB", NULL, offsetof(Classes::fl_display::InterpolationMethod, LINEAR_RGB), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RGB", NULL, offsetof(Classes::fl_display::InterpolationMethod, RGB), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

InterpolationMethod::InterpolationMethod(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> InterpolationMethod::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) InterpolationMethod(vm, AS3::fl_display::InterpolationMethodCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::InterpolationMethodCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo InterpolationMethodTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::InterpolationMethod::InstanceType),
    0, 2, 0, 0,
    "InterpolationMethod", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo InterpolationMethodCI = {
    &InterpolationMethodTI,
    ClassTraits::fl_display::InterpolationMethod::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::InterpolationMethod::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

JointStyle::JointStyle(ClassTraits::Traits &t) :
    Class(t), BEVEL("bevel"), MITER("miter"), ROUND("round") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo JointStyle::mi[3] = {
    {"BEVEL", NULL, offsetof(Classes::fl_display::JointStyle, BEVEL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MITER", NULL, offsetof(Classes::fl_display::JointStyle, MITER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ROUND", NULL, offsetof(Classes::fl_display::JointStyle, ROUND), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

JointStyle::JointStyle(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> JointStyle::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) JointStyle(vm, AS3::fl_display::JointStyleCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::JointStyleCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo JointStyleTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::JointStyle::InstanceType),
    0, 3, 0, 0,
    "JointStyle", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo JointStyleCI = {
    &JointStyleTI,
    ClassTraits::fl_display::JointStyle::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::JointStyle::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

LineScaleMode::LineScaleMode(ClassTraits::Traits &t) :
    Class(t), HORIZONTAL("horizontal"), NONE("none"), NORMAL("normal"), VERTICAL("vertical") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo LineScaleMode::mi[4] = {
    {"HORIZONTAL", NULL, offsetof(Classes::fl_display::LineScaleMode, HORIZONTAL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NONE", NULL, offsetof(Classes::fl_display::LineScaleMode, NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NORMAL", NULL, offsetof(Classes::fl_display::LineScaleMode, NORMAL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VERTICAL", NULL, offsetof(Classes::fl_display::LineScaleMode, VERTICAL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

LineScaleMode::LineScaleMode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> LineScaleMode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) LineScaleMode(vm, AS3::fl_display::LineScaleModeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::LineScaleModeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo LineScaleModeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::LineScaleMode::InstanceType),
    0, 4, 0, 0,
    "LineScaleMode", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo LineScaleModeCI = {
    &LineScaleModeTI,
    ClassTraits::fl_display::LineScaleMode::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::LineScaleMode::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
bool GetMethodDefArg<Instances::fl_display::Loader, 6, 0, bool>(StringManager &) {
    return true;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::Loader, Instances::fl_display::Loader::mid_contentGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_Loader_contentGet;
typedef ThunkFunc0<Instances::fl_display::Loader, Instances::fl_display::Loader::mid_contentLoaderInfoGet,
                    SPtr<Instances::fl_display::LoaderInfo>> TFunc_Instances_Loader_contentLoaderInfoGet;
typedef ThunkFunc0<Instances::fl_display::Loader, Instances::fl_display::Loader::mid_close, const Value> TFunc_Instances_Loader_close;
typedef ThunkFunc2<Instances::fl_display::Loader, Instances::fl_display::Loader::mid_load, const Value, Instances::fl_net::URLRequest *,
                    Instances::fl_system::LoaderContext *> TFunc_Instances_Loader_load;
typedef ThunkFunc2<Instances::fl_display::Loader, Instances::fl_display::Loader::mid_loadBytes, const Value,
                    Instances::fl_utils::ByteArray *, Instances::fl_system::LoaderContext *> TFunc_Instances_Loader_loadBytes;
typedef ThunkFunc0<Instances::fl_display::Loader, Instances::fl_display::Loader::mid_unload, const Value> TFunc_Instances_Loader_unload;
typedef ThunkFunc1<Instances::fl_display::Loader, Instances::fl_display::Loader::mid_unloadAndStop, const Value, bool>
    TFunc_Instances_Loader_unloadAndStop;

template <> const TFunc_Instances_Loader_contentGet::TMethod TFunc_Instances_Loader_contentGet::Method
    = &Instances::fl_display::Loader::contentGet;
template <> const TFunc_Instances_Loader_contentLoaderInfoGet::TMethod TFunc_Instances_Loader_contentLoaderInfoGet::Method
    = &Instances::fl_display::Loader::contentLoaderInfoGet;
template <> const TFunc_Instances_Loader_close::TMethod TFunc_Instances_Loader_close::Method = &Instances::fl_display::Loader::close;
template <> const TFunc_Instances_Loader_load::TMethod TFunc_Instances_Loader_load::Method = &Instances::fl_display::Loader::load;
template <> const TFunc_Instances_Loader_loadBytes::TMethod TFunc_Instances_Loader_loadBytes::Method
    = &Instances::fl_display::Loader::loadBytes;
template <> const TFunc_Instances_Loader_unload::TMethod TFunc_Instances_Loader_unload::Method = &Instances::fl_display::Loader::unload;
template <> const TFunc_Instances_Loader_unloadAndStop::TMethod TFunc_Instances_Loader_unloadAndStop::Method
    = &Instances::fl_display::Loader::unloadAndStop;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Loader::Loader(InstanceTraits::Traits &t) : DisplayObjectContainer(t) {}

void Loader::contentGet(SPtr<DisplayObject> &result) {
    if (GetContainer()->GetNumChildren() > 0)
        getChildAt(result, 0);
    else
        result = NULL;
}

void Loader::contentLoaderInfoGet(SPtr<LoaderInfo> &result) {
    result = pContentLoaderInfo;
}

void Loader::close(const Value &result) {
    static_cast<ASVM &>(GetVM()).GetMovieRoot()->UnloadMovie(this, false, false);
}

void Loader::loadBytes(const Value &result, fl_utils::ByteArray *bytes, fl_system::LoaderContext *context) {
    MovieRoot *root = static_cast<ASVM &>(GetVM()).GetMovieRoot();
    if (pContentLoaderInfo)
        pContentLoaderInfo->SetAppDomain(context ? context->applicationDomain : NULL);

    if (pContentLoaderInfo && pContentLoaderInfo->GetContentDispObj())
        root->UnloadMovie(this, false, false);
    root->AddNewLoadQueueEntry(bytes, this, GFx::LoadQueueEntry::LM_None);
}

void Loader::unload(const Value &result) {
    static_cast<ASVM &>(GetVM()).GetMovieRoot()->UnloadMovie(this, false, false);
}

void Loader::unloadAndStop(const Value &result, bool gc) {
    static_cast<ASVM &>(GetVM()).GetMovieRoot()->UnloadMovie(this, true, gc);
}

SPtr<DisplayObject> Loader::contentGet() {
    SPtr<DisplayObject> result;
    contentGet(result);
    return result;
}

SPtr<LoaderInfo> Loader::contentLoaderInfoGet() {
    SPtr<LoaderInfo> result;
    contentLoaderInfoGet(result);
    return result;
}

Loader::~Loader() {}

void Loader::ForEachChild_GC(Collector *prcc, GcOp op) const {
    DisplayObjectContainer::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, pContentLoaderInfo, op);
}

void Loader::ResetContent() {
    pContentLoaderInfo->ResetContent();
}

void Loader::ExecuteProgressEvent(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    if (pContentLoaderInfo)
        pContentLoaderInfo->ExecuteProgressEvent(aiValue, aiValue2);
}

void Loader::ExecuteCompleteEvent() {
    if (pContentLoaderInfo)
        pContentLoaderInfo->ExecuteCompleteEvent();
}

void Loader::ExecuteInitEvent(GFx::DisplayObject *content) {
    if (pContentLoaderInfo)
        pContentLoaderInfo->ExecuteInitEvent(content);
}

void Loader::ExecuteErrorEvent(const char *url) {
    if (pContentLoaderInfo) {
        char text[1024];
        SFsprintf(text, sizeof(text), "Error reading %s", url);
        pContentLoaderInfo->ExecuteErrorEvent(text);
    }
}

void Loader::ExecuteOpenEvent() {
    if (pContentLoaderInfo)
        pContentLoaderInfo->ExecuteOpenEvent();
}

LoaderInfo *Loader::GetContentLoaderInfo() const {
    return pContentLoaderInfo;
}

AvmLoader *Loader::GetAvmLoader() const {
    return static_cast<AvmLoader *>(GetContainer());
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Loader::tit[12] = {
    &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_display::LoaderInfoTI,
    NULL,
    NULL, &AS3::fl_net::URLRequestTI, &AS3::fl_system::LoaderContextTI,
    NULL, &AS3::fl_utils::ByteArrayTI, &AS3::fl_system::LoaderContextTI,
    NULL,
    NULL, &AS3::fl::BooleanTI,
};

const Abc::ConstValue Loader::dva[1] = {
    {Abc::CONSTANT_True, 0},
};

const ThunkInfo Loader::ti[7] = {
    {TFunc_Instances_Loader_contentGet::Func, &Loader::tit[0], "content", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Loader_contentLoaderInfoGet::Func, &Loader::tit[1], "contentLoaderInfo", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Loader_close::Func, &Loader::tit[2], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Loader_load::Func, &Loader::tit[3], "load", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Loader_loadBytes::Func, &Loader::tit[6], "loadBytes", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Loader_unload::Func, &Loader::tit[9], "unload", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Loader_unloadAndStop::Func, &Loader::tit[10], "unloadAndStop", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Loader::dva[0]},
};

Loader::Loader(VM &vm, const ClassInfo &ci) : fl_display::DisplayObjectContainer(vm, ci) {
    SetTraitsType(Traits_Loader);
}

void Loader::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Loader &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Loader::Loader(VM &vm, const ClassInfo &ci) : fl_display::DisplayObjectContainer(vm, ci) {
    SetTraitsType(Traits_Loader);
}

Pickable<Traits> Loader::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Loader(vm, AS3::fl_display::LoaderCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::LoaderCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo LoaderTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::Loader::InstanceType),
    0, 0, 7, 0,
    "Loader", "flash.display", &AS3::fl_display::DisplayObjectContainerTI,
    TypeInfo::None
};

const ClassInfo LoaderCI = {
    &LoaderTI,
    ClassTraits::fl_display::Loader::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::Loader::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_actionScriptVersionGet, unsigned long>
    TFunc_Instances_LoaderInfo_actionScriptVersionGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_applicationDomainGet,
                    SPtr<Instances::fl_system::ApplicationDomain>> TFunc_Instances_LoaderInfo_applicationDomainGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_bytesGet,
                    SPtr<Instances::fl_utils::ByteArray>> TFunc_Instances_LoaderInfo_bytesGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_bytesLoadedGet, unsigned long>
    TFunc_Instances_LoaderInfo_bytesLoadedGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_bytesTotalGet, unsigned long>
    TFunc_Instances_LoaderInfo_bytesTotalGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_childAllowsParentGet, bool>
    TFunc_Instances_LoaderInfo_childAllowsParentGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_childSandboxBridgeGet,
                    SPtr<Instances::fl::Object>> TFunc_Instances_LoaderInfo_childSandboxBridgeGet;
typedef ThunkFunc1<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_childSandboxBridgeSet, const Value,
                    const Value &> TFunc_Instances_LoaderInfo_childSandboxBridgeSet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_contentGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_LoaderInfo_contentGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_contentTypeGet, ASString>
    TFunc_Instances_LoaderInfo_contentTypeGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_frameRateGet, double>
    TFunc_Instances_LoaderInfo_frameRateGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_heightGet, long>
    TFunc_Instances_LoaderInfo_heightGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_loaderGet,
                    SPtr<Instances::fl_display::Loader>> TFunc_Instances_LoaderInfo_loaderGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_loaderURLGet, ASString>
    TFunc_Instances_LoaderInfo_loaderURLGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_parametersGet, SPtr<Instances::fl::Object>>
    TFunc_Instances_LoaderInfo_parametersGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_parentAllowsChildGet, bool>
    TFunc_Instances_LoaderInfo_parentAllowsChildGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_parentSandboxBridgeGet,
                    SPtr<Instances::fl::Object>> TFunc_Instances_LoaderInfo_parentSandboxBridgeGet;
typedef ThunkFunc1<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_parentSandboxBridgeSet, const Value,
                    const Value &> TFunc_Instances_LoaderInfo_parentSandboxBridgeSet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_sameDomainGet, bool>
    TFunc_Instances_LoaderInfo_sameDomainGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_sharedEventsGet,
                    SPtr<Instances::fl_events::EventDispatcher>> TFunc_Instances_LoaderInfo_sharedEventsGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_swfVersionGet, unsigned long>
    TFunc_Instances_LoaderInfo_swfVersionGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_urlGet, ASString>
    TFunc_Instances_LoaderInfo_urlGet;
typedef ThunkFunc0<Instances::fl_display::LoaderInfo, Instances::fl_display::LoaderInfo::mid_widthGet, long>
    TFunc_Instances_LoaderInfo_widthGet;

template <> const TFunc_Instances_LoaderInfo_actionScriptVersionGet::TMethod TFunc_Instances_LoaderInfo_actionScriptVersionGet::Method
    = &Instances::fl_display::LoaderInfo::actionScriptVersionGet;
template <> const TFunc_Instances_LoaderInfo_applicationDomainGet::TMethod TFunc_Instances_LoaderInfo_applicationDomainGet::Method
    = &Instances::fl_display::LoaderInfo::applicationDomainGet;
template <> const TFunc_Instances_LoaderInfo_bytesGet::TMethod TFunc_Instances_LoaderInfo_bytesGet::Method
    = &Instances::fl_display::LoaderInfo::bytesGet;
template <> const TFunc_Instances_LoaderInfo_bytesLoadedGet::TMethod TFunc_Instances_LoaderInfo_bytesLoadedGet::Method
    = &Instances::fl_display::LoaderInfo::bytesLoadedGet;
template <> const TFunc_Instances_LoaderInfo_bytesTotalGet::TMethod TFunc_Instances_LoaderInfo_bytesTotalGet::Method
    = &Instances::fl_display::LoaderInfo::bytesTotalGet;
template <> const TFunc_Instances_LoaderInfo_childAllowsParentGet::TMethod TFunc_Instances_LoaderInfo_childAllowsParentGet::Method
    = &Instances::fl_display::LoaderInfo::childAllowsParentGet;
template <> const TFunc_Instances_LoaderInfo_childSandboxBridgeGet::TMethod TFunc_Instances_LoaderInfo_childSandboxBridgeGet::Method
    = &Instances::fl_display::LoaderInfo::childSandboxBridgeGet;
template <> const TFunc_Instances_LoaderInfo_childSandboxBridgeSet::TMethod TFunc_Instances_LoaderInfo_childSandboxBridgeSet::Method
    = &Instances::fl_display::LoaderInfo::childSandboxBridgeSet;
template <> const TFunc_Instances_LoaderInfo_contentGet::TMethod TFunc_Instances_LoaderInfo_contentGet::Method
    = &Instances::fl_display::LoaderInfo::contentGet;
template <> const TFunc_Instances_LoaderInfo_contentTypeGet::TMethod TFunc_Instances_LoaderInfo_contentTypeGet::Method
    = &Instances::fl_display::LoaderInfo::contentTypeGet;
template <> const TFunc_Instances_LoaderInfo_frameRateGet::TMethod TFunc_Instances_LoaderInfo_frameRateGet::Method
    = &Instances::fl_display::LoaderInfo::frameRateGet;
template <> const TFunc_Instances_LoaderInfo_heightGet::TMethod TFunc_Instances_LoaderInfo_heightGet::Method
    = &Instances::fl_display::LoaderInfo::heightGet;
template <> const TFunc_Instances_LoaderInfo_loaderGet::TMethod TFunc_Instances_LoaderInfo_loaderGet::Method
    = &Instances::fl_display::LoaderInfo::loaderGet;
template <> const TFunc_Instances_LoaderInfo_loaderURLGet::TMethod TFunc_Instances_LoaderInfo_loaderURLGet::Method
    = &Instances::fl_display::LoaderInfo::loaderURLGet;
template <> const TFunc_Instances_LoaderInfo_parametersGet::TMethod TFunc_Instances_LoaderInfo_parametersGet::Method
    = &Instances::fl_display::LoaderInfo::parametersGet;
template <> const TFunc_Instances_LoaderInfo_parentAllowsChildGet::TMethod TFunc_Instances_LoaderInfo_parentAllowsChildGet::Method
    = &Instances::fl_display::LoaderInfo::parentAllowsChildGet;
template <> const TFunc_Instances_LoaderInfo_parentSandboxBridgeGet::TMethod TFunc_Instances_LoaderInfo_parentSandboxBridgeGet::Method
    = &Instances::fl_display::LoaderInfo::parentSandboxBridgeGet;
template <> const TFunc_Instances_LoaderInfo_parentSandboxBridgeSet::TMethod TFunc_Instances_LoaderInfo_parentSandboxBridgeSet::Method
    = &Instances::fl_display::LoaderInfo::parentSandboxBridgeSet;
template <> const TFunc_Instances_LoaderInfo_sameDomainGet::TMethod TFunc_Instances_LoaderInfo_sameDomainGet::Method
    = &Instances::fl_display::LoaderInfo::sameDomainGet;
template <> const TFunc_Instances_LoaderInfo_sharedEventsGet::TMethod TFunc_Instances_LoaderInfo_sharedEventsGet::Method
    = &Instances::fl_display::LoaderInfo::sharedEventsGet;
template <> const TFunc_Instances_LoaderInfo_swfVersionGet::TMethod TFunc_Instances_LoaderInfo_swfVersionGet::Method
    = &Instances::fl_display::LoaderInfo::swfVersionGet;
template <> const TFunc_Instances_LoaderInfo_urlGet::TMethod TFunc_Instances_LoaderInfo_urlGet::Method
    = &Instances::fl_display::LoaderInfo::urlGet;
template <> const TFunc_Instances_LoaderInfo_widthGet::TMethod TFunc_Instances_LoaderInfo_widthGet::Method
    = &Instances::fl_display::LoaderInfo::widthGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

LoaderInfo::LoaderInfo(InstanceTraits::Traits &t) :
    EventDispatcher(t), BytesLoaded(0), BytesTotal(0), AppDomain(&GetVM().GetFrameAppDomain()) {
}

void LoaderInfo::actionScriptVersionGet(unsigned long &result) {
    result = 3;
}

void LoaderInfo::applicationDomainGet(SPtr<fl_system::ApplicationDomain> &result) {
    InstanceTraits::Traits &tr = GetVM().GetITraitsApplicationDomain();
    result = InstanceTraits::fl_system::ApplicationDomain::MakeInstance(static_cast<InstanceTraits::fl_system::ApplicationDomain &>(tr));
    result->SetAppDomain(*AppDomain);
}

void LoaderInfo::bytesGet(SPtr<fl_utils::ByteArray> &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::bytesGet");
}

void LoaderInfo::bytesLoadedGet(unsigned long &result) {
    if (GetContentDispObj())
        result = GetContentDispObj()->GetResourceMovieDef()->GetBytesLoaded();
    else
        result = BytesLoaded;
}

void LoaderInfo::bytesTotalGet(unsigned long &result) {
    if (GetContentDispObj())
        result = GetContentDispObj()->GetResourceMovieDef()->GetFileBytes();
    else
        result = BytesTotal;
}

void LoaderInfo::childAllowsParentGet(bool &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::childAllowsParentGet");
}

void LoaderInfo::childSandboxBridgeGet(SPtr<fl::Object> &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::childSandboxBridgeGet");
}

void LoaderInfo::childSandboxBridgeSet(const Value &, const Value &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::childSandboxBridgeSet");
}

void LoaderInfo::contentGet(SPtr<DisplayObject> &result) {
    result = Content;
}

void LoaderInfo::contentTypeGet(ASString &result) {
    if (Content) {
        const MovieDataDef::MovieDataType type = GetContentDispObj()->GetResourceMovieDef()->GetDataDef()->MovieType;
        if (type == MovieDataDef::MT_Flash)
            result = "application/x-shockwave-flash";
        else if (type == MovieDataDef::MT_Image)
            result = "image";
        else
            result = "unknown";
    } else {
        result = "unknown";
    }
}

void LoaderInfo::frameRateGet(double &result) {
    if (Content)
        result = GetContentDispObj()->GetResourceMovieDef()->GetFrameRate();
    else
        result = 0.0;
}

void LoaderInfo::heightGet(long &result) {
    if (Content)
        result = static_cast<long>(GetContentDispObj()->GetResourceMovieDef()->GetHeight());
    else
        result = 0;
}

void LoaderInfo::loaderGet(SPtr<Loader> &result) {
    result = pLoader;
}

void LoaderInfo::loaderURLGet(ASString &result) {
    if (pLoader) {
        MovieDefImpl *def = pLoader->pDispObj->GetResourceMovieDef();
        result = GetStringManager().CreateString(def->GetFileURL());
    } else {
        result = GetStringManager().CreateEmptyString();
    }
}

void LoaderInfo::parametersGet(SPtr<fl::Object> &result) {
    result = GetVM().MakeObject();
    WARN_NOT_IMPLEMENTED("LoaderInfo::parametersGet");
}

void LoaderInfo::parentAllowsChildGet(bool &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::parentAllowsChildGet");
}

void LoaderInfo::parentSandboxBridgeGet(SPtr<fl::Object> &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::parentSandboxBridgeGet");
}

void LoaderInfo::parentSandboxBridgeSet(const Value &, const Value &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::parentSandboxBridgeSet");
}

void LoaderInfo::sameDomainGet(bool &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::sameDomainGet");
}

void LoaderInfo::sharedEventsGet(SPtr<fl_events::EventDispatcher> &) {
    WARN_NOT_IMPLEMENTED("LoaderInfo::sharedEventsGet");
}

void LoaderInfo::swfVersionGet(unsigned long &result) {
    if (Content)
        result = GetContentDispObj()->GetResourceMovieDef()->GetVersion();
    else
        result = 0;
}

void LoaderInfo::urlGet(ASString &result) {
    if (Content)
        result = GetStringManager().CreateString(GetContentDispObj()->GetResourceMovieDef()->GetFileURL());
    else
        result = GetStringManager().CreateEmptyString();
}

void LoaderInfo::widthGet(long &result) {
    if (Content)
        result = static_cast<long>(GetContentDispObj()->GetResourceMovieDef()->GetWidth());
    else
        result = 0;
}

SPtr<fl_system::ApplicationDomain> LoaderInfo::applicationDomainGet() {
    SPtr<fl_system::ApplicationDomain> result;
    applicationDomainGet(result);
    return result;
}

SPtr<fl_utils::ByteArray> LoaderInfo::bytesGet() {
    SPtr<fl_utils::ByteArray> result;
    WARN_NOT_IMPLEMENTED("LoaderInfo::bytesGet");
    return result;
}

SPtr<DisplayObject> LoaderInfo::contentGet() {
    SPtr<DisplayObject> result;
    contentGet(result);
    return result;
}

SPtr<Loader> LoaderInfo::loaderGet() {
    SPtr<Loader> result;
    loaderGet(result);
    return result;
}

SPtr<fl_events::EventDispatcher> LoaderInfo::sharedEventsGet() {
    SPtr<fl_events::EventDispatcher> result;
    WARN_NOT_IMPLEMENTED("LoaderInfo::sharedEventsGet");
    return result;
}

void LoaderInfo::ExecuteProgressEvent(UPInt bytesLoaded, UPInt totalBytes) {
    ASString type = static_cast<ASVM &>(GetVM()).GetBuiltin(AS3Builtin_progress);
    if (HasEventHandler(type, false)) {
        SPtr<fl_events::ProgressEvent> event = CreateProgressEventObject(type);
        event->Target = this;
        BytesLoaded = static_cast<UInt32>(bytesLoaded);
        BytesTotal = static_cast<UInt32>(totalBytes);
        event->SetBytesLoaded(bytesLoaded);
        event->SetBytesTotal(totalBytes);
        DispatchSingleEvent(event, false);
    }
}

void LoaderInfo::ExecuteCompleteEvent() {
    ASString type = static_cast<ASVM &>(GetVM()).GetBuiltin(AS3Builtin_complete);
    if (HasEventHandler(type, false)) {
        SPtr<fl_events::Event> event = CreateEventObject(type, false, false);
        event->Target = this;
        DispatchSingleEvent(event, false);
    }
}

void LoaderInfo::ExecuteErrorEvent(const char *text) {
    SPtr<fl_events::IOErrorEvent> event = CreateIOErrorEventObject(text);
    event->Target = this;
    DispatchSingleEvent(event, false);
}

void LoaderInfo::ExecuteOpenEvent() {
    ASString type = static_cast<ASVM &>(GetVM()).GetBuiltin(AS3Builtin_open);
    if (HasEventHandler(type, false)) {
        SPtr<fl_events::Event> event = CreateEventObject(type, false, false);
        event->Target = this;
        DispatchSingleEvent(event, false);
    }
}

void LoaderInfo::ExecuteInitEvent(GFx::DisplayObject *content) {
    ASString type = static_cast<ASVM &>(GetVM()).GetBuiltin(AS3Builtin_init);
    if (content) {
        ToAvmDisplayObj(content)->CreateASInstance(true);
        Content = ToAvmDisplayObj(content)->GetAS3Obj();
    }
    if (HasEventHandler(type, false)) {
        SPtr<fl_events::Event> event = CreateEventObject(type, false, false);
        event->Target = this;
        DispatchSingleEvent(event, false);
    }
}

void LoaderInfo::ForEachChild_GC(Collector *prcc, GcOp op) const {
    fl_events::EventDispatcher::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, Content, op);
    AS3::ForEachChild_GC(prcc, pLoader, op);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *LoaderInfo::tit[25] = {
    &AS3::fl::uintTI,
    &AS3::fl_system::ApplicationDomainTI,
    &AS3::fl_utils::ByteArrayTI,
    &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl_display::DisplayObjectTI,
    &AS3::fl::StringTI,
    &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    &AS3::fl_display::LoaderTI,
    &AS3::fl::StringTI,
    &AS3::fl::ObjectTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::BooleanTI,
    &AS3::fl_events::EventDispatcherTI,
    &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    &AS3::fl::int_TI,
};

const ThunkInfo LoaderInfo::ti[23] = {
    {TFunc_Instances_LoaderInfo_actionScriptVersionGet::Func, &LoaderInfo::tit[0], "actionScriptVersion", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_applicationDomainGet::Func, &LoaderInfo::tit[1], "applicationDomain", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_LoaderInfo_bytesGet::Func, &LoaderInfo::tit[2], "bytes", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_bytesLoadedGet::Func, &LoaderInfo::tit[3], "bytesLoaded", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_bytesTotalGet::Func, &LoaderInfo::tit[4], "bytesTotal", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_childAllowsParentGet::Func, &LoaderInfo::tit[5], "childAllowsParent", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_LoaderInfo_childSandboxBridgeGet::Func, &LoaderInfo::tit[6], "childSandboxBridge", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_childSandboxBridgeSet::Func, &LoaderInfo::tit[7], "childSandboxBridge", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_contentGet::Func, &LoaderInfo::tit[9], "content", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_contentTypeGet::Func, &LoaderInfo::tit[10], "contentType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_frameRateGet::Func, &LoaderInfo::tit[11], "frameRate", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_heightGet::Func, &LoaderInfo::tit[12], "height", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_loaderGet::Func, &LoaderInfo::tit[13], "loader", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_loaderURLGet::Func, &LoaderInfo::tit[14], "loaderURL", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_parametersGet::Func, &LoaderInfo::tit[15], "parameters", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_parentAllowsChildGet::Func, &LoaderInfo::tit[16], "parentAllowsChild", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_parentSandboxBridgeGet::Func, &LoaderInfo::tit[17], "parentSandboxBridge", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_parentSandboxBridgeSet::Func, &LoaderInfo::tit[18], "parentSandboxBridge", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_sameDomainGet::Func, &LoaderInfo::tit[20], "sameDomain", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_sharedEventsGet::Func, &LoaderInfo::tit[21], "sharedEvents", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_LoaderInfo_swfVersionGet::Func, &LoaderInfo::tit[22], "swfVersion", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_urlGet::Func, &LoaderInfo::tit[23], "url", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_LoaderInfo_widthGet::Func, &LoaderInfo::tit[24], "width", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

LoaderInfo::LoaderInfo(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void LoaderInfo::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<LoaderInfo &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

LoaderInfo::LoaderInfo(ClassTraits::Traits &t) : Class(t) {}

void LoaderInfo::getLoaderInfoByDefinition(SPtr<Instances::fl_display::LoaderInfo> &, const Value &) {
    WARN_NOT_IMPLEMENTED("class_::LoaderInfo::getLoaderInfoByDefinition");
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_display::LoaderInfo, Classes::fl_display::LoaderInfo::mid_getLoaderInfoByDefinition,
                    SPtr<Instances::fl_display::LoaderInfo>, const Value &> TFunc_Classes_LoaderInfo_getLoaderInfoByDefinition;

template <> const TFunc_Classes_LoaderInfo_getLoaderInfoByDefinition::TMethod TFunc_Classes_LoaderInfo_getLoaderInfoByDefinition::Method
    = &Classes::fl_display::LoaderInfo::getLoaderInfoByDefinition;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const TypeInfo *LoaderInfo::tit[2] = {
    &AS3::fl_display::LoaderInfoTI, &AS3::fl::ObjectTI,
};

const ThunkInfo LoaderInfo::ti[1] = {
    {TFunc_Classes_LoaderInfo_getLoaderInfoByDefinition::Func, &LoaderInfo::tit[0], "getLoaderInfoByDefinition", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
};

LoaderInfo::LoaderInfo(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> LoaderInfo::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) LoaderInfo(vm, AS3::fl_display::LoaderInfoCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::LoaderInfoCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo LoaderInfoTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::LoaderInfo::InstanceType),
    1, 0, 23, 0,
    "LoaderInfo", "flash.display", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo LoaderInfoCI = {
    &LoaderInfoTI,
    ClassTraits::fl_display::LoaderInfo::MakeClassTraits,
    ClassTraits::fl_display::LoaderInfo::ti,
    NULL,
    InstanceTraits::fl_display::LoaderInfo::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

MorphShape::MorphShape(InstanceTraits::Traits &t) : DisplayObject(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

MorphShape::MorphShape(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_MorphShape);
}

void MorphShape::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<MorphShape &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

MorphShape::MorphShape(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_MorphShape);
}

Pickable<Traits> MorphShape::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MorphShape(vm, AS3::fl_display::MorphShapeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::MorphShapeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo MorphShapeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::MorphShape::InstanceType),
    0, 0, 0, 0,
    "MorphShape", "flash.display", &AS3::fl_display::DisplayObjectTI,
    TypeInfo::None
};

const ClassInfo MorphShapeCI = {
    &MorphShapeTI,
    ClassTraits::fl_display::MorphShape::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_currentFrameGet, long>
    TFunc_Instances_MovieClip_currentFrameGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_currentFrameLabelGet, ASString>
    TFunc_Instances_MovieClip_currentFrameLabelGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_currentLabelGet, ASString>
    TFunc_Instances_MovieClip_currentLabelGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_currentLabelsGet, SPtr<Instances::fl::Array>>
    TFunc_Instances_MovieClip_currentLabelsGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_currentSceneGet,
                    SPtr<Instances::fl_display::Scene>> TFunc_Instances_MovieClip_currentSceneGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_enabledGet, bool>
    TFunc_Instances_MovieClip_enabledGet;
typedef ThunkFunc1<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_enabledSet, const Value, bool>
    TFunc_Instances_MovieClip_enabledSet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_framesLoadedGet, long>
    TFunc_Instances_MovieClip_framesLoadedGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_scenesGet, SPtr<Instances::fl::Array>>
    TFunc_Instances_MovieClip_scenesGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_totalFramesGet, long>
    TFunc_Instances_MovieClip_totalFramesGet;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_trackAsMenuGet, bool>
    TFunc_Instances_MovieClip_trackAsMenuGet;
typedef ThunkFunc1<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_trackAsMenuSet, const Value, bool>
    TFunc_Instances_MovieClip_trackAsMenuSet;
typedef ThunkFunc2<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_addFrameScript, Value, unsigned int,
                    const Value *> TFunc_Instances_MovieClip_addFrameScript;
typedef ThunkFunc2<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_gotoAndPlay, const Value, const Value &,
                    const Value &> TFunc_Instances_MovieClip_gotoAndPlay;
typedef ThunkFunc2<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_gotoAndStop, const Value, const Value &,
                    const Value &> TFunc_Instances_MovieClip_gotoAndStop;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_nextFrame, const Value>
    TFunc_Instances_MovieClip_nextFrame;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_nextScene, const Value>
    TFunc_Instances_MovieClip_nextScene;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_play, const Value>
    TFunc_Instances_MovieClip_play;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_prevFrame, const Value>
    TFunc_Instances_MovieClip_prevFrame;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_prevScene, const Value>
    TFunc_Instances_MovieClip_prevScene;
typedef ThunkFunc0<Instances::fl_display::MovieClip, Instances::fl_display::MovieClip::mid_stop, const Value>
    TFunc_Instances_MovieClip_stop;

template <> const TFunc_Instances_MovieClip_currentFrameGet::TMethod TFunc_Instances_MovieClip_currentFrameGet::Method
    = &Instances::fl_display::MovieClip::currentFrameGet;
template <> const TFunc_Instances_MovieClip_currentFrameLabelGet::TMethod TFunc_Instances_MovieClip_currentFrameLabelGet::Method
    = &Instances::fl_display::MovieClip::currentFrameLabelGet;
template <> const TFunc_Instances_MovieClip_currentLabelGet::TMethod TFunc_Instances_MovieClip_currentLabelGet::Method
    = &Instances::fl_display::MovieClip::currentLabelGet;
template <> const TFunc_Instances_MovieClip_currentLabelsGet::TMethod TFunc_Instances_MovieClip_currentLabelsGet::Method
    = &Instances::fl_display::MovieClip::currentLabelsGet;
template <> const TFunc_Instances_MovieClip_currentSceneGet::TMethod TFunc_Instances_MovieClip_currentSceneGet::Method
    = &Instances::fl_display::MovieClip::currentSceneGet;
template <> const TFunc_Instances_MovieClip_enabledGet::TMethod TFunc_Instances_MovieClip_enabledGet::Method
    = &Instances::fl_display::MovieClip::enabledGet;
template <> const TFunc_Instances_MovieClip_enabledSet::TMethod TFunc_Instances_MovieClip_enabledSet::Method
    = &Instances::fl_display::MovieClip::enabledSet;
template <> const TFunc_Instances_MovieClip_framesLoadedGet::TMethod TFunc_Instances_MovieClip_framesLoadedGet::Method
    = &Instances::fl_display::MovieClip::framesLoadedGet;
template <> const TFunc_Instances_MovieClip_scenesGet::TMethod TFunc_Instances_MovieClip_scenesGet::Method
    = &Instances::fl_display::MovieClip::scenesGet;
template <> const TFunc_Instances_MovieClip_totalFramesGet::TMethod TFunc_Instances_MovieClip_totalFramesGet::Method
    = &Instances::fl_display::MovieClip::totalFramesGet;
template <> const TFunc_Instances_MovieClip_trackAsMenuGet::TMethod TFunc_Instances_MovieClip_trackAsMenuGet::Method
    = &Instances::fl_display::MovieClip::trackAsMenuGet;
template <> const TFunc_Instances_MovieClip_trackAsMenuSet::TMethod TFunc_Instances_MovieClip_trackAsMenuSet::Method
    = &Instances::fl_display::MovieClip::trackAsMenuSet;
template <> const TFunc_Instances_MovieClip_addFrameScript::TMethod TFunc_Instances_MovieClip_addFrameScript::Method
    = &Instances::fl_display::MovieClip::addFrameScript;
template <> const TFunc_Instances_MovieClip_gotoAndPlay::TMethod TFunc_Instances_MovieClip_gotoAndPlay::Method
    = &Instances::fl_display::MovieClip::gotoAndPlay;
template <> const TFunc_Instances_MovieClip_gotoAndStop::TMethod TFunc_Instances_MovieClip_gotoAndStop::Method
    = &Instances::fl_display::MovieClip::gotoAndStop;
template <> const TFunc_Instances_MovieClip_nextFrame::TMethod TFunc_Instances_MovieClip_nextFrame::Method
    = &Instances::fl_display::MovieClip::nextFrame;
template <> const TFunc_Instances_MovieClip_nextScene::TMethod TFunc_Instances_MovieClip_nextScene::Method
    = &Instances::fl_display::MovieClip::nextScene;
template <> const TFunc_Instances_MovieClip_play::TMethod TFunc_Instances_MovieClip_play::Method = &Instances::fl_display::MovieClip::play;
template <> const TFunc_Instances_MovieClip_prevFrame::TMethod TFunc_Instances_MovieClip_prevFrame::Method
    = &Instances::fl_display::MovieClip::prevFrame;
template <> const TFunc_Instances_MovieClip_prevScene::TMethod TFunc_Instances_MovieClip_prevScene::Method
    = &Instances::fl_display::MovieClip::prevScene;
template <> const TFunc_Instances_MovieClip_stop::TMethod TFunc_Instances_MovieClip_stop::Method = &Instances::fl_display::MovieClip::stop;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

MovieClip::MovieClip(InstanceTraits::Traits &t) : Sprite(t) {}

void MovieClip::currentFrameGet(long &result) {
    GFx::Sprite *sprite = GetSprite();
    if (!sprite)
        result = 0;
    else
        result = sprite->GetCurrentFrame() + 1;
}

void MovieClip::currentFrameLabelGet(ASString &result) {
    ASVM &vm = static_cast<ASVM &>(GetVM());
    GFx::Sprite *sprite = GetSprite();
    unsigned labelFrame;
    const unsigned frame = sprite->GetCurrentFrame();
    const String *label = sprite->GetDef()->GetFrameLabel(frame, &labelFrame);
    if (label && frame == labelFrame)
        result = vm.GetStringManager().CreateString(label->ToCStr());
    else
        result.SetNull();
}

void MovieClip::currentLabelGet(ASString &result) {
    ASVM &vm = static_cast<ASVM &>(GetVM());
    GFx::Sprite *sprite = GetSprite();
    unsigned frame = sprite->GetCurrentFrame();
    const String *label = sprite->GetDef()->GetFrameLabel(frame, &frame);
    if (label)
        result = vm.GetStringManager().CreateString(label->ToCStr());
    else
        result.SetNull();
}

void MovieClip::currentLabelsGet(SPtr<fl::Array> &result) {
    SPtr<Scene> scene;
    currentSceneGet(scene);
    if (scene)
        scene->labelsGet(result);
    else
        result = NULL;
}

void MovieClip::enabledGet(bool &result) {
    result = GetIntObj()->IsEnabledFlagSet();
}

void MovieClip::enabledSet(const Value &result, bool value) {
    GetIntObj()->SetEnabledFlag(value);
}

void MovieClip::framesLoadedGet(long &result) {
    GFx::Sprite *sprite = GetSprite();
    if (!sprite)
        result = 1;
    else
        result = sprite->GetLoadingFrame();
}

void MovieClip::totalFramesGet(long &result) {
    result = GetSprite()->GetDef()->GetFrameCount();
}

void MovieClip::trackAsMenuGet(bool &result) {
    result = GetIntObj()->IsTrackAsMenuFlagSet();
}

void MovieClip::trackAsMenuSet(const Value &result, bool value) {
    GetIntObj()->SetTrackAsMenuFlag(value);
}

void MovieClip::gotoAndPlay(const Value &result, const Value &frame, const Value &scene) {
    GFx::Sprite *sprite = GetSprite();
    unsigned target;
    if (frame.IsString()) {
        if (!GetLabeledFrame(sprite, frame, scene, &target)) {
            GetSceneInfo(sprite->GetCurrentFrame());
            GetVM().ThrowArgumentError(VM::Error(VM::eFrameLabelNotFoundInScene, GetVM()));
            return;
        }
    } else {
        UInt32 number;
        if (!frame.Convert2UInt32(number))
            return;
        target = number - 1;
    }

    ASVM &vm = static_cast<ASVM &>(GetVM());
    if (target != sprite->GetCurrentFrame()) {
        vm.GetMovieRoot()->RemoveActionQueueEntriesFor(MovieRoot::AL_Frame, pDispObj);
        sprite->GotoFrame(target);
    }
    sprite->SetPlayState(State_Playing);
    vm.GetMovieRoot()->QueueFrameActions();
    if (!vm.GetMovieRoot()->IsInsideGotoFrameFlagSet()) {
        vm.GetMovieRoot()->SetInsideGotoFrameFlag(true);
        vm.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_Highest);
        vm.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_High);
        vm.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_Frame);
        vm.GetMovieRoot()->ClearInsideGotoFrameFlag();
    }
}

void MovieClip::nextFrame(const Value &result) {
    GFx::Sprite *sprite = GetSprite();
    const unsigned loaded = sprite->GetLoadingFrame();
    const unsigned frame = sprite->GetCurrentFrame();
    if (static_cast<int>(frame) < static_cast<int>(loaded))
        sprite->GotoFrame(frame + 1);
    sprite->SetPlayState(State_Stopped);
}

void MovieClip::play(const Value &result) {
    GetSprite()->SetPlayState(State_Playing);
}

void MovieClip::prevFrame(const Value &result) {
    GFx::Sprite *sprite = GetSprite();
    const int frame = sprite->GetCurrentFrame();
    if (frame > 0)
        sprite->GotoFrame(frame - 1);
    sprite->SetPlayState(State_Stopped);
}

void MovieClip::stop(const Value &result) {
    GetSprite()->SetPlayState(State_Stopped);
}

SPtr<fl::Array> MovieClip::currentLabelsGet() {
    SPtr<fl::Array> result;
    currentLabelsGet(result);
    return result;
}

SPtr<Scene> MovieClip::currentSceneGet() {
    SPtr<Scene> result;
    currentSceneGet(result);
    return result;
}

SPtr<fl::Array> MovieClip::scenesGet() {
    SPtr<fl::Array> result;
    scenesGet(result);
    return result;
}

const MovieDataDef::SceneInfo *MovieClip::GetSceneInfo(unsigned frame) const {
    GFx::Sprite *sprite = GetSprite();
    if (sprite->GetDef()->GetType() == CharacterDef::MovieData) {
        UPInt count = 0;
        const MovieDataDef::SceneInfo *scenes = sprite->GetResourceMovieDef()->GetDataDef()->GetScenes(&count);
        for (UPInt i = 0; i < count; ++i) {
            if (frame >= scenes[i].Offset && frame < scenes[i].Offset + scenes[i].NumFrames)
                return &scenes[i];
        }
    }
    return NULL;
}

const MovieDataDef::SceneInfo *MovieClip::GetSceneInfoByName(const ASString &name) const {
    GFx::Sprite *sprite = GetSprite();
    if (sprite->GetDef()->GetType() == CharacterDef::MovieData) {
        UPInt count = 0;
        const MovieDataDef::SceneInfo *scenes = sprite->GetResourceMovieDef()->GetDataDef()->GetScenes(&count);
        for (UPInt i = 0; i < count; ++i) {
            if (strcmp(name.ToCStr(), scenes[i].Name.ToCStr()) == 0)
                return &scenes[i];
        }
    }
    return NULL;
}

MovieClip::FrameScript::~FrameScript() {
    Clear();
}

void MovieClip::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Sprite::ForEachChild_GC(prcc, op);
    mFrameScript.ForEachChild_GC(prcc, op);
}

bool MovieClip::HasFrameScript() const {
    return !mFrameScript.IsEmpty();
}

bool MovieClip::GetFrameScript(unsigned frame, Value *script) {
    const FrameScript::Descr *descr = mFrameScript.Get(frame);
    if (descr && descr->Method.IsCallable() && !descr->Method.IsNull()) {
        script->Assign(descr->Method);
        return true;
    }
    return false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *MovieClip::tit[27] = {
    &AS3::fl::int_TI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::ArrayTI,
    &AS3::fl_display::SceneTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    &AS3::fl::ArrayTI,
    &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    NULL,
    NULL, NULL, &AS3::fl::ObjectTI,
    NULL, NULL, &AS3::fl::ObjectTI,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

const ThunkInfo MovieClip::ti[21] = {
    {TFunc_Instances_MovieClip_currentFrameGet::Func, &MovieClip::tit[0], "currentFrame", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_currentFrameLabelGet::Func, &MovieClip::tit[1], "currentFrameLabel", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_MovieClip_currentLabelGet::Func, &MovieClip::tit[2], "currentLabel", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_currentLabelsGet::Func, &MovieClip::tit[3], "currentLabels", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_currentSceneGet::Func, &MovieClip::tit[4], "currentScene", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_enabledGet::Func, &MovieClip::tit[5], "enabled", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_enabledSet::Func, &MovieClip::tit[6], "enabled", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MovieClip_framesLoadedGet::Func, &MovieClip::tit[8], "framesLoaded", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_scenesGet::Func, &MovieClip::tit[9], "scenes", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_totalFramesGet::Func, &MovieClip::tit[10], "totalFrames", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_trackAsMenuGet::Func, &MovieClip::tit[11], "trackAsMenu", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_trackAsMenuSet::Func, &MovieClip::tit[12], "trackAsMenu", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MovieClip_addFrameScript::Func, &MovieClip::tit[14], "addFrameScript", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_MovieClip_gotoAndPlay::Func, &MovieClip::tit[15], "gotoAndPlay", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_MovieClip_gotoAndStop::Func, &MovieClip::tit[18], "gotoAndStop", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_MovieClip_nextFrame::Func, &MovieClip::tit[21], "nextFrame", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_nextScene::Func, &MovieClip::tit[22], "nextScene", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_play::Func, &MovieClip::tit[23], "play", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_prevFrame::Func, &MovieClip::tit[24], "prevFrame", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_prevScene::Func, &MovieClip::tit[25], "prevScene", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MovieClip_stop::Func, &MovieClip::tit[26], "stop", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

MovieClip::MovieClip(VM &vm, const ClassInfo &ci) : fl_display::Sprite(vm, ci) {
    SetTraitsType(Traits_MovieClip);
}

void MovieClip::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<MovieClip &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

MovieClip::MovieClip(VM &vm, const ClassInfo &ci) : fl_display::Sprite(vm, ci) {
    SetTraitsType(Traits_MovieClip);
}

Pickable<Traits> MovieClip::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MovieClip(vm, AS3::fl_display::MovieClipCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::MovieClipCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo MovieClipTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_display::MovieClip::InstanceType),
    0, 0, 21, 0,
    "MovieClip", "flash.display", &AS3::fl_display::SpriteTI,
    TypeInfo::None
};

const ClassInfo MovieClipCI = {
    &MovieClipTI,
    ClassTraits::fl_display::MovieClip::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::MovieClip::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

PixelSnapping::PixelSnapping(ClassTraits::Traits &t) :
    Class(t), ALWAYS("always"), AUTO("auto"), NEVER("never") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo PixelSnapping::mi[3] = {
    {"ALWAYS", NULL, offsetof(Classes::fl_display::PixelSnapping, ALWAYS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"AUTO", NULL, offsetof(Classes::fl_display::PixelSnapping, AUTO), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NEVER", NULL, offsetof(Classes::fl_display::PixelSnapping, NEVER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

PixelSnapping::PixelSnapping(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> PixelSnapping::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) PixelSnapping(vm, AS3::fl_display::PixelSnappingCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::PixelSnappingCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo PixelSnappingTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::PixelSnapping::InstanceType),
    0, 3, 0, 0,
    "PixelSnapping", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo PixelSnappingCI = {
    &PixelSnappingTI,
    ClassTraits::fl_display::PixelSnapping::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::PixelSnapping::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::Scene, Instances::fl_display::Scene::mid_labelsGet, SPtr<Instances::fl::Array>>
    TFunc_Instances_Scene_labelsGet;
typedef ThunkFunc0<Instances::fl_display::Scene, Instances::fl_display::Scene::mid_nameGet, ASString> TFunc_Instances_Scene_nameGet;
typedef ThunkFunc0<Instances::fl_display::Scene, Instances::fl_display::Scene::mid_numFramesGet, long> TFunc_Instances_Scene_numFramesGet;

template <> const TFunc_Instances_Scene_labelsGet::TMethod TFunc_Instances_Scene_labelsGet::Method
    = &Instances::fl_display::Scene::labelsGet;
template <> const TFunc_Instances_Scene_nameGet::TMethod TFunc_Instances_Scene_nameGet::Method = &Instances::fl_display::Scene::nameGet;
template <> const TFunc_Instances_Scene_numFramesGet::TMethod TFunc_Instances_Scene_numFramesGet::Method
    = &Instances::fl_display::Scene::numFramesGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Scene::Scene(InstanceTraits::Traits &t) : Object(t), SceneInfo(NULL) {}

void Scene::numFramesGet(long &result) {
    if (SceneInfo)
        result = SceneInfo->NumFrames;
    else
        result = SpriteObj->GetDef()->GetFrameCount();
}

SPtr<fl::Array> Scene::labelsGet() {
    SPtr<fl::Array> result;
    labelsGet(result);
    return result;
}

void Scene::Set(const MovieDataDef::SceneInfo *apSceneInfo) {
    SceneInfo = apSceneInfo;
}

void Scene::Set(GFx::Sprite *sprite) {
    SpriteObj = sprite;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Scene::tit[3] = {
    &AS3::fl::ArrayTI,
    &AS3::fl::StringTI,
    &AS3::fl::int_TI,
};

const ThunkInfo Scene::ti[3] = {
    {TFunc_Instances_Scene_labelsGet::Func, &Scene::tit[0], "labels", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Scene_nameGet::Func, &Scene::tit[1], "name", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Scene_numFramesGet::Func, &Scene::tit[2], "numFrames", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

Scene::Scene(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Scene::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Scene &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Scene::Scene(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Scene::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Scene(vm, AS3::fl_display::SceneCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::SceneCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo SceneTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::Scene::InstanceType),
    0, 0, 3, 0,
    "Scene", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SceneCI = {
    &SceneTI,
    ClassTraits::fl_display::Scene::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::Scene::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Shader::Shader(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Shader::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Shader(vm, AS3::fl_display::ShaderCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::ShaderCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Shader_tit[8] = {
    NULL, &AS3::fl_utils::ByteArrayTI,
    &AS3::fl_display::ShaderDataTI,
    NULL, &AS3::fl_display::ShaderDataTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo Shader_ti[5] = {
    {&ThunkInfo::EmptyFunc, &Shader_tit[0], "byteCode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Shader_tit[2], "data", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Shader_tit[3], "data", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Shader_tit[5], "precisionHint", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Shader_tit[6], "precisionHint", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo ShaderTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_display::Shader::InstanceType),
    0, 0, 5, 0,
    "Shader", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ShaderCI = {
    &ShaderTI,
    ClassTraits::fl_display::Shader::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::Shader_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

ShaderData::ShaderData(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ShaderData::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ShaderData(vm, AS3::fl_display::ShaderDataCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::ShaderDataCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo ShaderDataTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::ShaderData::InstanceType),
    0, 0, 0, 0,
    "ShaderData", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ShaderDataCI = {
    &ShaderDataTI,
    ClassTraits::fl_display::ShaderData::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::Shape, Instances::fl_display::Shape::mid_graphicsGet, SPtr<Instances::fl_display::Graphics>>
    TFunc_Instances_Shape_graphicsGet;

template <> const TFunc_Instances_Shape_graphicsGet::TMethod TFunc_Instances_Shape_graphicsGet::Method
    = &Instances::fl_display::Shape::graphicsGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Shape::Shape(InstanceTraits::Traits &t) : DisplayObject(t) {}

SPtr<Graphics> Shape::graphicsGet() {
    SPtr<Graphics> result;
    graphicsGet(result);
    return result;
}

Shape::~Shape() {}

void Shape::ForEachChild_GC(Collector *prcc, GcOp op) const {
    fl_events::EventDispatcher::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, pLoaderInfo, op);
    AS3::ForEachChild_GC(prcc, pGraphics, op);
}

void Shape::InitInstance(bool abValue) {
    if (!abValue)
        Shape::CreateStageObject();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Shape::tit[1] = {
    &AS3::fl_display::GraphicsTI,
};

const ThunkInfo Shape::ti[1] = {
    {TFunc_Instances_Shape_graphicsGet::Func, &Shape::tit[0], "graphics", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

Shape::Shape(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_DisplayObject);
}

void Shape::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Shape &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Shape::Shape(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {
    SetTraitsType(Traits_DisplayObject);
}

Pickable<Traits> Shape::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Shape(vm, AS3::fl_display::ShapeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::ShapeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo ShapeTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::Shape::InstanceType),
    0, 0, 1, 0,
    "Shape", "flash.display", &AS3::fl_display::DisplayObjectTI,
    TypeInfo::None
};

const ClassInfo ShapeCI = {
    &ShapeTI,
    ClassTraits::fl_display::Shape::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::Shape::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_downStateGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_SimpleButton_downStateGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_downStateSet, const Value,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_SimpleButton_downStateSet;
typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_enabledGet, bool>
    TFunc_Instances_SimpleButton_enabledGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_enabledSet, const Value, bool>
    TFunc_Instances_SimpleButton_enabledSet;
typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_hitTestStateGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_SimpleButton_hitTestStateGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_hitTestStateSet, const Value,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_SimpleButton_hitTestStateSet;
typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_overStateGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_SimpleButton_overStateGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_overStateSet, const Value,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_SimpleButton_overStateSet;
typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_soundTransformGet,
                    SPtr<Instances::fl_media::SoundTransform>> TFunc_Instances_SimpleButton_soundTransformGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_soundTransformSet, const Value,
                    Instances::fl_media::SoundTransform *> TFunc_Instances_SimpleButton_soundTransformSet;
typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_trackAsMenuGet, bool>
    TFunc_Instances_SimpleButton_trackAsMenuGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_trackAsMenuSet, const Value, bool>
    TFunc_Instances_SimpleButton_trackAsMenuSet;
typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_upStateGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_SimpleButton_upStateGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_upStateSet, const Value,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_SimpleButton_upStateSet;
typedef ThunkFunc0<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_useHandCursorGet, bool>
    TFunc_Instances_SimpleButton_useHandCursorGet;
typedef ThunkFunc1<Instances::fl_display::SimpleButton, Instances::fl_display::SimpleButton::mid_useHandCursorSet, const Value, bool>
    TFunc_Instances_SimpleButton_useHandCursorSet;

template <> const TFunc_Instances_SimpleButton_downStateGet::TMethod TFunc_Instances_SimpleButton_downStateGet::Method
    = &Instances::fl_display::SimpleButton::downStateGet;
template <> const TFunc_Instances_SimpleButton_downStateSet::TMethod TFunc_Instances_SimpleButton_downStateSet::Method
    = &Instances::fl_display::SimpleButton::downStateSet;
template <> const TFunc_Instances_SimpleButton_enabledGet::TMethod TFunc_Instances_SimpleButton_enabledGet::Method
    = &Instances::fl_display::SimpleButton::enabledGet;
template <> const TFunc_Instances_SimpleButton_enabledSet::TMethod TFunc_Instances_SimpleButton_enabledSet::Method
    = &Instances::fl_display::SimpleButton::enabledSet;
template <> const TFunc_Instances_SimpleButton_hitTestStateGet::TMethod TFunc_Instances_SimpleButton_hitTestStateGet::Method
    = &Instances::fl_display::SimpleButton::hitTestStateGet;
template <> const TFunc_Instances_SimpleButton_hitTestStateSet::TMethod TFunc_Instances_SimpleButton_hitTestStateSet::Method
    = &Instances::fl_display::SimpleButton::hitTestStateSet;
template <> const TFunc_Instances_SimpleButton_overStateGet::TMethod TFunc_Instances_SimpleButton_overStateGet::Method
    = &Instances::fl_display::SimpleButton::overStateGet;
template <> const TFunc_Instances_SimpleButton_overStateSet::TMethod TFunc_Instances_SimpleButton_overStateSet::Method
    = &Instances::fl_display::SimpleButton::overStateSet;
template <> const TFunc_Instances_SimpleButton_soundTransformGet::TMethod TFunc_Instances_SimpleButton_soundTransformGet::Method
    = &Instances::fl_display::SimpleButton::soundTransformGet;
template <> const TFunc_Instances_SimpleButton_soundTransformSet::TMethod TFunc_Instances_SimpleButton_soundTransformSet::Method
    = &Instances::fl_display::SimpleButton::soundTransformSet;
template <> const TFunc_Instances_SimpleButton_trackAsMenuGet::TMethod TFunc_Instances_SimpleButton_trackAsMenuGet::Method
    = &Instances::fl_display::SimpleButton::trackAsMenuGet;
template <> const TFunc_Instances_SimpleButton_trackAsMenuSet::TMethod TFunc_Instances_SimpleButton_trackAsMenuSet::Method
    = &Instances::fl_display::SimpleButton::trackAsMenuSet;
template <> const TFunc_Instances_SimpleButton_upStateGet::TMethod TFunc_Instances_SimpleButton_upStateGet::Method
    = &Instances::fl_display::SimpleButton::upStateGet;
template <> const TFunc_Instances_SimpleButton_upStateSet::TMethod TFunc_Instances_SimpleButton_upStateSet::Method
    = &Instances::fl_display::SimpleButton::upStateSet;
template <> const TFunc_Instances_SimpleButton_useHandCursorGet::TMethod TFunc_Instances_SimpleButton_useHandCursorGet::Method
    = &Instances::fl_display::SimpleButton::useHandCursorGet;
template <> const TFunc_Instances_SimpleButton_useHandCursorSet::TMethod TFunc_Instances_SimpleButton_useHandCursorSet::Method
    = &Instances::fl_display::SimpleButton::useHandCursorSet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

SimpleButton::SimpleButton(InstanceTraits::Traits &t) : InteractiveObject(t) {}

void SimpleButton::downStateGet(SPtr<DisplayObject> &result) {
    result = DownStateObject;
}

void SimpleButton::downStateSet(const Value &result, DisplayObject *value) {
    GetAvmButton()->SetDownStateObject(value->pDispObj);
    DownStateObject = value;
}

void SimpleButton::enabledGet(bool &result) {
    result = GetIntObj()->IsEnabledFlagSet();
}

void SimpleButton::enabledSet(const Value &result, bool value) {
    GetIntObj()->SetEnabledFlag(value);
}

void SimpleButton::hitTestStateGet(SPtr<DisplayObject> &result) {
    result = HitTestStateObject;
}

void SimpleButton::hitTestStateSet(const Value &result, DisplayObject *value) {
    GetAvmButton()->SetHitStateObject(value->pDispObj);
    HitTestStateObject = value;
}

void SimpleButton::overStateGet(SPtr<DisplayObject> &result) {
    result = OverStateObject;
}

void SimpleButton::overStateSet(const Value &result, DisplayObject *value) {
    GetAvmButton()->SetOverStateObject(value->pDispObj);
    OverStateObject = value;
}

void SimpleButton::soundTransformGet(SPtr<fl_media::SoundTransform> &) {
    WARN_NOT_IMPLEMENTED("SimpleButton::soundTransformGet");
}

void SimpleButton::soundTransformSet(const Value &, fl_media::SoundTransform *) {
    WARN_NOT_IMPLEMENTED("SimpleButton::soundTransformSet");
}

void SimpleButton::trackAsMenuGet(bool &result) {
    result = GetIntObj()->IsTrackAsMenuFlagSet();
}

void SimpleButton::trackAsMenuSet(const Value &result, bool value) {
    GetIntObj()->SetTrackAsMenuFlag(value);
}

void SimpleButton::upStateGet(SPtr<DisplayObject> &result) {
    result = UpStateObject;
}

void SimpleButton::upStateSet(const Value &result, DisplayObject *value) {
    GetAvmButton()->SetUpStateObject(value->pDispObj);
    UpStateObject = value;
}

void SimpleButton::useHandCursorGet(bool &result) {
    result = GetIntObj()->IsUseHandCursorFlagTrue();
}

void SimpleButton::useHandCursorSet(const Value &result, bool value) {
    GetIntObj()->SetUseHandCursorFlag(value);
}

SPtr<DisplayObject> SimpleButton::downStateGet() {
    SPtr<DisplayObject> result;
    downStateGet(result);
    return result;
}

SPtr<DisplayObject> SimpleButton::hitTestStateGet() {
    SPtr<DisplayObject> result;
    hitTestStateGet(result);
    return result;
}

SPtr<DisplayObject> SimpleButton::overStateGet() {
    SPtr<DisplayObject> result;
    overStateGet(result);
    return result;
}

SPtr<fl_media::SoundTransform> SimpleButton::soundTransformGet() {
    SPtr<fl_media::SoundTransform> result;
    WARN_NOT_IMPLEMENTED("SimpleButton::soundTransformGet");
    return result;
}

SPtr<DisplayObject> SimpleButton::upStateGet() {
    SPtr<DisplayObject> result;
    upStateGet(result);
    return result;
}

AvmButton *SimpleButton::GetAvmButton() const {
    return ToAvmButton(pDispObj);
}

void SimpleButton::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc >= 1) {
        if (GetVM().IsOfType(argv[0], "flash.display.DisplayObject", GetVM().GetCurrentAppDomain())) {
            DisplayObject *obj = static_cast<DisplayObject *>(argv[0].GetObject());
            GetAvmButton()->SetUpStateObject(obj->pDispObj);
        }
    }
    if (argc >= 2) {
        if (GetVM().IsOfType(argv[1], "flash.display.DisplayObject", GetVM().GetCurrentAppDomain())) {
            DisplayObject *obj = static_cast<DisplayObject *>(argv[1].GetObject());
            GetAvmButton()->SetOverStateObject(obj->pDispObj);
        }
    }
    if (argc >= 3) {
        if (GetVM().IsOfType(argv[2], "flash.display.DisplayObject", GetVM().GetCurrentAppDomain())) {
            DisplayObject *obj = static_cast<DisplayObject *>(argv[2].GetObject());
            GetAvmButton()->SetDownStateObject(obj->pDispObj);
        }
    }
    if (argc >= 4) {
        if (GetVM().IsOfType(argv[3], "flash.display.DisplayObject", GetVM().GetCurrentAppDomain())) {
            DisplayObject *obj = static_cast<DisplayObject *>(argv[3].GetObject());
            GetAvmButton()->SetHitStateObject(obj->pDispObj);
        }
    }
}

void SimpleButton::InitInstance(bool abValue) {
    if (!abValue)
        SimpleButton::CreateStageObject();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *SimpleButton::tit[24] = {
    &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_media::SoundTransformTI,
    NULL, &AS3::fl_media::SoundTransformTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
};

const ThunkInfo SimpleButton::ti[16] = {
    {TFunc_Instances_SimpleButton_downStateGet::Func, &SimpleButton::tit[0], "downState", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_downStateSet::Func, &SimpleButton::tit[1], "downState", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_enabledGet::Func, &SimpleButton::tit[3], "enabled", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_enabledSet::Func, &SimpleButton::tit[4], "enabled", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_hitTestStateGet::Func, &SimpleButton::tit[6], "hitTestState", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_SimpleButton_hitTestStateSet::Func, &SimpleButton::tit[7], "hitTestState", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_SimpleButton_overStateGet::Func, &SimpleButton::tit[9], "overState", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_overStateSet::Func, &SimpleButton::tit[10], "overState", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_soundTransformGet::Func, &SimpleButton::tit[12], "soundTransform", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_SimpleButton_soundTransformSet::Func, &SimpleButton::tit[13], "soundTransform", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_SimpleButton_trackAsMenuGet::Func, &SimpleButton::tit[15], "trackAsMenu", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_SimpleButton_trackAsMenuSet::Func, &SimpleButton::tit[16], "trackAsMenu", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_SimpleButton_upStateGet::Func, &SimpleButton::tit[18], "upState", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_upStateSet::Func, &SimpleButton::tit[19], "upState", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SimpleButton_useHandCursorGet::Func, &SimpleButton::tit[21], "useHandCursor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_SimpleButton_useHandCursorSet::Func, &SimpleButton::tit[22], "useHandCursor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
};

SimpleButton::SimpleButton(VM &vm, const ClassInfo &ci) : fl_display::InteractiveObject(vm, ci) {
    SetTraitsType(Traits_SimpleButton);
}

void SimpleButton::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<SimpleButton &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

SimpleButton::SimpleButton(VM &vm, const ClassInfo &ci) : fl_display::InteractiveObject(vm, ci) {
    SetTraitsType(Traits_SimpleButton);
}

Pickable<Traits> SimpleButton::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SimpleButton(vm, AS3::fl_display::SimpleButtonCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::SimpleButtonCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo SimpleButtonTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::SimpleButton::InstanceType),
    0, 0, 16, 0,
    "SimpleButton", "flash.display", &AS3::fl_display::InteractiveObjectTI,
    TypeInfo::None
};

const ClassInfo SimpleButtonCI = {
    &SimpleButtonTI,
    ClassTraits::fl_display::SimpleButton::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::SimpleButton::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

SpreadMethod::SpreadMethod(ClassTraits::Traits &t) :
    Class(t), PAD("pad"), REFLECT("reflect"), REPEAT("repeat") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo SpreadMethod::mi[3] = {
    {"PAD", NULL, offsetof(Classes::fl_display::SpreadMethod, PAD), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"REFLECT", NULL, offsetof(Classes::fl_display::SpreadMethod, REFLECT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"REPEAT", NULL, offsetof(Classes::fl_display::SpreadMethod, REPEAT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

SpreadMethod::SpreadMethod(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SpreadMethod::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SpreadMethod(vm, AS3::fl_display::SpreadMethodCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::SpreadMethodCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo SpreadMethodTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::SpreadMethod::InstanceType),
    0, 3, 0, 0,
    "SpreadMethod", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SpreadMethodCI = {
    &SpreadMethodTI,
    ClassTraits::fl_display::SpreadMethod::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::SpreadMethod::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_buttonModeGet, bool>
    TFunc_Instances_Sprite_buttonModeGet;
typedef ThunkFunc1<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_buttonModeSet, const Value, bool>
    TFunc_Instances_Sprite_buttonModeSet;
typedef ThunkFunc0<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_dropTargetGet,
                    SPtr<Instances::fl_display::DisplayObject>> TFunc_Instances_Sprite_dropTargetGet;
typedef ThunkFunc0<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_graphicsGet, SPtr<Instances::fl_display::Graphics>>
    TFunc_Instances_Sprite_graphicsGet;
typedef ThunkFunc0<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_hitAreaGet, SPtr<Instances::fl_display::Sprite>>
    TFunc_Instances_Sprite_hitAreaGet;
typedef ThunkFunc1<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_hitAreaSet, const Value,
                    Instances::fl_display::Sprite *> TFunc_Instances_Sprite_hitAreaSet;
typedef ThunkFunc0<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_soundTransformGet,
                    SPtr<Instances::fl_media::SoundTransform>> TFunc_Instances_Sprite_soundTransformGet;
typedef ThunkFunc1<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_soundTransformSet, const Value,
                    Instances::fl_media::SoundTransform *> TFunc_Instances_Sprite_soundTransformSet;
typedef ThunkFunc0<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_useHandCursorGet, bool>
    TFunc_Instances_Sprite_useHandCursorGet;
typedef ThunkFunc1<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_useHandCursorSet, const Value, bool>
    TFunc_Instances_Sprite_useHandCursorSet;
typedef ThunkFunc2<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_startDrag, const Value, bool,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_Sprite_startDrag;
typedef ThunkFunc0<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_stopDrag, const Value> TFunc_Instances_Sprite_stopDrag;
typedef ThunkFunc3<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_startTouchDrag, const Value, long, bool,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_Sprite_startTouchDrag;
typedef ThunkFunc1<Instances::fl_display::Sprite, Instances::fl_display::Sprite::mid_stopTouchDrag, const Value, long>
    TFunc_Instances_Sprite_stopTouchDrag;

template <> const TFunc_Instances_Sprite_buttonModeGet::TMethod TFunc_Instances_Sprite_buttonModeGet::Method
    = &Instances::fl_display::Sprite::buttonModeGet;
template <> const TFunc_Instances_Sprite_buttonModeSet::TMethod TFunc_Instances_Sprite_buttonModeSet::Method
    = &Instances::fl_display::Sprite::buttonModeSet;
template <> const TFunc_Instances_Sprite_dropTargetGet::TMethod TFunc_Instances_Sprite_dropTargetGet::Method
    = &Instances::fl_display::Sprite::dropTargetGet;
template <> const TFunc_Instances_Sprite_graphicsGet::TMethod TFunc_Instances_Sprite_graphicsGet::Method
    = &Instances::fl_display::Sprite::graphicsGet;
template <> const TFunc_Instances_Sprite_hitAreaGet::TMethod TFunc_Instances_Sprite_hitAreaGet::Method
    = &Instances::fl_display::Sprite::hitAreaGet;
template <> const TFunc_Instances_Sprite_hitAreaSet::TMethod TFunc_Instances_Sprite_hitAreaSet::Method
    = &Instances::fl_display::Sprite::hitAreaSet;
template <> const TFunc_Instances_Sprite_soundTransformGet::TMethod TFunc_Instances_Sprite_soundTransformGet::Method
    = &Instances::fl_display::Sprite::soundTransformGet;
template <> const TFunc_Instances_Sprite_soundTransformSet::TMethod TFunc_Instances_Sprite_soundTransformSet::Method
    = &Instances::fl_display::Sprite::soundTransformSet;
template <> const TFunc_Instances_Sprite_useHandCursorGet::TMethod TFunc_Instances_Sprite_useHandCursorGet::Method
    = &Instances::fl_display::Sprite::useHandCursorGet;
template <> const TFunc_Instances_Sprite_useHandCursorSet::TMethod TFunc_Instances_Sprite_useHandCursorSet::Method
    = &Instances::fl_display::Sprite::useHandCursorSet;
template <> const TFunc_Instances_Sprite_startDrag::TMethod TFunc_Instances_Sprite_startDrag::Method
    = &Instances::fl_display::Sprite::startDrag;
template <> const TFunc_Instances_Sprite_stopDrag::TMethod TFunc_Instances_Sprite_stopDrag::Method
    = &Instances::fl_display::Sprite::stopDrag;
template <> const TFunc_Instances_Sprite_startTouchDrag::TMethod TFunc_Instances_Sprite_startTouchDrag::Method
    = &Instances::fl_display::Sprite::startTouchDrag;
template <> const TFunc_Instances_Sprite_stopTouchDrag::TMethod TFunc_Instances_Sprite_stopTouchDrag::Method
    = &Instances::fl_display::Sprite::stopTouchDrag;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Sprite::Sprite(InstanceTraits::Traits &t) : DisplayObjectContainer(t) {}

void Sprite::buttonModeGet(bool &result) {
    if (!pDispObj)
        result = false;
    else
        result = ToAvmSprite(GetIntObj())->IsButtonMode();
}

void Sprite::buttonModeSet(const Value &result, bool value) {
    static_cast<AvmSprite *>(ToAvmDisplayObj(pDispObj))->SetButtonMode(value);
}

void Sprite::graphicsGet(SPtr<Graphics> &result) {
    if (!pGraphics) {
        ASVM &vm = static_cast<ASVM &>(GetVM());
        if (vm.ConstructInstance(pGraphics, vm.GraphicsClass, 0, NULL)) {
            pGraphics->pDrawing = pDispObj->GetDrawingContext();
            pGraphics->pDispObj = pDispObj;
        }
    }
    result = pGraphics;
}

void Sprite::hitAreaSet(const Value &result, Sprite *value) {
    GFx::Sprite *sprite;
    if (value) {
        if (!value->pDispObj)
            value->CreateStageObject();
        GFx::Sprite *hitArea = static_cast<GFx::Sprite *>(value->pDispObj.GetPtr());
        sprite = static_cast<GFx::Sprite *>(pDispObj.GetPtr());
        sprite->SetHitArea(hitArea);
    } else {
        sprite = static_cast<GFx::Sprite *>(pDispObj.GetPtr());
        sprite->SetHitArea(NULL);
    }
}

void Sprite::soundTransformGet(SPtr<fl_media::SoundTransform> &) {
    WARN_NOT_IMPLEMENTED("Sprite::soundTransformGet");
}

void Sprite::soundTransformSet(const Value &, fl_media::SoundTransform *) {
    WARN_NOT_IMPLEMENTED("Sprite::soundTransformSet");
}

void Sprite::useHandCursorGet(bool &result) {
    result = GetIntObj()->IsUseHandCursorFlagTrue();
}

void Sprite::useHandCursorSet(const Value &result, bool value) {
    GetIntObj()->SetUseHandCursorFlag(value);
}

void Sprite::stopDrag(const Value &result) {
    GetIntObj()->GetMovieImpl()->StopDrag(0);
    GetIntObj()->ModifyOptimizedPlayList();
}

SPtr<DisplayObject> Sprite::dropTargetGet() {
    SPtr<DisplayObject> result;
    dropTargetGet(result);
    return result;
}

SPtr<Graphics> Sprite::graphicsGet() {
    SPtr<Graphics> result;
    graphicsGet(result);
    return result;
}

SPtr<fl_media::SoundTransform> Sprite::soundTransformGet() {
    SPtr<fl_media::SoundTransform> result;
    WARN_NOT_IMPLEMENTED("Sprite::soundTransformGet");
    return result;
}

Sprite::~Sprite() {}

void Sprite::AS3Constructor(unsigned argc, const Value *argv) {
    ToAvmSprite(GetIntObj())->CreateChildren();
}

void Sprite::InitInstance(bool extCall) {
    if (!extCall) {
        Sprite::CreateStageObject();
        GFx::Sprite *sprite = static_cast<GFx::Sprite *>(pDispObj.GetPtr());
        AvmSprite *avmSprite = ToAvmSprite(sprite);
        avmSprite->GetAS3Root()->AddScriptableMovieClip(sprite);
    }
    if (IsMovieClip())
        pDispObj->SetMovieClipFlag();
}

void Sprite::ForEachChild_GC(Collector *prcc, GcOp op) const {
    DisplayObjectContainer::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, pGraphics, op);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Sprite::tit[24] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_display::GraphicsTI,
    &AS3::fl_display::SpriteTI,
    NULL, &AS3::fl_display::SpriteTI,
    &AS3::fl_media::SoundTransformTI,
    NULL, &AS3::fl_media::SoundTransformTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI, &AS3::fl_geom::RectangleTI,
    NULL,
    NULL, &AS3::fl::int_TI, &AS3::fl::BooleanTI, &AS3::fl_geom::RectangleTI,
    NULL, &AS3::fl::int_TI,
};

const ThunkInfo Sprite::ti[14] = {
    {TFunc_Instances_Sprite_buttonModeGet::Func, &Sprite::tit[0], "buttonMode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sprite_buttonModeSet::Func, &Sprite::tit[1], "buttonMode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Sprite_dropTargetGet::Func, &Sprite::tit[3], "dropTarget", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sprite_graphicsGet::Func, &Sprite::tit[4], "graphics", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sprite_hitAreaGet::Func, &Sprite::tit[5], "hitArea", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sprite_hitAreaSet::Func, &Sprite::tit[6], "hitArea", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Sprite_soundTransformGet::Func, &Sprite::tit[8], "soundTransform", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sprite_soundTransformSet::Func, &Sprite::tit[9], "soundTransform", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Sprite_useHandCursorGet::Func, &Sprite::tit[11], "useHandCursor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sprite_useHandCursorSet::Func, &Sprite::tit[12], "useHandCursor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Sprite_startDrag::Func, &Sprite::tit[14], "startDrag", NULL, Abc::NS_Public, CT_Method, 0, 2, 0, 0, NULL},
    {TFunc_Instances_Sprite_stopDrag::Func, &Sprite::tit[17], "stopDrag", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sprite_startTouchDrag::Func, &Sprite::tit[18], "startTouchDrag", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {TFunc_Instances_Sprite_stopTouchDrag::Func, &Sprite::tit[22], "stopTouchDrag", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

Sprite::Sprite(VM &vm, const ClassInfo &ci) : fl_display::DisplayObjectContainer(vm, ci) {
    SetTraitsType(Traits_Sprite);
}

void Sprite::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Sprite &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Sprite::Sprite(VM &vm, const ClassInfo &ci) : fl_display::DisplayObjectContainer(vm, ci) {
    SetTraitsType(Traits_Sprite);
}

Pickable<Traits> Sprite::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Sprite(vm, AS3::fl_display::SpriteCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::SpriteCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo SpriteTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::Sprite::InstanceType),
    0, 0, 14, 0,
    "Sprite", "flash.display", &AS3::fl_display::DisplayObjectContainerTI,
    TypeInfo::None
};

const ClassInfo SpriteCI = {
    &SpriteTI,
    ClassTraits::fl_display::Sprite::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_display::Sprite::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_alignGet, ASString> TFunc_Instances_Stage_alignGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_alignSet, const Value, const ASString &>
    TFunc_Instances_Stage_alignSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_autoOrientsGet, bool>
    TFunc_Instances_Stage_autoOrientsGet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_deviceOrientationGet, ASString>
    TFunc_Instances_Stage_deviceOrientationGet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_displayStateGet, ASString>
    TFunc_Instances_Stage_displayStateGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_displayStateSet, const Value, const ASString &>
    TFunc_Instances_Stage_displayStateSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_focusGet,
                    SPtr<Instances::fl_display::InteractiveObject>> TFunc_Instances_Stage_focusGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_focusSet, const Value,
                    Instances::fl_display::InteractiveObject *> TFunc_Instances_Stage_focusSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_frameRateGet, double> TFunc_Instances_Stage_frameRateGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_frameRateSet, const Value, double>
    TFunc_Instances_Stage_frameRateSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_fullScreenHeightGet, unsigned long>
    TFunc_Instances_Stage_fullScreenHeightGet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_fullScreenSourceRectGet,
                    SPtr<Instances::fl_geom::Rectangle>> TFunc_Instances_Stage_fullScreenSourceRectGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_fullScreenSourceRectSet, const Value,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_Stage_fullScreenSourceRectSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_fullScreenWidthGet, unsigned long>
    TFunc_Instances_Stage_fullScreenWidthGet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_heightGet, double> TFunc_Instances_Stage_heightGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_heightSet, const Value, double>
    TFunc_Instances_Stage_heightSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_mouseChildrenGet, bool>
    TFunc_Instances_Stage_mouseChildrenGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_mouseChildrenSet, const Value, bool>
    TFunc_Instances_Stage_mouseChildrenSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_numChildrenGet, long>
    TFunc_Instances_Stage_numChildrenGet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_orientationGet, ASString>
    TFunc_Instances_Stage_orientationGet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_qualityGet, ASString> TFunc_Instances_Stage_qualityGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_qualitySet, const Value, const ASString &>
    TFunc_Instances_Stage_qualitySet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_scaleModeGet, ASString>
    TFunc_Instances_Stage_scaleModeGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_scaleModeSet, const Value, const ASString &>
    TFunc_Instances_Stage_scaleModeSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_showDefaultContextMenuGet, bool>
    TFunc_Instances_Stage_showDefaultContextMenuGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_showDefaultContextMenuSet, const Value, bool>
    TFunc_Instances_Stage_showDefaultContextMenuSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_stageFocusRectGet, bool>
    TFunc_Instances_Stage_stageFocusRectGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_stageFocusRectSet, const Value, bool>
    TFunc_Instances_Stage_stageFocusRectSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_stageHeightGet, long>
    TFunc_Instances_Stage_stageHeightGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_stageHeightSet, const Value, long>
    TFunc_Instances_Stage_stageHeightSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_stageWidthGet, long> TFunc_Instances_Stage_stageWidthGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_stageWidthSet, const Value, long>
    TFunc_Instances_Stage_stageWidthSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_tabChildrenGet, bool>
    TFunc_Instances_Stage_tabChildrenGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_tabChildrenSet, const Value, bool>
    TFunc_Instances_Stage_tabChildrenSet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_textSnapshotGet,
                    SPtr<Instances::fl_text::TextSnapshot>> TFunc_Instances_Stage_textSnapshotGet;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_widthGet, double> TFunc_Instances_Stage_widthGet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_widthSet, const Value, double>
    TFunc_Instances_Stage_widthSet;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_addChild, SPtr<Instances::fl_display::DisplayObject>,
                    Instances::fl_display::DisplayObject *> TFunc_Instances_Stage_addChild;
typedef ThunkFunc2<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_addChildAt,
                    SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject *, long>
    TFunc_Instances_Stage_addChildAt;
typedef ThunkFunc5<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_addEventListener, const Value, const ASString &,
                    const Value &, bool, long, bool> TFunc_Instances_Stage_addEventListener;
typedef ThunkFunc2<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_assignFocus, const Value,
                    Instances::fl_display::InteractiveObject *, const ASString &> TFunc_Instances_Stage_assignFocus;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_dispatchEvent, bool, Instances::fl_events::Event *>
    TFunc_Instances_Stage_dispatchEvent;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_hasEventListener, bool, const ASString &>
    TFunc_Instances_Stage_hasEventListener;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_invalidate, const Value>
    TFunc_Instances_Stage_invalidate;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_isFocusInaccessible, bool>
    TFunc_Instances_Stage_isFocusInaccessible;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_removeChildAt,
                    SPtr<Instances::fl_display::DisplayObject>, long> TFunc_Instances_Stage_removeChildAt;
typedef ThunkFunc3<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_removeEventListener, const Value, const ASString &,
                    const Value &, bool> TFunc_Instances_Stage_removeEventListener;
typedef ThunkFunc2<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_setChildIndex, const Value,
                    Instances::fl_display::DisplayObject *, long> TFunc_Instances_Stage_setChildIndex;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_setOrientation, const Value, const ASString &>
    TFunc_Instances_Stage_setOrientation;
typedef ThunkFunc2<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_swapChildrenAt, const Value, long, long>
    TFunc_Instances_Stage_swapChildrenAt;
typedef ThunkFunc1<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_willTrigger, bool, const ASString &>
    TFunc_Instances_Stage_willTrigger;
typedef ThunkFunc0<Instances::fl_display::Stage, Instances::fl_display::Stage::mid_nativeWindowGet,
                    SPtr<Instances::fl_display::NativeWindow>>
    TFunc_Instances_Stage_nativeWindowGet;

template <> const TFunc_Instances_Stage_alignGet::TMethod TFunc_Instances_Stage_alignGet::Method = &Instances::fl_display::Stage::alignGet;
template <> const TFunc_Instances_Stage_alignSet::TMethod TFunc_Instances_Stage_alignSet::Method = &Instances::fl_display::Stage::alignSet;
template <> const TFunc_Instances_Stage_autoOrientsGet::TMethod TFunc_Instances_Stage_autoOrientsGet::Method
    = &Instances::fl_display::Stage::autoOrientsGet;
template <> const TFunc_Instances_Stage_deviceOrientationGet::TMethod TFunc_Instances_Stage_deviceOrientationGet::Method
    = &Instances::fl_display::Stage::deviceOrientationGet;
template <> const TFunc_Instances_Stage_displayStateGet::TMethod TFunc_Instances_Stage_displayStateGet::Method
    = &Instances::fl_display::Stage::displayStateGet;
template <> const TFunc_Instances_Stage_displayStateSet::TMethod TFunc_Instances_Stage_displayStateSet::Method
    = &Instances::fl_display::Stage::displayStateSet;
template <> const TFunc_Instances_Stage_focusGet::TMethod TFunc_Instances_Stage_focusGet::Method = &Instances::fl_display::Stage::focusGet;
template <> const TFunc_Instances_Stage_focusSet::TMethod TFunc_Instances_Stage_focusSet::Method = &Instances::fl_display::Stage::focusSet;
template <> const TFunc_Instances_Stage_frameRateGet::TMethod TFunc_Instances_Stage_frameRateGet::Method
    = &Instances::fl_display::Stage::frameRateGet;
template <> const TFunc_Instances_Stage_frameRateSet::TMethod TFunc_Instances_Stage_frameRateSet::Method
    = &Instances::fl_display::Stage::frameRateSet;
template <> const TFunc_Instances_Stage_fullScreenHeightGet::TMethod TFunc_Instances_Stage_fullScreenHeightGet::Method
    = &Instances::fl_display::Stage::fullScreenHeightGet;
template <> const TFunc_Instances_Stage_fullScreenSourceRectGet::TMethod TFunc_Instances_Stage_fullScreenSourceRectGet::Method
    = &Instances::fl_display::Stage::fullScreenSourceRectGet;
template <> const TFunc_Instances_Stage_fullScreenSourceRectSet::TMethod TFunc_Instances_Stage_fullScreenSourceRectSet::Method
    = &Instances::fl_display::Stage::fullScreenSourceRectSet;
template <> const TFunc_Instances_Stage_fullScreenWidthGet::TMethod TFunc_Instances_Stage_fullScreenWidthGet::Method
    = &Instances::fl_display::Stage::fullScreenWidthGet;
template <> const TFunc_Instances_Stage_heightGet::TMethod TFunc_Instances_Stage_heightGet::Method
    = &Instances::fl_display::Stage::heightGet;
template <> const TFunc_Instances_Stage_heightSet::TMethod TFunc_Instances_Stage_heightSet::Method
    = &Instances::fl_display::Stage::heightSet;
template <> const TFunc_Instances_Stage_mouseChildrenGet::TMethod TFunc_Instances_Stage_mouseChildrenGet::Method
    = &Instances::fl_display::Stage::mouseChildrenGet;
template <> const TFunc_Instances_Stage_mouseChildrenSet::TMethod TFunc_Instances_Stage_mouseChildrenSet::Method
    = &Instances::fl_display::Stage::mouseChildrenSet;
template <> const TFunc_Instances_Stage_numChildrenGet::TMethod TFunc_Instances_Stage_numChildrenGet::Method
    = &Instances::fl_display::Stage::numChildrenGet;
template <> const TFunc_Instances_Stage_orientationGet::TMethod TFunc_Instances_Stage_orientationGet::Method
    = &Instances::fl_display::Stage::orientationGet;
template <> const TFunc_Instances_Stage_qualityGet::TMethod TFunc_Instances_Stage_qualityGet::Method
    = &Instances::fl_display::Stage::qualityGet;
template <> const TFunc_Instances_Stage_qualitySet::TMethod TFunc_Instances_Stage_qualitySet::Method
    = &Instances::fl_display::Stage::qualitySet;
template <> const TFunc_Instances_Stage_scaleModeGet::TMethod TFunc_Instances_Stage_scaleModeGet::Method
    = &Instances::fl_display::Stage::scaleModeGet;
template <> const TFunc_Instances_Stage_scaleModeSet::TMethod TFunc_Instances_Stage_scaleModeSet::Method
    = &Instances::fl_display::Stage::scaleModeSet;
template <> const TFunc_Instances_Stage_showDefaultContextMenuGet::TMethod TFunc_Instances_Stage_showDefaultContextMenuGet::Method
    = &Instances::fl_display::Stage::showDefaultContextMenuGet;
template <> const TFunc_Instances_Stage_showDefaultContextMenuSet::TMethod TFunc_Instances_Stage_showDefaultContextMenuSet::Method
    = &Instances::fl_display::Stage::showDefaultContextMenuSet;
template <> const TFunc_Instances_Stage_stageFocusRectGet::TMethod TFunc_Instances_Stage_stageFocusRectGet::Method
    = &Instances::fl_display::Stage::stageFocusRectGet;
template <> const TFunc_Instances_Stage_stageFocusRectSet::TMethod TFunc_Instances_Stage_stageFocusRectSet::Method
    = &Instances::fl_display::Stage::stageFocusRectSet;
template <> const TFunc_Instances_Stage_stageHeightGet::TMethod TFunc_Instances_Stage_stageHeightGet::Method
    = &Instances::fl_display::Stage::stageHeightGet;
template <> const TFunc_Instances_Stage_stageHeightSet::TMethod TFunc_Instances_Stage_stageHeightSet::Method
    = &Instances::fl_display::Stage::stageHeightSet;
template <> const TFunc_Instances_Stage_stageWidthGet::TMethod TFunc_Instances_Stage_stageWidthGet::Method
    = &Instances::fl_display::Stage::stageWidthGet;
template <> const TFunc_Instances_Stage_stageWidthSet::TMethod TFunc_Instances_Stage_stageWidthSet::Method
    = &Instances::fl_display::Stage::stageWidthSet;
template <> const TFunc_Instances_Stage_tabChildrenGet::TMethod TFunc_Instances_Stage_tabChildrenGet::Method
    = &Instances::fl_display::Stage::tabChildrenGet;
template <> const TFunc_Instances_Stage_tabChildrenSet::TMethod TFunc_Instances_Stage_tabChildrenSet::Method
    = &Instances::fl_display::Stage::tabChildrenSet;
template <> const TFunc_Instances_Stage_textSnapshotGet::TMethod TFunc_Instances_Stage_textSnapshotGet::Method
    = &Instances::fl_display::Stage::textSnapshotGet;
template <> const TFunc_Instances_Stage_widthGet::TMethod TFunc_Instances_Stage_widthGet::Method = &Instances::fl_display::Stage::widthGet;
template <> const TFunc_Instances_Stage_widthSet::TMethod TFunc_Instances_Stage_widthSet::Method = &Instances::fl_display::Stage::widthSet;
template <> const TFunc_Instances_Stage_addChild::TMethod TFunc_Instances_Stage_addChild::Method = &Instances::fl_display::Stage::addChild;
template <> const TFunc_Instances_Stage_addChildAt::TMethod TFunc_Instances_Stage_addChildAt::Method
    = &Instances::fl_display::Stage::addChildAt;
template <> const TFunc_Instances_Stage_addEventListener::TMethod TFunc_Instances_Stage_addEventListener::Method
    = &Instances::fl_display::Stage::addEventListener;
template <> const TFunc_Instances_Stage_assignFocus::TMethod TFunc_Instances_Stage_assignFocus::Method
    = &Instances::fl_display::Stage::assignFocus;
template <> const TFunc_Instances_Stage_dispatchEvent::TMethod TFunc_Instances_Stage_dispatchEvent::Method
    = &Instances::fl_display::Stage::dispatchEvent;
template <> const TFunc_Instances_Stage_hasEventListener::TMethod TFunc_Instances_Stage_hasEventListener::Method
    = &Instances::fl_display::Stage::hasEventListener;
template <> const TFunc_Instances_Stage_invalidate::TMethod TFunc_Instances_Stage_invalidate::Method
    = &Instances::fl_display::Stage::invalidate;
template <> const TFunc_Instances_Stage_isFocusInaccessible::TMethod TFunc_Instances_Stage_isFocusInaccessible::Method
    = &Instances::fl_display::Stage::isFocusInaccessible;
template <> const TFunc_Instances_Stage_removeChildAt::TMethod TFunc_Instances_Stage_removeChildAt::Method
    = &Instances::fl_display::Stage::removeChildAt;
template <> const TFunc_Instances_Stage_removeEventListener::TMethod TFunc_Instances_Stage_removeEventListener::Method
    = &Instances::fl_display::Stage::removeEventListener;
template <> const TFunc_Instances_Stage_setChildIndex::TMethod TFunc_Instances_Stage_setChildIndex::Method
    = &Instances::fl_display::Stage::setChildIndex;
template <> const TFunc_Instances_Stage_setOrientation::TMethod TFunc_Instances_Stage_setOrientation::Method
    = &Instances::fl_display::Stage::setOrientation;
template <> const TFunc_Instances_Stage_swapChildrenAt::TMethod TFunc_Instances_Stage_swapChildrenAt::Method
    = &Instances::fl_display::Stage::swapChildrenAt;
template <> const TFunc_Instances_Stage_willTrigger::TMethod TFunc_Instances_Stage_willTrigger::Method
    = &Instances::fl_display::Stage::willTrigger;
template <> const TFunc_Instances_Stage_nativeWindowGet::TMethod TFunc_Instances_Stage_nativeWindowGet::Method = &Instances::fl_display::Stage::nativeWindowGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Stage::Stage(InstanceTraits::Traits &t) : DisplayObjectContainer(t) {}

void Stage::alignGet(ASString &result) {
    const char *align;
    switch (static_cast<ASVM &>(GetVM()).GetMovieImpl()->GetViewAlignment()) {
    case GFx::Movie::Align_TopCenter: align = "T"; break;
    case GFx::Movie::Align_BottomCenter: align = "B"; break;
    case GFx::Movie::Align_CenterLeft: align = "L"; break;
    case GFx::Movie::Align_CenterRight: align = "R"; break;
    case GFx::Movie::Align_TopLeft: align = "LT"; break;
    case GFx::Movie::Align_TopRight: align = "TR"; break;
    case GFx::Movie::Align_BottomLeft: align = "LB"; break;
    case GFx::Movie::Align_BottomRight: align = "RB"; break;
    default: align = "";
    }
    result.Append(GetStringManager().CreateConstString(align));
}

void Stage::autoOrientsGet(bool &result) {
    result = static_cast<ASVM &>(GetVM()).GetMovieImpl()->DoesStageAutoOrients();
}

void Stage::deviceOrientationGet(ASString &result) {
    ASVM &vm = static_cast<ASVM &>(GetVM());
    const char *orientation;
    switch (vm.GetMovieImpl()->GetDeviceOrientation()) {
    case OrientationEvent::Default: orientation = "default"; break;
    case OrientationEvent::RotatedLeft: orientation = "rotatedLeft"; break;
    case OrientationEvent::RotatedRight: orientation = "rotatedRight"; break;
    case OrientationEvent::UpsideDown: orientation = "upsideDown"; break;
    default: orientation = "unknown";
    }
    result = vm.GetStringManager().CreateConstString(orientation);
}

void Stage::displayStateGet(ASString &) {
    WARN_NOT_IMPLEMENTED("Stage::displayStateGet");
}

void Stage::displayStateSet(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("Stage::displayStateSet");
}

void Stage::frameRateGet(double &result) {
    result = static_cast<ASVM &>(GetVM()).GetMovieImpl()->GetMovieDef()->GetFrameRate();
}

void Stage::frameRateSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("Stage::frameRateSet");
}

void Stage::fullScreenHeightGet(unsigned long &) {
    WARN_NOT_IMPLEMENTED("Stage::fullScreenHeightGet");
}

void Stage::fullScreenSourceRectGet(SPtr<fl_geom::Rectangle> &) {
    WARN_NOT_IMPLEMENTED("Stage::fullScreenSourceRectGet");
}

void Stage::fullScreenSourceRectSet(const Value &, fl_geom::Rectangle *) {
    WARN_NOT_IMPLEMENTED("Stage::fullScreenSourceRectSet");
}

void Stage::fullScreenWidthGet(unsigned long &) {
    WARN_NOT_IMPLEMENTED("Stage::fullScreenWidthGet");
}

void Stage::heightGet(double &result) {
    GFx::DisplayObject *obj = pDispObj;
    const Render::Rect<float> bounds = obj->GetBounds(obj->GetMatrix());
    result = Render::TwipsToPixels(static_cast<double>(bounds.Height()));
}

void Stage::heightSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("Stage::heightSet");
}

void Stage::mouseChildrenGet(bool &result) {
    result = !GetIntObj()->IsMouseChildrenDisabledFlagSet();
}

void Stage::mouseChildrenSet(const Value &result, bool value) {
    GetIntObj()->SetMouseChildrenDisabledFlag(!value);
}

void Stage::nativeWindowGet(SPtr<NativeWindow> &) {
    WARN_NOT_IMPLEMENTED("instance::Stage::nativeWindowGet");
}

void Stage::numChildrenGet(long &result) {
    result = static_cast<long>(static_cast<DisplayObjContainer *>(pDispObj.GetPtr())->GetNumChildren());
}

void Stage::orientationGet(ASString &result) {
    result = GetStageObj()->GetCurrentStageOrientation();
}

void Stage::qualityGet(ASString &) {
    WARN_NOT_IMPLEMENTED("Stage::qualityGet");
}

void Stage::qualitySet(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("Stage::qualitySet");
}

void Stage::scaleModeGet(ASString &result) {
    const char *mode;
    switch (static_cast<ASVM &>(GetVM()).GetMovieImpl()->GetViewScaleMode()) {
    case GFx::Movie::SM_NoScale: mode = "noScale"; break;
    case GFx::Movie::SM_ExactFit: mode = "exactFit"; break;
    case GFx::Movie::SM_NoBorder: mode = "noBorder"; break;
    default: mode = "showAll";
    }
    result.Append(GetStringManager().CreateConstString(mode));
}

void Stage::scaleModeSet(const Value &result, const ASString &value) {
    ASString mode = value;
    MovieImpl *movie = static_cast<ASVM &>(GetVM()).GetMovieImpl();
    GFx::Movie::ScaleModeType scaleMode;
    if (String::CompareNoCase(mode.ToCStr(), "noScale") == 0)
        scaleMode = GFx::Movie::SM_NoScale;
    else if (String::CompareNoCase(mode.ToCStr(), "exactFit") == 0)
        scaleMode = GFx::Movie::SM_ExactFit;
    else if (String::CompareNoCase(mode.ToCStr(), "noBorder") == 0)
        scaleMode = GFx::Movie::SM_NoBorder;
    else
        scaleMode = GFx::Movie::SM_ShowAll;
    if (movie)
        movie->SetViewScaleMode(scaleMode);
}

void Stage::showDefaultContextMenuGet(bool &) {
    WARN_NOT_IMPLEMENTED("Stage::showDefaultContextMenuGet");
}

void Stage::showDefaultContextMenuSet(const Value &, bool) {
    WARN_NOT_IMPLEMENTED("Stage::showDefaultContextMenuSet");
}

void Stage::stageFocusRectGet(bool &result) {
    result = GetIntObj()->IsFocusRectEnabled();
}

void Stage::stageFocusRectSet(const Value &result, bool value) {
    GetIntObj()->SetFocusRectFlag(value);
}

void Stage::stageHeightGet(long &result) {
    result = static_cast<long>(static_cast<ASVM &>(GetVM()).GetMovieImpl()->GetVisibleFrameRect().Height());
}

void Stage::stageHeightSet(const Value &, long) {
    WARN_NOT_IMPLEMENTED("Stage::stageHeightSet");
}

void Stage::stageWidthGet(long &result) {
    result = static_cast<long>(static_cast<ASVM &>(GetVM()).GetMovieImpl()->GetVisibleFrameRect().Width());
}

void Stage::stageWidthSet(const Value &, long) {
    WARN_NOT_IMPLEMENTED("Stage::stageWidthSet");
}

void Stage::tabChildrenGet(bool &) {
    WARN_NOT_IMPLEMENTED("Stage::tabChildrenGet");
}

void Stage::tabChildrenSet(const Value &, bool) {
    WARN_NOT_IMPLEMENTED("Stage::tabChildrenSet");
}

void Stage::textSnapshotGet(SPtr<fl_text::TextSnapshot> &) {
    WARN_NOT_IMPLEMENTED("Stage::textSnapshotGet");
}

void Stage::widthGet(double &result) {
    GFx::DisplayObject *obj = pDispObj;
    const Render::Rect<float> bounds = obj->GetBounds(obj->GetMatrix());
    result = Render::TwipsToPixels(static_cast<double>(bounds.Width()));
}

void Stage::widthSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("Stage::widthSet");
}

void Stage::addChild(SPtr<DisplayObject> &result, DisplayObject *value) {
    DisplayObjectContainer::addChild(result, value);
}

void Stage::addChildAt(SPtr<DisplayObject> &result, DisplayObject *a1, long a2) {
    DisplayObjectContainer::addChildAt(result, a1, a2);
}

void Stage::assignFocus(const Value &, InteractiveObject *, const ASString &) {
    WARN_NOT_IMPLEMENTED("Stage::assignFocus");
}

void Stage::dispatchEvent(bool &result, fl_events::Event *value) {
    fl_events::EventDispatcher::dispatchEvent(result, value);
}

void Stage::hasEventListener(bool &result, const ASString &value) {
    fl_events::EventDispatcher::hasEventListener(result, value);
}

void Stage::isFocusInaccessible(bool &) {
    WARN_NOT_IMPLEMENTED("Stage::isFocusInaccessible");
}

void Stage::removeChildAt(SPtr<DisplayObject> &result, long value) {
    DisplayObjectContainer::removeChildAt(result, value);
}

void Stage::setChildIndex(const Value &result, DisplayObject *a1, long a2) {
    DisplayObjectContainer::setChildIndex(result, a1, a2);
}

void Stage::swapChildrenAt(const Value &result, long aiValue, long aiValue2) {
    DisplayObjectContainer::swapChildrenAt(result, aiValue, aiValue2);
}

void Stage::willTrigger(bool &arValue, const ASString &arASString) {
    fl_events::EventDispatcher::willTrigger(arValue, arASString);
}

SPtr<InteractiveObject> Stage::focusGet() {
    SPtr<InteractiveObject> result;
    focusGet(result);
    return result;
}

SPtr<fl_geom::Rectangle> Stage::fullScreenSourceRectGet() {
    SPtr<fl_geom::Rectangle> result;
    WARN_NOT_IMPLEMENTED("Stage::fullScreenSourceRectGet");
    return result;
}

SPtr<fl_text::TextSnapshot> Stage::textSnapshotGet() {
    SPtr<fl_text::TextSnapshot> result;
    WARN_NOT_IMPLEMENTED("Stage::textSnapshotGet");
    return result;
}

SPtr<DisplayObject> Stage::addChild(DisplayObject *value) {
    SPtr<DisplayObject> result;
    DisplayObjectContainer::addChild(result, value);
    return result;
}

SPtr<DisplayObject> Stage::addChildAt(DisplayObject *a1, long a2) {
    SPtr<DisplayObject> result;
    DisplayObjectContainer::addChildAt(result, a1, a2);
    return result;
}

SPtr<DisplayObject> Stage::removeChildAt(long value) {
    SPtr<DisplayObject> result;
    DisplayObjectContainer::removeChildAt(result, value);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

const TypeInfo *Stage::tit[88] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_display::InteractiveObjectTI,
    NULL, &AS3::fl_display::InteractiveObjectTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::uintTI,
    &AS3::fl_geom::RectangleTI,
    NULL, &AS3::fl_geom::RectangleTI,
    &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_text::TextSnapshotTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl_display::DisplayObjectTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl_display::DisplayObjectTI, &AS3::fl::int_TI,
    NULL, &AS3::fl::StringTI, NULL, &AS3::fl::BooleanTI, &AS3::fl::int_TI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_display::InteractiveObjectTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl_events::EventTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
    NULL,
    &AS3::fl::BooleanTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl::int_TI,
    NULL, &AS3::fl::StringTI, NULL, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_display::DisplayObjectTI, &AS3::fl::int_TI,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
};

const ThunkInfo Stage::ti[51] = {
    {TFunc_Instances_Stage_alignGet::Func, &Stage::tit[0], "align", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_alignSet::Func, &Stage::tit[1], "align", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_autoOrientsGet::Func, &Stage::tit[3], "autoOrients", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_deviceOrientationGet::Func, &Stage::tit[4], "deviceOrientation", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_displayStateGet::Func, &Stage::tit[5], "displayState", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_displayStateSet::Func, &Stage::tit[6], "displayState", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_focusGet::Func, &Stage::tit[8], "focus", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_focusSet::Func, &Stage::tit[9], "focus", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_frameRateGet::Func, &Stage::tit[11], "frameRate", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_frameRateSet::Func, &Stage::tit[12], "frameRate", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_fullScreenHeightGet::Func, &Stage::tit[14], "fullScreenHeight", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_fullScreenSourceRectGet::Func, &Stage::tit[15], "fullScreenSourceRect", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_Stage_fullScreenSourceRectSet::Func, &Stage::tit[16], "fullScreenSourceRect", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_Stage_fullScreenWidthGet::Func, &Stage::tit[18], "fullScreenWidth", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_heightGet::Func, &Stage::tit[19], "height", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_heightSet::Func, &Stage::tit[20], "height", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_mouseChildrenGet::Func, &Stage::tit[22], "mouseChildren", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_mouseChildrenSet::Func, &Stage::tit[23], "mouseChildren", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_numChildrenGet::Func, &Stage::tit[25], "numChildren", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_orientationGet::Func, &Stage::tit[26], "orientation", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_qualityGet::Func, &Stage::tit[27], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_qualitySet::Func, &Stage::tit[28], "quality", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_scaleModeGet::Func, &Stage::tit[30], "scaleMode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_scaleModeSet::Func, &Stage::tit[31], "scaleMode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_showDefaultContextMenuGet::Func, &Stage::tit[33], "showDefaultContextMenu", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_Stage_showDefaultContextMenuSet::Func, &Stage::tit[34], "showDefaultContextMenu", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_Stage_stageFocusRectGet::Func, &Stage::tit[36], "stageFocusRect", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_stageFocusRectSet::Func, &Stage::tit[37], "stageFocusRect", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_stageHeightGet::Func, &Stage::tit[39], "stageHeight", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_stageHeightSet::Func, &Stage::tit[40], "stageHeight", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_stageWidthGet::Func, &Stage::tit[42], "stageWidth", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_stageWidthSet::Func, &Stage::tit[43], "stageWidth", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_tabChildrenGet::Func, &Stage::tit[45], "tabChildren", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_tabChildrenSet::Func, &Stage::tit[46], "tabChildren", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_textSnapshotGet::Func, &Stage::tit[48], "textSnapshot", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_widthGet::Func, &Stage::tit[49], "width", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_widthSet::Func, &Stage::tit[50], "width", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_addChild::Func, &Stage::tit[52], "addChild", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_addChildAt::Func, &Stage::tit[54], "addChildAt", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Stage_addEventListener::Func, &Stage::tit[57], "addEventListener", NULL, Abc::NS_Public, CT_Method, 2, 5, 0, 0, NULL},
    {TFunc_Instances_Stage_assignFocus::Func, &Stage::tit[63], "assignFocus", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Stage_dispatchEvent::Func, &Stage::tit[66], "dispatchEvent", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_hasEventListener::Func, &Stage::tit[68], "hasEventListener", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_invalidate::Func, &Stage::tit[70], "invalidate", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Stage_isFocusInaccessible::Func, &Stage::tit[71], "isFocusInaccessible", NULL, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_Stage_removeChildAt::Func, &Stage::tit[72], "removeChildAt", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_removeEventListener::Func, &Stage::tit[74], "removeEventListener", NULL, Abc::NS_Public, CT_Method, 2, 3, 0,
     0, NULL},
    {TFunc_Instances_Stage_setChildIndex::Func, &Stage::tit[78], "setChildIndex", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Stage_setOrientation::Func, &Stage::tit[81], "setOrientation", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Stage_swapChildrenAt::Func, &Stage::tit[83], "swapChildrenAt", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Stage_willTrigger::Func, &Stage::tit[86], "willTrigger", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

Stage::Stage(VM &vm, const ClassInfo &ci) : fl_display::DisplayObjectContainer(vm, ci) {
    SetTraitsType(Traits_Stage);
}

void Stage::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Stage &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

Stage::Stage(ClassTraits::Traits &t) : Class(t) {}

void Stage::supportsOrientationChangeGet(bool &result) {
    result = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_display::Stage, Classes::fl_display::Stage::mid_supportsOrientationChangeGet, bool>
    TFunc_Classes_Stage_supportsOrientationChangeGet;

template <> const TFunc_Classes_Stage_supportsOrientationChangeGet::TMethod TFunc_Classes_Stage_supportsOrientationChangeGet::Method
    = &Classes::fl_display::Stage::supportsOrientationChangeGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const TypeInfo *Stage::tit[1] = {
    &AS3::fl::BooleanTI,
};

const ThunkInfo Stage::ti[1] = {
    {TFunc_Classes_Stage_supportsOrientationChangeGet::Func, &Stage::tit[0], "supportsOrientationChange", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
};

Stage::Stage(VM &vm, const ClassInfo &ci) : fl_display::DisplayObjectContainer(vm, ci) {
    SetTraitsType(Traits_Stage);
}

Pickable<Traits> Stage::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Stage(vm, AS3::fl_display::StageCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::StageCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo StageTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_display::Stage::InstanceType),
    1, 0, 51, 0,
    "Stage", "flash.display", &AS3::fl_display::DisplayObjectContainerTI,
    TypeInfo::None
};

const ClassInfo StageCI = {
    &StageTI,
    ClassTraits::fl_display::Stage::MakeClassTraits,
    ClassTraits::fl_display::Stage::ti,
    NULL,
    InstanceTraits::fl_display::Stage::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

StageAlign::StageAlign(ClassTraits::Traits &t) :
    Class(t), BOTTOM("B"), BOTTOM_LEFT("BL"), BOTTOM_RIGHT("BR"), LEFT("L"), RIGHT("R"), TOP("T"), TOP_LEFT("TL"), TOP_RIGHT("TR") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo StageAlign::mi[8] = {
    {"BOTTOM", NULL, offsetof(Classes::fl_display::StageAlign, BOTTOM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"BOTTOM_LEFT", NULL, offsetof(Classes::fl_display::StageAlign, BOTTOM_LEFT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"BOTTOM_RIGHT", NULL, offsetof(Classes::fl_display::StageAlign, BOTTOM_RIGHT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LEFT", NULL, offsetof(Classes::fl_display::StageAlign, LEFT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RIGHT", NULL, offsetof(Classes::fl_display::StageAlign, RIGHT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOP", NULL, offsetof(Classes::fl_display::StageAlign, TOP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOP_LEFT", NULL, offsetof(Classes::fl_display::StageAlign, TOP_LEFT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOP_RIGHT", NULL, offsetof(Classes::fl_display::StageAlign, TOP_RIGHT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

StageAlign::StageAlign(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> StageAlign::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StageAlign(vm, AS3::fl_display::StageAlignCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::StageAlignCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo StageAlignTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::StageAlign::InstanceType),
    0, 8, 0, 0,
    "StageAlign", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo StageAlignCI = {
    &StageAlignTI,
    ClassTraits::fl_display::StageAlign::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::StageAlign::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

StageDisplayState::StageDisplayState(ClassTraits::Traits &t) :
    Class(t), FULL_SCREEN("fullScreen"), FULL_SCREEN_INTERACTIVE("fullScreenInteractive"), NORMAL("normal") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo StageDisplayState::mi[3] = {
    {"FULL_SCREEN", NULL, offsetof(Classes::fl_display::StageDisplayState, FULL_SCREEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"FULL_SCREEN_INTERACTIVE", NULL, offsetof(Classes::fl_display::StageDisplayState, FULL_SCREEN_INTERACTIVE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NORMAL", NULL, offsetof(Classes::fl_display::StageDisplayState, NORMAL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

StageDisplayState::StageDisplayState(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> StageDisplayState::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StageDisplayState(vm, AS3::fl_display::StageDisplayStateCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::StageDisplayStateCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo StageDisplayStateTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::StageDisplayState::InstanceType),
    0, 3, 0, 0,
    "StageDisplayState", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo StageDisplayStateCI = {
    &StageDisplayStateTI,
    ClassTraits::fl_display::StageDisplayState::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::StageDisplayState::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

StageQuality::StageQuality(ClassTraits::Traits &t) :
    Class(t), BEST("best"), HIGH("high"), LOW("low"), MEDIUM("medium") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo StageQuality::mi[4] = {
    {"BEST", NULL, offsetof(Classes::fl_display::StageQuality, BEST), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HIGH", NULL, offsetof(Classes::fl_display::StageQuality, HIGH), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LOW", NULL, offsetof(Classes::fl_display::StageQuality, LOW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MEDIUM", NULL, offsetof(Classes::fl_display::StageQuality, MEDIUM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

StageQuality::StageQuality(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> StageQuality::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StageQuality(vm, AS3::fl_display::StageQualityCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::StageQualityCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo StageQualityTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::StageQuality::InstanceType),
    0, 4, 0, 0,
    "StageQuality", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo StageQualityCI = {
    &StageQualityTI,
    ClassTraits::fl_display::StageQuality::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::StageQuality::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

StageScaleMode::StageScaleMode(ClassTraits::Traits &t) :
    Class(t), EXACT_FIT("exactFit"), NO_BORDER("noBorder"), NO_SCALE("noScale"), SHOW_ALL("showAll") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo StageScaleMode::mi[4] = {
    {"EXACT_FIT", NULL, offsetof(Classes::fl_display::StageScaleMode, EXACT_FIT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NO_BORDER", NULL, offsetof(Classes::fl_display::StageScaleMode, NO_BORDER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NO_SCALE", NULL, offsetof(Classes::fl_display::StageScaleMode, NO_SCALE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SHOW_ALL", NULL, offsetof(Classes::fl_display::StageScaleMode, SHOW_ALL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

StageScaleMode::StageScaleMode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> StageScaleMode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StageScaleMode(vm, AS3::fl_display::StageScaleModeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::StageScaleModeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo StageScaleModeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::StageScaleMode::InstanceType),
    0, 4, 0, 0,
    "StageScaleMode", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo StageScaleModeCI = {
    &StageScaleModeTI,
    ClassTraits::fl_display::StageScaleMode::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::StageScaleMode::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

SWFVersion::SWFVersion(ClassTraits::Traits &t) :
    Class(t), FLASH1(1), FLASH2(2), FLASH3(3), FLASH4(4), FLASH5(5), FLASH6(6), FLASH7(7), FLASH8(8), FLASH9(9) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

const MemberInfo SWFVersion::mi[9] = {
    {"FLASH1", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH1), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH2", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH2), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH3", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH3), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH4", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH4), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH5", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH5), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH6", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH6), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH7", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH7), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH8", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH8), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"FLASH9", NULL, offsetof(Classes::fl_display::SWFVersion, FLASH9), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

SWFVersion::SWFVersion(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SWFVersion::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SWFVersion(vm, AS3::fl_display::SWFVersionCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_display::SWFVersionCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_display {

const TypeInfo SWFVersionTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_display::SWFVersion::InstanceType),
    0, 9, 0, 0,
    "SWFVersion", "flash.display", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SWFVersionCI = {
    &SWFVersionTI,
    ClassTraits::fl_display::SWFVersion::MakeClassTraits,
    NULL,
    ClassTraits::fl_display::SWFVersion::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_display
