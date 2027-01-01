#pragma once
#include "scaleform/gfx/as3/as3_intervaltimer.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_dictionary.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_timer.h"

// What the combined source of the package fl_utils has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_utils::ByteArray::ByteArray(InstanceTraits::Traits &t) :
    Object(t), Encoding(static_cast<Classes::fl_utils::ByteArray &>(t.GetConstructor()).GetDefEncoding()), Endian(endianBig),
    Position(0), Length(0) {
}

inline Instances::fl_utils::Dictionary::Dictionary(InstanceTraits::Traits &t) : Object(t), WeakKeys(false) { }

inline Instances::fl_utils::Proxy::Proxy(InstanceTraits::Traits &t) :
    Object(t), callPropertyInd(-1), deletePropertyInd(-1), getDescendantsInd(-1), getPropertyInd(-1), hasPropertyInd(-1),
    isAttributeInd(-1), nextNameInd(-1), nextNameIndexInd(-1), nextValueInd(-1), setPropertyInd(-1) {
}

inline Instances::fl_utils::Timer::Timer(InstanceTraits::Traits &t) : EventDispatcher(t), RepeatCount(0), CurrentCount(0), Delay(0) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
