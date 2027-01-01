#include <stddef.h>
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.h"

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_sensors::Accelerometer, Instances::fl_sensors::Accelerometer::mid_mutedGet, bool>
    TFunc_Instances_Accelerometer_mutedGet;
typedef ThunkFunc1<Instances::fl_sensors::Accelerometer, Instances::fl_sensors::Accelerometer::mid_setRequestedUpdateInterval,
                    const Value, double> TFunc_Instances_Accelerometer_setRequestedUpdateInterval;

template <> const TFunc_Instances_Accelerometer_mutedGet::TMethod TFunc_Instances_Accelerometer_mutedGet::Method
    = &Instances::fl_sensors::Accelerometer::mutedGet;
template <> const TFunc_Instances_Accelerometer_setRequestedUpdateInterval::TMethod TFunc_Instances_Accelerometer_setRequestedUpdateInterval::Method
    = &Instances::fl_sensors::Accelerometer::setRequestedUpdateInterval;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors {

Accelerometer::Accelerometer(InstanceTraits::Traits &t) :
    EventDispatcher(t), AccelerometerId(AccelerometerIdCount++) {
    ASVM &vm = static_cast<ASVM &>(VMRef);
    vm.GetMovieRoot()->AddToAccelerometers(this);
    vm.GetMovieRoot()->GetMovieImpl()->RegisterAccelerometer(AccelerometerId);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_sensors

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_sensors {

const TypeInfo *Accelerometer::tit[3] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::NumberTI,
};

const ThunkInfo Accelerometer::ti[2] = {
    {TFunc_Instances_Accelerometer_mutedGet::Func, &Accelerometer::tit[0], "muted", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Accelerometer_setRequestedUpdateInterval::Func, &Accelerometer::tit[1], "setRequestedUpdateInterval", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

Accelerometer::Accelerometer(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void Accelerometer::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Accelerometer &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_sensors

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_sensors {

Accelerometer::Accelerometer(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_sensors

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_sensors::Accelerometer, Classes::fl_sensors::Accelerometer::mid_isSupportedGet, bool>
    TFunc_Classes_Accelerometer_isSupportedGet;

template <> const TFunc_Classes_Accelerometer_isSupportedGet::TMethod TFunc_Classes_Accelerometer_isSupportedGet::Method
    = &Classes::fl_sensors::Accelerometer::isSupportedGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_sensors {

const TypeInfo *Accelerometer::tit[1] = {
    &AS3::fl::BooleanTI,
};

const ThunkInfo Accelerometer::ti[1] = {
    {TFunc_Classes_Accelerometer_isSupportedGet::Func, &Accelerometer::tit[0], "isSupported", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
};

Accelerometer::Accelerometer(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> Accelerometer::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Accelerometer(vm, AS3::fl_sensors::AccelerometerCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_sensors::AccelerometerCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_sensors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_sensors {

const TypeInfo AccelerometerTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_sensors::Accelerometer::InstanceType),
    1, 0, 2, 0,
    "Accelerometer", "flash.sensors", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo AccelerometerCI = {
    &AccelerometerTI,
    ClassTraits::fl_sensors::Accelerometer::MakeClassTraits,
    ClassTraits::fl_sensors::Accelerometer::ti,
    NULL,
    InstanceTraits::fl_sensors::Accelerometer::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_sensors
