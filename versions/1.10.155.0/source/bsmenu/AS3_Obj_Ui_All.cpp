#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuitem.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_keylocation.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_mousecursor.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.h"
#include "scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouchinputmode.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

Mouse::Mouse(ClassTraits::Traits &arTraits) : Class(arTraits) {}

Multitouch::Multitouch(ClassTraits::Traits &arTraits) : Class(arTraits) {}

MultitouchInputMode::MultitouchInputMode(ClassTraits::Traits &arTraits) : Class(arTraits), GESTURE("gesture"), NONE("none"),
                                         TOUCH_POINT("touchPoint") {}

KeyLocation::KeyLocation(ClassTraits::Traits &arTraits) : Class(arTraits), LEFT(1), NUM_PAD(3), RIGHT(2), STANDARD(0) {}

MouseCursor::MouseCursor(ClassTraits::Traits &arTraits) : Class(arTraits), ARROW("arrow"), AUTO("auto"), BUTTON("button"), HAND("hand"),
                         IBEAM("ibeam") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui {

ContextMenuClipboardItems::ContextMenuClipboardItems(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), clear(false), copy(false),
                                                     cut(false), paste(false), selectAll(true) {}

ContextMenuBuiltInItems::ContextMenuBuiltInItems(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), forwardAndBack(true),
                                                 loop(true), play(true), print(true), quality(true), rewind(true), save(true), zoom(true) {}

ContextMenu::ContextMenu(InstanceTraits::Traits &arTraits) : fl_events::EventDispatcher(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

MultitouchInputMode::MultitouchInputMode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

KeyLocation::KeyLocation(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

ContextMenuItem::ContextMenuItem(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

MouseCursor::MouseCursor(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui {

ContextMenuClipboardItems::ContextMenuClipboardItems(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

ContextMenuBuiltInItems::ContextMenuBuiltInItems(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

ContextMenuClipboardItems::ContextMenuClipboardItems(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

ContextMenuBuiltInItems::ContextMenuBuiltInItems(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

Mouse::Mouse(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui {

ContextMenu::ContextMenu(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

Multitouch::Multitouch(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

ContextMenu::ContextMenu(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

void Keyboard::isAccessible(bool &arValue) {
    arValue = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

Keyboard::Keyboard(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui
