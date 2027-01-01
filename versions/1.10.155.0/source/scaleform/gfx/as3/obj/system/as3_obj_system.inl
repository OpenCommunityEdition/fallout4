#pragma once
#include "scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_loadercontext.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_securitydomain.h"

// What the combined source of the package fl_system has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_system::LoaderContext::LoaderContext(InstanceTraits::Traits &t) :
    Object(t), allowLoadBytesCodeExecution(false), checkPolicyFile(false) {
}

inline Instances::fl_system::SecurityDomain::SecurityDomain(InstanceTraits::Traits &t) : Object(t) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
