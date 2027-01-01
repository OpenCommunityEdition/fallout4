#include <stddef.h>
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_error.h"
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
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
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_accelerationXGet, double>
    TFunc_Instances_AccelerometerEvent_accelerationXGet;
typedef ThunkFunc1<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_accelerationXSet,
                    const Value, double> TFunc_Instances_AccelerometerEvent_accelerationXSet;
typedef ThunkFunc0<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_accelerationYGet, double>
    TFunc_Instances_AccelerometerEvent_accelerationYGet;
typedef ThunkFunc1<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_accelerationYSet,
                    const Value, double> TFunc_Instances_AccelerometerEvent_accelerationYSet;
typedef ThunkFunc0<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_accelerationZGet, double>
    TFunc_Instances_AccelerometerEvent_accelerationZGet;
typedef ThunkFunc1<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_accelerationZSet,
                    const Value, double> TFunc_Instances_AccelerometerEvent_accelerationZSet;
typedef ThunkFunc0<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_timestampGet, double>
    TFunc_Instances_AccelerometerEvent_timestampGet;
typedef ThunkFunc1<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_timestampSet, const Value,
                    double> TFunc_Instances_AccelerometerEvent_timestampSet;
typedef ThunkFunc0<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_AccelerometerEvent_clone;
typedef ThunkFunc0<Instances::fl_events::AccelerometerEvent, Instances::fl_events::AccelerometerEvent::mid_toString, ASString>
    TFunc_Instances_AccelerometerEvent_toString;

template <> const TFunc_Instances_AccelerometerEvent_accelerationXGet::TMethod TFunc_Instances_AccelerometerEvent_accelerationXGet::Method
    = &Instances::fl_events::AccelerometerEvent::accelerationXGet;
template <> const TFunc_Instances_AccelerometerEvent_accelerationXSet::TMethod TFunc_Instances_AccelerometerEvent_accelerationXSet::Method
    = &Instances::fl_events::AccelerometerEvent::accelerationXSet;
template <> const TFunc_Instances_AccelerometerEvent_accelerationYGet::TMethod TFunc_Instances_AccelerometerEvent_accelerationYGet::Method
    = &Instances::fl_events::AccelerometerEvent::accelerationYGet;
template <> const TFunc_Instances_AccelerometerEvent_accelerationYSet::TMethod TFunc_Instances_AccelerometerEvent_accelerationYSet::Method
    = &Instances::fl_events::AccelerometerEvent::accelerationYSet;
template <> const TFunc_Instances_AccelerometerEvent_accelerationZGet::TMethod TFunc_Instances_AccelerometerEvent_accelerationZGet::Method
    = &Instances::fl_events::AccelerometerEvent::accelerationZGet;
template <> const TFunc_Instances_AccelerometerEvent_accelerationZSet::TMethod TFunc_Instances_AccelerometerEvent_accelerationZSet::Method
    = &Instances::fl_events::AccelerometerEvent::accelerationZSet;
template <> const TFunc_Instances_AccelerometerEvent_timestampGet::TMethod TFunc_Instances_AccelerometerEvent_timestampGet::Method
    = &Instances::fl_events::AccelerometerEvent::timestampGet;
template <> const TFunc_Instances_AccelerometerEvent_timestampSet::TMethod TFunc_Instances_AccelerometerEvent_timestampSet::Method
    = &Instances::fl_events::AccelerometerEvent::timestampSet;
template <> const TFunc_Instances_AccelerometerEvent_clone::TMethod TFunc_Instances_AccelerometerEvent_clone::Method
    = &Instances::fl_events::AccelerometerEvent::clone;
template <> const TFunc_Instances_AccelerometerEvent_toString::TMethod TFunc_Instances_AccelerometerEvent_toString::Method
    = &Instances::fl_events::AccelerometerEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

AccelerometerEvent::AccelerometerEvent(InstanceTraits::Traits &t) : Event(t) {}

void AccelerometerEvent::accelerationXGet(double &result) {
    result = accelerationX;
}

void AccelerometerEvent::accelerationXSet(const Value &result, double value) {
    accelerationX = value;
}

void AccelerometerEvent::accelerationYGet(double &result) {
    result = accelerationY;
}

void AccelerometerEvent::accelerationYSet(const Value &result, double value) {
    accelerationY = value;
}

void AccelerometerEvent::accelerationZGet(double &result) {
    result = accelerationZ;
}

void AccelerometerEvent::accelerationZSet(const Value &result, double value) {
    accelerationZ = value;
}

void AccelerometerEvent::timestampGet(double &result) {
    result = timestamp;
}

void AccelerometerEvent::timestampSet(const Value &result, double value) {
    timestamp = value;
}

void AccelerometerEvent::clone(SPtr<Event> &result) {
    SPtr<Event> event = Event::Clone();
    AccelerometerEvent *copy = static_cast<AccelerometerEvent *>(event.GetPtr());
    copy->timestamp = timestamp;
    copy->accelerationX = accelerationX;
    copy->accelerationY = accelerationY;
    copy->accelerationZ = accelerationZ;
    result = event.GetPtr();
}

void AccelerometerEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[8] = {
        Value(vm.GetStringManager().CreateConstString("AccelerometerEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("timestamp")),
        Value(vm.GetStringManager().CreateConstString("accelerationX")),
        Value(vm.GetStringManager().CreateConstString("accelerationY")),
        Value(vm.GetStringManager().CreateConstString("accelerationZ")),
    };
    formatToString(value, 8, params);
    value.Convert2String(result);
}

SPtr<Event> AccelerometerEvent::clone() {
    SPtr<Event> result;
    clone(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *AccelerometerEvent::tit[14] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo AccelerometerEvent::ti[10] = {
    {TFunc_Instances_AccelerometerEvent_accelerationXGet::Func, &AccelerometerEvent::tit[0], "accelerationX", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_accelerationXSet::Func, &AccelerometerEvent::tit[1], "accelerationX", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_accelerationYGet::Func, &AccelerometerEvent::tit[3], "accelerationY", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_accelerationYSet::Func, &AccelerometerEvent::tit[4], "accelerationY", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_accelerationZGet::Func, &AccelerometerEvent::tit[6], "accelerationZ", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_accelerationZSet::Func, &AccelerometerEvent::tit[7], "accelerationZ", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_timestampGet::Func, &AccelerometerEvent::tit[9], "timestamp", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_timestampSet::Func, &AccelerometerEvent::tit[10], "timestamp", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_AccelerometerEvent_clone::Func, &AccelerometerEvent::tit[12], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_AccelerometerEvent_toString::Func, &AccelerometerEvent::tit[13], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

AccelerometerEvent::AccelerometerEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void AccelerometerEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<AccelerometerEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

AccelerometerEvent::AccelerometerEvent(ClassTraits::Traits &t) :
    Class(t), UPDATE("update") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo AccelerometerEvent::mi[1] = {
    {"UPDATE", NULL, offsetof(Classes::fl_events::AccelerometerEvent, UPDATE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

AccelerometerEvent::AccelerometerEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> AccelerometerEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) AccelerometerEvent(vm, AS3::fl_events::AccelerometerEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::AccelerometerEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo AccelerometerEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::AccelerometerEvent::InstanceType),
    0, 1, 10, 0,
    "AccelerometerEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo AccelerometerEventCI = {
    &AccelerometerEventTI,
    ClassTraits::fl_events::AccelerometerEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::AccelerometerEvent::mi,
    InstanceTraits::fl_events::AccelerometerEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ActivityEvent::ActivityEvent(ClassTraits::Traits &t) :
    Class(t), ACTIVITY("activity") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo ActivityEvent::mi[1] = {
    {"ACTIVITY", NULL, offsetof(Classes::fl_events::ActivityEvent, ACTIVITY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

ActivityEvent::ActivityEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> ActivityEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ActivityEvent(vm, AS3::fl_events::ActivityEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::ActivityEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *ActivityEvent_tit[5] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo ActivityEvent_ti[4] = {
    {&ThunkInfo::EmptyFunc, &ActivityEvent_tit[0], "activating", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ActivityEvent_tit[1], "activating", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ActivityEvent_tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ActivityEvent_tit[4], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo ActivityEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::ActivityEvent::InstanceType),
    0, 1, 4, 0,
    "ActivityEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo ActivityEventCI = {
    &ActivityEventTI,
    ClassTraits::fl_events::ActivityEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::ActivityEvent::mi,
    InstanceTraits::fl_events::ActivityEvent_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

AsyncErrorEvent::AsyncErrorEvent(InstanceTraits::Traits &t) : ErrorEvent(t) {}

AsyncErrorEvent::~AsyncErrorEvent() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *AsyncErrorEvent::tit[2] = {
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo AsyncErrorEvent::ti[2] = {
    {&ThunkInfo::EmptyFunc, &AsyncErrorEvent::tit[0], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AsyncErrorEvent::tit[1], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo AsyncErrorEvent::mi[1] = {
    {"error", NULL, offsetof(Instances::fl_events::AsyncErrorEvent, error), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
};

AsyncErrorEvent::AsyncErrorEvent(VM &vm, const ClassInfo &ci) : fl_events::ErrorEvent(vm, ci) {}

void AsyncErrorEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<AsyncErrorEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

AsyncErrorEvent::AsyncErrorEvent(ClassTraits::Traits &t) :
    Class(t), ASYNC_ERROR("asyncError") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo AsyncErrorEvent::mi[1] = {
    {"ASYNC_ERROR", NULL, offsetof(Classes::fl_events::AsyncErrorEvent, ASYNC_ERROR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

AsyncErrorEvent::AsyncErrorEvent(VM &vm, const ClassInfo &ci) : fl_events::ErrorEvent(vm, ci) {}

Pickable<Traits> AsyncErrorEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) AsyncErrorEvent(vm, AS3::fl_events::AsyncErrorEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::AsyncErrorEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo AsyncErrorEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::AsyncErrorEvent::InstanceType),
    0, 1, 2, 1,
    "AsyncErrorEvent", "flash.events", &AS3::fl_events::ErrorEventTI,
    TypeInfo::None
};

const ClassInfo AsyncErrorEventCI = {
    &AsyncErrorEventTI,
    ClassTraits::fl_events::AsyncErrorEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::AsyncErrorEvent::mi,
    InstanceTraits::fl_events::AsyncErrorEvent::ti,
    InstanceTraits::fl_events::AsyncErrorEvent::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ContextMenuEvent::ContextMenuEvent(ClassTraits::Traits &t) :
    Class(t), MENU_ITEM_SELECT("menuItemSelect"), MENU_SELECT("menuSelect") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo ContextMenuEvent::mi[2] = {
    {"MENU_ITEM_SELECT", NULL, offsetof(Classes::fl_events::ContextMenuEvent, MENU_ITEM_SELECT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MENU_SELECT", NULL, offsetof(Classes::fl_events::ContextMenuEvent, MENU_SELECT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

ContextMenuEvent::ContextMenuEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> ContextMenuEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ContextMenuEvent(vm, AS3::fl_events::ContextMenuEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::ContextMenuEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *ContextMenuEvent_tit[8] = {
    &AS3::fl_display::InteractiveObjectTI,
    NULL, &AS3::fl_display::InteractiveObjectTI,
    &AS3::fl_display::InteractiveObjectTI,
    NULL, &AS3::fl_display::InteractiveObjectTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo ContextMenuEvent_ti[6] = {
    {&ThunkInfo::EmptyFunc, &ContextMenuEvent_tit[0], "contextMenuOwner", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuEvent_tit[1], "contextMenuOwner", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuEvent_tit[3], "mouseTarget", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuEvent_tit[4], "mouseTarget", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuEvent_tit[6], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuEvent_tit[7], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo ContextMenuEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::ContextMenuEvent::InstanceType),
    0, 2, 6, 0,
    "ContextMenuEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo ContextMenuEventCI = {
    &ContextMenuEventTI,
    ClassTraits::fl_events::ContextMenuEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::ContextMenuEvent::mi,
    InstanceTraits::fl_events::ContextMenuEvent_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

DataEvent::DataEvent(ClassTraits::Traits &t) :
    Class(t), DATA("data"), UPLOAD_COMPLETE_DATA("uploadCompleteData") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo DataEvent::mi[2] = {
    {"DATA", NULL, offsetof(Classes::fl_events::DataEvent, DATA), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"UPLOAD_COMPLETE_DATA", NULL, offsetof(Classes::fl_events::DataEvent, UPLOAD_COMPLETE_DATA), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

DataEvent::DataEvent(VM &vm, const ClassInfo &ci) : fl_events::TextEvent(vm, ci) {}

Pickable<Traits> DataEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DataEvent(vm, AS3::fl_events::DataEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::DataEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *DataEvent_tit[5] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo DataEvent_ti[4] = {
    {&ThunkInfo::EmptyFunc, &DataEvent_tit[0], "data", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &DataEvent_tit[1], "data", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &DataEvent_tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &DataEvent_tit[4], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo DataEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::DataEvent::InstanceType),
    0, 2, 4, 0,
    "DataEvent", "flash.events", &AS3::fl_events::TextEventTI,
    TypeInfo::None
};

const ClassInfo DataEventCI = {
    &DataEventTI,
    ClassTraits::fl_events::DataEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::DataEvent::mi,
    InstanceTraits::fl_events::DataEvent_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::ErrorEvent, Instances::fl_events::ErrorEvent::mid_errorIDGet, long>
    TFunc_Instances_ErrorEvent_errorIDGet;
typedef ThunkFunc0<Instances::fl_events::ErrorEvent, Instances::fl_events::ErrorEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_ErrorEvent_clone;
typedef ThunkFunc0<Instances::fl_events::ErrorEvent, Instances::fl_events::ErrorEvent::mid_toString, ASString>
    TFunc_Instances_ErrorEvent_toString;

template <> const TFunc_Instances_ErrorEvent_errorIDGet::TMethod TFunc_Instances_ErrorEvent_errorIDGet::Method
    = &Instances::fl_events::ErrorEvent::errorIDGet;
template <> const TFunc_Instances_ErrorEvent_clone::TMethod TFunc_Instances_ErrorEvent_clone::Method
    = &Instances::fl_events::ErrorEvent::clone;
template <> const TFunc_Instances_ErrorEvent_toString::TMethod TFunc_Instances_ErrorEvent_toString::Method
    = &Instances::fl_events::ErrorEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

ErrorEvent::ErrorEvent(InstanceTraits::Traits &t) : TextEvent(t) {}

void ErrorEvent::errorIDGet(long &result) {
    result = errorID;
}

void ErrorEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void ErrorEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[7] = {
        Value(vm.GetStringManager().CreateConstString("ErrorEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text")),
        Value(vm.GetStringManager().CreateConstString("errorID")),
    };
    formatToString(value, 7, params);
    value.Convert2String(result);
}

SPtr<Event> ErrorEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void ErrorEvent::AS3Constructor(unsigned argc, const Value *argv) {
    Event::AS3Constructor(argc, argv);
    if (argc >= 4) {
        if (!argv[3].IsNull() && argv[3].IsInt())
            errorID = argv[3].AsInt();
    }
}

SPtr<Event> ErrorEvent::Clone() const {
    SPtr<Event> event = TextEvent::Clone();
    ErrorEvent *copy = static_cast<ErrorEvent *>(event.GetPtr());
    copy->errorID = errorID;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *ErrorEvent::tit[3] = {
    &AS3::fl::int_TI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo ErrorEvent::ti[3] = {
    {TFunc_Instances_ErrorEvent_errorIDGet::Func, &ErrorEvent::tit[0], "errorID", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ErrorEvent_clone::Func, &ErrorEvent::tit[1], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ErrorEvent_toString::Func, &ErrorEvent::tit[2], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

ErrorEvent::ErrorEvent(VM &vm, const ClassInfo &ci) : fl_events::TextEvent(vm, ci) {}

void ErrorEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ErrorEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ErrorEvent::ErrorEvent(ClassTraits::Traits &t) :
    Class(t), ERROR("error") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo ErrorEvent::mi[1] = {
    {"ERROR", NULL, offsetof(Classes::fl_events::ErrorEvent, ERROR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

ErrorEvent::ErrorEvent(VM &vm, const ClassInfo &ci) : fl_events::TextEvent(vm, ci) {}

Pickable<Traits> ErrorEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ErrorEvent(vm, AS3::fl_events::ErrorEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::ErrorEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo ErrorEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::ErrorEvent::InstanceType),
    0, 1, 3, 0,
    "ErrorEvent", "flash.events", &AS3::fl_events::TextEventTI,
    TypeInfo::None
};

const ClassInfo ErrorEventCI = {
    &ErrorEventTI,
    ClassTraits::fl_events::ErrorEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::ErrorEvent::mi,
    InstanceTraits::fl_events::ErrorEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_bubblesGet, bool> TFunc_Instances_Event_bubblesGet;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_cancelableGet, bool> TFunc_Instances_Event_cancelableGet;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_currentTargetGet, SPtr<Instances::fl::Object>>
    TFunc_Instances_Event_currentTargetGet;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_eventPhaseGet, unsigned long>
    TFunc_Instances_Event_eventPhaseGet;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_targetGet, SPtr<Instances::fl::Object>>
    TFunc_Instances_Event_targetGet;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_typeGet, ASString> TFunc_Instances_Event_typeGet;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_Event_clone;
typedef ThunkFunc2<Instances::fl_events::Event, Instances::fl_events::Event::mid_formatToString, Value, unsigned int, const Value *>
    TFunc_Instances_Event_formatToString;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_isDefaultPrevented, bool>
    TFunc_Instances_Event_isDefaultPrevented;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_preventDefault, const Value>
    TFunc_Instances_Event_preventDefault;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_stopImmediatePropagation, const Value>
    TFunc_Instances_Event_stopImmediatePropagation;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_stopPropagation, const Value>
    TFunc_Instances_Event_stopPropagation;
typedef ThunkFunc0<Instances::fl_events::Event, Instances::fl_events::Event::mid_toString, ASString> TFunc_Instances_Event_toString;

template <> const TFunc_Instances_Event_bubblesGet::TMethod TFunc_Instances_Event_bubblesGet::Method
    = &Instances::fl_events::Event::bubblesGet;
template <> const TFunc_Instances_Event_cancelableGet::TMethod TFunc_Instances_Event_cancelableGet::Method
    = &Instances::fl_events::Event::cancelableGet;
template <> const TFunc_Instances_Event_currentTargetGet::TMethod TFunc_Instances_Event_currentTargetGet::Method
    = &Instances::fl_events::Event::currentTargetGet;
template <> const TFunc_Instances_Event_eventPhaseGet::TMethod TFunc_Instances_Event_eventPhaseGet::Method
    = &Instances::fl_events::Event::eventPhaseGet;
template <> const TFunc_Instances_Event_targetGet::TMethod TFunc_Instances_Event_targetGet::Method
    = &Instances::fl_events::Event::targetGet;
template <> const TFunc_Instances_Event_typeGet::TMethod TFunc_Instances_Event_typeGet::Method = &Instances::fl_events::Event::typeGet;
template <> const TFunc_Instances_Event_clone::TMethod TFunc_Instances_Event_clone::Method = &Instances::fl_events::Event::clone;
template <> const TFunc_Instances_Event_formatToString::TMethod TFunc_Instances_Event_formatToString::Method
    = &Instances::fl_events::Event::formatToString;
template <> const TFunc_Instances_Event_isDefaultPrevented::TMethod TFunc_Instances_Event_isDefaultPrevented::Method
    = &Instances::fl_events::Event::isDefaultPrevented;
template <> const TFunc_Instances_Event_preventDefault::TMethod TFunc_Instances_Event_preventDefault::Method
    = &Instances::fl_events::Event::preventDefault;
template <> const TFunc_Instances_Event_stopImmediatePropagation::TMethod TFunc_Instances_Event_stopImmediatePropagation::Method
    = &Instances::fl_events::Event::stopImmediatePropagation;
template <> const TFunc_Instances_Event_stopPropagation::TMethod TFunc_Instances_Event_stopPropagation::Method
    = &Instances::fl_events::Event::stopPropagation;
template <> const TFunc_Instances_Event_toString::TMethod TFunc_Instances_Event_toString::Method = &Instances::fl_events::Event::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

Event::Event(InstanceTraits::Traits &t) :
    Object(t), Type(GetVM().GetStringManager().CreateEmptyString()), Phase(2), Bubbles(false), Cancelable(false),
    DefaultPrevented(false), PropagationStopped(false), ImmPropagationStopped(false), WasDispatched(false) {
}

void Event::bubblesGet(bool &result) {
    result = Bubbles;
}

void Event::cancelableGet(bool &result) {
    result = Cancelable;
}

void Event::currentTargetGet(SPtr<fl::Object> &result) {
    result.SetPtr(CurrentTarget);
}

void Event::eventPhaseGet(unsigned long &result) {
    result = Phase;
}

void Event::targetGet(SPtr<fl::Object> &result) {
    result.SetPtr(Target);
}

void Event::typeGet(ASString &result) {
    result = Type;
}

void Event::clone(SPtr<Event> &result) {
    SPtr<Event> event = Clone();
    result = event;
}

void Event::isDefaultPrevented(bool &result) {
    result = DefaultPrevented;
}

void Event::preventDefault(const Value &result) {
    if (Cancelable)
        DefaultPrevented = true;
}

void Event::stopImmediatePropagation(const Value &result) {
    ImmPropagationStopped = true;
}

void Event::stopPropagation(const Value &result) {
    PropagationStopped = true;
}

void Event::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[5] = {
        Value(vm.GetStringManager().CreateConstString(GetEventName())),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
    };
    formatToString(value, 5, params);
    value.Convert2String(result);
}

Event::~Event() {}

void Event::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc < 1) {
        GetVM().ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
        return;
    }

    argv[0].Convert2String(Type);
    if (argc >= 2)
        Bubbles = argv[1].Convert2Boolean();
    if (argc >= 3)
        Cancelable = argv[2].Convert2Boolean();
}

void Event::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
    AS3::ForEachChild_GC(prcc, Target, op);
}

Object *Event::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).EventClass;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *Event::tit[14] = {
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    &AS3::fl::ObjectTI,
    &AS3::fl::StringTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL,
    NULL,
    NULL,
    &AS3::fl::StringTI,
};

const ThunkInfo Event::ti[13] = {
    {TFunc_Instances_Event_bubblesGet::Func, &Event::tit[0], "bubbles", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_cancelableGet::Func, &Event::tit[1], "cancelable", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_currentTargetGet::Func, &Event::tit[2], "currentTarget", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_eventPhaseGet::Func, &Event::tit[3], "eventPhase", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_targetGet::Func, &Event::tit[4], "target", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_typeGet::Func, &Event::tit[5], "type", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_clone::Func, &Event::tit[6], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_formatToString::Func, &Event::tit[7], "formatToString", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM,
     1, 0, NULL},
    {TFunc_Instances_Event_isDefaultPrevented::Func, &Event::tit[9], "isDefaultPrevented", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Event_preventDefault::Func, &Event::tit[10], "preventDefault", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_stopImmediatePropagation::Func, &Event::tit[11], "stopImmediatePropagation", NULL, Abc::NS_Public, CT_Method,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_stopPropagation::Func, &Event::tit[12], "stopPropagation", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Event_toString::Func, &Event::tit[13], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Event::Event(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Event::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Event &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

Event::Event(ClassTraits::Traits &t) :
    Class(t), ACTIVATE("activate"), ADDED("added"), ADDED_TO_STAGE("addedToStage"), CANCEL("cancel"), CHANGE("change"), CLOSE("close"),
    CLOSING("closing"), COMPLETE("complete"), CONNECT("connect"), DEACTIVATE("deactivate"), DISPLAYING("displaying"),
    ENTER_FRAME("enterFrame"), EXITING("exiting"), EXIT_FRAME("exitFrame"), FRAME_CONSTRUCTED("frameConstructed"),
    FULLSCREEN("fullScreen"), HTML_BOUNDS_CHANGE("htmlBoundsChange"), HTML_DOM_INITIALIZE("htmlDOMInitialize"), HTML_RENDER("htmlRender"),
    ID3("id3"), INIT("init"), LOCATION_CHANGE("locationChange"), MOUSE_LEAVE("mouseLeave"), NETWORK_CHANGE("networkChange"), OPEN("open"),
    REMOVED("removed"), REMOVED_FROM_STAGE("removedFromStage"), RENDER("render"), RESIZE("resize"), SCROLL("scroll"), SELECT("select"),
    SOUND_COMPLETE("soundComplete"), TAB_CHILDREN_CHANGE("tabChildrenChange"), TAB_ENABLED_CHANGE("tabEnabledChange"),
    TAB_INDEX_CHANGE("tabIndexChange"), UNLOAD("unload"), USER_IDLE("userIdle"), USER_PRESENT("userPresent") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo Event::mi[38] = {
    {"ACTIVATE", NULL, offsetof(Classes::fl_events::Event, ACTIVATE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ADDED", NULL, offsetof(Classes::fl_events::Event, ADDED), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ADDED_TO_STAGE", NULL, offsetof(Classes::fl_events::Event, ADDED_TO_STAGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"CANCEL", NULL, offsetof(Classes::fl_events::Event, CANCEL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"CHANGE", NULL, offsetof(Classes::fl_events::Event, CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"CLOSE", NULL, offsetof(Classes::fl_events::Event, CLOSE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"CLOSING", NULL, offsetof(Classes::fl_events::Event, CLOSING), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"COMPLETE", NULL, offsetof(Classes::fl_events::Event, COMPLETE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"CONNECT", NULL, offsetof(Classes::fl_events::Event, CONNECT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DEACTIVATE", NULL, offsetof(Classes::fl_events::Event, DEACTIVATE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DISPLAYING", NULL, offsetof(Classes::fl_events::Event, DISPLAYING), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ENTER_FRAME", NULL, offsetof(Classes::fl_events::Event, ENTER_FRAME), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"EXITING", NULL, offsetof(Classes::fl_events::Event, EXITING), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"EXIT_FRAME", NULL, offsetof(Classes::fl_events::Event, EXIT_FRAME), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"FRAME_CONSTRUCTED", NULL, offsetof(Classes::fl_events::Event, FRAME_CONSTRUCTED), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"FULLSCREEN", NULL, offsetof(Classes::fl_events::Event, FULLSCREEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HTML_BOUNDS_CHANGE", NULL, offsetof(Classes::fl_events::Event, HTML_BOUNDS_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HTML_DOM_INITIALIZE", NULL, offsetof(Classes::fl_events::Event, HTML_DOM_INITIALIZE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HTML_RENDER", NULL, offsetof(Classes::fl_events::Event, HTML_RENDER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ID3", NULL, offsetof(Classes::fl_events::Event, ID3), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"INIT", NULL, offsetof(Classes::fl_events::Event, INIT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LOCATION_CHANGE", NULL, offsetof(Classes::fl_events::Event, LOCATION_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_LEAVE", NULL, offsetof(Classes::fl_events::Event, MOUSE_LEAVE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NETWORK_CHANGE", NULL, offsetof(Classes::fl_events::Event, NETWORK_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"OPEN", NULL, offsetof(Classes::fl_events::Event, OPEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"REMOVED", NULL, offsetof(Classes::fl_events::Event, REMOVED), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"REMOVED_FROM_STAGE", NULL, offsetof(Classes::fl_events::Event, REMOVED_FROM_STAGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RENDER", NULL, offsetof(Classes::fl_events::Event, RENDER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RESIZE", NULL, offsetof(Classes::fl_events::Event, RESIZE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SCROLL", NULL, offsetof(Classes::fl_events::Event, SCROLL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SELECT", NULL, offsetof(Classes::fl_events::Event, SELECT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SOUND_COMPLETE", NULL, offsetof(Classes::fl_events::Event, SOUND_COMPLETE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TAB_CHILDREN_CHANGE", NULL, offsetof(Classes::fl_events::Event, TAB_CHILDREN_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TAB_ENABLED_CHANGE", NULL, offsetof(Classes::fl_events::Event, TAB_ENABLED_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TAB_INDEX_CHANGE", NULL, offsetof(Classes::fl_events::Event, TAB_INDEX_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"UNLOAD", NULL, offsetof(Classes::fl_events::Event, UNLOAD), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"USER_IDLE", NULL, offsetof(Classes::fl_events::Event, USER_IDLE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"USER_PRESENT", NULL, offsetof(Classes::fl_events::Event, USER_PRESENT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

Event::Event(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Event::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Event(vm, AS3::fl_events::EventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::EventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo EventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::Event::InstanceType),
    0, 38, 13, 0,
    "Event", "flash.events", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo EventCI = {
    &EventTI,
    ClassTraits::fl_events::Event::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::Event::mi,
    InstanceTraits::fl_events::Event::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc5<Instances::fl_events::EventDispatcher, Instances::fl_events::EventDispatcher::mid_addEventListener, const Value,
                    const ASString &, const Value &, bool, long, bool> TFunc_Instances_EventDispatcher_addEventListener;
typedef ThunkFunc1<Instances::fl_events::EventDispatcher, Instances::fl_events::EventDispatcher::mid_dispatchEvent, bool,
                    Instances::fl_events::Event *> TFunc_Instances_EventDispatcher_dispatchEvent;
typedef ThunkFunc1<Instances::fl_events::EventDispatcher, Instances::fl_events::EventDispatcher::mid_hasEventListener, bool,
                    const ASString &> TFunc_Instances_EventDispatcher_hasEventListener;
typedef ThunkFunc3<Instances::fl_events::EventDispatcher, Instances::fl_events::EventDispatcher::mid_removeEventListener, const Value,
                    const ASString &, const Value &, bool> TFunc_Instances_EventDispatcher_removeEventListener;
typedef ThunkFunc1<Instances::fl_events::EventDispatcher, Instances::fl_events::EventDispatcher::mid_willTrigger, bool, const ASString &>
    TFunc_Instances_EventDispatcher_willTrigger;

template <> const TFunc_Instances_EventDispatcher_addEventListener::TMethod TFunc_Instances_EventDispatcher_addEventListener::Method
    = &Instances::fl_events::EventDispatcher::addEventListener;
template <> const TFunc_Instances_EventDispatcher_dispatchEvent::TMethod TFunc_Instances_EventDispatcher_dispatchEvent::Method
    = &Instances::fl_events::EventDispatcher::dispatchEvent;
template <> const TFunc_Instances_EventDispatcher_hasEventListener::TMethod TFunc_Instances_EventDispatcher_hasEventListener::Method
    = &Instances::fl_events::EventDispatcher::hasEventListener;
template <> const TFunc_Instances_EventDispatcher_removeEventListener::TMethod TFunc_Instances_EventDispatcher_removeEventListener::Method
    = &Instances::fl_events::EventDispatcher::removeEventListener;
template <> const TFunc_Instances_EventDispatcher_willTrigger::TMethod TFunc_Instances_EventDispatcher_willTrigger::Method
    = &Instances::fl_events::EventDispatcher::willTrigger;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

EventDispatcher::EventDispatcher(InstanceTraits::Traits &t) : Object(t), VMRef(t.GetVM()) {}

EventDispatcher::~EventDispatcher() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::HasButtonHandlers() const {
    if (pImpl.GetPtr())
        return pImpl.GetPtr()->CaptureButtonHandlersCnt > 0 || pImpl.GetPtr()->ButtonHandlersCnt > 0;
    return false;
}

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

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ExecuteCapturePhase(Scaleform::GFx::AS3::Instances::fl_events::Event *evtObj, Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2> &evtFlowArray) {
    evtObj->Phase = 1;
    for (unsigned __int64 i = evtFlowArray.GetSize() - 1; static_cast<__int64>(i) >= 0; --i) {
        if (!evtFlowArray[i]->DispatchSingleEvent(evtObj, true)) {
            if (evtFlowArray[i]->pDispObj)
                (*evtFlowArray[i]->pDispObj).SetExecutionAborted();
            return false;
        }
        if (evtObj->IsPropagationStopped())
            return false;
    }
    return true;
}

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveEnterFrameHandler() const {
    if (pImpl.GetPtr())
        return (pImpl.GetPtr()->Flags & 1) != 0;
    return false;
}

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveFrameConstructedHandler() const {
    EventDispatcherImpl *extra = pImpl.GetPtr();
    if (extra)
        return (extra->Flags & 0x20) != 0;
    return false;
}

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveExitFrameHandler() const {
    EventDispatcherImpl *child = pImpl.GetPtr();
    if (child)
        return (child->Flags & 0x40) != 0;
    return false;
}

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveActivateHandler() const {
    EventDispatcherImpl *target = pImpl.GetPtr();
    if (target)
        return (target->Flags & 2) != 0;
    return false;
}

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveDeactivateHandler() const {
    EventDispatcherImpl *target = pImpl.GetPtr();
    if (target)
        return (target->Flags & 4) != 0;
    return false;
}

bool Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveRenderHandler() const {
    EventDispatcherImpl *holder = pImpl.GetPtr();
    if (holder)
        return (holder->Flags & 8) != 0;
    return false;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void EventDispatcher::RemoveListenersForMovieDef(MovieDefImpl *apMovieDefImpl) {
    if (pImpl.GetPtr()) {
        RemoveListenersForMovieDef(apMovieDefImpl, *reinterpret_cast<EventDispatcher::ListenersHash *>(pImpl.GetPtr()));
        RemoveListenersForMovieDef(apMovieDefImpl, pImpl.GetPtr()->Listeners);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *EventDispatcher::tit[16] = {
    NULL, &AS3::fl::StringTI, NULL, &AS3::fl::BooleanTI, &AS3::fl::int_TI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl_events::EventTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI, NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
};

const ThunkInfo EventDispatcher::ti[5] = {
    {TFunc_Instances_EventDispatcher_addEventListener::Func, &EventDispatcher::tit[0], "addEventListener", NULL, Abc::NS_Public,
     CT_Method, 2, 5, 0, 0, NULL},
    {TFunc_Instances_EventDispatcher_dispatchEvent::Func, &EventDispatcher::tit[6], "dispatchEvent", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_EventDispatcher_hasEventListener::Func, &EventDispatcher::tit[8], "hasEventListener", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_EventDispatcher_removeEventListener::Func, &EventDispatcher::tit[10], "removeEventListener", NULL, Abc::NS_Public,
     CT_Method, 2, 3, 0, 0, NULL},
    {TFunc_Instances_EventDispatcher_willTrigger::Func, &EventDispatcher::tit[14], "willTrigger", NULL, Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
};

EventDispatcher::EventDispatcher(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void EventDispatcher::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<EventDispatcher &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

EventDispatcher::EventDispatcher(ClassTraits::Traits &t) : Class(t) {}

void EventDispatcher::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Class::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, EventTraits, op);
    AS3::ForEachChild_GC(prcc, MouseEventTraits, op);
}

void EventDispatcher::CacheEventTraits() {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

EventDispatcher::EventDispatcher(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> EventDispatcher::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) EventDispatcher(vm, AS3::fl_events::EventDispatcherCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::EventDispatcherCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

static const TypeInfo *EventDispatcherImplements[2] = {&AS3::fl_events::IEventDispatcherTI, NULL};

const TypeInfo EventDispatcherTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::EventDispatcher::InstanceType),
    0, 0, 5, 0,
    "EventDispatcher", "flash.events", &AS3::fl::ObjectTI,
    EventDispatcherImplements
};

const ClassInfo EventDispatcherCI = {
    &EventDispatcherTI,
    ClassTraits::fl_events::EventDispatcher::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_events::EventDispatcher::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

EventPhase::EventPhase(ClassTraits::Traits &t) :
    Class(t), AT_TARGET(2), BUBBLING_PHASE(3), CAPTURING_PHASE(1) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo EventPhase::mi[3] = {
    {"AT_TARGET", NULL, offsetof(Classes::fl_events::EventPhase, AT_TARGET), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"BUBBLING_PHASE", NULL, offsetof(Classes::fl_events::EventPhase, BUBBLING_PHASE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"CAPTURING_PHASE", NULL, offsetof(Classes::fl_events::EventPhase, CAPTURING_PHASE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

EventPhase::EventPhase(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> EventPhase::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) EventPhase(vm, AS3::fl_events::EventPhaseCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::EventPhaseCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo EventPhaseTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_events::EventPhase::InstanceType),
    0, 3, 0, 0,
    "EventPhase", "flash.events", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo EventPhaseCI = {
    &EventPhaseTI,
    ClassTraits::fl_events::EventPhase::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::EventPhase::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_directionGet, ASString>
    TFunc_Instances_FocusEvent_directionGet;
typedef ThunkFunc1<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_directionSet, const Value, const ASString &>
    TFunc_Instances_FocusEvent_directionSet;
typedef ThunkFunc0<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_keyCodeGet, unsigned long>
    TFunc_Instances_FocusEvent_keyCodeGet;
typedef ThunkFunc1<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_keyCodeSet, const Value, unsigned long>
    TFunc_Instances_FocusEvent_keyCodeSet;
typedef ThunkFunc0<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_relatedObjectGet,
                    SPtr<Instances::fl_display::InteractiveObject>> TFunc_Instances_FocusEvent_relatedObjectGet;
typedef ThunkFunc1<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_relatedObjectSet, const Value,
                    Instances::fl_display::InteractiveObject *> TFunc_Instances_FocusEvent_relatedObjectSet;
typedef ThunkFunc0<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_shiftKeyGet, bool>
    TFunc_Instances_FocusEvent_shiftKeyGet;
typedef ThunkFunc1<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_shiftKeySet, const Value, bool>
    TFunc_Instances_FocusEvent_shiftKeySet;
typedef ThunkFunc0<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_FocusEvent_clone;
typedef ThunkFunc0<Instances::fl_events::FocusEvent, Instances::fl_events::FocusEvent::mid_toString, ASString>
    TFunc_Instances_FocusEvent_toString;

template <> const TFunc_Instances_FocusEvent_directionGet::TMethod TFunc_Instances_FocusEvent_directionGet::Method
    = &Instances::fl_events::FocusEvent::directionGet;
template <> const TFunc_Instances_FocusEvent_directionSet::TMethod TFunc_Instances_FocusEvent_directionSet::Method
    = &Instances::fl_events::FocusEvent::directionSet;
template <> const TFunc_Instances_FocusEvent_keyCodeGet::TMethod TFunc_Instances_FocusEvent_keyCodeGet::Method
    = &Instances::fl_events::FocusEvent::keyCodeGet;
template <> const TFunc_Instances_FocusEvent_keyCodeSet::TMethod TFunc_Instances_FocusEvent_keyCodeSet::Method
    = &Instances::fl_events::FocusEvent::keyCodeSet;
template <> const TFunc_Instances_FocusEvent_relatedObjectGet::TMethod TFunc_Instances_FocusEvent_relatedObjectGet::Method
    = &Instances::fl_events::FocusEvent::relatedObjectGet;
template <> const TFunc_Instances_FocusEvent_relatedObjectSet::TMethod TFunc_Instances_FocusEvent_relatedObjectSet::Method
    = &Instances::fl_events::FocusEvent::relatedObjectSet;
template <> const TFunc_Instances_FocusEvent_shiftKeyGet::TMethod TFunc_Instances_FocusEvent_shiftKeyGet::Method
    = &Instances::fl_events::FocusEvent::shiftKeyGet;
template <> const TFunc_Instances_FocusEvent_shiftKeySet::TMethod TFunc_Instances_FocusEvent_shiftKeySet::Method
    = &Instances::fl_events::FocusEvent::shiftKeySet;
template <> const TFunc_Instances_FocusEvent_clone::TMethod TFunc_Instances_FocusEvent_clone::Method
    = &Instances::fl_events::FocusEvent::clone;
template <> const TFunc_Instances_FocusEvent_toString::TMethod TFunc_Instances_FocusEvent_toString::Method
    = &Instances::fl_events::FocusEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

FocusEvent::FocusEvent(InstanceTraits::Traits &t) : Event(t), ShiftKey(false), KeyCode(0) {
}

void FocusEvent::directionGet(ASString &) {
    WARN_NOT_IMPLEMENTED("FocusEvent::directionGet");
}

void FocusEvent::directionSet(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("FocusEvent::directionSet");
}

void FocusEvent::keyCodeGet(unsigned long &result) {
    result = KeyCode;
}

void FocusEvent::keyCodeSet(const Value &result, unsigned long value) {
    KeyCode = value;
}

void FocusEvent::relatedObjectGet(SPtr<fl_display::InteractiveObject> &result) {
    result = RelatedObj;
}

void FocusEvent::relatedObjectSet(const Value &result, fl_display::InteractiveObject *value) {
    RelatedObj = value;
}

void FocusEvent::shiftKeyGet(bool &result) {
    result = ShiftKey;
}

void FocusEvent::shiftKeySet(const Value &result, bool value) {
    ShiftKey = value;
}

void FocusEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void FocusEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[8] = {
        Value(vm.GetStringManager().CreateConstString("FocusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("keyCode")),
    };
    formatToString(value, 8, params);
    value.Convert2String(result);
}

SPtr<fl_display::InteractiveObject> FocusEvent::relatedObjectGet() {
    SPtr<fl_display::InteractiveObject> result;
    relatedObjectGet(result);
    return result;
}

SPtr<Event> FocusEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void FocusEvent::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, RelatedObj, op);
}

Object *FocusEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).FocusEventClass;
}

SPtr<Event> FocusEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    FocusEvent *copy = static_cast<FocusEvent *>(event.GetPtr());
    copy->RelatedObj = RelatedObj;
    copy->ShiftKey = ShiftKey;
    copy->KeyCode = KeyCode;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *FocusEvent::tit[14] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl_display::InteractiveObjectTI,
    NULL, &AS3::fl_display::InteractiveObjectTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo FocusEvent::ti[10] = {
    {TFunc_Instances_FocusEvent_directionGet::Func, &FocusEvent::tit[0], "direction", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_FocusEvent_directionSet::Func, &FocusEvent::tit[1], "direction", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_FocusEvent_keyCodeGet::Func, &FocusEvent::tit[3], "keyCode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_FocusEvent_keyCodeSet::Func, &FocusEvent::tit[4], "keyCode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_FocusEvent_relatedObjectGet::Func, &FocusEvent::tit[6], "relatedObject", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_FocusEvent_relatedObjectSet::Func, &FocusEvent::tit[7], "relatedObject", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_FocusEvent_shiftKeyGet::Func, &FocusEvent::tit[9], "shiftKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_FocusEvent_shiftKeySet::Func, &FocusEvent::tit[10], "shiftKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_FocusEvent_clone::Func, &FocusEvent::tit[12], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_FocusEvent_toString::Func, &FocusEvent::tit[13], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

FocusEvent::FocusEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void FocusEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<FocusEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

FocusEvent::FocusEvent(ClassTraits::Traits &t) :
    Class(t), FOCUS_IN("focusIn"), FOCUS_OUT("focusOut"), KEY_FOCUS_CHANGE("keyFocusChange"), MOUSE_FOCUS_CHANGE("mouseFocusChange") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo FocusEvent::mi[4] = {
    {"FOCUS_IN", NULL, offsetof(Classes::fl_events::FocusEvent, FOCUS_IN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"FOCUS_OUT", NULL, offsetof(Classes::fl_events::FocusEvent, FOCUS_OUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEY_FOCUS_CHANGE", NULL, offsetof(Classes::fl_events::FocusEvent, KEY_FOCUS_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_FOCUS_CHANGE", NULL, offsetof(Classes::fl_events::FocusEvent, MOUSE_FOCUS_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

FocusEvent::FocusEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> FocusEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FocusEvent(vm, AS3::fl_events::FocusEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::FocusEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo FocusEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::FocusEvent::InstanceType),
    0, 4, 10, 0,
    "FocusEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo FocusEventCI = {
    &FocusEventTI,
    ClassTraits::fl_events::FocusEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::FocusEvent::mi,
    InstanceTraits::fl_events::FocusEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

FullScreenEvent::FullScreenEvent(ClassTraits::Traits &t) :
    Class(t), FULL_SCREEN("fullScreen") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo FullScreenEvent::mi[1] = {
    {"FULL_SCREEN", NULL, offsetof(Classes::fl_events::FullScreenEvent, FULL_SCREEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

FullScreenEvent::FullScreenEvent(VM &vm, const ClassInfo &ci) : fl_events::ActivityEvent(vm, ci) {}

Pickable<Traits> FullScreenEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FullScreenEvent(vm, AS3::fl_events::FullScreenEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::FullScreenEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *FullScreenEvent_tit[3] = {
    &AS3::fl::BooleanTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo FullScreenEvent_ti[3] = {
    {&ThunkInfo::EmptyFunc, &FullScreenEvent_tit[0], "fullScreen", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FullScreenEvent_tit[1], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &FullScreenEvent_tit[2], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo FullScreenEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::FullScreenEvent::InstanceType),
    0, 1, 3, 0,
    "FullScreenEvent", "flash.events", &AS3::fl_events::ActivityEventTI,
    TypeInfo::None
};

const ClassInfo FullScreenEventCI = {
    &FullScreenEventTI,
    ClassTraits::fl_events::FullScreenEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::FullScreenEvent::mi,
    InstanceTraits::fl_events::FullScreenEvent_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_altitudeGet, double>
    TFunc_Instances_GeolocationEvent_altitudeGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_altitudeSet, const Value, double>
    TFunc_Instances_GeolocationEvent_altitudeSet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_headingGet, double>
    TFunc_Instances_GeolocationEvent_headingGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_headingSet, const Value, double>
    TFunc_Instances_GeolocationEvent_headingSet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_horizontalAccuracyGet, double>
    TFunc_Instances_GeolocationEvent_horizontalAccuracyGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_horizontalAccuracySet,
                    const Value, double> TFunc_Instances_GeolocationEvent_horizontalAccuracySet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_latitudeGet, double>
    TFunc_Instances_GeolocationEvent_latitudeGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_latitudeSet, const Value, double>
    TFunc_Instances_GeolocationEvent_latitudeSet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_longitudeGet, double>
    TFunc_Instances_GeolocationEvent_longitudeGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_longitudeSet, const Value, double>
    TFunc_Instances_GeolocationEvent_longitudeSet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_speedGet, double>
    TFunc_Instances_GeolocationEvent_speedGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_speedSet, const Value, double>
    TFunc_Instances_GeolocationEvent_speedSet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_timestampGet, double>
    TFunc_Instances_GeolocationEvent_timestampGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_timestampSet, const Value, double>
    TFunc_Instances_GeolocationEvent_timestampSet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_verticalAccuracyGet, double>
    TFunc_Instances_GeolocationEvent_verticalAccuracyGet;
typedef ThunkFunc1<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_verticalAccuracySet, const Value,
                    double> TFunc_Instances_GeolocationEvent_verticalAccuracySet;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_GeolocationEvent_clone;
typedef ThunkFunc0<Instances::fl_events::GeolocationEvent, Instances::fl_events::GeolocationEvent::mid_toString, ASString>
    TFunc_Instances_GeolocationEvent_toString;

template <> const TFunc_Instances_GeolocationEvent_altitudeGet::TMethod TFunc_Instances_GeolocationEvent_altitudeGet::Method
    = &Instances::fl_events::GeolocationEvent::altitudeGet;
template <> const TFunc_Instances_GeolocationEvent_altitudeSet::TMethod TFunc_Instances_GeolocationEvent_altitudeSet::Method
    = &Instances::fl_events::GeolocationEvent::altitudeSet;
template <> const TFunc_Instances_GeolocationEvent_headingGet::TMethod TFunc_Instances_GeolocationEvent_headingGet::Method
    = &Instances::fl_events::GeolocationEvent::headingGet;
template <> const TFunc_Instances_GeolocationEvent_headingSet::TMethod TFunc_Instances_GeolocationEvent_headingSet::Method
    = &Instances::fl_events::GeolocationEvent::headingSet;
template <> const TFunc_Instances_GeolocationEvent_horizontalAccuracyGet::TMethod TFunc_Instances_GeolocationEvent_horizontalAccuracyGet::Method
    = &Instances::fl_events::GeolocationEvent::horizontalAccuracyGet;
template <> const TFunc_Instances_GeolocationEvent_horizontalAccuracySet::TMethod TFunc_Instances_GeolocationEvent_horizontalAccuracySet::Method
    = &Instances::fl_events::GeolocationEvent::horizontalAccuracySet;
template <> const TFunc_Instances_GeolocationEvent_latitudeGet::TMethod TFunc_Instances_GeolocationEvent_latitudeGet::Method
    = &Instances::fl_events::GeolocationEvent::latitudeGet;
template <> const TFunc_Instances_GeolocationEvent_latitudeSet::TMethod TFunc_Instances_GeolocationEvent_latitudeSet::Method
    = &Instances::fl_events::GeolocationEvent::latitudeSet;
template <> const TFunc_Instances_GeolocationEvent_longitudeGet::TMethod TFunc_Instances_GeolocationEvent_longitudeGet::Method
    = &Instances::fl_events::GeolocationEvent::longitudeGet;
template <> const TFunc_Instances_GeolocationEvent_longitudeSet::TMethod TFunc_Instances_GeolocationEvent_longitudeSet::Method
    = &Instances::fl_events::GeolocationEvent::longitudeSet;
template <> const TFunc_Instances_GeolocationEvent_speedGet::TMethod TFunc_Instances_GeolocationEvent_speedGet::Method
    = &Instances::fl_events::GeolocationEvent::speedGet;
template <> const TFunc_Instances_GeolocationEvent_speedSet::TMethod TFunc_Instances_GeolocationEvent_speedSet::Method
    = &Instances::fl_events::GeolocationEvent::speedSet;
template <> const TFunc_Instances_GeolocationEvent_timestampGet::TMethod TFunc_Instances_GeolocationEvent_timestampGet::Method
    = &Instances::fl_events::GeolocationEvent::timestampGet;
template <> const TFunc_Instances_GeolocationEvent_timestampSet::TMethod TFunc_Instances_GeolocationEvent_timestampSet::Method
    = &Instances::fl_events::GeolocationEvent::timestampSet;
template <> const TFunc_Instances_GeolocationEvent_verticalAccuracyGet::TMethod TFunc_Instances_GeolocationEvent_verticalAccuracyGet::Method
    = &Instances::fl_events::GeolocationEvent::verticalAccuracyGet;
template <> const TFunc_Instances_GeolocationEvent_verticalAccuracySet::TMethod TFunc_Instances_GeolocationEvent_verticalAccuracySet::Method
    = &Instances::fl_events::GeolocationEvent::verticalAccuracySet;
template <> const TFunc_Instances_GeolocationEvent_clone::TMethod TFunc_Instances_GeolocationEvent_clone::Method
    = &Instances::fl_events::GeolocationEvent::clone;
template <> const TFunc_Instances_GeolocationEvent_toString::TMethod TFunc_Instances_GeolocationEvent_toString::Method
    = &Instances::fl_events::GeolocationEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

GeolocationEvent::GeolocationEvent(InstanceTraits::Traits &t) : Event(t) {}

void GeolocationEvent::altitudeGet(double &result) {
    result = altitude;
}

void GeolocationEvent::altitudeSet(const Value &result, double value) {
    altitude = result.AsNumber();
}

void GeolocationEvent::headingGet(double &result) {
    result = heading;
}

void GeolocationEvent::headingSet(const Value &result, double value) {
    heading = result.AsNumber();
}

void GeolocationEvent::horizontalAccuracyGet(double &result) {
    result = hAccuracy;
}

void GeolocationEvent::horizontalAccuracySet(const Value &result, double value) {
    hAccuracy = result.AsNumber();
}

void GeolocationEvent::latitudeGet(double &result) {
    result = latitude;
}

void GeolocationEvent::latitudeSet(const Value &result, double value) {
    latitude = result.AsNumber();
}

void GeolocationEvent::longitudeGet(double &result) {
    result = longitude;
}

void GeolocationEvent::longitudeSet(const Value &result, double value) {
    longitude = result.AsNumber();
}

void GeolocationEvent::speedGet(double &result) {
    result = speed;
}

void GeolocationEvent::speedSet(const Value &result, double value) {
    speed = result.AsNumber();
}

void GeolocationEvent::timestampGet(double &result) {
    result = timestamp;
}

void GeolocationEvent::timestampSet(const Value &result, double value) {
    timestamp = result.AsNumber();
}

void GeolocationEvent::verticalAccuracyGet(double &result) {
    result = vAccuracy;
}

void GeolocationEvent::verticalAccuracySet(const Value &result, double value) {
    vAccuracy = result.AsNumber();
}

void GeolocationEvent::clone(SPtr<Event> &result) {
    SPtr<Event> event = Event::Clone();
    GeolocationEvent *copy = static_cast<GeolocationEvent *>(event.GetPtr());
    copy->latitude = latitude;
    copy->longitude = longitude;
    copy->altitude = altitude;
    copy->hAccuracy = hAccuracy;
    copy->vAccuracy = vAccuracy;
    copy->speed = speed;
    copy->heading = heading;
    copy->timestamp = timestamp;
    result = event.GetPtr();
}

void GeolocationEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[12] = {
        Value(vm.GetStringManager().CreateConstString("GeolocationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("latitude")),
        Value(vm.GetStringManager().CreateConstString("longitude")),
        Value(vm.GetStringManager().CreateConstString("altitude")),
        Value(vm.GetStringManager().CreateConstString("hAccuracy")),
        Value(vm.GetStringManager().CreateConstString("vAccuracy")),
        Value(vm.GetStringManager().CreateConstString("speed")),
        Value(vm.GetStringManager().CreateConstString("heading")),
        Value(vm.GetStringManager().CreateConstString("timestamp")),
    };
    formatToString(value, 12, params);
    value.Convert2String(result);
}

SPtr<Event> GeolocationEvent::clone() {
    SPtr<Event> result;
    clone(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *GeolocationEvent::tit[26] = {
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
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo GeolocationEvent::ti[18] = {
    {TFunc_Instances_GeolocationEvent_altitudeGet::Func, &GeolocationEvent::tit[0], "altitude", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_GeolocationEvent_altitudeSet::Func, &GeolocationEvent::tit[1], "altitude", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_GeolocationEvent_headingGet::Func, &GeolocationEvent::tit[3], "heading", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_GeolocationEvent_headingSet::Func, &GeolocationEvent::tit[4], "heading", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_GeolocationEvent_horizontalAccuracyGet::Func, &GeolocationEvent::tit[6], "horizontalAccuracy", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GeolocationEvent_horizontalAccuracySet::Func, &GeolocationEvent::tit[7], "horizontalAccuracy", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GeolocationEvent_latitudeGet::Func, &GeolocationEvent::tit[9], "latitude", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_GeolocationEvent_latitudeSet::Func, &GeolocationEvent::tit[10], "latitude", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_GeolocationEvent_longitudeGet::Func, &GeolocationEvent::tit[12], "longitude", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_GeolocationEvent_longitudeSet::Func, &GeolocationEvent::tit[13], "longitude", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_GeolocationEvent_speedGet::Func, &GeolocationEvent::tit[15], "speed", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GeolocationEvent_speedSet::Func, &GeolocationEvent::tit[16], "speed", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GeolocationEvent_timestampGet::Func, &GeolocationEvent::tit[18], "timestamp", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_GeolocationEvent_timestampSet::Func, &GeolocationEvent::tit[19], "timestamp", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_GeolocationEvent_verticalAccuracyGet::Func, &GeolocationEvent::tit[21], "verticalAccuracy", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GeolocationEvent_verticalAccuracySet::Func, &GeolocationEvent::tit[22], "verticalAccuracy", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GeolocationEvent_clone::Func, &GeolocationEvent::tit[24], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GeolocationEvent_toString::Func, &GeolocationEvent::tit[25], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
};

GeolocationEvent::GeolocationEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void GeolocationEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<GeolocationEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

GeolocationEvent::GeolocationEvent(ClassTraits::Traits &t) :
    Class(t), UPDATE("update") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo GeolocationEvent::mi[1] = {
    {"UPDATE", NULL, offsetof(Classes::fl_events::GeolocationEvent, UPDATE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

GeolocationEvent::GeolocationEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> GeolocationEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GeolocationEvent(vm, AS3::fl_events::GeolocationEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::GeolocationEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo GeolocationEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::GeolocationEvent::InstanceType),
    0, 1, 18, 0,
    "GeolocationEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo GeolocationEventCI = {
    &GeolocationEventTI,
    ClassTraits::fl_events::GeolocationEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::GeolocationEvent::mi,
    InstanceTraits::fl_events::GeolocationEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

GesturePhase::GesturePhase(ClassTraits::Traits &t) :
    Class(t), ALL("all"), BEGIN("begin"), END("end"), UPDATE("update") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo GesturePhase::mi[4] = {
    {"ALL", NULL, offsetof(Classes::fl_events::GesturePhase, ALL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"BEGIN", NULL, offsetof(Classes::fl_events::GesturePhase, BEGIN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"END", NULL, offsetof(Classes::fl_events::GesturePhase, END), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"UPDATE", NULL, offsetof(Classes::fl_events::GesturePhase, UPDATE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

GesturePhase::GesturePhase(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> GesturePhase::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GesturePhase(vm, AS3::fl_events::GesturePhaseCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::GesturePhaseCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo GesturePhaseTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_events::GesturePhase::InstanceType),
    0, 4, 0, 0,
    "GesturePhase", "flash.events", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo GesturePhaseCI = {
    &GesturePhaseTI,
    ClassTraits::fl_events::GesturePhase::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::GesturePhase::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

HTTPStatusEvent::HTTPStatusEvent(ClassTraits::Traits &t) :
    Class(t), HTTP_RESPONSE_STATUS("httpResponseStatus"), HTTP_STATUS("httpStatus") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo HTTPStatusEvent::mi[2] = {
    {"HTTP_RESPONSE_STATUS", NULL, offsetof(Classes::fl_events::HTTPStatusEvent, HTTP_RESPONSE_STATUS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HTTP_STATUS", NULL, offsetof(Classes::fl_events::HTTPStatusEvent, HTTP_STATUS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

HTTPStatusEvent::HTTPStatusEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> HTTPStatusEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) HTTPStatusEvent(vm, AS3::fl_events::HTTPStatusEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::HTTPStatusEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *HTTPStatusEvent_tit[9] = {
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo HTTPStatusEvent_ti[7] = {
    {&ThunkInfo::EmptyFunc, &HTTPStatusEvent_tit[0], "responseHeaders", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &HTTPStatusEvent_tit[1], "responseHeaders", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &HTTPStatusEvent_tit[3], "responseURL", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &HTTPStatusEvent_tit[4], "responseURL", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &HTTPStatusEvent_tit[6], "status", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &HTTPStatusEvent_tit[7], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &HTTPStatusEvent_tit[8], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo HTTPStatusEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::HTTPStatusEvent::InstanceType),
    0, 2, 7, 0,
    "HTTPStatusEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo HTTPStatusEventCI = {
    &HTTPStatusEventTI,
    ClassTraits::fl_events::HTTPStatusEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::HTTPStatusEvent::mi,
    InstanceTraits::fl_events::HTTPStatusEvent_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

IEventDispatcher::IEventDispatcher(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IEventDispatcher::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IEventDispatcher(vm, AS3::fl_events::IEventDispatcherCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::IEventDispatcherCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *IEventDispatcher_tit[16] = {
    NULL, &AS3::fl::StringTI, &AS3::fl::FunctionTI, &AS3::fl::BooleanTI, &AS3::fl::int_TI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl_events::EventTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::FunctionTI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
};

const ThunkInfo IEventDispatcher_ti[5] = {
    {&ThunkInfo::EmptyFunc, &IEventDispatcher_tit[0], "addEventListener", "flash.events:IEventDispatcher", Abc::NS_Public, CT_Method, 2,
     5, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IEventDispatcher_tit[6], "dispatchEvent", "flash.events:IEventDispatcher", Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IEventDispatcher_tit[8], "hasEventListener", "flash.events:IEventDispatcher", Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IEventDispatcher_tit[10], "removeEventListener", "flash.events:IEventDispatcher", Abc::NS_Public, CT_Method,
     2, 3, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &IEventDispatcher_tit[14], "willTrigger", "flash.events:IEventDispatcher", Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo IEventDispatcherTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_events::IEventDispatcher::InstanceType),
    0, 0, 5, 0,
    "IEventDispatcher", "flash.events", NULL,
    TypeInfo::None
};

const ClassInfo IEventDispatcherCI = {
    &IEventDispatcherTI,
    ClassTraits::fl_events::IEventDispatcher::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_events::IEventDispatcher_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::IMEEvent, Instances::fl_events::IMEEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_IMEEvent_clone;
typedef ThunkFunc0<Instances::fl_events::IMEEvent, Instances::fl_events::IMEEvent::mid_toString, ASString>
    TFunc_Instances_IMEEvent_toString;

template <> const TFunc_Instances_IMEEvent_clone::TMethod TFunc_Instances_IMEEvent_clone::Method = &Instances::fl_events::IMEEvent::clone;
template <> const TFunc_Instances_IMEEvent_toString::TMethod TFunc_Instances_IMEEvent_toString::Method
    = &Instances::fl_events::IMEEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

IMEEvent::IMEEvent(InstanceTraits::Traits &t) : TextEvent(t) {}

void IMEEvent::clone(SPtr<Event> &arSPtr) {}

void IMEEvent::toString(ASString &result) {}

SPtr<Event> IMEEvent::clone() {
    return SPtr<Event>(0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *IMEEvent::tit[2] = {
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo IMEEvent::ti[2] = {
    {TFunc_Instances_IMEEvent_clone::Func, &IMEEvent::tit[0], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_IMEEvent_toString::Func, &IMEEvent::tit[1], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

IMEEvent::IMEEvent(VM &vm, const ClassInfo &ci) : fl_events::TextEvent(vm, ci) {}

void IMEEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<IMEEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

IMEEvent::IMEEvent(ClassTraits::Traits &t) :
    Class(t), IME_COMPOSITION("imeComposition") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo IMEEvent::mi[1] = {
    {"IME_COMPOSITION", NULL, offsetof(Classes::fl_events::IMEEvent, IME_COMPOSITION), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

IMEEvent::IMEEvent(VM &vm, const ClassInfo &ci) : fl_events::TextEvent(vm, ci) {}

Pickable<Traits> IMEEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IMEEvent(vm, AS3::fl_events::IMEEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::IMEEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo IMEEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::IMEEvent::InstanceType),
    0, 1, 2, 0,
    "IMEEvent", "flash.events", &AS3::fl_events::TextEventTI,
    TypeInfo::None
};

const ClassInfo IMEEventCI = {
    &IMEEventTI,
    ClassTraits::fl_events::IMEEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::IMEEvent::mi,
    InstanceTraits::fl_events::IMEEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::IOErrorEvent, Instances::fl_events::IOErrorEvent::mid_textGet, ASString>
    TFunc_Instances_IOErrorEvent_textGet;
typedef ThunkFunc1<Instances::fl_events::IOErrorEvent, Instances::fl_events::IOErrorEvent::mid_textSet, const Value, const ASString &>
    TFunc_Instances_IOErrorEvent_textSet;
typedef ThunkFunc0<Instances::fl_events::IOErrorEvent, Instances::fl_events::IOErrorEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_IOErrorEvent_clone;
typedef ThunkFunc0<Instances::fl_events::IOErrorEvent, Instances::fl_events::IOErrorEvent::mid_toString, ASString>
    TFunc_Instances_IOErrorEvent_toString;

template <> const TFunc_Instances_IOErrorEvent_textGet::TMethod TFunc_Instances_IOErrorEvent_textGet::Method
    = &Instances::fl_events::IOErrorEvent::textGet;
template <> const TFunc_Instances_IOErrorEvent_textSet::TMethod TFunc_Instances_IOErrorEvent_textSet::Method
    = &Instances::fl_events::IOErrorEvent::textSet;
template <> const TFunc_Instances_IOErrorEvent_clone::TMethod TFunc_Instances_IOErrorEvent_clone::Method
    = &Instances::fl_events::IOErrorEvent::clone;
template <> const TFunc_Instances_IOErrorEvent_toString::TMethod TFunc_Instances_IOErrorEvent_toString::Method
    = &Instances::fl_events::IOErrorEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

IOErrorEvent::IOErrorEvent(InstanceTraits::Traits &t) :
    ErrorEvent(t), Text(GetVM().GetStringManager().GetBuiltin(AS3Builtin_empty_)) {
}

void IOErrorEvent::textGet(ASString &result) {
    result = Text;
}

void IOErrorEvent::textSet(const Value &result, const ASString &value) {
    Text = value;
}

void IOErrorEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void IOErrorEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[4] = {
        Value(vm.GetStringManager().CreateConstString("IOErrorEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("text")),
    };
    formatToString(value, 4, params);
    value.Convert2String(result);
}

SPtr<Event> IOErrorEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *IOErrorEvent::GetEventClass() const {
    return GetVM().GetClass("flash.events.IOErrorEvent", GetVM().GetCurrentAppDomain());
}

SPtr<Event> IOErrorEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    IOErrorEvent *copy = static_cast<IOErrorEvent *>(event.GetPtr());
    copy->Text = Text;
    return event;
}

void IOErrorEvent::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    Event::AS3Constructor(auiValue, apValue);
    if (auiValue >= 4)
        apValue[3].Convert2String(Text);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *IOErrorEvent::tit[5] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo IOErrorEvent::ti[4] = {
    {TFunc_Instances_IOErrorEvent_textGet::Func, &IOErrorEvent::tit[0], "text", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_IOErrorEvent_textSet::Func, &IOErrorEvent::tit[1], "text", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_IOErrorEvent_clone::Func, &IOErrorEvent::tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_IOErrorEvent_toString::Func, &IOErrorEvent::tit[4], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

IOErrorEvent::IOErrorEvent(VM &vm, const ClassInfo &ci) : fl_events::ErrorEvent(vm, ci) {}

void IOErrorEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<IOErrorEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

IOErrorEvent::IOErrorEvent(ClassTraits::Traits &t) :
    Class(t), IO_ERROR("ioError") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo IOErrorEvent::mi[1] = {
    {"IO_ERROR", NULL, offsetof(Classes::fl_events::IOErrorEvent, IO_ERROR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

IOErrorEvent::IOErrorEvent(VM &vm, const ClassInfo &ci) : fl_events::ErrorEvent(vm, ci) {}

Pickable<Traits> IOErrorEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IOErrorEvent(vm, AS3::fl_events::IOErrorEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::IOErrorEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo IOErrorEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::IOErrorEvent::InstanceType),
    0, 1, 4, 0,
    "IOErrorEvent", "flash.events", &AS3::fl_events::ErrorEventTI,
    TypeInfo::None
};

const ClassInfo IOErrorEventCI = {
    &IOErrorEventTI,
    ClassTraits::fl_events::IOErrorEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::IOErrorEvent::mi,
    InstanceTraits::fl_events::IOErrorEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_altKeyGet, bool>
    TFunc_Instances_KeyboardEvent_altKeyGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_altKeySet, const Value, bool>
    TFunc_Instances_KeyboardEvent_altKeySet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_charCodeGet, unsigned long>
    TFunc_Instances_KeyboardEvent_charCodeGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_charCodeSet, const Value, unsigned long>
    TFunc_Instances_KeyboardEvent_charCodeSet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_commandKeyGet, bool>
    TFunc_Instances_KeyboardEvent_commandKeyGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_commandKeySet, const Value, bool>
    TFunc_Instances_KeyboardEvent_commandKeySet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_controlKeyGet, bool>
    TFunc_Instances_KeyboardEvent_controlKeyGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_controlKeySet, const Value, bool>
    TFunc_Instances_KeyboardEvent_controlKeySet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_ctrlKeyGet, bool>
    TFunc_Instances_KeyboardEvent_ctrlKeyGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_ctrlKeySet, const Value, bool>
    TFunc_Instances_KeyboardEvent_ctrlKeySet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_keyCodeGet, unsigned long>
    TFunc_Instances_KeyboardEvent_keyCodeGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_keyCodeSet, const Value, unsigned long>
    TFunc_Instances_KeyboardEvent_keyCodeSet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_keyLocationGet, unsigned long>
    TFunc_Instances_KeyboardEvent_keyLocationGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_keyLocationSet, const Value,
                    unsigned long> TFunc_Instances_KeyboardEvent_keyLocationSet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_shiftKeyGet, bool>
    TFunc_Instances_KeyboardEvent_shiftKeyGet;
typedef ThunkFunc1<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_shiftKeySet, const Value, bool>
    TFunc_Instances_KeyboardEvent_shiftKeySet;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_KeyboardEvent_clone;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_toString, ASString>
    TFunc_Instances_KeyboardEvent_toString;
typedef ThunkFunc0<Instances::fl_events::KeyboardEvent, Instances::fl_events::KeyboardEvent::mid_updateAfterEvent, const Value>
    TFunc_Instances_KeyboardEvent_updateAfterEvent;

template <> const TFunc_Instances_KeyboardEvent_altKeyGet::TMethod TFunc_Instances_KeyboardEvent_altKeyGet::Method
    = &Instances::fl_events::KeyboardEvent::altKeyGet;
template <> const TFunc_Instances_KeyboardEvent_altKeySet::TMethod TFunc_Instances_KeyboardEvent_altKeySet::Method
    = &Instances::fl_events::KeyboardEvent::altKeySet;
template <> const TFunc_Instances_KeyboardEvent_charCodeGet::TMethod TFunc_Instances_KeyboardEvent_charCodeGet::Method
    = &Instances::fl_events::KeyboardEvent::charCodeGet;
template <> const TFunc_Instances_KeyboardEvent_charCodeSet::TMethod TFunc_Instances_KeyboardEvent_charCodeSet::Method
    = &Instances::fl_events::KeyboardEvent::charCodeSet;
template <> const TFunc_Instances_KeyboardEvent_commandKeyGet::TMethod TFunc_Instances_KeyboardEvent_commandKeyGet::Method
    = &Instances::fl_events::KeyboardEvent::commandKeyGet;
template <> const TFunc_Instances_KeyboardEvent_commandKeySet::TMethod TFunc_Instances_KeyboardEvent_commandKeySet::Method
    = &Instances::fl_events::KeyboardEvent::commandKeySet;
template <> const TFunc_Instances_KeyboardEvent_controlKeyGet::TMethod TFunc_Instances_KeyboardEvent_controlKeyGet::Method
    = &Instances::fl_events::KeyboardEvent::controlKeyGet;
template <> const TFunc_Instances_KeyboardEvent_controlKeySet::TMethod TFunc_Instances_KeyboardEvent_controlKeySet::Method
    = &Instances::fl_events::KeyboardEvent::controlKeySet;
template <> const TFunc_Instances_KeyboardEvent_ctrlKeyGet::TMethod TFunc_Instances_KeyboardEvent_ctrlKeyGet::Method
    = &Instances::fl_events::KeyboardEvent::ctrlKeyGet;
template <> const TFunc_Instances_KeyboardEvent_ctrlKeySet::TMethod TFunc_Instances_KeyboardEvent_ctrlKeySet::Method
    = &Instances::fl_events::KeyboardEvent::ctrlKeySet;
template <> const TFunc_Instances_KeyboardEvent_keyCodeGet::TMethod TFunc_Instances_KeyboardEvent_keyCodeGet::Method
    = &Instances::fl_events::KeyboardEvent::keyCodeGet;
template <> const TFunc_Instances_KeyboardEvent_keyCodeSet::TMethod TFunc_Instances_KeyboardEvent_keyCodeSet::Method
    = &Instances::fl_events::KeyboardEvent::keyCodeSet;
template <> const TFunc_Instances_KeyboardEvent_keyLocationGet::TMethod TFunc_Instances_KeyboardEvent_keyLocationGet::Method
    = &Instances::fl_events::KeyboardEvent::keyLocationGet;
template <> const TFunc_Instances_KeyboardEvent_keyLocationSet::TMethod TFunc_Instances_KeyboardEvent_keyLocationSet::Method
    = &Instances::fl_events::KeyboardEvent::keyLocationSet;
template <> const TFunc_Instances_KeyboardEvent_shiftKeyGet::TMethod TFunc_Instances_KeyboardEvent_shiftKeyGet::Method
    = &Instances::fl_events::KeyboardEvent::shiftKeyGet;
template <> const TFunc_Instances_KeyboardEvent_shiftKeySet::TMethod TFunc_Instances_KeyboardEvent_shiftKeySet::Method
    = &Instances::fl_events::KeyboardEvent::shiftKeySet;
template <> const TFunc_Instances_KeyboardEvent_clone::TMethod TFunc_Instances_KeyboardEvent_clone::Method
    = &Instances::fl_events::KeyboardEvent::clone;
template <> const TFunc_Instances_KeyboardEvent_toString::TMethod TFunc_Instances_KeyboardEvent_toString::Method
    = &Instances::fl_events::KeyboardEvent::toString;
template <> const TFunc_Instances_KeyboardEvent_updateAfterEvent::TMethod TFunc_Instances_KeyboardEvent_updateAfterEvent::Method
    = &Instances::fl_events::KeyboardEvent::updateAfterEvent;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void KeyboardEvent::altKeyGet(bool &result) {
    result = (EvtId.KeysState.States & 4) ? true : false;
}

void KeyboardEvent::altKeySet(const Value &result, bool value) {
    if (value)
        EvtId.KeysState.States |= 4;
    else
        EvtId.KeysState.States &= ~0x4;
}

void KeyboardEvent::charCodeGet(unsigned long &result) {
    result = EvtId.AsciiCode;
}

void KeyboardEvent::charCodeSet(const Value &result, unsigned long value) {
    EvtId.AsciiCode = static_cast<unsigned char>(value);
}

void KeyboardEvent::commandKeyGet(bool &result) {
    result = (EvtId.KeysState.States & 2) ? true : false;
}

void KeyboardEvent::commandKeySet(const Value &result, bool value) {
    if (value)
        EvtId.KeysState.States |= 2;
    else
        EvtId.KeysState.States &= ~0x2;
}

void KeyboardEvent::controlKeyGet(bool &result) {
    result = (EvtId.KeysState.States & 2) ? true : false;
}

void KeyboardEvent::controlKeySet(const Value &result, bool value) {
    if (value)
        EvtId.KeysState.States |= 2;
    else
        EvtId.KeysState.States &= ~0x2;
}

void KeyboardEvent::ctrlKeyGet(bool &result) {
    result = (EvtId.KeysState.States & 2) ? true : false;
}

void KeyboardEvent::ctrlKeySet(const Value &result, bool value) {
    if (value)
        EvtId.KeysState.States |= 2;
    else
        EvtId.KeysState.States &= ~0x2;
}

void KeyboardEvent::keyCodeGet(unsigned long &result) {
    result = EvtId.KeyCode;
}

void KeyboardEvent::keyCodeSet(const Value &result, unsigned long value) {
    EvtId.KeyCode = value;
}

void KeyboardEvent::keyLocationGet(unsigned long &result) {
    if (KeyLocation < 0) {
        // Shift, control and alt are the keys that exist twice.
        if (EvtId.KeysState.States & 7)
            KeyLocation = (EvtId.KeysState.States & 0x40) ? 2 : 1;
        else
            KeyLocation = 0;
    }
    result = KeyLocation;
}

void KeyboardEvent::keyLocationSet(const Value &result, unsigned long value) {
    KeyLocation = value;
}

void KeyboardEvent::shiftKeyGet(bool &result) {
    result = (EvtId.KeysState.States & 1) != 0;
}

void KeyboardEvent::shiftKeySet(const Value &result, bool value) {
    if (value)
        EvtId.KeysState.States |= 1;
    else
        EvtId.KeysState.States &= ~0x1;
}

void KeyboardEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void KeyboardEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[11] = {
        Value(vm.GetStringManager().CreateConstString("KeyboardEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("charCode")),
        Value(vm.GetStringManager().CreateConstString("keyCode")),
        Value(vm.GetStringManager().CreateConstString("keyLocation")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
    };
    formatToString(value, 11, params);
    value.Convert2String(result);
}

void KeyboardEvent::updateAfterEvent(const Value &) {
    WARN_NOT_IMPLEMENTED("KeyboardEvent::updateAfterEvent");
}

SPtr<Event> KeyboardEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void KeyboardEvent::SetEventId(const EventId &evtId) {
    EvtId = evtId;
    if (!EvtId.AsciiCode)
        EvtId.AsciiCode = EvtId.ConvertKeyCodeToAscii();
}

Object *KeyboardEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).KeyboardEventClass;
}

SPtr<Event> KeyboardEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    KeyboardEvent *copy = static_cast<KeyboardEvent *>(event.GetPtr());
    copy->EvtId = EvtId;
    copy->KeyLocation = KeyLocation;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *KeyboardEvent::tit[27] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
    NULL,
};

const ThunkInfo KeyboardEvent::ti[19] = {
    {TFunc_Instances_KeyboardEvent_altKeyGet::Func, &KeyboardEvent::tit[0], "altKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_altKeySet::Func, &KeyboardEvent::tit[1], "altKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_charCodeGet::Func, &KeyboardEvent::tit[3], "charCode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_charCodeSet::Func, &KeyboardEvent::tit[4], "charCode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_commandKeyGet::Func, &KeyboardEvent::tit[6], "commandKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_KeyboardEvent_commandKeySet::Func, &KeyboardEvent::tit[7], "commandKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_KeyboardEvent_controlKeyGet::Func, &KeyboardEvent::tit[9], "controlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_KeyboardEvent_controlKeySet::Func, &KeyboardEvent::tit[10], "controlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_KeyboardEvent_ctrlKeyGet::Func, &KeyboardEvent::tit[12], "ctrlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_ctrlKeySet::Func, &KeyboardEvent::tit[13], "ctrlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_keyCodeGet::Func, &KeyboardEvent::tit[15], "keyCode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_keyCodeSet::Func, &KeyboardEvent::tit[16], "keyCode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_keyLocationGet::Func, &KeyboardEvent::tit[18], "keyLocation", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_KeyboardEvent_keyLocationSet::Func, &KeyboardEvent::tit[19], "keyLocation", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_KeyboardEvent_shiftKeyGet::Func, &KeyboardEvent::tit[21], "shiftKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_shiftKeySet::Func, &KeyboardEvent::tit[22], "shiftKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_clone::Func, &KeyboardEvent::tit[24], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_toString::Func, &KeyboardEvent::tit[25], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_KeyboardEvent_updateAfterEvent::Func, &KeyboardEvent::tit[26], "updateAfterEvent", NULL, Abc::NS_Public, CT_Method,
     0, 0, 0, 0, NULL},
};

KeyboardEvent::KeyboardEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void KeyboardEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<KeyboardEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

KeyboardEvent::KeyboardEvent(ClassTraits::Traits &t) :
    Class(t), KEY_DOWN("keyDown"), KEY_UP("keyUp") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo KeyboardEvent::mi[2] = {
    {"KEY_DOWN", NULL, offsetof(Classes::fl_events::KeyboardEvent, KEY_DOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEY_UP", NULL, offsetof(Classes::fl_events::KeyboardEvent, KEY_UP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

KeyboardEvent::KeyboardEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> KeyboardEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) KeyboardEvent(vm, AS3::fl_events::KeyboardEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::KeyboardEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo KeyboardEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::KeyboardEvent::InstanceType),
    0, 2, 19, 0,
    "KeyboardEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo KeyboardEventCI = {
    &KeyboardEventTI,
    ClassTraits::fl_events::KeyboardEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::KeyboardEvent::mi,
    InstanceTraits::fl_events::KeyboardEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_altKeyGet, bool>
    TFunc_Instances_MouseEvent_altKeyGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_altKeySet, const Value, bool>
    TFunc_Instances_MouseEvent_altKeySet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_buttonDownGet, bool>
    TFunc_Instances_MouseEvent_buttonDownGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_buttonDownSet, const Value, bool>
    TFunc_Instances_MouseEvent_buttonDownSet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_clickCountGet, long>
    TFunc_Instances_MouseEvent_clickCountGet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_commandKeyGet, bool>
    TFunc_Instances_MouseEvent_commandKeyGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_commandKeySet, const Value, bool>
    TFunc_Instances_MouseEvent_commandKeySet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_controlKeyGet, bool>
    TFunc_Instances_MouseEvent_controlKeyGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_controlKeySet, const Value, bool>
    TFunc_Instances_MouseEvent_controlKeySet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_ctrlKeyGet, bool>
    TFunc_Instances_MouseEvent_ctrlKeyGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_ctrlKeySet, const Value, bool>
    TFunc_Instances_MouseEvent_ctrlKeySet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_deltaGet, long>
    TFunc_Instances_MouseEvent_deltaGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_deltaSet, const Value, long>
    TFunc_Instances_MouseEvent_deltaSet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_localXGet, double>
    TFunc_Instances_MouseEvent_localXGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_localXSet, const Value, double>
    TFunc_Instances_MouseEvent_localXSet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_localYGet, double>
    TFunc_Instances_MouseEvent_localYGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_localYSet, const Value, double>
    TFunc_Instances_MouseEvent_localYSet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_relatedObjectGet,
                    SPtr<Instances::fl_display::InteractiveObject>> TFunc_Instances_MouseEvent_relatedObjectGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_relatedObjectSet, const Value,
                    Instances::fl_display::InteractiveObject *> TFunc_Instances_MouseEvent_relatedObjectSet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_shiftKeyGet, bool>
    TFunc_Instances_MouseEvent_shiftKeyGet;
typedef ThunkFunc1<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_shiftKeySet, const Value, bool>
    TFunc_Instances_MouseEvent_shiftKeySet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_stageXGet, double>
    TFunc_Instances_MouseEvent_stageXGet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_stageYGet, double>
    TFunc_Instances_MouseEvent_stageYGet;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_MouseEvent_clone;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_toString, ASString>
    TFunc_Instances_MouseEvent_toString;
typedef ThunkFunc0<Instances::fl_events::MouseEvent, Instances::fl_events::MouseEvent::mid_updateAfterEvent, const Value>
    TFunc_Instances_MouseEvent_updateAfterEvent;

template <> const TFunc_Instances_MouseEvent_altKeyGet::TMethod TFunc_Instances_MouseEvent_altKeyGet::Method
    = &Instances::fl_events::MouseEvent::altKeyGet;
template <> const TFunc_Instances_MouseEvent_altKeySet::TMethod TFunc_Instances_MouseEvent_altKeySet::Method
    = &Instances::fl_events::MouseEvent::altKeySet;
template <> const TFunc_Instances_MouseEvent_buttonDownGet::TMethod TFunc_Instances_MouseEvent_buttonDownGet::Method
    = &Instances::fl_events::MouseEvent::buttonDownGet;
template <> const TFunc_Instances_MouseEvent_buttonDownSet::TMethod TFunc_Instances_MouseEvent_buttonDownSet::Method
    = &Instances::fl_events::MouseEvent::buttonDownSet;
template <> const TFunc_Instances_MouseEvent_clickCountGet::TMethod TFunc_Instances_MouseEvent_clickCountGet::Method
    = &Instances::fl_events::MouseEvent::clickCountGet;
template <> const TFunc_Instances_MouseEvent_commandKeyGet::TMethod TFunc_Instances_MouseEvent_commandKeyGet::Method
    = &Instances::fl_events::MouseEvent::commandKeyGet;
template <> const TFunc_Instances_MouseEvent_commandKeySet::TMethod TFunc_Instances_MouseEvent_commandKeySet::Method
    = &Instances::fl_events::MouseEvent::commandKeySet;
template <> const TFunc_Instances_MouseEvent_controlKeyGet::TMethod TFunc_Instances_MouseEvent_controlKeyGet::Method
    = &Instances::fl_events::MouseEvent::controlKeyGet;
template <> const TFunc_Instances_MouseEvent_controlKeySet::TMethod TFunc_Instances_MouseEvent_controlKeySet::Method
    = &Instances::fl_events::MouseEvent::controlKeySet;
template <> const TFunc_Instances_MouseEvent_ctrlKeyGet::TMethod TFunc_Instances_MouseEvent_ctrlKeyGet::Method
    = &Instances::fl_events::MouseEvent::ctrlKeyGet;
template <> const TFunc_Instances_MouseEvent_ctrlKeySet::TMethod TFunc_Instances_MouseEvent_ctrlKeySet::Method
    = &Instances::fl_events::MouseEvent::ctrlKeySet;
template <> const TFunc_Instances_MouseEvent_deltaGet::TMethod TFunc_Instances_MouseEvent_deltaGet::Method
    = &Instances::fl_events::MouseEvent::deltaGet;
template <> const TFunc_Instances_MouseEvent_deltaSet::TMethod TFunc_Instances_MouseEvent_deltaSet::Method
    = &Instances::fl_events::MouseEvent::deltaSet;
template <> const TFunc_Instances_MouseEvent_localXGet::TMethod TFunc_Instances_MouseEvent_localXGet::Method
    = &Instances::fl_events::MouseEvent::localXGet;
template <> const TFunc_Instances_MouseEvent_localXSet::TMethod TFunc_Instances_MouseEvent_localXSet::Method
    = &Instances::fl_events::MouseEvent::localXSet;
template <> const TFunc_Instances_MouseEvent_localYGet::TMethod TFunc_Instances_MouseEvent_localYGet::Method
    = &Instances::fl_events::MouseEvent::localYGet;
template <> const TFunc_Instances_MouseEvent_localYSet::TMethod TFunc_Instances_MouseEvent_localYSet::Method
    = &Instances::fl_events::MouseEvent::localYSet;
template <> const TFunc_Instances_MouseEvent_relatedObjectGet::TMethod TFunc_Instances_MouseEvent_relatedObjectGet::Method
    = &Instances::fl_events::MouseEvent::relatedObjectGet;
template <> const TFunc_Instances_MouseEvent_relatedObjectSet::TMethod TFunc_Instances_MouseEvent_relatedObjectSet::Method
    = &Instances::fl_events::MouseEvent::relatedObjectSet;
template <> const TFunc_Instances_MouseEvent_shiftKeyGet::TMethod TFunc_Instances_MouseEvent_shiftKeyGet::Method
    = &Instances::fl_events::MouseEvent::shiftKeyGet;
template <> const TFunc_Instances_MouseEvent_shiftKeySet::TMethod TFunc_Instances_MouseEvent_shiftKeySet::Method
    = &Instances::fl_events::MouseEvent::shiftKeySet;
template <> const TFunc_Instances_MouseEvent_stageXGet::TMethod TFunc_Instances_MouseEvent_stageXGet::Method
    = &Instances::fl_events::MouseEvent::stageXGet;
template <> const TFunc_Instances_MouseEvent_stageYGet::TMethod TFunc_Instances_MouseEvent_stageYGet::Method
    = &Instances::fl_events::MouseEvent::stageYGet;
template <> const TFunc_Instances_MouseEvent_clone::TMethod TFunc_Instances_MouseEvent_clone::Method
    = &Instances::fl_events::MouseEvent::clone;
template <> const TFunc_Instances_MouseEvent_toString::TMethod TFunc_Instances_MouseEvent_toString::Method
    = &Instances::fl_events::MouseEvent::toString;
template <> const TFunc_Instances_MouseEvent_updateAfterEvent::TMethod TFunc_Instances_MouseEvent_updateAfterEvent::Method
    = &Instances::fl_events::MouseEvent::updateAfterEvent;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

MouseEvent::MouseEvent(InstanceTraits::Traits &t) : Event(t) {
    AltKey = CtrlKey = ShiftKey = false;
    Delta = 0;
    LocalX = LocalY = 0.0;
    ButtonsMask = 0;
}

void MouseEvent::altKeyGet(bool &result) {
    result = AltKey;
}

void MouseEvent::altKeySet(const Value &result, bool value) {
    AltKey = value;
}

void MouseEvent::buttonDownGet(bool &result) {
    result = (ButtonsMask & 1) != 0;
}

void MouseEvent::buttonDownSet(const Value &result, bool value) {
    if (value)
        ButtonsMask |= 1;
    else
        ButtonsMask &= ~0x1;
}

void MouseEvent::clickCountGet(long &) {
    WARN_NOT_IMPLEMENTED("MouseEvent::clickCountGet");
}

void MouseEvent::commandKeyGet(bool &result) {
    result = CtrlKey;
}

void MouseEvent::commandKeySet(const Value &result, bool value) {
    CtrlKey = value;
}

void MouseEvent::controlKeyGet(bool &result) {
    result = CtrlKey;
}

void MouseEvent::controlKeySet(const Value &result, bool value) {
    CtrlKey = value;
}

void MouseEvent::ctrlKeyGet(bool &result) {
    result = CtrlKey;
}

void MouseEvent::ctrlKeySet(const Value &result, bool value) {
    CtrlKey = value;
}

void MouseEvent::deltaGet(long &result) {
    result = Delta;
}

void MouseEvent::deltaSet(const Value &result, long value) {
    Delta = value;
}

void MouseEvent::localXGet(double &result) {
    result = LocalX * 0.05;
}

void MouseEvent::localXSet(const Value &result, double value) {
    LocalX = value * 20.0;
}

void MouseEvent::localYGet(double &result) {
    result = LocalY * 0.05;
}

void MouseEvent::localYSet(const Value &result, double value) {
    LocalY = value * 20.0;
}

void MouseEvent::relatedObjectGet(SPtr<fl_display::InteractiveObject> &result) {
    result = RelatedObj;
}

void MouseEvent::relatedObjectSet(const Value &result, fl_display::InteractiveObject *value) {
    RelatedObj = value;
}

void MouseEvent::shiftKeyGet(bool &result) {
    result = ShiftKey;
}

void MouseEvent::shiftKeySet(const Value &result, bool value) {
    ShiftKey = value;
}

void MouseEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void MouseEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[14] = {
        Value(vm.GetStringManager().CreateConstString("MouseEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("delta")),
    };
    formatToString(value, 14, params);
    value.Convert2String(result);
}

void MouseEvent::updateAfterEvent(const Value &) {
    WARN_NOT_IMPLEMENTED("MouseEvent::updateAfterEvent");
}

SPtr<fl_display::InteractiveObject> MouseEvent::relatedObjectGet() {
    SPtr<fl_display::InteractiveObject> result;
    relatedObjectGet(result);
    return result;
}

SPtr<Event> MouseEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void MouseEvent::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, RelatedObj, op);
}

Object *MouseEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).MouseEventClass;
}

SPtr<Event> MouseEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    MouseEvent *copy = static_cast<MouseEvent *>(event.GetPtr());
    copy->AltKey = AltKey;
    copy->CtrlKey = CtrlKey;
    copy->ShiftKey = ShiftKey;
    copy->Delta = Delta;
    copy->RelatedObj = RelatedObj;
    copy->LocalX = LocalX;
    copy->LocalY = LocalY;
    copy->ButtonsMask = ButtonsMask;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *MouseEvent::tit[36] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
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
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_display::InteractiveObjectTI,
    NULL, &AS3::fl_display::InteractiveObjectTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
    NULL,
};

const ThunkInfo MouseEvent::ti[26] = {
    {TFunc_Instances_MouseEvent_altKeyGet::Func, &MouseEvent::tit[0], "altKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_altKeySet::Func, &MouseEvent::tit[1], "altKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_buttonDownGet::Func, &MouseEvent::tit[3], "buttonDown", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_buttonDownSet::Func, &MouseEvent::tit[4], "buttonDown", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_clickCountGet::Func, &MouseEvent::tit[6], "clickCount", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_commandKeyGet::Func, &MouseEvent::tit[7], "commandKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_commandKeySet::Func, &MouseEvent::tit[8], "commandKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_controlKeyGet::Func, &MouseEvent::tit[10], "controlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_controlKeySet::Func, &MouseEvent::tit[11], "controlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_ctrlKeyGet::Func, &MouseEvent::tit[13], "ctrlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_ctrlKeySet::Func, &MouseEvent::tit[14], "ctrlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_deltaGet::Func, &MouseEvent::tit[16], "delta", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_deltaSet::Func, &MouseEvent::tit[17], "delta", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_localXGet::Func, &MouseEvent::tit[19], "localX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_localXSet::Func, &MouseEvent::tit[20], "localX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_localYGet::Func, &MouseEvent::tit[22], "localY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_localYSet::Func, &MouseEvent::tit[23], "localY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_relatedObjectGet::Func, &MouseEvent::tit[25], "relatedObject", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_MouseEvent_relatedObjectSet::Func, &MouseEvent::tit[26], "relatedObject", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_MouseEvent_shiftKeyGet::Func, &MouseEvent::tit[28], "shiftKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_shiftKeySet::Func, &MouseEvent::tit[29], "shiftKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_stageXGet::Func, &MouseEvent::tit[31], "stageX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_stageYGet::Func, &MouseEvent::tit[32], "stageY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_clone::Func, &MouseEvent::tit[33], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_toString::Func, &MouseEvent::tit[34], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_MouseEvent_updateAfterEvent::Func, &MouseEvent::tit[35], "updateAfterEvent", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

MouseEvent::MouseEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void MouseEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<MouseEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

MouseEvent::MouseEvent(ClassTraits::Traits &t) :
    Class(t), CLICK("click"), CONTEXT_MENU("contextMenu"), DOUBLE_CLICK("doubleClick"), MIDDLE_CLICK("middleClick"),
    MIDDLE_MOUSE_DOWN("middleMouseDown"), MIDDLE_MOUSE_UP("middleMouseUp"), MOUSE_DOWN("mouseDown"), MOUSE_MOVE("mouseMove"),
    MOUSE_OUT("mouseOut"), MOUSE_OVER("mouseOver"), MOUSE_UP("mouseUp"), MOUSE_WHEEL("mouseWheel"), RIGHT_CLICK("rightClick"),
    RIGHT_MOUSE_DOWN("rightMouseDown"), RIGHT_MOUSE_UP("rightMouseUp"), ROLL_OUT("rollOut"), ROLL_OVER("rollOver") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo MouseEvent::mi[17] = {
    {"CLICK", NULL, offsetof(Classes::fl_events::MouseEvent, CLICK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"CONTEXT_MENU", NULL, offsetof(Classes::fl_events::MouseEvent, CONTEXT_MENU), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DOUBLE_CLICK", NULL, offsetof(Classes::fl_events::MouseEvent, DOUBLE_CLICK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MIDDLE_CLICK", NULL, offsetof(Classes::fl_events::MouseEvent, MIDDLE_CLICK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MIDDLE_MOUSE_DOWN", NULL, offsetof(Classes::fl_events::MouseEvent, MIDDLE_MOUSE_DOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MIDDLE_MOUSE_UP", NULL, offsetof(Classes::fl_events::MouseEvent, MIDDLE_MOUSE_UP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_DOWN", NULL, offsetof(Classes::fl_events::MouseEvent, MOUSE_DOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_MOVE", NULL, offsetof(Classes::fl_events::MouseEvent, MOUSE_MOVE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_OUT", NULL, offsetof(Classes::fl_events::MouseEvent, MOUSE_OUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_OVER", NULL, offsetof(Classes::fl_events::MouseEvent, MOUSE_OVER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_UP", NULL, offsetof(Classes::fl_events::MouseEvent, MOUSE_UP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MOUSE_WHEEL", NULL, offsetof(Classes::fl_events::MouseEvent, MOUSE_WHEEL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RIGHT_CLICK", NULL, offsetof(Classes::fl_events::MouseEvent, RIGHT_CLICK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RIGHT_MOUSE_DOWN", NULL, offsetof(Classes::fl_events::MouseEvent, RIGHT_MOUSE_DOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RIGHT_MOUSE_UP", NULL, offsetof(Classes::fl_events::MouseEvent, RIGHT_MOUSE_UP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ROLL_OUT", NULL, offsetof(Classes::fl_events::MouseEvent, ROLL_OUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ROLL_OVER", NULL, offsetof(Classes::fl_events::MouseEvent, ROLL_OVER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

MouseEvent::MouseEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> MouseEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MouseEvent(vm, AS3::fl_events::MouseEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::MouseEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo MouseEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::MouseEvent::InstanceType),
    0, 17, 26, 0,
    "MouseEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo MouseEventCI = {
    &MouseEventTI,
    ClassTraits::fl_events::MouseEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::MouseEvent::mi,
    InstanceTraits::fl_events::MouseEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::NetStatusEvent, Instances::fl_events::NetStatusEvent::mid_infoGet, SPtr<Instances::fl::Object>>
    TFunc_Instances_NetStatusEvent_infoGet;
typedef ThunkFunc1<Instances::fl_events::NetStatusEvent, Instances::fl_events::NetStatusEvent::mid_infoSet, const Value, const Value &>
    TFunc_Instances_NetStatusEvent_infoSet;
typedef ThunkFunc0<Instances::fl_events::NetStatusEvent, Instances::fl_events::NetStatusEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_NetStatusEvent_clone;
typedef ThunkFunc0<Instances::fl_events::NetStatusEvent, Instances::fl_events::NetStatusEvent::mid_toString, ASString>
    TFunc_Instances_NetStatusEvent_toString;

template <> const TFunc_Instances_NetStatusEvent_infoGet::TMethod TFunc_Instances_NetStatusEvent_infoGet::Method
    = &Instances::fl_events::NetStatusEvent::infoGet;
template <> const TFunc_Instances_NetStatusEvent_infoSet::TMethod TFunc_Instances_NetStatusEvent_infoSet::Method
    = &Instances::fl_events::NetStatusEvent::infoSet;
template <> const TFunc_Instances_NetStatusEvent_clone::TMethod TFunc_Instances_NetStatusEvent_clone::Method
    = &Instances::fl_events::NetStatusEvent::clone;
template <> const TFunc_Instances_NetStatusEvent_toString::TMethod TFunc_Instances_NetStatusEvent_toString::Method
    = &Instances::fl_events::NetStatusEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

NetStatusEvent::NetStatusEvent(InstanceTraits::Traits &t) :
    Event(t), Code(GetStringManager().CreateEmptyString()), Level(GetStringManager().CreateEmptyString()) {
}

void NetStatusEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

SPtr<Event> NetStatusEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void NetStatusEvent::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    Event::AS3Constructor(auiValue, apValue);
    if (auiValue >= 4)
        apValue[3].Convert2String(Code);
    if (auiValue >= 5)
        apValue[4].Convert2String(Level);
}

SPtr<Event> NetStatusEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    NetStatusEvent *copy = static_cast<NetStatusEvent *>(event.GetPtr());
    copy->Code = Code;
    copy->Level = Level;
    return event;
}

const char *NetStatusEvent::GetEventName() const {
    return "NetStatusEvent";
}

Object *NetStatusEvent::GetEventClass() const {
    return GetVM().GetClass("flash.events.NetStatusEvent", GetVM().GetCurrentAppDomain());
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *NetStatusEvent::tit[5] = {
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo NetStatusEvent::ti[4] = {
    {TFunc_Instances_NetStatusEvent_infoGet::Func, &NetStatusEvent::tit[0], "info", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetStatusEvent_infoSet::Func, &NetStatusEvent::tit[1], "info", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_NetStatusEvent_clone::Func, &NetStatusEvent::tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_NetStatusEvent_toString::Func, &NetStatusEvent::tit[4], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

NetStatusEvent::NetStatusEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void NetStatusEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<NetStatusEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

NetStatusEvent::NetStatusEvent(ClassTraits::Traits &t) :
    Class(t), NET_STATUS("netStatus") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo NetStatusEvent::mi[1] = {
    {"NET_STATUS", NULL, offsetof(Classes::fl_events::NetStatusEvent, NET_STATUS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

NetStatusEvent::NetStatusEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> NetStatusEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) NetStatusEvent(vm, AS3::fl_events::NetStatusEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::NetStatusEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo NetStatusEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::NetStatusEvent::InstanceType),
    0, 1, 4, 0,
    "NetStatusEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo NetStatusEventCI = {
    &NetStatusEventTI,
    ClassTraits::fl_events::NetStatusEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::NetStatusEvent::mi,
    InstanceTraits::fl_events::NetStatusEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::ProgressEvent, Instances::fl_events::ProgressEvent::mid_bytesLoadedGet, double>
    TFunc_Instances_ProgressEvent_bytesLoadedGet;
typedef ThunkFunc1<Instances::fl_events::ProgressEvent, Instances::fl_events::ProgressEvent::mid_bytesLoadedSet, const Value, double>
    TFunc_Instances_ProgressEvent_bytesLoadedSet;
typedef ThunkFunc0<Instances::fl_events::ProgressEvent, Instances::fl_events::ProgressEvent::mid_bytesTotalGet, double>
    TFunc_Instances_ProgressEvent_bytesTotalGet;
typedef ThunkFunc1<Instances::fl_events::ProgressEvent, Instances::fl_events::ProgressEvent::mid_bytesTotalSet, const Value, double>
    TFunc_Instances_ProgressEvent_bytesTotalSet;
typedef ThunkFunc0<Instances::fl_events::ProgressEvent, Instances::fl_events::ProgressEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_ProgressEvent_clone;
typedef ThunkFunc0<Instances::fl_events::ProgressEvent, Instances::fl_events::ProgressEvent::mid_toString, ASString>
    TFunc_Instances_ProgressEvent_toString;

template <> const TFunc_Instances_ProgressEvent_bytesLoadedGet::TMethod TFunc_Instances_ProgressEvent_bytesLoadedGet::Method
    = &Instances::fl_events::ProgressEvent::bytesLoadedGet;
template <> const TFunc_Instances_ProgressEvent_bytesLoadedSet::TMethod TFunc_Instances_ProgressEvent_bytesLoadedSet::Method
    = &Instances::fl_events::ProgressEvent::bytesLoadedSet;
template <> const TFunc_Instances_ProgressEvent_bytesTotalGet::TMethod TFunc_Instances_ProgressEvent_bytesTotalGet::Method
    = &Instances::fl_events::ProgressEvent::bytesTotalGet;
template <> const TFunc_Instances_ProgressEvent_bytesTotalSet::TMethod TFunc_Instances_ProgressEvent_bytesTotalSet::Method
    = &Instances::fl_events::ProgressEvent::bytesTotalSet;
template <> const TFunc_Instances_ProgressEvent_clone::TMethod TFunc_Instances_ProgressEvent_clone::Method
    = &Instances::fl_events::ProgressEvent::clone;
template <> const TFunc_Instances_ProgressEvent_toString::TMethod TFunc_Instances_ProgressEvent_toString::Method
    = &Instances::fl_events::ProgressEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

ProgressEvent::ProgressEvent(InstanceTraits::Traits &t) : Event(t) {
    BytesLoaded = BytesTotal = 0;
}

void ProgressEvent::bytesLoadedGet(double &result) {
    result = static_cast<double>(BytesLoaded);
}

void ProgressEvent::bytesLoadedSet(const Value &result, double value) {
    BytesLoaded = static_cast<UPInt>(value);
}

void ProgressEvent::bytesTotalGet(double &result) {
    result = static_cast<double>(BytesTotal);
}

void ProgressEvent::bytesTotalSet(const Value &result, double value) {
    BytesTotal = static_cast<UPInt>(value);
}

void ProgressEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void ProgressEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[7] = {
        Value(vm.GetStringManager().CreateConstString("ProgressEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("bytesLoaded")),
        Value(vm.GetStringManager().CreateConstString("bytesTotal")),
    };
    formatToString(value, 7, params);
    value.Convert2String(result);
}

SPtr<Event> ProgressEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *ProgressEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).ProgressEventClass;
}

SPtr<Event> ProgressEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    ProgressEvent *copy = static_cast<ProgressEvent *>(event.GetPtr());
    copy->BytesLoaded = BytesLoaded;
    copy->BytesTotal = BytesTotal;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *ProgressEvent::tit[8] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo ProgressEvent::ti[6] = {
    {TFunc_Instances_ProgressEvent_bytesLoadedGet::Func, &ProgressEvent::tit[0], "bytesLoaded", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_ProgressEvent_bytesLoadedSet::Func, &ProgressEvent::tit[1], "bytesLoaded", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_ProgressEvent_bytesTotalGet::Func, &ProgressEvent::tit[3], "bytesTotal", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_ProgressEvent_bytesTotalSet::Func, &ProgressEvent::tit[4], "bytesTotal", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_ProgressEvent_clone::Func, &ProgressEvent::tit[6], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ProgressEvent_toString::Func, &ProgressEvent::tit[7], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

ProgressEvent::ProgressEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void ProgressEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ProgressEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

ProgressEvent::ProgressEvent(ClassTraits::Traits &t) :
    Class(t), PROGRESS("progress"), SOCKET_DATA("socketData") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo ProgressEvent::mi[2] = {
    {"PROGRESS", NULL, offsetof(Classes::fl_events::ProgressEvent, PROGRESS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SOCKET_DATA", NULL, offsetof(Classes::fl_events::ProgressEvent, SOCKET_DATA), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

ProgressEvent::ProgressEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> ProgressEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ProgressEvent(vm, AS3::fl_events::ProgressEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::ProgressEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo ProgressEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::ProgressEvent::InstanceType),
    0, 2, 6, 0,
    "ProgressEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo ProgressEventCI = {
    &ProgressEventTI,
    ClassTraits::fl_events::ProgressEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::ProgressEvent::mi,
    InstanceTraits::fl_events::ProgressEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

SecurityErrorEvent::SecurityErrorEvent(ClassTraits::Traits &t) :
    Class(t), SECURITY_ERROR("securityError") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo SecurityErrorEvent::mi[1] = {
    {"SECURITY_ERROR", NULL, offsetof(Classes::fl_events::SecurityErrorEvent, SECURITY_ERROR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

SecurityErrorEvent::SecurityErrorEvent(VM &vm, const ClassInfo &ci) : fl_events::ErrorEvent(vm, ci) {}

Pickable<Traits> SecurityErrorEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SecurityErrorEvent(vm, AS3::fl_events::SecurityErrorEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::SecurityErrorEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *SecurityErrorEvent_tit[2] = {
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo SecurityErrorEvent_ti[2] = {
    {&ThunkInfo::EmptyFunc, &SecurityErrorEvent_tit[0], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &SecurityErrorEvent_tit[1], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo SecurityErrorEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::SecurityErrorEvent::InstanceType),
    0, 1, 2, 0,
    "SecurityErrorEvent", "flash.events", &AS3::fl_events::ErrorEventTI,
    TypeInfo::None
};

const ClassInfo SecurityErrorEventCI = {
    &SecurityErrorEventTI,
    ClassTraits::fl_events::SecurityErrorEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::SecurityErrorEvent::mi,
    InstanceTraits::fl_events::SecurityErrorEvent_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

StageOrientation::StageOrientation(ClassTraits::Traits &t) :
    Class(t), DEFAULT("default"), ROTATED_LEFT("rotatedLeft"), ROTATED_RIGHT("rotatedRight"), UNKNOWN("unknown"),
    UPSIDE_DOWN("upsideDown") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo StageOrientation::mi[5] = {
    {"DEFAULT", NULL, offsetof(Classes::fl_events::StageOrientation, DEFAULT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ROTATED_LEFT", NULL, offsetof(Classes::fl_events::StageOrientation, ROTATED_LEFT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ROTATED_RIGHT", NULL, offsetof(Classes::fl_events::StageOrientation, ROTATED_RIGHT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"UNKNOWN", NULL, offsetof(Classes::fl_events::StageOrientation, UNKNOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"UPSIDE_DOWN", NULL, offsetof(Classes::fl_events::StageOrientation, UPSIDE_DOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

StageOrientation::StageOrientation(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> StageOrientation::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StageOrientation(vm, AS3::fl_events::StageOrientationCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::StageOrientationCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo StageOrientationTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_events::StageOrientation::InstanceType),
    0, 5, 0, 0,
    "StageOrientation", "flash.events", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo StageOrientationCI = {
    &StageOrientationTI,
    ClassTraits::fl_events::StageOrientation::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::StageOrientation::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::StatusEvent, Instances::fl_events::StatusEvent::mid_codeGet, ASString>
    TFunc_Instances_StatusEvent_codeGet;
typedef ThunkFunc1<Instances::fl_events::StatusEvent, Instances::fl_events::StatusEvent::mid_codeSet, const Value, const ASString &>
    TFunc_Instances_StatusEvent_codeSet;
typedef ThunkFunc0<Instances::fl_events::StatusEvent, Instances::fl_events::StatusEvent::mid_levelGet, ASString>
    TFunc_Instances_StatusEvent_levelGet;
typedef ThunkFunc1<Instances::fl_events::StatusEvent, Instances::fl_events::StatusEvent::mid_levelSet, const Value, const ASString &>
    TFunc_Instances_StatusEvent_levelSet;
typedef ThunkFunc0<Instances::fl_events::StatusEvent, Instances::fl_events::StatusEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_StatusEvent_clone;
typedef ThunkFunc0<Instances::fl_events::StatusEvent, Instances::fl_events::StatusEvent::mid_toString, ASString>
    TFunc_Instances_StatusEvent_toString;

template <> const TFunc_Instances_StatusEvent_codeGet::TMethod TFunc_Instances_StatusEvent_codeGet::Method
    = &Instances::fl_events::StatusEvent::codeGet;
template <> const TFunc_Instances_StatusEvent_codeSet::TMethod TFunc_Instances_StatusEvent_codeSet::Method
    = &Instances::fl_events::StatusEvent::codeSet;
template <> const TFunc_Instances_StatusEvent_levelGet::TMethod TFunc_Instances_StatusEvent_levelGet::Method
    = &Instances::fl_events::StatusEvent::levelGet;
template <> const TFunc_Instances_StatusEvent_levelSet::TMethod TFunc_Instances_StatusEvent_levelSet::Method
    = &Instances::fl_events::StatusEvent::levelSet;
template <> const TFunc_Instances_StatusEvent_clone::TMethod TFunc_Instances_StatusEvent_clone::Method
    = &Instances::fl_events::StatusEvent::clone;
template <> const TFunc_Instances_StatusEvent_toString::TMethod TFunc_Instances_StatusEvent_toString::Method
    = &Instances::fl_events::StatusEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

StatusEvent::StatusEvent(InstanceTraits::Traits &t) :
    Event(t), Code(GetStringManager().CreateEmptyString()), Level(GetStringManager().CreateEmptyString()) {
}

void StatusEvent::codeGet(ASString &result) {
    result = Code;
}

void StatusEvent::codeSet(const Value &result, const ASString &value) {
    Code = value;
}

void StatusEvent::levelGet(ASString &result) {
    result = Level;
}

void StatusEvent::levelSet(const Value &result, const ASString &value) {
    Level = value;
}

void StatusEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void StatusEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[7] = {
        Value(vm.GetStringManager().CreateConstString("StatusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("code")),
        Value(vm.GetStringManager().CreateConstString("level")),
    };
    formatToString(value, 7, params);
    value.Convert2String(result);
}

SPtr<Event> StatusEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *StatusEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).TextEventClass;
}

SPtr<Event> StatusEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    StatusEvent *copy = static_cast<StatusEvent *>(event.GetPtr());
    copy->Code = Code;
    copy->Level = Level;
    return event;
}

void StatusEvent::SetCode(wchar_t code) {
    Code = GetStringManager().CreateString(&code, 1);
}

void StatusEvent::SetCode(const wchar_t *code) {
    Code = GetStringManager().CreateString(code);
}

void StatusEvent::SetLevel(wchar_t level) {
    Level = GetStringManager().CreateString(&level, 1);
}

void StatusEvent::SetLevel(const wchar_t *level) {
    Level = GetStringManager().CreateString(level);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *StatusEvent::tit[8] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo StatusEvent::ti[6] = {
    {TFunc_Instances_StatusEvent_codeGet::Func, &StatusEvent::tit[0], "code", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_StatusEvent_codeSet::Func, &StatusEvent::tit[1], "code", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_StatusEvent_levelGet::Func, &StatusEvent::tit[3], "level", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_StatusEvent_levelSet::Func, &StatusEvent::tit[4], "level", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_StatusEvent_clone::Func, &StatusEvent::tit[6], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_StatusEvent_toString::Func, &StatusEvent::tit[7], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

StatusEvent::StatusEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void StatusEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<StatusEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

StatusEvent::StatusEvent(ClassTraits::Traits &t) :
    Class(t), STATUS("status") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo StatusEvent::mi[1] = {
    {"STATUS", NULL, offsetof(Classes::fl_events::StatusEvent, STATUS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

StatusEvent::StatusEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> StatusEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StatusEvent(vm, AS3::fl_events::StatusEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::StatusEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo StatusEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::StatusEvent::InstanceType),
    0, 1, 6, 0,
    "StatusEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo StatusEventCI = {
    &StatusEventTI,
    ClassTraits::fl_events::StatusEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::StatusEvent::mi,
    InstanceTraits::fl_events::StatusEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

SyncEvent::SyncEvent(ClassTraits::Traits &t) :
    Class(t), SYNC("sync") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo SyncEvent::mi[1] = {
    {"SYNC", NULL, offsetof(Classes::fl_events::SyncEvent, SYNC), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

SyncEvent::SyncEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> SyncEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SyncEvent(vm, AS3::fl_events::SyncEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::SyncEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *SyncEvent_tit[5] = {
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo SyncEvent_ti[4] = {
    {&ThunkInfo::EmptyFunc, &SyncEvent_tit[0], "changeList", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &SyncEvent_tit[1], "changeList", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &SyncEvent_tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &SyncEvent_tit[4], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo SyncEventTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_events::SyncEvent::InstanceType),
    0, 1, 4, 0,
    "SyncEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo SyncEventCI = {
    &SyncEventTI,
    ClassTraits::fl_events::SyncEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::SyncEvent::mi,
    InstanceTraits::fl_events::SyncEvent_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::TextEvent, Instances::fl_events::TextEvent::mid_textGet, ASString>
    TFunc_Instances_TextEvent_textGet;
typedef ThunkFunc1<Instances::fl_events::TextEvent, Instances::fl_events::TextEvent::mid_textSet, const Value, const ASString &>
    TFunc_Instances_TextEvent_textSet;
typedef ThunkFunc0<Instances::fl_events::TextEvent, Instances::fl_events::TextEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_TextEvent_clone;
typedef ThunkFunc0<Instances::fl_events::TextEvent, Instances::fl_events::TextEvent::mid_toString, ASString>
    TFunc_Instances_TextEvent_toString;

template <> const TFunc_Instances_TextEvent_textGet::TMethod TFunc_Instances_TextEvent_textGet::Method
    = &Instances::fl_events::TextEvent::textGet;
template <> const TFunc_Instances_TextEvent_textSet::TMethod TFunc_Instances_TextEvent_textSet::Method
    = &Instances::fl_events::TextEvent::textSet;
template <> const TFunc_Instances_TextEvent_clone::TMethod TFunc_Instances_TextEvent_clone::Method
    = &Instances::fl_events::TextEvent::clone;
template <> const TFunc_Instances_TextEvent_toString::TMethod TFunc_Instances_TextEvent_toString::Method
    = &Instances::fl_events::TextEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

TextEvent::TextEvent(InstanceTraits::Traits &t) : Event(t), Text(GetStringManager().CreateEmptyString()) {
}

void TextEvent::textGet(ASString &result) {
    result = Text;
}

void TextEvent::textSet(const Value &result, const ASString &value) {
    Text = value;
}

void TextEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void TextEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[6] = {
        Value(vm.GetStringManager().CreateConstString("TextEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text")),
    };
    formatToString(value, 6, params);
    value.Convert2String(result);
}

SPtr<Event> TextEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *TextEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).TextEventClass;
}

SPtr<Event> TextEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    TextEvent *copy = static_cast<TextEvent *>(event.GetPtr());
    copy->Text = Text;
    return event;
}

void TextEvent::SetText(wchar_t text) {
    Text = GetStringManager().CreateString(&text, 1);
}

void TextEvent::SetText(const wchar_t *text) {
    Text = GetStringManager().CreateString(text);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *TextEvent::tit[5] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo TextEvent::ti[4] = {
    {TFunc_Instances_TextEvent_textGet::Func, &TextEvent::tit[0], "text", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextEvent_textSet::Func, &TextEvent::tit[1], "text", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextEvent_clone::Func, &TextEvent::tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextEvent_toString::Func, &TextEvent::tit[4], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

TextEvent::TextEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void TextEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TextEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

TextEvent::TextEvent(ClassTraits::Traits &t) :
    Class(t), LINK("link"), TEXT_INPUT("textInput") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo TextEvent::mi[2] = {
    {"LINK", NULL, offsetof(Classes::fl_events::TextEvent, LINK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TEXT_INPUT", NULL, offsetof(Classes::fl_events::TextEvent, TEXT_INPUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextEvent::TextEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> TextEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextEvent(vm, AS3::fl_events::TextEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::TextEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo TextEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::TextEvent::InstanceType),
    0, 2, 4, 0,
    "TextEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo TextEventCI = {
    &TextEventTI,
    ClassTraits::fl_events::TextEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::TextEvent::mi,
    InstanceTraits::fl_events::TextEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::TimerEvent, Instances::fl_events::TimerEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_TimerEvent_clone;
typedef ThunkFunc0<Instances::fl_events::TimerEvent, Instances::fl_events::TimerEvent::mid_toString, ASString>
    TFunc_Instances_TimerEvent_toString;
typedef ThunkFunc0<Instances::fl_events::TimerEvent, Instances::fl_events::TimerEvent::mid_updateAfterEvent, const Value>
    TFunc_Instances_TimerEvent_updateAfterEvent;

template <> const TFunc_Instances_TimerEvent_clone::TMethod TFunc_Instances_TimerEvent_clone::Method
    = &Instances::fl_events::TimerEvent::clone;
template <> const TFunc_Instances_TimerEvent_toString::TMethod TFunc_Instances_TimerEvent_toString::Method
    = &Instances::fl_events::TimerEvent::toString;
template <> const TFunc_Instances_TimerEvent_updateAfterEvent::TMethod TFunc_Instances_TimerEvent_updateAfterEvent::Method
    = &Instances::fl_events::TimerEvent::updateAfterEvent;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

TimerEvent::TimerEvent(InstanceTraits::Traits &t) : Event(t) {}

void TimerEvent::clone(SPtr<Event> &arSPtr) {
    Event::clone(arSPtr);
}

void TimerEvent::toString(ASString &result) {
    Event::toString(result);
}

void TimerEvent::updateAfterEvent(const Value &) {
    WARN_NOT_IMPLEMENTED("TimerEvent::updateAfterEvent");
}

SPtr<Event> TimerEvent::clone() {
    SPtr<Event> result;
    Event::clone(result);
    return result;
}

Object *TimerEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).TimerEventClass;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *TimerEvent::tit[3] = {
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
    NULL,
};

const ThunkInfo TimerEvent::ti[3] = {
    {TFunc_Instances_TimerEvent_clone::Func, &TimerEvent::tit[0], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TimerEvent_toString::Func, &TimerEvent::tit[1], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TimerEvent_updateAfterEvent::Func, &TimerEvent::tit[2], "updateAfterEvent", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

TimerEvent::TimerEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void TimerEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TimerEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

TimerEvent::TimerEvent(ClassTraits::Traits &t) :
    Class(t), TIMER("timer"), TIMER_COMPLETE("timerComplete") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo TimerEvent::mi[2] = {
    {"TIMER", NULL, offsetof(Classes::fl_events::TimerEvent, TIMER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TIMER_COMPLETE", NULL, offsetof(Classes::fl_events::TimerEvent, TIMER_COMPLETE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TimerEvent::TimerEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> TimerEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TimerEvent(vm, AS3::fl_events::TimerEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::TimerEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo TimerEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::TimerEvent::InstanceType),
    0, 2, 3, 0,
    "TimerEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo TimerEventCI = {
    &TimerEventTI,
    ClassTraits::fl_events::TimerEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::TimerEvent::mi,
    InstanceTraits::fl_events::TimerEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_altKeyGet, bool>
    TFunc_Instances_GestureEvent_altKeyGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_altKeySet, const Value, bool>
    TFunc_Instances_GestureEvent_altKeySet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_commandKeyGet, bool>
    TFunc_Instances_GestureEvent_commandKeyGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_commandKeySet, const Value, bool>
    TFunc_Instances_GestureEvent_commandKeySet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_controlKeyGet, bool>
    TFunc_Instances_GestureEvent_controlKeyGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_controlKeySet, const Value, bool>
    TFunc_Instances_GestureEvent_controlKeySet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_ctrlKeyGet, bool>
    TFunc_Instances_GestureEvent_ctrlKeyGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_ctrlKeySet, const Value, bool>
    TFunc_Instances_GestureEvent_ctrlKeySet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_localXGet, double>
    TFunc_Instances_GestureEvent_localXGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_localXSet, const Value, double>
    TFunc_Instances_GestureEvent_localXSet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_localYGet, double>
    TFunc_Instances_GestureEvent_localYGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_localYSet, const Value, double>
    TFunc_Instances_GestureEvent_localYSet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_phaseGet, ASString>
    TFunc_Instances_GestureEvent_phaseGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_phaseSet, const Value, const ASString &>
    TFunc_Instances_GestureEvent_phaseSet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_shiftKeyGet, bool>
    TFunc_Instances_GestureEvent_shiftKeyGet;
typedef ThunkFunc1<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_shiftKeySet, const Value, bool>
    TFunc_Instances_GestureEvent_shiftKeySet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_stageXGet, double>
    TFunc_Instances_GestureEvent_stageXGet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_stageYGet, double>
    TFunc_Instances_GestureEvent_stageYGet;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_GestureEvent_clone;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_toString, ASString>
    TFunc_Instances_GestureEvent_toString;
typedef ThunkFunc0<Instances::fl_events::GestureEvent, Instances::fl_events::GestureEvent::mid_updateAfterEvent, const Value>
    TFunc_Instances_GestureEvent_updateAfterEvent;

template <> const TFunc_Instances_GestureEvent_altKeyGet::TMethod TFunc_Instances_GestureEvent_altKeyGet::Method
    = &Instances::fl_events::GestureEvent::altKeyGet;
template <> const TFunc_Instances_GestureEvent_altKeySet::TMethod TFunc_Instances_GestureEvent_altKeySet::Method
    = &Instances::fl_events::GestureEvent::altKeySet;
template <> const TFunc_Instances_GestureEvent_commandKeyGet::TMethod TFunc_Instances_GestureEvent_commandKeyGet::Method
    = &Instances::fl_events::GestureEvent::commandKeyGet;
template <> const TFunc_Instances_GestureEvent_commandKeySet::TMethod TFunc_Instances_GestureEvent_commandKeySet::Method
    = &Instances::fl_events::GestureEvent::commandKeySet;
template <> const TFunc_Instances_GestureEvent_controlKeyGet::TMethod TFunc_Instances_GestureEvent_controlKeyGet::Method
    = &Instances::fl_events::GestureEvent::controlKeyGet;
template <> const TFunc_Instances_GestureEvent_controlKeySet::TMethod TFunc_Instances_GestureEvent_controlKeySet::Method
    = &Instances::fl_events::GestureEvent::controlKeySet;
template <> const TFunc_Instances_GestureEvent_ctrlKeyGet::TMethod TFunc_Instances_GestureEvent_ctrlKeyGet::Method
    = &Instances::fl_events::GestureEvent::ctrlKeyGet;
template <> const TFunc_Instances_GestureEvent_ctrlKeySet::TMethod TFunc_Instances_GestureEvent_ctrlKeySet::Method
    = &Instances::fl_events::GestureEvent::ctrlKeySet;
template <> const TFunc_Instances_GestureEvent_localXGet::TMethod TFunc_Instances_GestureEvent_localXGet::Method
    = &Instances::fl_events::GestureEvent::localXGet;
template <> const TFunc_Instances_GestureEvent_localXSet::TMethod TFunc_Instances_GestureEvent_localXSet::Method
    = &Instances::fl_events::GestureEvent::localXSet;
template <> const TFunc_Instances_GestureEvent_localYGet::TMethod TFunc_Instances_GestureEvent_localYGet::Method
    = &Instances::fl_events::GestureEvent::localYGet;
template <> const TFunc_Instances_GestureEvent_localYSet::TMethod TFunc_Instances_GestureEvent_localYSet::Method
    = &Instances::fl_events::GestureEvent::localYSet;
template <> const TFunc_Instances_GestureEvent_phaseGet::TMethod TFunc_Instances_GestureEvent_phaseGet::Method
    = &Instances::fl_events::GestureEvent::phaseGet;
template <> const TFunc_Instances_GestureEvent_phaseSet::TMethod TFunc_Instances_GestureEvent_phaseSet::Method
    = &Instances::fl_events::GestureEvent::phaseSet;
template <> const TFunc_Instances_GestureEvent_shiftKeyGet::TMethod TFunc_Instances_GestureEvent_shiftKeyGet::Method
    = &Instances::fl_events::GestureEvent::shiftKeyGet;
template <> const TFunc_Instances_GestureEvent_shiftKeySet::TMethod TFunc_Instances_GestureEvent_shiftKeySet::Method
    = &Instances::fl_events::GestureEvent::shiftKeySet;
template <> const TFunc_Instances_GestureEvent_stageXGet::TMethod TFunc_Instances_GestureEvent_stageXGet::Method
    = &Instances::fl_events::GestureEvent::stageXGet;
template <> const TFunc_Instances_GestureEvent_stageYGet::TMethod TFunc_Instances_GestureEvent_stageYGet::Method
    = &Instances::fl_events::GestureEvent::stageYGet;
template <> const TFunc_Instances_GestureEvent_clone::TMethod TFunc_Instances_GestureEvent_clone::Method
    = &Instances::fl_events::GestureEvent::clone;
template <> const TFunc_Instances_GestureEvent_toString::TMethod TFunc_Instances_GestureEvent_toString::Method
    = &Instances::fl_events::GestureEvent::toString;
template <> const TFunc_Instances_GestureEvent_updateAfterEvent::TMethod TFunc_Instances_GestureEvent_updateAfterEvent::Method
    = &Instances::fl_events::GestureEvent::updateAfterEvent;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

GestureEvent::GestureEvent(InstanceTraits::Traits &t) : Event(t) {
    AltKey = CtrlKey = ShiftKey = CommandKey = ControlKey = false;
    LocalX = LocalY = 0.0;
    StageX = StageY = 0.0;
    Phase = Phase_All;
    LocalInitialized = false;
}

void GestureEvent::altKeyGet(bool &result) {
    result = AltKey;
}

void GestureEvent::altKeySet(const Value &result, bool value) {
    AltKey = value;
}

void GestureEvent::commandKeyGet(bool &result) {
    result = CommandKey;
}

void GestureEvent::commandKeySet(const Value &result, bool value) {
    CommandKey = value;
}

void GestureEvent::controlKeyGet(bool &result) {
    result = ControlKey;
}

void GestureEvent::controlKeySet(const Value &result, bool value) {
    ControlKey = value;
}

void GestureEvent::ctrlKeyGet(bool &result) {
    result = CtrlKey;
}

void GestureEvent::ctrlKeySet(const Value &result, bool value) {
    CtrlKey = value;
}

void GestureEvent::localXGet(double &result) {
    InitLocalCoords();
    result = LocalX * 0.05;
}

void GestureEvent::localXSet(const Value &result, double value) {
    InitLocalCoords();
    LocalX = value * 20.0;
}

void GestureEvent::localYGet(double &result) {
    InitLocalCoords();
    result = LocalY * 0.05;
}

void GestureEvent::localYSet(const Value &result, double value) {
    InitLocalCoords();
    LocalY = value * 20.0;
}

void GestureEvent::shiftKeyGet(bool &result) {
    result = ShiftKey;
}

void GestureEvent::shiftKeySet(const Value &result, bool value) {
    ShiftKey = value;
}

void GestureEvent::stageXGet(double &result) {
    result = StageX * 0.05;
}

void GestureEvent::stageYGet(double &result) {
    result = StageY * 0.05;
}

void GestureEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void GestureEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[14] = {
        Value(vm.GetStringManager().CreateConstString("GestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey")),
    };
    formatToString(value, 14, params);
    value.Convert2String(result);
}

void GestureEvent::updateAfterEvent(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::GestureEvent::updateAfterEvent");
}

SPtr<Event> GestureEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *GestureEvent::GetEventClass() const {
    return 0;
}

SPtr<Event> GestureEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    GestureEvent *copy = static_cast<GestureEvent *>(event.GetPtr());
    copy->AltKey = AltKey;
    copy->CtrlKey = CtrlKey;
    copy->ShiftKey = ShiftKey;
    copy->CommandKey = CommandKey;
    copy->ControlKey = ControlKey;
    copy->LocalX = LocalX;
    copy->LocalY = LocalY;
    copy->StageX = StageX;
    copy->StageY = StageY;
    copy->Phase = Phase;
    copy->LocalInitialized = LocalInitialized;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *GestureEvent::tit[29] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
    NULL,
};

const ThunkInfo GestureEvent::ti[21] = {
    {TFunc_Instances_GestureEvent_altKeyGet::Func, &GestureEvent::tit[0], "altKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_altKeySet::Func, &GestureEvent::tit[1], "altKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_commandKeyGet::Func, &GestureEvent::tit[3], "commandKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_commandKeySet::Func, &GestureEvent::tit[4], "commandKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_controlKeyGet::Func, &GestureEvent::tit[6], "controlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_controlKeySet::Func, &GestureEvent::tit[7], "controlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_ctrlKeyGet::Func, &GestureEvent::tit[9], "ctrlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_ctrlKeySet::Func, &GestureEvent::tit[10], "ctrlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_localXGet::Func, &GestureEvent::tit[12], "localX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_localXSet::Func, &GestureEvent::tit[13], "localX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_localYGet::Func, &GestureEvent::tit[15], "localY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_localYSet::Func, &GestureEvent::tit[16], "localY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_phaseGet::Func, &GestureEvent::tit[18], "phase", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_phaseSet::Func, &GestureEvent::tit[19], "phase", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_shiftKeyGet::Func, &GestureEvent::tit[21], "shiftKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_shiftKeySet::Func, &GestureEvent::tit[22], "shiftKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_stageXGet::Func, &GestureEvent::tit[24], "stageX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_stageYGet::Func, &GestureEvent::tit[25], "stageY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_clone::Func, &GestureEvent::tit[26], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_toString::Func, &GestureEvent::tit[27], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GestureEvent_updateAfterEvent::Func, &GestureEvent::tit[28], "updateAfterEvent", NULL, Abc::NS_Public, CT_Method, 0,
     0, 0, 0, NULL},
};

GestureEvent::GestureEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void GestureEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<GestureEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

GestureEvent::GestureEvent(ClassTraits::Traits &t) :
    Class(t), GESTURE_TWO_FINGER_TAP("gestureTwoFingerTap") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo GestureEvent::mi[1] = {
    {"GESTURE_TWO_FINGER_TAP", NULL, offsetof(Classes::fl_events::GestureEvent, GESTURE_TWO_FINGER_TAP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

GestureEvent::GestureEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> GestureEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GestureEvent(vm, AS3::fl_events::GestureEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::GestureEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo GestureEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::GestureEvent::InstanceType),
    0, 1, 21, 0,
    "GestureEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo GestureEventCI = {
    &GestureEventTI,
    ClassTraits::fl_events::GestureEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::GestureEvent::mi,
    InstanceTraits::fl_events::GestureEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_offsetXGet, double>
    TFunc_Instances_TransformGestureEvent_offsetXGet;
typedef ThunkFunc1<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_offsetXSet,
                    const Value, double> TFunc_Instances_TransformGestureEvent_offsetXSet;
typedef ThunkFunc0<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_offsetYGet, double>
    TFunc_Instances_TransformGestureEvent_offsetYGet;
typedef ThunkFunc1<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_offsetYSet,
                    const Value, double> TFunc_Instances_TransformGestureEvent_offsetYSet;
typedef ThunkFunc0<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_rotationGet, double>
    TFunc_Instances_TransformGestureEvent_rotationGet;
typedef ThunkFunc1<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_rotationSet,
                    const Value, double> TFunc_Instances_TransformGestureEvent_rotationSet;
typedef ThunkFunc0<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_scaleXGet, double>
    TFunc_Instances_TransformGestureEvent_scaleXGet;
typedef ThunkFunc1<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_scaleXSet, const Value,
                    double> TFunc_Instances_TransformGestureEvent_scaleXSet;
typedef ThunkFunc0<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_scaleYGet, double>
    TFunc_Instances_TransformGestureEvent_scaleYGet;
typedef ThunkFunc1<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_scaleYSet, const Value,
                    double> TFunc_Instances_TransformGestureEvent_scaleYSet;
typedef ThunkFunc0<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_TransformGestureEvent_clone;
typedef ThunkFunc0<Instances::fl_events::TransformGestureEvent, Instances::fl_events::TransformGestureEvent::mid_toString, ASString>
    TFunc_Instances_TransformGestureEvent_toString;

template <> const TFunc_Instances_TransformGestureEvent_offsetXGet::TMethod TFunc_Instances_TransformGestureEvent_offsetXGet::Method
    = &Instances::fl_events::TransformGestureEvent::offsetXGet;
template <> const TFunc_Instances_TransformGestureEvent_offsetXSet::TMethod TFunc_Instances_TransformGestureEvent_offsetXSet::Method
    = &Instances::fl_events::TransformGestureEvent::offsetXSet;
template <> const TFunc_Instances_TransformGestureEvent_offsetYGet::TMethod TFunc_Instances_TransformGestureEvent_offsetYGet::Method
    = &Instances::fl_events::TransformGestureEvent::offsetYGet;
template <> const TFunc_Instances_TransformGestureEvent_offsetYSet::TMethod TFunc_Instances_TransformGestureEvent_offsetYSet::Method
    = &Instances::fl_events::TransformGestureEvent::offsetYSet;
template <> const TFunc_Instances_TransformGestureEvent_rotationGet::TMethod TFunc_Instances_TransformGestureEvent_rotationGet::Method
    = &Instances::fl_events::TransformGestureEvent::rotationGet;
template <> const TFunc_Instances_TransformGestureEvent_rotationSet::TMethod TFunc_Instances_TransformGestureEvent_rotationSet::Method
    = &Instances::fl_events::TransformGestureEvent::rotationSet;
template <> const TFunc_Instances_TransformGestureEvent_scaleXGet::TMethod TFunc_Instances_TransformGestureEvent_scaleXGet::Method
    = &Instances::fl_events::TransformGestureEvent::scaleXGet;
template <> const TFunc_Instances_TransformGestureEvent_scaleXSet::TMethod TFunc_Instances_TransformGestureEvent_scaleXSet::Method
    = &Instances::fl_events::TransformGestureEvent::scaleXSet;
template <> const TFunc_Instances_TransformGestureEvent_scaleYGet::TMethod TFunc_Instances_TransformGestureEvent_scaleYGet::Method
    = &Instances::fl_events::TransformGestureEvent::scaleYGet;
template <> const TFunc_Instances_TransformGestureEvent_scaleYSet::TMethod TFunc_Instances_TransformGestureEvent_scaleYSet::Method
    = &Instances::fl_events::TransformGestureEvent::scaleYSet;
template <> const TFunc_Instances_TransformGestureEvent_clone::TMethod TFunc_Instances_TransformGestureEvent_clone::Method
    = &Instances::fl_events::TransformGestureEvent::clone;
template <> const TFunc_Instances_TransformGestureEvent_toString::TMethod TFunc_Instances_TransformGestureEvent_toString::Method
    = &Instances::fl_events::TransformGestureEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

TransformGestureEvent::TransformGestureEvent(InstanceTraits::Traits &t) : GestureEvent(t) {
    LocalOffsetX = LocalOffsetY = 0.0;
    OffsetX = OffsetY = 0.0;
    ScaleX = ScaleY = 1.0;
    Rotation = 0.0;
    LocalInitialized = false;
}

void TransformGestureEvent::offsetXGet(double &result) {
    InitLocalCoords();
    result = LocalOffsetX * 0.05;
}

void TransformGestureEvent::offsetXSet(const Value &result, double value) {
    InitLocalCoords();
    LocalOffsetX = value * 20.0;
}

void TransformGestureEvent::offsetYGet(double &result) {
    InitLocalCoords();
    result = LocalOffsetY * 0.05;
}

void TransformGestureEvent::offsetYSet(const Value &result, double value) {
    InitLocalCoords();
    LocalOffsetY = value * 20.0;
}

void TransformGestureEvent::rotationGet(double &result) {
    result = Rotation;
}

void TransformGestureEvent::rotationSet(const Value &result, double value) {
    Rotation = value;
}

void TransformGestureEvent::scaleXGet(double &result) {
    result = ScaleX;
}

void TransformGestureEvent::scaleXSet(const Value &result, double value) {
    ScaleX = value;
}

void TransformGestureEvent::scaleYGet(double &result) {
    result = ScaleY;
}

void TransformGestureEvent::scaleYSet(const Value &result, double value) {
    ScaleY = value;
}

void TransformGestureEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void TransformGestureEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[19] = {
        Value(vm.GetStringManager().CreateConstString("TransformGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("scaleX")),
        Value(vm.GetStringManager().CreateConstString("scaleY")),
        Value(vm.GetStringManager().CreateConstString("rotation")),
        Value(vm.GetStringManager().CreateConstString("offsetX")),
        Value(vm.GetStringManager().CreateConstString("offsetY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey")),
    };
    formatToString(value, 19, params);
    value.Convert2String(result);
}

SPtr<Event> TransformGestureEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *TransformGestureEvent::GetEventClass() const {
    return 0;
}

SPtr<Event> TransformGestureEvent::Clone() const {
    SPtr<Event> event = GestureEvent::Clone();
    TransformGestureEvent *copy = static_cast<TransformGestureEvent *>(event.GetPtr());
    copy->OffsetX = OffsetX;
    copy->OffsetY = OffsetY;
    copy->ScaleX = ScaleX;
    copy->ScaleY = ScaleY;
    copy->Rotation = Rotation;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *TransformGestureEvent::tit[17] = {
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
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo TransformGestureEvent::ti[12] = {
    {TFunc_Instances_TransformGestureEvent_offsetXGet::Func, &TransformGestureEvent::tit[0], "offsetX", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_offsetXSet::Func, &TransformGestureEvent::tit[1], "offsetX", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_offsetYGet::Func, &TransformGestureEvent::tit[3], "offsetY", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_offsetYSet::Func, &TransformGestureEvent::tit[4], "offsetY", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_rotationGet::Func, &TransformGestureEvent::tit[6], "rotation", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_rotationSet::Func, &TransformGestureEvent::tit[7], "rotation", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_scaleXGet::Func, &TransformGestureEvent::tit[9], "scaleX", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_scaleXSet::Func, &TransformGestureEvent::tit[10], "scaleX", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_scaleYGet::Func, &TransformGestureEvent::tit[12], "scaleY", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_scaleYSet::Func, &TransformGestureEvent::tit[13], "scaleY", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_clone::Func, &TransformGestureEvent::tit[15], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_TransformGestureEvent_toString::Func, &TransformGestureEvent::tit[16], "toString", NULL, Abc::NS_Public, CT_Method,
     0, 0, 0, 0, NULL},
};

TransformGestureEvent::TransformGestureEvent(VM &vm, const ClassInfo &ci) : fl_events::GestureEvent(vm, ci) {}

void TransformGestureEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TransformGestureEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

TransformGestureEvent::TransformGestureEvent(ClassTraits::Traits &t) :
    Class(t), GESTURE_PAN("gesturePan"), GESTURE_ROTATE("gestureRotate"), GESTURE_SWIPE("gestureSwipe"), GESTURE_ZOOM("gestureZoom") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo TransformGestureEvent::mi[4] = {
    {"GESTURE_PAN", NULL, offsetof(Classes::fl_events::TransformGestureEvent, GESTURE_PAN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"GESTURE_ROTATE", NULL, offsetof(Classes::fl_events::TransformGestureEvent, GESTURE_ROTATE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"GESTURE_SWIPE", NULL, offsetof(Classes::fl_events::TransformGestureEvent, GESTURE_SWIPE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"GESTURE_ZOOM", NULL, offsetof(Classes::fl_events::TransformGestureEvent, GESTURE_ZOOM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TransformGestureEvent::TransformGestureEvent(VM &vm, const ClassInfo &ci) : fl_events::GestureEvent(vm, ci) {}

Pickable<Traits> TransformGestureEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TransformGestureEvent(vm, AS3::fl_events::TransformGestureEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::TransformGestureEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo TransformGestureEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::TransformGestureEvent::InstanceType),
    0, 4, 12, 0,
    "TransformGestureEvent", "flash.events", &AS3::fl_events::GestureEventTI,
    TypeInfo::None
};

const ClassInfo TransformGestureEventCI = {
    &TransformGestureEventTI,
    ClassTraits::fl_events::TransformGestureEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::TransformGestureEvent::mi,
    InstanceTraits::fl_events::TransformGestureEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_tapLocalXGet,
                    double> TFunc_Instances_PressAndTapGestureEvent_tapLocalXGet;
typedef ThunkFunc1<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_tapLocalXSet,
                    const Value, double> TFunc_Instances_PressAndTapGestureEvent_tapLocalXSet;
typedef ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_tapLocalYGet,
                    double> TFunc_Instances_PressAndTapGestureEvent_tapLocalYGet;
typedef ThunkFunc1<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_tapLocalYSet,
                    const Value, double> TFunc_Instances_PressAndTapGestureEvent_tapLocalYSet;
typedef ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_tapStageXGet,
                    double> TFunc_Instances_PressAndTapGestureEvent_tapStageXGet;
typedef ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_tapStageYGet,
                    double> TFunc_Instances_PressAndTapGestureEvent_tapStageYGet;
typedef ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_PressAndTapGestureEvent_clone;
typedef ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, Instances::fl_events::PressAndTapGestureEvent::mid_toString, ASString>
    TFunc_Instances_PressAndTapGestureEvent_toString;

template <> const TFunc_Instances_PressAndTapGestureEvent_tapLocalXGet::TMethod TFunc_Instances_PressAndTapGestureEvent_tapLocalXGet::Method
    = &Instances::fl_events::PressAndTapGestureEvent::tapLocalXGet;
template <> const TFunc_Instances_PressAndTapGestureEvent_tapLocalXSet::TMethod TFunc_Instances_PressAndTapGestureEvent_tapLocalXSet::Method
    = &Instances::fl_events::PressAndTapGestureEvent::tapLocalXSet;
template <> const TFunc_Instances_PressAndTapGestureEvent_tapLocalYGet::TMethod TFunc_Instances_PressAndTapGestureEvent_tapLocalYGet::Method
    = &Instances::fl_events::PressAndTapGestureEvent::tapLocalYGet;
template <> const TFunc_Instances_PressAndTapGestureEvent_tapLocalYSet::TMethod TFunc_Instances_PressAndTapGestureEvent_tapLocalYSet::Method
    = &Instances::fl_events::PressAndTapGestureEvent::tapLocalYSet;
template <> const TFunc_Instances_PressAndTapGestureEvent_tapStageXGet::TMethod TFunc_Instances_PressAndTapGestureEvent_tapStageXGet::Method
    = &Instances::fl_events::PressAndTapGestureEvent::tapStageXGet;
template <> const TFunc_Instances_PressAndTapGestureEvent_tapStageYGet::TMethod TFunc_Instances_PressAndTapGestureEvent_tapStageYGet::Method
    = &Instances::fl_events::PressAndTapGestureEvent::tapStageYGet;
template <> const TFunc_Instances_PressAndTapGestureEvent_clone::TMethod TFunc_Instances_PressAndTapGestureEvent_clone::Method
    = &Instances::fl_events::PressAndTapGestureEvent::clone;
template <> const TFunc_Instances_PressAndTapGestureEvent_toString::TMethod TFunc_Instances_PressAndTapGestureEvent_toString::Method
    = &Instances::fl_events::PressAndTapGestureEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

PressAndTapGestureEvent::PressAndTapGestureEvent(InstanceTraits::Traits &t) : GestureEvent(t) {
    TapLocalX = TapLocalY = 0;
    TapStageX = TapStageY = 0;
    LocalInitialized = TapStageSet = false;
}

void PressAndTapGestureEvent::tapLocalXGet(double &result) {
    InitLocalCoords();
    result = TapLocalX * 0.05;
}

void PressAndTapGestureEvent::tapLocalXSet(const Value &result, double value) {
    InitLocalCoords();
    TapLocalX = value * 20.0;
}

void PressAndTapGestureEvent::tapLocalYGet(double &result) {
    InitLocalCoords();
    result = TapLocalY * 0.05;
}

void PressAndTapGestureEvent::tapLocalYSet(const Value &result, double value) {
    InitLocalCoords();
    TapLocalY = value * 20.0;
}

void PressAndTapGestureEvent::tapStageXGet(double &result) {
    result = TapStageX * 0.05;
}

void PressAndTapGestureEvent::tapStageYGet(double &result) {
    result = TapStageY * 0.05;
}

void PressAndTapGestureEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void PressAndTapGestureEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[14] = {
        Value(vm.GetStringManager().CreateConstString("PressAndTapGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("tapLocalX")),
        Value(vm.GetStringManager().CreateConstString("tapLocalY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey")),
    };
    formatToString(value, 14, params);
    value.Convert2String(result);
}

SPtr<Event> PressAndTapGestureEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *PressAndTapGestureEvent::GetEventClass() const {
    return 0;
}

SPtr<Event> PressAndTapGestureEvent::Clone() const {
    SPtr<Event> event = GestureEvent::Clone();
    PressAndTapGestureEvent *copy = static_cast<PressAndTapGestureEvent *>(event.GetPtr());
    copy->TapLocalX = TapLocalX;
    copy->TapLocalY = TapLocalY;
    copy->TapStageX = TapStageX;
    copy->TapStageY = TapStageY;
    copy->LocalInitialized = LocalInitialized;
    copy->TapStageSet = TapStageSet;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *PressAndTapGestureEvent::tit[10] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo PressAndTapGestureEvent::ti[8] = {
    {TFunc_Instances_PressAndTapGestureEvent_tapLocalXGet::Func, &PressAndTapGestureEvent::tit[0], "tapLocalX", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_PressAndTapGestureEvent_tapLocalXSet::Func, &PressAndTapGestureEvent::tit[1], "tapLocalX", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_PressAndTapGestureEvent_tapLocalYGet::Func, &PressAndTapGestureEvent::tit[3], "tapLocalY", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_PressAndTapGestureEvent_tapLocalYSet::Func, &PressAndTapGestureEvent::tit[4], "tapLocalY", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_PressAndTapGestureEvent_tapStageXGet::Func, &PressAndTapGestureEvent::tit[6], "tapStageX", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_PressAndTapGestureEvent_tapStageYGet::Func, &PressAndTapGestureEvent::tit[7], "tapStageY", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_PressAndTapGestureEvent_clone::Func, &PressAndTapGestureEvent::tit[8], "clone", NULL, Abc::NS_Public, CT_Method, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_PressAndTapGestureEvent_toString::Func, &PressAndTapGestureEvent::tit[9], "toString", NULL, Abc::NS_Public,
     CT_Method, 0, 0, 0, 0, NULL},
};

PressAndTapGestureEvent::PressAndTapGestureEvent(VM &vm, const ClassInfo &ci) : fl_events::GestureEvent(vm, ci) {}

void PressAndTapGestureEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<PressAndTapGestureEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

PressAndTapGestureEvent::PressAndTapGestureEvent(ClassTraits::Traits &t) :
    Class(t), GESTURE_PRESS_AND_TAP("gesturePressAndTap") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo PressAndTapGestureEvent::mi[1] = {
    {"GESTURE_PRESS_AND_TAP", NULL, offsetof(Classes::fl_events::PressAndTapGestureEvent, GESTURE_PRESS_AND_TAP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

PressAndTapGestureEvent::PressAndTapGestureEvent(VM &vm, const ClassInfo &ci) : fl_events::GestureEvent(vm, ci) {}

Pickable<Traits> PressAndTapGestureEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) PressAndTapGestureEvent(vm, AS3::fl_events::PressAndTapGestureEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::PressAndTapGestureEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo PressAndTapGestureEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::PressAndTapGestureEvent::InstanceType),
    0, 1, 8, 0,
    "PressAndTapGestureEvent", "flash.events", &AS3::fl_events::GestureEventTI,
    TypeInfo::None
};

const ClassInfo PressAndTapGestureEventCI = {
    &PressAndTapGestureEventTI,
    ClassTraits::fl_events::PressAndTapGestureEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::PressAndTapGestureEvent::mi,
    InstanceTraits::fl_events::PressAndTapGestureEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_altKeyGet, bool>
    TFunc_Instances_TouchEvent_altKeyGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_altKeySet, const Value, bool>
    TFunc_Instances_TouchEvent_altKeySet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_commandKeyGet, bool>
    TFunc_Instances_TouchEvent_commandKeyGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_commandKeySet, const Value, bool>
    TFunc_Instances_TouchEvent_commandKeySet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_controlKeyGet, bool>
    TFunc_Instances_TouchEvent_controlKeyGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_controlKeySet, const Value, bool>
    TFunc_Instances_TouchEvent_controlKeySet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_ctrlKeyGet, bool>
    TFunc_Instances_TouchEvent_ctrlKeyGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_ctrlKeySet, const Value, bool>
    TFunc_Instances_TouchEvent_ctrlKeySet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_isPrimaryTouchPointGet, bool>
    TFunc_Instances_TouchEvent_isPrimaryTouchPointGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_isPrimaryTouchPointSet, const Value, bool>
    TFunc_Instances_TouchEvent_isPrimaryTouchPointSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_isRelatedObjectInaccessibleGet, bool>
    TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_isRelatedObjectInaccessibleSet, const Value,
                    bool> TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_localXGet, double>
    TFunc_Instances_TouchEvent_localXGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_localXSet, const Value, double>
    TFunc_Instances_TouchEvent_localXSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_localYGet, double>
    TFunc_Instances_TouchEvent_localYGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_localYSet, const Value, double>
    TFunc_Instances_TouchEvent_localYSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_pressureGet, double>
    TFunc_Instances_TouchEvent_pressureGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_pressureSet, const Value, double>
    TFunc_Instances_TouchEvent_pressureSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_relatedObjectGet,
                    SPtr<Instances::fl_display::InteractiveObject>> TFunc_Instances_TouchEvent_relatedObjectGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_relatedObjectSet, const Value,
                    Instances::fl_display::InteractiveObject *> TFunc_Instances_TouchEvent_relatedObjectSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_shiftKeyGet, bool>
    TFunc_Instances_TouchEvent_shiftKeyGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_shiftKeySet, const Value, bool>
    TFunc_Instances_TouchEvent_shiftKeySet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_sizeXGet, double>
    TFunc_Instances_TouchEvent_sizeXGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_sizeXSet, const Value, double>
    TFunc_Instances_TouchEvent_sizeXSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_sizeYGet, double>
    TFunc_Instances_TouchEvent_sizeYGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_sizeYSet, const Value, double>
    TFunc_Instances_TouchEvent_sizeYSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_stageXGet, double>
    TFunc_Instances_TouchEvent_stageXGet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_stageYGet, double>
    TFunc_Instances_TouchEvent_stageYGet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_touchPointIDGet, long>
    TFunc_Instances_TouchEvent_touchPointIDGet;
typedef ThunkFunc1<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_touchPointIDSet, const Value, long>
    TFunc_Instances_TouchEvent_touchPointIDSet;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_clone, SPtr<Instances::fl_events::Event>>
    TFunc_Instances_TouchEvent_clone;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_toString, ASString>
    TFunc_Instances_TouchEvent_toString;
typedef ThunkFunc0<Instances::fl_events::TouchEvent, Instances::fl_events::TouchEvent::mid_updateAfterEvent, const Value>
    TFunc_Instances_TouchEvent_updateAfterEvent;

template <> const TFunc_Instances_TouchEvent_altKeyGet::TMethod TFunc_Instances_TouchEvent_altKeyGet::Method
    = &Instances::fl_events::TouchEvent::altKeyGet;
template <> const TFunc_Instances_TouchEvent_altKeySet::TMethod TFunc_Instances_TouchEvent_altKeySet::Method
    = &Instances::fl_events::TouchEvent::altKeySet;
template <> const TFunc_Instances_TouchEvent_commandKeyGet::TMethod TFunc_Instances_TouchEvent_commandKeyGet::Method
    = &Instances::fl_events::TouchEvent::commandKeyGet;
template <> const TFunc_Instances_TouchEvent_commandKeySet::TMethod TFunc_Instances_TouchEvent_commandKeySet::Method
    = &Instances::fl_events::TouchEvent::commandKeySet;
template <> const TFunc_Instances_TouchEvent_controlKeyGet::TMethod TFunc_Instances_TouchEvent_controlKeyGet::Method
    = &Instances::fl_events::TouchEvent::controlKeyGet;
template <> const TFunc_Instances_TouchEvent_controlKeySet::TMethod TFunc_Instances_TouchEvent_controlKeySet::Method
    = &Instances::fl_events::TouchEvent::controlKeySet;
template <> const TFunc_Instances_TouchEvent_ctrlKeyGet::TMethod TFunc_Instances_TouchEvent_ctrlKeyGet::Method
    = &Instances::fl_events::TouchEvent::ctrlKeyGet;
template <> const TFunc_Instances_TouchEvent_ctrlKeySet::TMethod TFunc_Instances_TouchEvent_ctrlKeySet::Method
    = &Instances::fl_events::TouchEvent::ctrlKeySet;
template <> const TFunc_Instances_TouchEvent_isPrimaryTouchPointGet::TMethod TFunc_Instances_TouchEvent_isPrimaryTouchPointGet::Method
    = &Instances::fl_events::TouchEvent::isPrimaryTouchPointGet;
template <> const TFunc_Instances_TouchEvent_isPrimaryTouchPointSet::TMethod TFunc_Instances_TouchEvent_isPrimaryTouchPointSet::Method
    = &Instances::fl_events::TouchEvent::isPrimaryTouchPointSet;
template <> const TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleGet::TMethod TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleGet::Method
    = &Instances::fl_events::TouchEvent::isRelatedObjectInaccessibleGet;
template <> const TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleSet::TMethod TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleSet::Method
    = &Instances::fl_events::TouchEvent::isRelatedObjectInaccessibleSet;
template <> const TFunc_Instances_TouchEvent_localXGet::TMethod TFunc_Instances_TouchEvent_localXGet::Method
    = &Instances::fl_events::TouchEvent::localXGet;
template <> const TFunc_Instances_TouchEvent_localXSet::TMethod TFunc_Instances_TouchEvent_localXSet::Method
    = &Instances::fl_events::TouchEvent::localXSet;
template <> const TFunc_Instances_TouchEvent_localYGet::TMethod TFunc_Instances_TouchEvent_localYGet::Method
    = &Instances::fl_events::TouchEvent::localYGet;
template <> const TFunc_Instances_TouchEvent_localYSet::TMethod TFunc_Instances_TouchEvent_localYSet::Method
    = &Instances::fl_events::TouchEvent::localYSet;
template <> const TFunc_Instances_TouchEvent_pressureGet::TMethod TFunc_Instances_TouchEvent_pressureGet::Method
    = &Instances::fl_events::TouchEvent::pressureGet;
template <> const TFunc_Instances_TouchEvent_pressureSet::TMethod TFunc_Instances_TouchEvent_pressureSet::Method
    = &Instances::fl_events::TouchEvent::pressureSet;
template <> const TFunc_Instances_TouchEvent_relatedObjectGet::TMethod TFunc_Instances_TouchEvent_relatedObjectGet::Method
    = &Instances::fl_events::TouchEvent::relatedObjectGet;
template <> const TFunc_Instances_TouchEvent_relatedObjectSet::TMethod TFunc_Instances_TouchEvent_relatedObjectSet::Method
    = &Instances::fl_events::TouchEvent::relatedObjectSet;
template <> const TFunc_Instances_TouchEvent_shiftKeyGet::TMethod TFunc_Instances_TouchEvent_shiftKeyGet::Method
    = &Instances::fl_events::TouchEvent::shiftKeyGet;
template <> const TFunc_Instances_TouchEvent_shiftKeySet::TMethod TFunc_Instances_TouchEvent_shiftKeySet::Method
    = &Instances::fl_events::TouchEvent::shiftKeySet;
template <> const TFunc_Instances_TouchEvent_sizeXGet::TMethod TFunc_Instances_TouchEvent_sizeXGet::Method
    = &Instances::fl_events::TouchEvent::sizeXGet;
template <> const TFunc_Instances_TouchEvent_sizeXSet::TMethod TFunc_Instances_TouchEvent_sizeXSet::Method
    = &Instances::fl_events::TouchEvent::sizeXSet;
template <> const TFunc_Instances_TouchEvent_sizeYGet::TMethod TFunc_Instances_TouchEvent_sizeYGet::Method
    = &Instances::fl_events::TouchEvent::sizeYGet;
template <> const TFunc_Instances_TouchEvent_sizeYSet::TMethod TFunc_Instances_TouchEvent_sizeYSet::Method
    = &Instances::fl_events::TouchEvent::sizeYSet;
template <> const TFunc_Instances_TouchEvent_stageXGet::TMethod TFunc_Instances_TouchEvent_stageXGet::Method
    = &Instances::fl_events::TouchEvent::stageXGet;
template <> const TFunc_Instances_TouchEvent_stageYGet::TMethod TFunc_Instances_TouchEvent_stageYGet::Method
    = &Instances::fl_events::TouchEvent::stageYGet;
template <> const TFunc_Instances_TouchEvent_touchPointIDGet::TMethod TFunc_Instances_TouchEvent_touchPointIDGet::Method
    = &Instances::fl_events::TouchEvent::touchPointIDGet;
template <> const TFunc_Instances_TouchEvent_touchPointIDSet::TMethod TFunc_Instances_TouchEvent_touchPointIDSet::Method
    = &Instances::fl_events::TouchEvent::touchPointIDSet;
template <> const TFunc_Instances_TouchEvent_clone::TMethod TFunc_Instances_TouchEvent_clone::Method
    = &Instances::fl_events::TouchEvent::clone;
template <> const TFunc_Instances_TouchEvent_toString::TMethod TFunc_Instances_TouchEvent_toString::Method
    = &Instances::fl_events::TouchEvent::toString;
template <> const TFunc_Instances_TouchEvent_updateAfterEvent::TMethod TFunc_Instances_TouchEvent_updateAfterEvent::Method
    = &Instances::fl_events::TouchEvent::updateAfterEvent;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

TouchEvent::TouchEvent(InstanceTraits::Traits &t) : Event(t) {
    AltKey = CtrlKey = ShiftKey = CommandKey = ControlKey = false;
    Pressure = 1.0;
    LocalX = LocalY = SizeX = SizeY = 0.0;
    StageX = StageY = 0.0;
    TouchPointID = 0;
    PrimaryPoint = false;
    LocalInitialized = false;
}

void TouchEvent::altKeyGet(bool &result) {
    result = AltKey;
}

void TouchEvent::altKeySet(const Value &result, bool value) {
    AltKey = value;
}

void TouchEvent::commandKeyGet(bool &result) {
    result = CommandKey;
}

void TouchEvent::commandKeySet(const Value &result, bool value) {
    CommandKey = value;
}

void TouchEvent::controlKeyGet(bool &result) {
    result = ControlKey;
}

void TouchEvent::controlKeySet(const Value &result, bool value) {
    ControlKey = value;
}

void TouchEvent::ctrlKeyGet(bool &result) {
    result = CtrlKey;
}

void TouchEvent::ctrlKeySet(const Value &result, bool value) {
    CtrlKey = value;
}

void TouchEvent::isPrimaryTouchPointGet(bool &result) {
    result = PrimaryPoint;
}

void TouchEvent::isPrimaryTouchPointSet(const Value &result, bool value) {
    PrimaryPoint = value;
}

void TouchEvent::isRelatedObjectInaccessibleGet(bool &result) {
    result = false;
}

void TouchEvent::isRelatedObjectInaccessibleSet(const Value &result, bool value) {}

void TouchEvent::localXGet(double &result) {
    InitLocalCoords();
    result = LocalX * 0.05;
}

void TouchEvent::localXSet(const Value &result, double value) {
    InitLocalCoords();
    LocalX = value * 20.0;
}

void TouchEvent::localYGet(double &result) {
    InitLocalCoords();
    result = LocalY * 0.05;
}

void TouchEvent::localYSet(const Value &result, double value) {
    InitLocalCoords();
    LocalY = value * 20.0;
}

void TouchEvent::pressureGet(double &result) {
    result = Pressure;
}

void TouchEvent::pressureSet(const Value &result, double value) {
    Pressure = value;
}

void TouchEvent::relatedObjectGet(SPtr<fl_display::InteractiveObject> &result) {
    result = RelatedObj;
}

void TouchEvent::relatedObjectSet(const Value &result, fl_display::InteractiveObject *value) {
    RelatedObj = value;
}

void TouchEvent::shiftKeyGet(bool &result) {
    result = ShiftKey;
}

void TouchEvent::shiftKeySet(const Value &result, bool value) {
    ShiftKey = value;
}

void TouchEvent::sizeXGet(double &result) {
    InitLocalCoords();
    result = SizeX * 0.05;
}

void TouchEvent::sizeXSet(const Value &result, double value) {
    InitLocalCoords();
    SizeX = value * 20.0;
}

void TouchEvent::sizeYGet(double &result) {
    InitLocalCoords();
    result = SizeY * 0.05;
}

void TouchEvent::sizeYSet(const Value &result, double value) {
    InitLocalCoords();
    SizeY = value * 20.0;
}

void TouchEvent::stageXGet(double &result) {
    result = StageX * 0.05;
}

void TouchEvent::stageYGet(double &result) {
    result = StageY * 0.05;
}

void TouchEvent::touchPointIDGet(long &result) {
    result = TouchPointID;
}

void TouchEvent::touchPointIDSet(const Value &result, long value) {
    TouchPointID = value;
}

void TouchEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void TouchEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[19] = {
        Value(vm.GetStringManager().CreateConstString("TouchEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("touchPointID")),
        Value(vm.GetStringManager().CreateConstString("isPrimaryTouchPoint")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("sizeX")),
        Value(vm.GetStringManager().CreateConstString("sizeY")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey")),
    };
    formatToString(value, 19, params);
    value.Convert2String(result);
}

void TouchEvent::updateAfterEvent(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::TouchEvent::updateAfterEvent");
}

SPtr<fl_display::InteractiveObject> TouchEvent::relatedObjectGet() {
    SPtr<fl_display::InteractiveObject> result;
    relatedObjectGet(result);
    return result;
}

SPtr<Event> TouchEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void TouchEvent::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, RelatedObj, op);
}

Object *TouchEvent::GetEventClass() const {
    return 0;
}

SPtr<Event> TouchEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    TouchEvent *copy = static_cast<TouchEvent *>(event.GetPtr());
    copy->AltKey = AltKey;
    copy->CtrlKey = CtrlKey;
    copy->ShiftKey = ShiftKey;
    copy->CommandKey = CommandKey;
    copy->ControlKey = ControlKey;
    copy->Pressure = Pressure;
    copy->RelatedObj = RelatedObj;
    copy->LocalX = LocalX;
    copy->LocalY = LocalY;
    copy->StageX = StageX;
    copy->StageY = StageY;
    copy->SizeX = SizeX;
    copy->SizeY = SizeY;
    copy->TouchPointID = TouchPointID;
    copy->PrimaryPoint = PrimaryPoint;
    copy->LocalInitialized = LocalInitialized;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *TouchEvent::tit[47] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_display::InteractiveObjectTI,
    NULL, &AS3::fl_display::InteractiveObjectTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
    NULL,
};

const ThunkInfo TouchEvent::ti[33] = {
    {TFunc_Instances_TouchEvent_altKeyGet::Func, &TouchEvent::tit[0], "altKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_altKeySet::Func, &TouchEvent::tit[1], "altKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_commandKeyGet::Func, &TouchEvent::tit[3], "commandKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_commandKeySet::Func, &TouchEvent::tit[4], "commandKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_controlKeyGet::Func, &TouchEvent::tit[6], "controlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_controlKeySet::Func, &TouchEvent::tit[7], "controlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_ctrlKeyGet::Func, &TouchEvent::tit[9], "ctrlKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_ctrlKeySet::Func, &TouchEvent::tit[10], "ctrlKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_isPrimaryTouchPointGet::Func, &TouchEvent::tit[12], "isPrimaryTouchPoint", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_isPrimaryTouchPointSet::Func, &TouchEvent::tit[13], "isPrimaryTouchPoint", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleGet::Func, &TouchEvent::tit[15], "isRelatedObjectInaccessible", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_isRelatedObjectInaccessibleSet::Func, &TouchEvent::tit[16], "isRelatedObjectInaccessible", NULL,
     Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_localXGet::Func, &TouchEvent::tit[18], "localX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_localXSet::Func, &TouchEvent::tit[19], "localX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_localYGet::Func, &TouchEvent::tit[21], "localY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_localYSet::Func, &TouchEvent::tit[22], "localY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_pressureGet::Func, &TouchEvent::tit[24], "pressure", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_pressureSet::Func, &TouchEvent::tit[25], "pressure", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_relatedObjectGet::Func, &TouchEvent::tit[27], "relatedObject", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_TouchEvent_relatedObjectSet::Func, &TouchEvent::tit[28], "relatedObject", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_TouchEvent_shiftKeyGet::Func, &TouchEvent::tit[30], "shiftKey", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_shiftKeySet::Func, &TouchEvent::tit[31], "shiftKey", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_sizeXGet::Func, &TouchEvent::tit[33], "sizeX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_sizeXSet::Func, &TouchEvent::tit[34], "sizeX", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_sizeYGet::Func, &TouchEvent::tit[36], "sizeY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_sizeYSet::Func, &TouchEvent::tit[37], "sizeY", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_stageXGet::Func, &TouchEvent::tit[39], "stageX", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_stageYGet::Func, &TouchEvent::tit[40], "stageY", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_touchPointIDGet::Func, &TouchEvent::tit[41], "touchPointID", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_TouchEvent_touchPointIDSet::Func, &TouchEvent::tit[42], "touchPointID", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_TouchEvent_clone::Func, &TouchEvent::tit[44], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_toString::Func, &TouchEvent::tit[45], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TouchEvent_updateAfterEvent::Func, &TouchEvent::tit[46], "updateAfterEvent", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

TouchEvent::TouchEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void TouchEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TouchEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

TouchEvent::TouchEvent(ClassTraits::Traits &t) :
    Class(t), TOUCH_BEGIN("touchBegin"), TOUCH_END("touchEnd"), TOUCH_MOVE("touchMove"), TOUCH_OUT("touchOut"), TOUCH_OVER("touchOver"),
    TOUCH_ROLL_OUT("touchRollOut"), TOUCH_ROLL_OVER("touchRollOver"), TOUCH_TAP("touchTap") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo TouchEvent::mi[8] = {
    {"TOUCH_BEGIN", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_BEGIN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_END", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_END), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_MOVE", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_MOVE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_OUT", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_OUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_OVER", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_OVER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_ROLL_OUT", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_ROLL_OUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_ROLL_OVER", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_ROLL_OVER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_TAP", NULL, offsetof(Classes::fl_events::TouchEvent, TOUCH_TAP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TouchEvent::TouchEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> TouchEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TouchEvent(vm, AS3::fl_events::TouchEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::TouchEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo TouchEventTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_events::TouchEvent::InstanceType),
    0, 8, 33, 0,
    "TouchEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo TouchEventCI = {
    &TouchEventTI,
    ClassTraits::fl_events::TouchEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::TouchEvent::mi,
    InstanceTraits::fl_events::TouchEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::AppLifecycleEvent, Instances::fl_events::AppLifecycleEvent::mid_statusGet,
                    SPtr<Instances::fl::Object>> TFunc_Instances_AppLifecycleEvent_statusGet;
typedef ThunkFunc0<Instances::fl_events::AppLifecycleEvent, Instances::fl_events::AppLifecycleEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_AppLifecycleEvent_clone;
typedef ThunkFunc0<Instances::fl_events::AppLifecycleEvent, Instances::fl_events::AppLifecycleEvent::mid_toString, ASString>
    TFunc_Instances_AppLifecycleEvent_toString;

template <> const TFunc_Instances_AppLifecycleEvent_statusGet::TMethod TFunc_Instances_AppLifecycleEvent_statusGet::Method
    = &Instances::fl_events::AppLifecycleEvent::statusGet;
template <> const TFunc_Instances_AppLifecycleEvent_clone::TMethod TFunc_Instances_AppLifecycleEvent_clone::Method
    = &Instances::fl_events::AppLifecycleEvent::clone;
template <> const TFunc_Instances_AppLifecycleEvent_toString::TMethod TFunc_Instances_AppLifecycleEvent_toString::Method
    = &Instances::fl_events::AppLifecycleEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

AppLifecycleEvent::AppLifecycleEvent(InstanceTraits::Traits &t) : Event(t) {
    Status.SetNull();
}

void AppLifecycleEvent::statusGet(SPtr<fl::Object> &result) {
    if (Status.IsObject())
        result = static_cast<fl::Object *>(Status.GetObject());
}

void AppLifecycleEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void AppLifecycleEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[5] = {
        Value(vm.GetStringManager().CreateConstString("AppLifecycleEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("status")),
    };
    formatToString(value, 5, params);
    value.Convert2String(result);
}

SPtr<Event> AppLifecycleEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void AppLifecycleEvent::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, Status, op);
}

void AppLifecycleEvent::AS3Constructor(unsigned argc, const Value *argv) {
    Event::AS3Constructor(argc, argv);
    VM &vm = GetVM();
    if (argc >= 4) {
        Status.Assign(argv[3]);
        if (!argv[3].IsNull())
            Status.ToStringValue(vm.GetStringManager());
    }
}

Object *AppLifecycleEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).AppLifecycleEventClass;
}

SPtr<Event> AppLifecycleEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    AppLifecycleEvent *copy = static_cast<AppLifecycleEvent *>(event.GetPtr());
    copy->Status = Status;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *AppLifecycleEvent::tit[3] = {
    &AS3::fl::ObjectTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo AppLifecycleEvent::ti[3] = {
    {TFunc_Instances_AppLifecycleEvent_statusGet::Func, &AppLifecycleEvent::tit[0], "status", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_AppLifecycleEvent_clone::Func, &AppLifecycleEvent::tit[1], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_AppLifecycleEvent_toString::Func, &AppLifecycleEvent::tit[2], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
};

AppLifecycleEvent::AppLifecycleEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void AppLifecycleEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<AppLifecycleEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

AppLifecycleEvent::AppLifecycleEvent(ClassTraits::Traits &t) :
    Class(t), ONPAUSE("onPause"), ONRESUME("onResume") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo AppLifecycleEvent::mi[2] = {
    {"ONPAUSE", NULL, offsetof(Classes::fl_events::AppLifecycleEvent, ONPAUSE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ONRESUME", NULL, offsetof(Classes::fl_events::AppLifecycleEvent, ONRESUME), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

AppLifecycleEvent::AppLifecycleEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> AppLifecycleEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) AppLifecycleEvent(vm, AS3::fl_events::AppLifecycleEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::AppLifecycleEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo AppLifecycleEventTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_events::AppLifecycleEvent::InstanceType),
    0, 2, 3, 0,
    "AppLifecycleEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo AppLifecycleEventCI = {
    &AppLifecycleEventTI,
    ClassTraits::fl_events::AppLifecycleEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::AppLifecycleEvent::mi,
    InstanceTraits::fl_events::AppLifecycleEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_events::StageOrientationEvent, Instances::fl_events::StageOrientationEvent::mid_afterOrientationGet,
                    ASString> TFunc_Instances_StageOrientationEvent_afterOrientationGet;
typedef ThunkFunc0<Instances::fl_events::StageOrientationEvent, Instances::fl_events::StageOrientationEvent::mid_beforeOrientationGet,
                    ASString> TFunc_Instances_StageOrientationEvent_beforeOrientationGet;
typedef ThunkFunc0<Instances::fl_events::StageOrientationEvent, Instances::fl_events::StageOrientationEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_StageOrientationEvent_clone;
typedef ThunkFunc0<Instances::fl_events::StageOrientationEvent, Instances::fl_events::StageOrientationEvent::mid_toString, ASString>
    TFunc_Instances_StageOrientationEvent_toString;

template <> const TFunc_Instances_StageOrientationEvent_afterOrientationGet::TMethod TFunc_Instances_StageOrientationEvent_afterOrientationGet::Method
    = &Instances::fl_events::StageOrientationEvent::afterOrientationGet;
template <> const TFunc_Instances_StageOrientationEvent_beforeOrientationGet::TMethod TFunc_Instances_StageOrientationEvent_beforeOrientationGet::Method
    = &Instances::fl_events::StageOrientationEvent::beforeOrientationGet;
template <> const TFunc_Instances_StageOrientationEvent_clone::TMethod TFunc_Instances_StageOrientationEvent_clone::Method
    = &Instances::fl_events::StageOrientationEvent::clone;
template <> const TFunc_Instances_StageOrientationEvent_toString::TMethod TFunc_Instances_StageOrientationEvent_toString::Method
    = &Instances::fl_events::StageOrientationEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

StageOrientationEvent::StageOrientationEvent(InstanceTraits::Traits &t) : Event(t) {
    BeforeOrientation.SetNull();
    AfterOrientation.SetNull();
}

void StageOrientationEvent::clone(SPtr<Event> &result) {
    result = Clone().GetPtr();
}

void StageOrientationEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[6] = {
        Value(vm.GetStringManager().CreateConstString("StageOrientationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("beforeOrientation")),
        Value(vm.GetStringManager().CreateConstString("afterOrientation")),
    };
    formatToString(value, 6, params);
    value.Convert2String(result);
}

SPtr<Event> StageOrientationEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

void StageOrientationEvent::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, BeforeOrientation, op);
    AS3::ForEachChild_GC(prcc, AfterOrientation, op);
}

Object *StageOrientationEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).StageOrientationEventClass;
}

SPtr<Event> StageOrientationEvent::Clone() const {
    SPtr<Event> event = Event::Clone();
    StageOrientationEvent *copy = static_cast<StageOrientationEvent *>(event.GetPtr());
    copy->BeforeOrientation = BeforeOrientation;
    copy->AfterOrientation = AfterOrientation;
    return event;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events {

const TypeInfo *StageOrientationEvent::tit[4] = {
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo StageOrientationEvent::ti[4] = {
    {TFunc_Instances_StageOrientationEvent_afterOrientationGet::Func, &StageOrientationEvent::tit[0], "afterOrientation", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_StageOrientationEvent_beforeOrientationGet::Func, &StageOrientationEvent::tit[1], "beforeOrientation", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_StageOrientationEvent_clone::Func, &StageOrientationEvent::tit[2], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_StageOrientationEvent_toString::Func, &StageOrientationEvent::tit[3], "toString", NULL, Abc::NS_Public, CT_Method,
     0, 0, 0, 0, NULL},
};

StageOrientationEvent::StageOrientationEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void StageOrientationEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<StageOrientationEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events {

StageOrientationEvent::StageOrientationEvent(ClassTraits::Traits &t) :
    Class(t), ORIENTATION_CHANGE("orientationChange"), ORIENTATION_CHANGING("orientationChanging") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events {

const MemberInfo StageOrientationEvent::mi[2] = {
    {"ORIENTATION_CHANGE", NULL, offsetof(Classes::fl_events::StageOrientationEvent, ORIENTATION_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ORIENTATION_CHANGING", NULL, offsetof(Classes::fl_events::StageOrientationEvent, ORIENTATION_CHANGING), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

StageOrientationEvent::StageOrientationEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> StageOrientationEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StageOrientationEvent(vm, AS3::fl_events::StageOrientationEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_events::StageOrientationEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_events

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_events {

const TypeInfo StageOrientationEventTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_events::StageOrientationEvent::InstanceType),
    0, 2, 4, 0,
    "StageOrientationEvent", "flash.events", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo StageOrientationEventCI = {
    &StageOrientationEventTI,
    ClassTraits::fl_events::StageOrientationEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_events::StageOrientationEvent::mi,
    InstanceTraits::fl_events::StageOrientationEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_events
