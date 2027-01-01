#pragma once
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.h"

// What the combined source of the package fl_ui has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_ui::ContextMenu::ContextMenu(InstanceTraits::Traits &t) : EventDispatcher(t) { }

inline Instances::fl_ui::ContextMenuBuiltInItems::ContextMenuBuiltInItems(InstanceTraits::Traits &t) :
    Object(t), forwardAndBack(true), loop(true), play(true), print(true), quality(true), rewind(true), save(true), zoom(true) {
}

inline Instances::fl_ui::ContextMenuClipboardItems::ContextMenuClipboardItems(InstanceTraits::Traits &t) :
    Object(t), clear(false), copy(false), cut(false), paste(false), selectAll(true) {
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
