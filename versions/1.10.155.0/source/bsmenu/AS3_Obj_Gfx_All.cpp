#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepad.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.h"
#include "scaleform/gfx/gfx_displayobject.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

DisplayObjectEx::DisplayObjectEx(ClassTraits::Traits &arTraits) : Class(arTraits) {}

FocusManager::FocusManager(ClassTraits::Traits &arTraits) : Class(arTraits) {}

InteractiveObjectEx::InteractiveObjectEx(ClassTraits::Traits &arTraits) : Class(arTraits) {}

IMEEx::IMEEx(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

FocusEventEx::FocusEventEx(InstanceTraits::Traits &arTraits) : fl_events::FocusEvent(arTraits), controllerIdx(0) {}

KeyboardEventEx::KeyboardEventEx(InstanceTraits::Traits &arTraits) : fl_events::KeyboardEvent(arTraits), controllerIdx(0) {}

TextEventEx::TextEventEx(InstanceTraits::Traits &arTraits) : fl_events::TextEvent(arTraits), controllerIdx(0), buttonIdx(0) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void DisplayObjectEx::disableBatching(const Value &arValue, Instances::fl_display::DisplayObject *apDisplayObject, bool abValue) {
    if (apDisplayObject)
        apDisplayObject->pDispObj->DisableBatching(abValue);
}

Extensions::Extensions(ClassTraits::Traits &arTraits) : Class(arTraits), EDGEAA_INHERIT(0), EDGEAA_ON(1), EDGEAA_OFF(2),
                       EDGEAA_DISABLE(3) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

MouseEventEx::MouseEventEx(InstanceTraits::Traits &arTraits) : fl_events::MouseEvent(arTraits), mouseIdx(0), buttonIdx(0), nestingIdx(0) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

SystemEx::SystemEx(ClassTraits::Traits &arTraits) : Class(arTraits), REPORT_SHORT_FILENAMES(1), REPORT_NO_CIRCULAR_REFERENCES(2),
                   REPORT_SUPPRESS_OVERALL_STATS(4), REPORT_ONLY_ANON_OBJ_ADDRESSES(8) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

IMECandidateListStyle::IMECandidateListStyle(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), textColor(-1),
                                             selectedTextColor(-1), fontSize(-1), backgroundColor(-1), selectedBackgroundColor(-1),
                                             indexBackgroundColor(-1), selectedIndexBackgroundColor(-1), readingWindowTextColor(-1),
                                             readingWindowBackgroundColor(-1), readingWindowFontSize(-1) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

TextFieldEx::TextFieldEx(ClassTraits::Traits &arTraits) : Class(arTraits), VALIGN_NONE("none"), VALIGN_TOP("top"), VALIGN_CENTER("center"),
                         VALIGN_BOTTOM("bottom"), TEXTAUTOSZ_NONE("none"), TEXTAUTOSZ_SHRINK("shrink"), TEXTAUTOSZ_FIT("fit"),
                         VAUTOSIZE_NONE("none"), VAUTOSIZE_TOP("top"), VAUTOSIZE_CENTER("center"), VAUTOSIZE_BOTTOM("bottom") {}

void DisplayObjectEx::isBatchingDisabled(bool &arValue, Instances::fl_display::DisplayObject *apDisplayObject) {
    if (apDisplayObject)
        arValue = apDisplayObject->pDispObj->IsBatchingDisabled();
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

IMEEventEx::IMEEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

GamePadAnalogEvent::GamePadAnalogEvent(InstanceTraits::Traits &arTraits) : fl_events::Event(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

MouseCursorEvent::MouseCursorEvent(VM &arVM, const ClassInfo &arClassInfo) : fl_events::Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::codeGet(unsigned long &arValue) {
    arValue = Code;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void GamePad::supportsAnalogEvents(bool &arValue) {
    arValue = true;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

KeyboardEventEx::KeyboardEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::KeyboardEvent(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::codeSet(const Value &arValue, unsigned long aiValue) {
    Code = aiValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

FocusEventEx::FocusEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::FocusEvent(arVM, arClassInfo) {}

TextEventEx::TextEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::TextEvent(arVM, arClassInfo) {}

IMECandidateListStyle::IMECandidateListStyle(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void InteractiveObjectEx::getTopmostLevel(bool &arValue, Instances::fl_display::InteractiveObject *apInteractiveObject) {
    if (apInteractiveObject && apInteractiveObject->pDispObj && apInteractiveObject->pDispObj->IsInteractiveObject())
        arValue = apInteractiveObject->pDispObj->IsTopmostLevelFlagSet();
    else
        arValue = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::controllerIdxGet(unsigned long &arValue) {
    arValue = ControllerIdx;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

MouseCursorEvent::MouseCursorEvent(ClassTraits::Traits &arTraits) : Class(arTraits), CURSOR_CHANGE("mouseCursorChange") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

MouseEventEx::MouseEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::MouseEvent(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

IMEEventEx::IMEEventEx(ClassTraits::Traits &arTraits) : Class(arTraits), SET_CURRENT_INPUT_LANGUAGE("SetCurrentInputLanguage"),
                       SET_SUPPORTED_LANGUAGES("SetSupportedLanguages"), SET_SUPPORTED_IMENAMES("SetSupportedIMENames"),
                       SET_IMENAME("SetIMEName"), SET_CURRENT_LANGUAGE("SetCurrentLanguage"), REMOVE_STATUS_WINDOW("RemoveStatusWindow"),
                       DISPLAY_STATUS_WINDOW("DisplayStatusWindow"), SET_CONVERSION_STATUS("SetConversionStatus") {}

void DisplayObjectEx::setRendererFloat(const Value &arValue, Instances::fl_display::DisplayObject *apDisplayObject, double adValue) {
    if (apDisplayObject)
        apDisplayObject->pDispObj->SetRendererFloat(static_cast<float>(adValue));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::controllerIdxSet(const Value &arValue, unsigned long aiValue) {
    ControllerIdx = aiValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

KeyboardEventEx::KeyboardEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::KeyboardEvent(arVM, arClassInfo) {}

FocusEventEx::FocusEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::FocusEvent(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

TextEventEx::TextEventEx(ClassTraits::Traits &arTraits) : Class(arTraits), LINK_MOUSE_OVER("linkMouseOver"),
                         LINK_MOUSE_OUT("linkMouseOut") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

IMECandidateListStyle::IMECandidateListStyle(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void DisplayObjectEx::getRendererFloat(double &arValue, Instances::fl_display::DisplayObject *apDisplayObject) {
    if (apDisplayObject)
        arValue = static_cast<double>(apDisplayObject->pDispObj->GetRendererFloat());
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::xvalueGet(double &arValue) {
    arValue = XValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

MouseCursorEvent::MouseCursorEvent(VM &arVM, const ClassInfo &arClassInfo) : fl_events::Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

MouseEventEx::MouseEventEx(ClassTraits::Traits &arTraits) : Class(arTraits), LEFT_BUTTON(0), RIGHT_BUTTON(1), MIDDLE_BUTTON(2) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::xvalueSet(const Value &arValue, double adValue) {
    XValue = adValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

IMEEventEx::IMEEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::yvalueGet(double &arValue) {
    arValue = YValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

TextEventEx::TextEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::TextEvent(arVM, arClassInfo) {}

InteractiveObjectEx::InteractiveObjectEx(VM &arVM, const ClassInfo &arClassInfo) : DisplayObjectEx(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

void GamePadAnalogEvent::yvalueSet(const Value &arValue, double adValue) {
    YValue = adValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

MouseEventEx::MouseEventEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::MouseEvent(arVM, arClassInfo) {}

GamePad::GamePad(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

DisplayObjectEx::DisplayObjectEx(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

SystemEx::SystemEx(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void Extensions::isScaleformGet(bool &arValue) {
    arValue = true;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

GamePadAnalogEvent::GamePadAnalogEvent(VM &arVM, const ClassInfo &arClassInfo) : fl_events::Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

GamePadAnalogEvent::GamePadAnalogEvent(ClassTraits::Traits &arTraits) : Class(arTraits), CHANGE("gamePadAnalogChange") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

IMEEx::IMEEx(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

GamePadAnalogEvent::GamePadAnalogEvent(VM &arVM, const ClassInfo &arClassInfo) : fl_events::Event(arVM, arClassInfo) {}

Extensions::Extensions(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

FocusManager::FocusManager(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

TextFieldEx::TextFieldEx(VM &arVM, const ClassInfo &arClassInfo) : InteractiveObjectEx(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx
