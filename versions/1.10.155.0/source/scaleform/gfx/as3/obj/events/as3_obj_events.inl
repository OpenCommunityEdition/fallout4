#pragma once
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_error.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_asyncerrorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.h"

// What the combined source of the package fl_events has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_events::AccelerometerEvent::AccelerometerEvent(InstanceTraits::Traits &t) : Event(t) { }

inline Instances::fl_events::AsyncErrorEvent::AsyncErrorEvent(InstanceTraits::Traits &t) : ErrorEvent(t) { }

inline Instances::fl_events::ErrorEvent::ErrorEvent(InstanceTraits::Traits &t) : TextEvent(t) { }

inline Instances::fl_events::Event::Event(InstanceTraits::Traits &t) :
    Object(t), Type(GetVM().GetStringManager().CreateEmptyString()), Phase(2), Bubbles(false), Cancelable(false),
    DefaultPrevented(false), PropagationStopped(false), ImmPropagationStopped(false), WasDispatched(false) {
}

inline Instances::fl_events::EventDispatcher::EventDispatcher(InstanceTraits::Traits &t) : Object(t), VMRef(t.GetVM()) { }

inline Instances::fl_events::GeolocationEvent::GeolocationEvent(InstanceTraits::Traits &t) : Event(t) { }

inline Instances::fl_events::IMEEvent::IMEEvent(InstanceTraits::Traits &t) : TextEvent(t) { }

inline Instances::fl_events::IOErrorEvent::IOErrorEvent(InstanceTraits::Traits &t) :
    ErrorEvent(t), Text(GetVM().GetStringManager().GetBuiltin(AS3Builtin_empty_)) {
}

inline Instances::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent(InstanceTraits::Traits &t) : GestureEvent(t) {
    TapLocalX = TapLocalY = 0;
    TapStageX = TapStageY = 0;
    LocalInitialized = TapStageSet = false;
}

inline Instances::fl_events::TimerEvent::TimerEvent(InstanceTraits::Traits &t) : Event(t) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
