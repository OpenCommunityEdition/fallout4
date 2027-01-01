#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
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
#include "scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_pixelsnapping.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_scene.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_shader.h"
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
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_sprite.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

AVM1Movie::AVM1Movie(InstanceTraits::Traits &arTraits) : DisplayObject(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

ActionScriptVersion::ActionScriptVersion(ClassTraits::Traits &arTraits) : Class(arTraits), ACTIONSCRIPT2(2), ACTIONSCRIPT3(3) {}

GradientType::GradientType(ClassTraits::Traits &arTraits) : Class(arTraits), LINEAR("linear"), RADIAL("radial") {}

GraphicsPathWinding::GraphicsPathWinding(ClassTraits::Traits &arTraits) : Class(arTraits), EVEN_ODD("evenOdd"), NON_ZERO("nonZero") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

IBitmapDrawable::IBitmapDrawable(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

IGraphicsData::IGraphicsData(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

IGraphicsPath::IGraphicsPath(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

GraphicsPathCommand::GraphicsPathCommand(ClassTraits::Traits &arTraits) : Class(arTraits), CUBIC_CURVE_TO(6), CURVE_TO(3), LINE_TO(2),
                                         MOVE_TO(1), NO_OP(0), WIDE_LINE_TO(5), WIDE_MOVE_TO(4) {}

StageAlign::StageAlign(ClassTraits::Traits &arTraits) : Class(arTraits), BOTTOM("B"), BOTTOM_LEFT("BL"), BOTTOM_RIGHT("BR"), LEFT("L"),
                       RIGHT("R"), TOP("T"), TOP_LEFT("TL"), TOP_RIGHT("TR") {}

SWFVersion::SWFVersion(ClassTraits::Traits &arTraits) : Class(arTraits), FLASH1(1), FLASH2(2), FLASH3(3), FLASH4(4), FLASH5(5), FLASH6(6),
                       FLASH7(7), FLASH8(8), FLASH9(9) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Shape::Shape(InstanceTraits::Traits &arTraits) : DisplayObject(arTraits) {}

Scene::Scene(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), SceneInfo(0) {}

void FrameLabel::frameGet(long &arValue) {
    arValue = FrameNumber;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

AS3ByteArray_DIPixelProvider::AS3ByteArray_DIPixelProvider(Instances::fl_utils::ByteArray &arByteArray) : PixelArray(arByteArray) {}

unsigned long AS3ByteArray_DIPixelProvider::ReadNextPixel() {
    unsigned long ulValue;
    PixelArray.readUnsignedInt(ulValue);
    return ulValue;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Bitmap::Bitmap(InstanceTraits::Traits &arTraits) : DisplayObject(arTraits), PixelSnapping(Never), Smoothing(true) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

ActionScriptVersion::ActionScriptVersion(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

GradientType::GradientType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

GraphicsPathWinding::GraphicsPathWinding(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

InterpolationMethod::InterpolationMethod(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

CapsStyle::CapsStyle(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

JointStyle::JointStyle(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

PixelSnapping::PixelSnapping(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

SpreadMethod::SpreadMethod(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

StageDisplayState::StageDisplayState(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

BitmapDataChannel::BitmapDataChannel(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

LineScaleMode::LineScaleMode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

StageQuality::StageQuality(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

StageScaleMode::StageScaleMode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

unsigned __int64 AS3ByteArray_DIPixelProvider::GetLength() const {
    return PixelArray.GetLength();
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

InteractiveObject::InteractiveObject(InstanceTraits::Traits &arTraits) : DisplayObject(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Shader::Shader(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

GraphicsPathCommand::GraphicsPathCommand(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

StageAlign::StageAlign(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

SWFVersion::SWFVersion(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Loader::Loader(InstanceTraits::Traits &arTraits) : DisplayObjectContainer(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 {

AS3Vectoruint_DIPixelProvider::AS3Vectoruint_DIPixelProvider(Instances::fl_vec::Vector_uint &arVector_uint) : Location(0),
                                                             PixelVector(arVector_uint) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Shape::~Shape() {}

SimpleButton::SimpleButton(InstanceTraits::Traits &arTraits) : InteractiveObject(arTraits) {}

Sprite::Sprite(InstanceTraits::Traits &arTraits) : DisplayObjectContainer(arTraits) {}

void GraphicsPath::cubicCurveTo(const Value &arValue, double adValue, double adValue2, double adValue3, double adValue4, double adValue5,
                                double adValue6) {
    commands->PushBack(6);
    data->PushBack(adValue);
    data->PushBack(adValue3);
    data->PushBack(adValue2);
    data->PushBack(adValue4);
    data->PushBack(adValue5);
    data->PushBack(adValue6);
}

void Bitmap::pixelSnappingGet(ASString &arASString) {
    switch (PixelSnapping) {
    case Auto:
        arASString = "auto";
        break;
    case Always:
        arASString = "always";
        break;
    case Never:
        arASString = "never";
        break;
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

FrameLabel::FrameLabel(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void Shape::InitInstance(bool abValue) {
    if (!abValue)
        Shape::CreateStageObject();
}

void GraphicsPath::curveTo(const Value &arValue, double adValue, double adValue2, double adValue3, double adValue4) {
    commands->PushBack(3);
    data->PushBack(adValue);
    data->PushBack(adValue2);
    data->PushBack(adValue3);
    data->PushBack(adValue4);
}

DisplayObjectContainer::DisplayObjectContainer(InstanceTraits::Traits &arTraits) : InteractiveObject(arTraits) {}

void GraphicsPath::lineTo(const Value &arValue, double adValue, double adValue2) {
    commands->PushBack(2);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

void Bitmap::smoothingGet(bool &arValue) {
    arValue = Smoothing;
}

void LoaderInfo::actionScriptVersionGet(unsigned long &arValue) {
    arValue = 3;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

FrameLabel::FrameLabel(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

Graphics::Graphics(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), pDispObj(0) {}

void GraphicsPath::moveTo(const Value &arValue, double adValue, double adValue2) {
    commands->PushBack(2);
    data->PushBack(adValue);
    data->PushBack(adValue2);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

BlendMode::BlendMode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void Scene::numFramesGet(long &arValue) {
    if (SceneInfo)
        arValue = SceneInfo->NumFrames;
    else
        arValue = SpriteObj->GetDef()->GetFrameCount();
}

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

ImageResource *Bitmap::GetImageResource() const {
    if (pBitmapData)
        return pBitmapData->GetImageResource();
    return 0;
}

void Scene::Set(const MovieDataDef::SceneInfo *apSceneInfo) {
    SceneInfo = apSceneInfo;
}

void Graphics::beginFill(const Value &arValue, unsigned long aiValue, double adValue) {
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(true);
    pDrawing->BeginSolidFill(static_cast<unsigned int>(static_cast<__int64>(adValue * 255.0)) << 24 | aiValue);
}

Stage::Stage(InstanceTraits::Traits &arTraits) : DisplayObjectContainer(arTraits) {}

void Graphics::beginGradientFill(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    CreateGradientHelper(auiValue, aValueconstconst, pDrawing->CreateNewComplexFill());
    pDrawing->BeginFill();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

Scene::Scene(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void Graphics::clear(const Value &arValue) {
    pDrawing->Clear();
    pDispObj->InvalidateHitResult();
    pDispObj->SetDirtyFlag();
}

void Bitmap::InitInstance(bool abValue) {
    if (!abValue)
        Bitmap::CreateStageObject();
}

void Graphics::curveTo(const Value &arValue, double adValue, double adValue2, double adValue3, double adValue4) {
    pDrawing->CurveTo(static_cast<float>(adValue) * 20.0f, static_cast<float>(adValue2) * 20.0f, static_cast<float>(adValue3) * 20.0f,
        static_cast<float>(adValue4) * 20.0f);
    pDispObj->InvalidateHitResult();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Scene::Scene(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

InteractiveObject::~InteractiveObject() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

GraphicsPath::GraphicsPath(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void DisplayObject::alphaGet(double &arValue) {
    arValue = pDispObj->GetAlpha() / 100.0;
}

void DisplayObject::alphaSet(const Value &arValue, double adValue) {
    pDispObj->SetAlpha(adValue * 100.0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

GraphicsPath::GraphicsPath(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void Loader::ExecuteProgressEvent(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    if (pContentLoaderInfo)
        pContentLoaderInfo->ExecuteProgressEvent(aiValue, aiValue2);
}

void DisplayObject::cacheAsBitmapGet(bool &arValue) {
    arValue = pDispObj->GetFilters() != 0;
}

void DisplayObject::cacheAsBitmapSet(const Value &arValue, bool abValue) {
    pDispObj->SetCacheAsBitmap(abValue);
}

LoaderInfo *Loader::GetContentLoaderInfo() const {
    return pContentLoaderInfo;
}

void DisplayObject::heightGet(double &arValue) {
    arValue = pDispObj->GetHeight();
}

void DisplayObject::heightSet(const Value &arValue, double adValue) {
    pDispObj->SetHeight(adValue);
}

void DisplayObject::maskSet(const Value &arValue, DisplayObject *apDisplayObject) {
    if (!apDisplayObject) {
        pDispObj->SetMask(0);
    } else {
        if (!apDisplayObject->pDispObj)
            apDisplayObject->CreateStageObject();
        pDispObj->SetMask(apDisplayObject->pDispObj);
    }
}

void BitmapData::dispose(const Value &arValue) {
    pImage = 0;
    Width = 0;
    Height = 0;
}

void DisplayObject::mouseXGet(double &arValue) {
    arValue = pDispObj->GetMouseX();
}

void DisplayObject::mouseYGet(double &arValue) {
    arValue = pDispObj->GetMouseY();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

LoaderInfo::LoaderInfo(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

LoaderInfo::LoaderInfo(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void DisplayObject::rotationGet(double &arValue) {
    arValue = pDispObj->GetRotation();
}

void DisplayObject::rotationSet(const Value &arValue, double adValue) {
    pDispObj->SetRotation(adValue);
}

void DisplayObject::rotationXGet(double &arValue) {
    arValue = pDispObj->GetXRotation();
}

void DisplayObject::rotationXSet(const Value &arValue, double adValue) {
    pDispObj->SetXRotation(adValue);
}

void DisplayObject::rotationYGet(double &arValue) {
    arValue = pDispObj->GetYRotation();
}

void DisplayObject::rotationYSet(const Value &arValue, double adValue) {
    pDispObj->SetYRotation(adValue);
}

void DisplayObject::rotationZGet(double &arValue) {
    arValue = pDispObj->GetRotation();
}

void Graphics::endFill(const Value &arValue) {
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(true);
    pDrawing->EndFill();
}

void Stage::swapChildrenAt(const Value &arValue, long aiValue, long aiValue2) {
    DisplayObjectContainer::swapChildrenAt(arValue, aiValue, aiValue2);
}

void DisplayObject::rotationZSet(const Value &arValue, double adValue) {
    pDispObj->SetRotation(adValue);
}

void Graphics::lineGradientStyle(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    CreateGradientHelper(auiValue, aValueconstconst, pDrawing->CreateLineComplexFill());
}

void Stage::willTrigger(bool &arValue, const ASString &arASString) {
    fl_events::EventDispatcher::willTrigger(arValue, arASString);
}

void DisplayObject::scaleXGet(double &arValue) {
    arValue = pDispObj->GetXScale() / 100.0;
}

void DisplayObject::scaleXSet(const Value &arValue, double adValue) {
    pDispObj->SetXScale(adValue * 100.0);
}

void DisplayObject::scaleYGet(double &arValue) {
    arValue = pDispObj->GetYScale() / 100.0;
}

void DisplayObject::scaleYSet(const Value &arValue, double adValue) {
    pDispObj->SetYScale(adValue * 100.0);
}

void DisplayObject::scaleZGet(double &arValue) {
    arValue = pDispObj->GetZScale() / 100.0;
}

void DisplayObject::scaleZSet(const Value &arValue, double adValue) {
    pDispObj->SetZScale(adValue * 100.0);
}

void Graphics::lineTo(const Value &arValue, double adValue, double adValue2) {
    pDrawing->LineTo(static_cast<float>(adValue * 20.0), static_cast<float>(adValue2 * 20.0));
    pDispObj->InvalidateHitResult();
}

void Graphics::moveTo(const Value &arValue, double adValue, double adValue2) {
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

MovieClip::FrameScript::~FrameScript() {
    Clear();
}

void BitmapData::lock(const Value &arValue) {}

void DisplayObject::visibleGet(bool &arValue) {
    arValue = pDispObj->GetVisible();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display {

Stage::Stage(ClassTraits::Traits &arTraits) : Class(arTraits) {}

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

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {

Graphics::Graphics(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

Graphics::Graphics(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

void BitmapData::unlock(const Value &arValue, fl_geom::Rectangle *apRectangle) {}

BitmapData::~BitmapData() {}

void BitmapData::InitInstance(bool abValue) {
    if (!abValue)
        CreateLibraryObject(0, 0);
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

BitmapData::BitmapData(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display {

BitmapData::BitmapData(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_display
