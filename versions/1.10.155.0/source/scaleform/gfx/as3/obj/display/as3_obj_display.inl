#pragma once
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_avm1movie.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_graphics.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loader.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_morphshape.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_scene.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_shape.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_stage.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/render/render_image.h"

// What the combined source of the package fl_display has inline: the default arguments of its methods and the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <>
inline ASString GetMethodDefArg<Instances::fl_display::BitmapData, 11, 3, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("null", 4);
}

template <>
inline bool GetMethodDefArg<Instances::fl_display::BitmapData, 15, 2, bool>(StringManager &) {
    return true;
}

template <>
inline unsigned long GetMethodDefArg<Instances::fl_display::BitmapData, 20, 4, unsigned long>(StringManager &) {
    return 1;
}

template <>
inline unsigned long GetMethodDefArg<Instances::fl_display::BitmapData, 24, 2, unsigned long>(StringManager &) {
    return 0xFF;
}

template <>
inline unsigned long GetMethodDefArg<Instances::fl_display::BitmapData, 24, 3, unsigned long>(StringManager &) {
    return 7;
}

template <>
inline long GetMethodDefArg<Instances::fl_display::DisplayObjectContainer, 16, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

template <>
inline bool GetMethodDefArg<Instances::fl_display::Graphics, 0, 2, bool>(StringManager &) {
    return true;
}

template <>
inline double GetMethodDefArg<Instances::fl_display::Graphics, 1, 1, double>(StringManager &) {
    return 1;
}

template <>
inline ASString GetMethodDefArg<Instances::fl_display::Graphics, 8, 2, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("evenOdd", 7);
}

template <>
inline bool GetMethodDefArg<Instances::fl_display::Loader, 6, 0, bool>(StringManager &) {
    return true;
}

template <>
inline Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

}  // namespace Impl

inline Instances::fl_display::AVM1Movie::AVM1Movie(InstanceTraits::Traits &t) : DisplayObject(t) { }

inline Instances::fl_display::Bitmap::Bitmap(InstanceTraits::Traits &t) : DisplayObject(t), PixelSnapping(Never), Smoothing(true) { }

inline Instances::fl_display::BitmapData::BitmapData(InstanceTraits::Traits &t) :
    Object(t), Width(0), Height(0), Transparent(true), ClearColor(0) {
}

inline Instances::fl_display::DisplayObjectContainer::DisplayObjectContainer(InstanceTraits::Traits &t) : InteractiveObject(t) { }

inline Instances::fl_display::FrameLabel::FrameLabel(InstanceTraits::Traits &t) :
    Object(t), FrameNumber(~0u), FrameName(GetVM().GetStringManager().CreateEmptyString()) {
}

inline Instances::fl_display::Graphics::Graphics(InstanceTraits::Traits &t) : Object(t), pDispObj(NULL) { }

inline Instances::fl_display::GraphicsPath::GraphicsPath(InstanceTraits::Traits &t) :
    Object(t), Winding(GetVM().GetStringManager().CreateString("evenOdd")) {
}

inline Instances::fl_display::InteractiveObject::InteractiveObject(InstanceTraits::Traits &t) : DisplayObject(t) { }

inline Instances::fl_display::Loader::Loader(InstanceTraits::Traits &t) : DisplayObjectContainer(t) { }

inline Instances::fl_display::LoaderInfo::LoaderInfo(InstanceTraits::Traits &t) :
    EventDispatcher(t), BytesLoaded(0), BytesTotal(0), AppDomain(&GetVM().GetFrameAppDomain()) {
}

inline Instances::fl_display::MorphShape::MorphShape(InstanceTraits::Traits &t) : DisplayObject(t) { }

inline Instances::fl_display::MovieClip::MovieClip(InstanceTraits::Traits &t) : Sprite(t) { }

inline Instances::fl_display::Scene::Scene(InstanceTraits::Traits &t) : Object(t), SceneInfo(NULL) { }

inline Instances::fl_display::Shape::Shape(InstanceTraits::Traits &t) : DisplayObject(t) { }

inline Instances::fl_display::SimpleButton::SimpleButton(InstanceTraits::Traits &t) : InteractiveObject(t) { }

inline Instances::fl_display::Sprite::Sprite(InstanceTraits::Traits &t) : DisplayObjectContainer(t) { }

inline Instances::fl_display::Stage::Stage(InstanceTraits::Traits &t) : DisplayObjectContainer(t) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
