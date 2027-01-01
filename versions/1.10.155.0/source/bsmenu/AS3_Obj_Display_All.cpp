#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.local.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_scene.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_stage.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/render/render_types2d.h"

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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void GraphicsPath::wideLineTo(const Value &arValue, double adValue, double adValue2) {
    commands->PushBack(5);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

void GraphicsPath::wideMoveTo(const Value &arValue, double adValue, double adValue2) {
    commands->PushBack(4);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

void Scene::Set(const MovieDataDef::SceneInfo *apSceneInfo) {
    SceneInfo = apSceneInfo;
}

void Stage::swapChildrenAt(const Value &arValue, long aiValue, long aiValue2) {
    DisplayObjectContainer::swapChildrenAt(arValue, aiValue, aiValue2);
}

void Stage::willTrigger(bool &arValue, const ASString &arASString) {
    fl_events::EventDispatcher::willTrigger(arValue, arASString);
}

MovieClip::FrameScript::~FrameScript() {
    Clear();
}

void DisplayObject::visibleGet(bool &arValue) {
    arValue = pDispObj->GetVisible();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

void Stage::supportsOrientationChangeGet(bool &arValue) {
    arValue = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void DisplayObject::visibleSet(const Value &arValue, bool abValue) {
    pDispObj->SetVisible(abValue);
}

void DisplayObject::widthGet(double &arValue) {
    arValue = pDispObj->GetWidth();
}

void DisplayObject::widthSet(const Value &arValue, double adValue) {
    pDispObj->SetWidth(adValue);
}

void DisplayObject::xGet(double &arValue) {
    arValue = pDispObj->GetX();
}

void DisplayObject::xSet(const Value &arValue, double adValue) {
    pDispObj->SetX(adValue);
}

void DisplayObject::yGet(double &arValue) {
    arValue = pDispObj->GetY();
}

void DisplayObject::ySet(const Value &arValue, double adValue) {
    pDispObj->SetY(adValue);
}

void DisplayObject::zGet(double &arValue) {
    arValue = pDispObj->GetZ() * 0.05;
}

void DisplayObject::zSet(const Value &arValue, double adValue) {
    pDispObj->SetZ(adValue * 20.0);
}

void BitmapData::unlock(const Value &arValue, fl_geom::Rectangle *apRectangle) {}

Render::Rect<long> BitmapData::RectangleToRect(const fl_geom::Rectangle &arRectangle) {
    return Render::Rect<long>(static_cast<int>(arRectangle.x), static_cast<int>(arRectangle.y),
        static_cast<int>(arRectangle.x + arRectangle.width), static_cast<int>(arRectangle.y + arRectangle.height));
}

Render::Point<long> BitmapData::PointToPoint(const fl_geom::Point &arPoint) {
    return Render::Point<long>(static_cast<int>(arPoint.x), static_cast<int>(arPoint.y));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display
