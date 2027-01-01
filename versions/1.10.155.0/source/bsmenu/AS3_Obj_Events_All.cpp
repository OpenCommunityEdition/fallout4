#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_error.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_activityevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_asyncerrorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_contextmenuevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_dataevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventphase.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_fullscreenevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_gesturephase.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_httpstatusevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_ieventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_securityerrorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_stageorientation.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_syncevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_keycodes.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

AsyncErrorEvent::AsyncErrorEvent(InstanceTraits::Traits &arTraits) : ErrorEvent(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

EventPhase::EventPhase(ClassTraits::Traits &arTraits) : Class(arTraits), AT_TARGET(2), BUBBLING_PHASE(3), CAPTURING_PHASE(1) {}

GesturePhase::GesturePhase(ClassTraits::Traits &arTraits) : Class(arTraits), ALL("all"), BEGIN("begin"), END("end"), UPDATE("update") {}

StageOrientation::StageOrientation(ClassTraits::Traits &arTraits) : Class(arTraits), DEFAULT("default"), ROTATED_LEFT("rotatedLeft"),
                                   ROTATED_RIGHT("rotatedRight"), UNKNOWN("unknown"), UPSIDE_DOWN("upsideDown") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

IMEEvent::IMEEvent(InstanceTraits::Traits &arTraits) : TextEvent(arTraits) {}

ErrorEvent::ErrorEvent(InstanceTraits::Traits &arTraits) : TextEvent(arTraits) {}

AsyncErrorEvent::~AsyncErrorEvent() {}

void IMEEvent::clone(SPtr<Event> &arSPtr) {}

void ErrorEvent::errorIDGet(long &arValue) {
    arValue = errorID;
}

void TimerEvent::clone(SPtr<Event> &arSPtr) {
    Event::clone(arSPtr);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

SecurityErrorEvent::SecurityErrorEvent(ClassTraits::Traits &arTraits) : Class(arTraits), SECURITY_ERROR("securityError") {}

FullScreenEvent::FullScreenEvent(ClassTraits::Traits &arTraits) : Class(arTraits), FULL_SCREEN("fullScreen") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void IMEEvent::toString(ASString &arASString) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ActivityEvent::ActivityEvent(ClassTraits::Traits &arTraits) : Class(arTraits), ACTIVITY("activity") {}

DataEvent::DataEvent(ClassTraits::Traits &arTraits) : Class(arTraits), DATA("data"), UPLOAD_COMPLETE_DATA("uploadCompleteData") {}

SyncEvent::SyncEvent(ClassTraits::Traits &arTraits) : Class(arTraits), SYNC("sync") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

EventPhase::EventPhase(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TimerEvent::toString(ASString &arASString) {
    Event::toString(arASString);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

IEventDispatcher::IEventDispatcher(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

GesturePhase::GesturePhase(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ContextMenuEvent::ContextMenuEvent(ClassTraits::Traits &arTraits) : Class(arTraits), MENU_ITEM_SELECT("menuItemSelect"),
                                   MENU_SELECT("menuSelect") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

SPtr<Event> IMEEvent::clone() {
    return SPtr<Event>(0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

StageOrientation::StageOrientation(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

HTTPStatusEvent::HTTPStatusEvent(ClassTraits::Traits &arTraits) : Class(arTraits), HTTP_RESPONSE_STATUS("httpResponseStatus"),
                                 HTTP_STATUS("httpStatus") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void AccelerometerEvent::accelerationXGet(double &arValue) {
    arValue = accelerationX;
}

void PressAndTapGestureEvent::tapLocalXGet(double &arValue) {
    InitLocalCoords();
    arValue = TapLocalX * 0.05;
}

void AccelerometerEvent::accelerationXSet(const Value &arValue, double adValue) {
    accelerationX = adValue;
}

void PressAndTapGestureEvent::tapLocalXSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    TapLocalX = adValue * 20.0;
}

void TransformGestureEvent::offsetXGet(double &arValue) {
    InitLocalCoords();
    arValue = LocalOffsetX * 0.05;
}

void AccelerometerEvent::accelerationYGet(double &arValue) {
    arValue = accelerationY;
}

void Event::bubblesGet(bool &arValue) {
    arValue = Bubbles;
}

void GeolocationEvent::altitudeGet(double &arValue) {
    arValue = altitude;
}

void PressAndTapGestureEvent::tapLocalYGet(double &arValue) {
    InitLocalCoords();
    arValue = TapLocalY * 0.05;
}

void TransformGestureEvent::offsetXSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    LocalOffsetX = adValue * 20.0;
}

void FocusEvent::keyCodeGet(unsigned long &arValue) {
    arValue = KeyCode;
}

void KeyboardEvent::altKeyGet(bool &arValue) {
    arValue = (EvtId.KeysState.States & 4) ? true : false;
}

void Event::cancelableGet(bool &arValue) {
    arValue = Cancelable;
}

void AccelerometerEvent::accelerationYSet(const Value &arValue, double adValue) {
    accelerationY = adValue;
}

void FocusEvent::keyCodeSet(const Value &arValue, unsigned long aiValue) {
    KeyCode = aiValue;
}

void PressAndTapGestureEvent::tapLocalYSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    TapLocalY = adValue * 20.0;
}

void TransformGestureEvent::offsetYGet(double &arValue) {
    InitLocalCoords();
    arValue = LocalOffsetY * 0.05;
}

void KeyboardEvent::altKeySet(const Value &arValue, bool abValue) {
    if (abValue)
        EvtId.KeysState.States |= 4;
    else
        EvtId.KeysState.States &= ~0x4;
}

void Event::currentTargetGet(SPtr<fl::Object> &arSPtr) {
    arSPtr.SetPtr(CurrentTarget);
}

void GestureEvent::altKeyGet(bool &arValue) {
    arValue = AltKey;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

AsyncErrorEvent::AsyncErrorEvent(ClassTraits::Traits &arTraits) : Class(arTraits), ASYNC_ERROR("asyncError") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void AccelerometerEvent::accelerationZGet(double &arValue) {
    arValue = accelerationZ;
}

void GeolocationEvent::headingGet(double &arValue) {
    arValue = heading;
}

void Event::eventPhaseGet(unsigned long &arValue) {
    arValue = Phase;
}

void KeyboardEvent::charCodeGet(unsigned long &arValue) {
    arValue = EvtId.AsciiCode;
}

void PressAndTapGestureEvent::tapStageXGet(double &arValue) {
    arValue = TapStageX * 0.05;
}

void TransformGestureEvent::offsetYSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    LocalOffsetY = adValue * 20.0;
}

void GestureEvent::altKeySet(const Value &arValue, bool abValue) {
    AltKey = abValue;
}

void AccelerometerEvent::accelerationZSet(const Value &arValue, double adValue) {
    accelerationZ = adValue;
}

void MouseEvent::altKeyGet(bool &arValue) {
    arValue = AltKey;
}

void Event::targetGet(SPtr<fl::Object> &arSPtr) {
    arSPtr.SetPtr(Target);
}

void KeyboardEvent::charCodeSet(const Value &arValue, unsigned long aiValue) {
    EvtId.AsciiCode = static_cast<unsigned char>(aiValue);
}

void PressAndTapGestureEvent::tapStageYGet(double &arValue) {
    arValue = TapStageY * 0.05;
}

void TransformGestureEvent::rotationGet(double &arValue) {
    arValue = Rotation;
}

void GestureEvent::commandKeyGet(bool &arValue) {
    arValue = CommandKey;
}

void AccelerometerEvent::timestampGet(double &arValue) {
    arValue = timestamp;
}

void GeolocationEvent::horizontalAccuracyGet(double &arValue) {
    arValue = hAccuracy;
}

void MouseEvent::altKeySet(const Value &arValue, bool abValue) {
    AltKey = abValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

IMEEvent::IMEEvent(ClassTraits::Traits &arTraits) : Class(arTraits), IME_COMPOSITION("imeComposition") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void FocusEvent::shiftKeyGet(bool &arValue) {
    arValue = ShiftKey;
}

void KeyboardEvent::commandKeyGet(bool &arValue) {
    arValue = (EvtId.KeysState.States & 2) ? true : false;
}

void NetStatusEvent::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    Event::AS3Constructor(auiValue, apValue);
    if (auiValue >= 4)
        apValue[3].Convert2String(Code);
    if (auiValue >= 5)
        apValue[4].Convert2String(Level);
}

void TransformGestureEvent::rotationSet(const Value &arValue, double adValue) {
    Rotation = adValue;
}

void GestureEvent::commandKeySet(const Value &arValue, bool abValue) {
    CommandKey = abValue;
}

void AccelerometerEvent::timestampSet(const Value &arValue, double adValue) {
    timestamp = adValue;
}

void IOErrorEvent::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    Event::AS3Constructor(auiValue, apValue);
    if (auiValue >= 4)
        apValue[3].Convert2String(Text);
}

void KeyboardEvent::commandKeySet(const Value &arValue, bool abValue) {
    if (abValue)
        EvtId.KeysState.States |= 2;
    else
        EvtId.KeysState.States &= ~0x2;
}

void MouseEvent::buttonDownGet(bool &arValue) {
    arValue = (ButtonsMask & 1) != 0;
}

void FocusEvent::shiftKeySet(const Value &arValue, bool abValue) {
    ShiftKey = abValue;
}

void TransformGestureEvent::scaleXGet(double &arValue) {
    arValue = ScaleX;
}

void GestureEvent::controlKeyGet(bool &arValue) {
    arValue = ControlKey;
}

void TouchEvent::altKeyGet(bool &arValue) {
    arValue = AltKey;
}

void GeolocationEvent::latitudeGet(double &arValue) {
    arValue = latitude;
}

void KeyboardEvent::controlKeyGet(bool &arValue) {
    arValue = (EvtId.KeysState.States & 2) ? true : false;
}

void MouseEvent::buttonDownSet(const Value &arValue, bool abValue) {
    if (abValue)
        ButtonsMask |= 1;
    else
        ButtonsMask &= ~0x1;
}

void TransformGestureEvent::scaleXSet(const Value &arValue, double adValue) {
    ScaleX = adValue;
}

void GestureEvent::controlKeySet(const Value &arValue, bool abValue) {
    ControlKey = abValue;
}

void TouchEvent::altKeySet(const Value &arValue, bool abValue) {
    AltKey = abValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

TimerEvent::TimerEvent(ClassTraits::Traits &arTraits) : Class(arTraits), TIMER("timer"), TIMER_COMPLETE("timerComplete") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

const char *NetStatusEvent::GetEventName() const {
    return "NetStatusEvent";
}

void KeyboardEvent::controlKeySet(const Value &arValue, bool abValue) {
    if (abValue)
        EvtId.KeysState.States |= 2;
    else
        EvtId.KeysState.States &= ~0x2;
}

void TransformGestureEvent::scaleYGet(double &arValue) {
    arValue = ScaleY;
}

void GestureEvent::ctrlKeyGet(bool &arValue) {
    arValue = CtrlKey;
}

void TouchEvent::commandKeyGet(bool &arValue) {
    arValue = CommandKey;
}

void KeyboardEvent::ctrlKeyGet(bool &arValue) {
    arValue = (EvtId.KeysState.States & 2) ? true : false;
}

void GeolocationEvent::longitudeGet(double &arValue) {
    arValue = longitude;
}

void MouseEvent::commandKeyGet(bool &arValue) {
    arValue = CtrlKey;
}

void TransformGestureEvent::scaleYSet(const Value &arValue, double adValue) {
    ScaleY = adValue;
}

void GestureEvent::ctrlKeySet(const Value &arValue, bool abValue) {
    CtrlKey = abValue;
}

void TouchEvent::commandKeySet(const Value &arValue, bool abValue) {
    CommandKey = abValue;
}

void KeyboardEvent::ctrlKeySet(const Value &arValue, bool abValue) {
    if (abValue)
        EvtId.KeysState.States |= 2;
    else
        EvtId.KeysState.States &= ~0x2;
}

void MouseEvent::commandKeySet(const Value &arValue, bool abValue) {
    CtrlKey = abValue;
}

void GestureEvent::localXGet(double &arValue) {
    InitLocalCoords();
    arValue = LocalX * 0.05;
}

void TouchEvent::controlKeyGet(bool &arValue) {
    arValue = ControlKey;
}

void KeyboardEvent::keyCodeGet(unsigned long &arValue) {
    arValue = EvtId.KeyCode;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ErrorEvent::ErrorEvent(ClassTraits::Traits &arTraits) : Class(arTraits), ERROR("error") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void GeolocationEvent::speedGet(double &arValue) {
    arValue = speed;
}

void MouseEvent::controlKeyGet(bool &arValue) {
    arValue = CtrlKey;
}

void KeyboardEvent::keyCodeSet(const Value &arValue, unsigned long aiValue) {
    EvtId.KeyCode = aiValue;
}

void TouchEvent::controlKeySet(const Value &arValue, bool abValue) {
    ControlKey = abValue;
}

void GestureEvent::localXSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    LocalX = adValue * 20.0;
}

void MouseEvent::controlKeySet(const Value &arValue, bool abValue) {
    CtrlKey = abValue;
}

void TouchEvent::ctrlKeyGet(bool &arValue) {
    arValue = CtrlKey;
}

void GestureEvent::localYGet(double &arValue) {
    InitLocalCoords();
    arValue = LocalY * 0.05;
}

void GeolocationEvent::timestampGet(double &arValue) {
    arValue = timestamp;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

IOErrorEvent::IOErrorEvent(ClassTraits::Traits &arTraits) : Class(arTraits), IO_ERROR("ioError") {}

TextEvent::TextEvent(ClassTraits::Traits &arTraits) : Class(arTraits), LINK("link"), TEXT_INPUT("textInput") {}

AppLifecycleEvent::AppLifecycleEvent(ClassTraits::Traits &arTraits) : Class(arTraits), ONPAUSE("onPause"), ONRESUME("onResume") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void MouseEvent::ctrlKeyGet(bool &arValue) {
    arValue = CtrlKey;
}

void TouchEvent::ctrlKeySet(const Value &arValue, bool abValue) {
    CtrlKey = abValue;
}

void GestureEvent::localYSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    LocalY = adValue * 20.0;
}

void MouseEvent::ctrlKeySet(const Value &arValue, bool abValue) {
    CtrlKey = abValue;
}

void KeyboardEvent::keyLocationSet(const Value &arValue, unsigned long aiValue) {
    KeyLocation = aiValue;
}

void TouchEvent::isPrimaryTouchPointGet(bool &arValue) {
    arValue = PrimaryPoint;
}

void GeolocationEvent::verticalAccuracyGet(double &arValue) {
    arValue = vAccuracy;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ProgressEvent::ProgressEvent(ClassTraits::Traits &arTraits) : Class(arTraits), PROGRESS("progress"), SOCKET_DATA("socketData") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void Event::isDefaultPrevented(bool &arValue) {
    arValue = DefaultPrevented;
}

void MouseEvent::deltaGet(long &arValue) {
    arValue = Delta;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

NetStatusEvent::NetStatusEvent(ClassTraits::Traits &arTraits) : Class(arTraits), NET_STATUS("netStatus") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void KeyboardEvent::shiftKeyGet(bool &arValue) {
    arValue = (EvtId.KeysState.States & 1) != 0;
}

void TouchEvent::isPrimaryTouchPointSet(const Value &arValue, bool abValue) {
    PrimaryPoint = abValue;
}

void Event::preventDefault(const Value &arValue) {
    if (Cancelable)
        DefaultPrevented = true;
}

void KeyboardEvent::shiftKeySet(const Value &arValue, bool abValue) {
    if (abValue)
        EvtId.KeysState.States |= 1;
    else
        EvtId.KeysState.States &= ~0x1;
}

void MouseEvent::deltaSet(const Value &arValue, long aiValue) {
    Delta = aiValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

StageOrientationEvent::StageOrientationEvent(ClassTraits::Traits &arTraits) : Class(arTraits), ORIENTATION_CHANGE("orientationChange"),
                                             ORIENTATION_CHANGING("orientationChanging") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::isRelatedObjectInaccessibleGet(bool &arValue) {
    arValue = false;
}

void MouseEvent::localXGet(double &arValue) {
    arValue = LocalX * 0.05;
}

void Event::stopImmediatePropagation(const Value &arValue) {
    ImmPropagationStopped = true;
}

void TouchEvent::isRelatedObjectInaccessibleSet(const Value &arValue, bool abValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

StatusEvent::StatusEvent(ClassTraits::Traits &arTraits) : Class(arTraits), STATUS("status") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void MouseEvent::localXSet(const Value &arValue, double adValue) {
    LocalX = adValue * 20.0;
}

Object *PressAndTapGestureEvent::GetEventClass() const {
    return 0;
}

void Event::stopPropagation(const Value &arValue) {
    PropagationStopped = true;
}

void TouchEvent::localXGet(double &arValue) {
    InitLocalCoords();
    arValue = LocalX * 0.05;
}

void MouseEvent::localYGet(double &arValue) {
    arValue = LocalY * 0.05;
}

void GestureEvent::shiftKeyGet(bool &arValue) {
    arValue = ShiftKey;
}

void TouchEvent::localXSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    LocalX = adValue * 20.0;
}

void MouseEvent::localYSet(const Value &arValue, double adValue) {
    LocalY = adValue * 20.0;
}

void GestureEvent::shiftKeySet(const Value &arValue, bool abValue) {
    ShiftKey = abValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

AccelerometerEvent::AccelerometerEvent(ClassTraits::Traits &arTraits) : Class(arTraits), UPDATE("update") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::localYGet(double &arValue) {
    InitLocalCoords();
    arValue = LocalY * 0.05;
}

void GestureEvent::stageXGet(double &arValue) {
    arValue = StageX * 0.05;
}

void TouchEvent::localYSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    LocalY = adValue * 20.0;
}

Event::~Event() {}

void GestureEvent::stageYGet(double &arValue) {
    arValue = StageY * 0.05;
}

void TouchEvent::pressureGet(double &arValue) {
    arValue = Pressure;
}

void MouseEvent::shiftKeyGet(bool &arValue) {
    arValue = ShiftKey;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

AccelerometerEvent::AccelerometerEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::pressureSet(const Value &arValue, double adValue) {
    Pressure = adValue;
}

void MouseEvent::shiftKeySet(const Value &arValue, bool abValue) {
    ShiftKey = abValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

FocusEvent::FocusEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::shiftKeyGet(bool &arValue) {
    arValue = ShiftKey;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

FocusEvent::FocusEvent(ClassTraits::Traits &arTraits) : Class(arTraits), FOCUS_IN("focusIn"), FOCUS_OUT("focusOut"),
                       KEY_FOCUS_CHANGE("keyFocusChange"), MOUSE_FOCUS_CHANGE("mouseFocusChange") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

Object *TransformGestureEvent::GetEventClass() const {
    return 0;
}

void TouchEvent::shiftKeySet(const Value &arValue, bool abValue) {
    ShiftKey = abValue;
}

void TouchEvent::sizeXGet(double &arValue) {
    InitLocalCoords();
    arValue = SizeX * 0.05;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

PressAndTapGestureEvent::PressAndTapGestureEvent(VM &arVM, const ClassInfo &arClassInfo) : GestureEvent(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::sizeXSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    SizeX = adValue * 20.0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

FocusEvent::FocusEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

GeolocationEvent::GeolocationEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::sizeYGet(double &arValue) {
    InitLocalCoords();
    arValue = SizeY * 0.05;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

PressAndTapGestureEvent::PressAndTapGestureEvent(ClassTraits::Traits &arTraits) : Class(arTraits),
                                                 GESTURE_PRESS_AND_TAP("gesturePressAndTap") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::sizeYSet(const Value &arValue, double adValue) {
    InitLocalCoords();
    SizeY = adValue * 20.0;
}

void TouchEvent::stageXGet(double &arValue) {
    arValue = StageX * 0.05;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

GeolocationEvent::GeolocationEvent(ClassTraits::Traits &arTraits) : Class(arTraits), UPDATE("update") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::stageYGet(double &arValue) {
    arValue = StageY * 0.05;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

KeyboardEvent::KeyboardEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

PressAndTapGestureEvent::PressAndTapGestureEvent(VM &arVM, const ClassInfo &arClassInfo) : GestureEvent(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void TouchEvent::touchPointIDGet(long &arValue) {
    arValue = TouchPointID;
}

void TouchEvent::touchPointIDSet(const Value &arValue, long aiValue) {
    TouchPointID = aiValue;
}

Object *GestureEvent::GetEventClass() const {
    return 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

GeolocationEvent::GeolocationEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

KeyboardEvent::KeyboardEvent(ClassTraits::Traits &arTraits) : Class(arTraits), KEY_DOWN("keyDown"), KEY_UP("keyUp") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

TransformGestureEvent::TransformGestureEvent(VM &arVM, const ClassInfo &arClassInfo) : GestureEvent(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

KeyboardEvent::KeyboardEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

EventDispatcher::~EventDispatcher() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

TransformGestureEvent::TransformGestureEvent(ClassTraits::Traits &arTraits) : Class(arTraits), GESTURE_PAN("gesturePan"),
                                             GESTURE_ROTATE("gestureRotate"), GESTURE_SWIPE("gestureSwipe"), GESTURE_ZOOM("gestureZoom") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

Event::Event(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

TransformGestureEvent::TransformGestureEvent(VM &arVM, const ClassInfo &arClassInfo) : GestureEvent(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void EventDispatcher::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                                      void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {
    Object::ForEachChild_GC(apRefCountCollector, apValue);
    if (pImpl.GetPtr()) {
        pImpl.GetPtr()->CaptureListeners.ForEachChild_GC(apRefCountCollector, apValue, VMRef, *this, true);
        pImpl.GetPtr()->Listeners.ForEachChild_GC(apRefCountCollector, apValue, VMRef, *this, false);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

GestureEvent::GestureEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

GestureEvent::GestureEvent(ClassTraits::Traits &arTraits) : Class(arTraits), GESTURE_TWO_FINGER_TAP("gestureTwoFingerTap") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

GestureEvent::GestureEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

Object *TouchEvent::GetEventClass() const {
    return 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

Event::Event(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

MouseEvent::MouseEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

MouseEvent::MouseEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

TouchEvent::TouchEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

TouchEvent::TouchEvent(ClassTraits::Traits &arTraits) : Class(arTraits), TOUCH_BEGIN("touchBegin"), TOUCH_END("touchEnd"),
                       TOUCH_MOVE("touchMove"), TOUCH_OUT("touchOut"), TOUCH_OVER("touchOver"), TOUCH_ROLL_OUT("touchRollOut"),
                       TOUCH_ROLL_OVER("touchRollOver"), TOUCH_TAP("touchTap") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

TouchEvent::TouchEvent(VM &arVM, const ClassInfo &arClassInfo) : Event(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void EventDispatcher::RemoveListenersForMovieDef(MovieDefImpl *apMovieDefImpl) {
    if (pImpl.GetPtr()) {
        RemoveListenersForMovieDef(apMovieDefImpl, *reinterpret_cast<EventDispatcher::ListenersHash *>(pImpl.GetPtr()));
        RemoveListenersForMovieDef(apMovieDefImpl, pImpl.GetPtr()->Listeners);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

EventDispatcher::EventDispatcher(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

EventDispatcher::EventDispatcher(ClassTraits::Traits &arTraits) : Class(arTraits) {}

void EventDispatcher::CacheEventTraits() {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

EventDispatcher::EventDispatcher(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events
