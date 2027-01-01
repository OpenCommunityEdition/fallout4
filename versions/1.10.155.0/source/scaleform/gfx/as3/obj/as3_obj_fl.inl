#pragma once
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_date.h"
#include "scaleform/gfx/as3/obj/as3_obj_domain.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_regexp.h"

// What the combined source of the package fl has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl::Date::Date(InstanceTraits::Traits &t) : Object(t), LocalTZA(0), UseDST(false), TimeValue(0) { }

inline Instances::fl::Domain::Domain(InstanceTraits::Traits &t) : Object(t), VMDomain(&GetVM().GetFrameAppDomain()) { }

inline Instances::fl::Object::Object(InstanceTraits::Traits &t) : Instance(t) { }

inline Instances::fl::RegExp::RegExp(InstanceTraits::Traits &t) :
    Object(t), CompRegExp(NULL), MatchOffset(-1), MatchLength(0), IsGlobal(false), LastIndex(0), OptionFlags(0x800),
    HasNamedGroups(false) {
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
