#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.h"
#include "scaleform/kernel/sf_autoptr.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void IMEEvent::toString(ASString &arASString) {}

void TimerEvent::toString(ASString &arASString) {
    Event::toString(arASString);
}

SPtr<Event> IMEEvent::clone() {
    return SPtr<Event>(0);
}

void PressAndTapGestureEvent::tapStageXGet(double &arValue) {
    arValue = TapStageX * 0.05;
}

void Event::targetGet(SPtr<fl::Object> &arSPtr) {
    arSPtr.SetPtr(Target);
}

void PressAndTapGestureEvent::tapStageYGet(double &arValue) {
    arValue = TapStageY * 0.05;
}

void AccelerometerEvent::timestampGet(double &arValue) {
    arValue = timestamp;
}

void AccelerometerEvent::timestampSet(const Value &arValue, double adValue) {
    timestamp = adValue;
}

void GeolocationEvent::timestampGet(double &arValue) {
    arValue = timestamp;
}

void GeolocationEvent::verticalAccuracyGet(double &arValue) {
    arValue = vAccuracy;
}

void TouchEvent::touchPointIDGet(long &arValue) {
    arValue = TouchPointID;
}

void TouchEvent::touchPointIDSet(const Value &arValue, long aiValue) {
    TouchPointID = aiValue;
}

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

void EventDispatcher::CacheEventTraits() {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

EventDispatcher::EventDispatcher(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events
