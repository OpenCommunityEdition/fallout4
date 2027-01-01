#pragma once
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.h"

// What the combined source of the package fl_external has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_external::ExtensionContext::ExtensionContext(InstanceTraits::Traits &t) :
    EventDispatcher(t), ExtensionID(GetVM().GetStringManager().GetBuiltin(AS3Builtin_empty_)),
    ContextID(GetVM().GetStringManager().GetBuiltin(AS3Builtin_empty_)) {
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
