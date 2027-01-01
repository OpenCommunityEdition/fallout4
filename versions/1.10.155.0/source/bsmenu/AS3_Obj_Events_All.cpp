#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

SPtr<Event> IMEEvent::clone() {
    return SPtr<Event>(0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

void EventDispatcher::CacheEventTraits() {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events
