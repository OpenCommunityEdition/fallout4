#include "scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_sensors {

Accelerometer::Accelerometer(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_sensors

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_sensors {

Accelerometer::Accelerometer(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_sensors

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_sensors {

Accelerometer::Accelerometer(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_sensors
