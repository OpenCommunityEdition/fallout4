#pragma once
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.h"

// What the combined source of the package fl_gfx has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_gfx::FocusEventEx::FocusEventEx(InstanceTraits::Traits &t) : FocusEvent(t), controllerIdx(0) { }

inline Instances::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent(InstanceTraits::Traits &t) : Event(t) { }

inline Instances::fl_gfx::IMECandidateListStyle::IMECandidateListStyle(InstanceTraits::Traits &t) :
    Object(t), textColor(-1), selectedTextColor(-1), fontSize(-1), backgroundColor(-1), selectedBackgroundColor(-1),
    indexBackgroundColor(-1), selectedIndexBackgroundColor(-1), readingWindowTextColor(-1), readingWindowBackgroundColor(-1),
    readingWindowFontSize(-1) {
}

inline Instances::fl_gfx::IMEEventEx::IMEEventEx(InstanceTraits::Traits &t) :
    Event(t), message(GetVM().GetStringManager().CreateEmptyString()) {
}

inline Instances::fl_gfx::KeyboardEventEx::KeyboardEventEx(InstanceTraits::Traits &t) : KeyboardEvent(t), controllerIdx(0) { }

inline Instances::fl_gfx::MouseCursorEvent::MouseCursorEvent(InstanceTraits::Traits &t) :
    Event(t), cursor(GetVM().GetStringManager().CreateEmptyString()), mouseIdx(0) {
    Bubbles = false;
    Cancelable = true;
}

inline Instances::fl_gfx::MouseEventEx::MouseEventEx(InstanceTraits::Traits &t) :
    MouseEvent(t), mouseIdx(0), buttonIdx(0), nestingIdx(0) {
}

inline Instances::fl_gfx::TextEventEx::TextEventEx(InstanceTraits::Traits &t) : TextEvent(t), controllerIdx(0), buttonIdx(0) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
