#pragma once
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.h"
#include "scaleform/gfx/gfx_playerimpl.h"

// What the combined source of the package fl_sensors has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_sensors::Accelerometer::Accelerometer(InstanceTraits::Traits &t) :
    EventDispatcher(t), AccelerometerId(AccelerometerIdCount++) {
    ASVM &vm = static_cast<ASVM &>(VMRef);
    vm.GetMovieRoot()->AddToAccelerometers(this);
    vm.GetMovieRoot()->GetMovieImpl()->RegisterAccelerometer(AccelerometerId);
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
