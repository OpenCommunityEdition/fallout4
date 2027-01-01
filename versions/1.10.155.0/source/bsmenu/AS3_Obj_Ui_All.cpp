#include <stddef.h>
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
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
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_playerimpl.h"

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_ui::ContextMenu, Instances::fl_ui::ContextMenu::mid_builtInItemsGet,
                    SPtr<Instances::fl_ui::ContextMenuBuiltInItems>> TFunc_Instances_ContextMenu_builtInItemsGet;
typedef ThunkFunc1<Instances::fl_ui::ContextMenu, Instances::fl_ui::ContextMenu::mid_builtInItemsSet, const Value,
                    Instances::fl_ui::ContextMenuBuiltInItems *> TFunc_Instances_ContextMenu_builtInItemsSet;
typedef ThunkFunc0<Instances::fl_ui::ContextMenu, Instances::fl_ui::ContextMenu::mid_customItemsGet, SPtr<Instances::fl::Array>>
    TFunc_Instances_ContextMenu_customItemsGet;
typedef ThunkFunc1<Instances::fl_ui::ContextMenu, Instances::fl_ui::ContextMenu::mid_customItemsSet, const Value, Instances::fl::Array *>
    TFunc_Instances_ContextMenu_customItemsSet;
typedef ThunkFunc0<Instances::fl_ui::ContextMenu, Instances::fl_ui::ContextMenu::mid_hideBuiltInItems, const Value>
    TFunc_Instances_ContextMenu_hideBuiltInItems;
typedef ThunkFunc0<Instances::fl_ui::ContextMenu, Instances::fl_ui::ContextMenu::mid_clone, SPtr<Instances::fl_display::NativeMenu>>
    TFunc_Instances_ContextMenu_clone;

template <> const TFunc_Instances_ContextMenu_builtInItemsGet::TMethod TFunc_Instances_ContextMenu_builtInItemsGet::Method
    = &Instances::fl_ui::ContextMenu::builtInItemsGet;
template <> const TFunc_Instances_ContextMenu_builtInItemsSet::TMethod TFunc_Instances_ContextMenu_builtInItemsSet::Method
    = &Instances::fl_ui::ContextMenu::builtInItemsSet;
template <> const TFunc_Instances_ContextMenu_customItemsGet::TMethod TFunc_Instances_ContextMenu_customItemsGet::Method
    = &Instances::fl_ui::ContextMenu::customItemsGet;
template <> const TFunc_Instances_ContextMenu_customItemsSet::TMethod TFunc_Instances_ContextMenu_customItemsSet::Method
    = &Instances::fl_ui::ContextMenu::customItemsSet;
template <> const TFunc_Instances_ContextMenu_hideBuiltInItems::TMethod TFunc_Instances_ContextMenu_hideBuiltInItems::Method
    = &Instances::fl_ui::ContextMenu::hideBuiltInItems;
template <> const TFunc_Instances_ContextMenu_clone::TMethod TFunc_Instances_ContextMenu_clone::Method = &Instances::fl_ui::ContextMenu::clone;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui {

ContextMenu::ContextMenu(InstanceTraits::Traits &t) : EventDispatcher(t) {}

void ContextMenu::builtInItemsSet(const Value &, ContextMenuBuiltInItems *) {
    WARN_NOT_IMPLEMENTED("instance::ContextMenu::builtInItemsSet");
}

void ContextMenu::customItemsSet(const Value &, fl::Array *) {
    WARN_NOT_IMPLEMENTED("instance::ContextMenu::customItemsSet");
}

void ContextMenu::clone(SPtr<fl_display::NativeMenu> &) {
    WARN_NOT_IMPLEMENTED("instance::ContextMenu::clone");
}

void ContextMenu::hideBuiltInItems(const Value &) {
    WARN_NOT_IMPLEMENTED("instance::ContextMenu::hideBuiltInItems");
}

SPtr<fl::Array> ContextMenu::customItemsGet() {
    SPtr<fl::Array> result;
    customItemsGet(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui {

const TypeInfo *ContextMenu::tit[7] = {
    &AS3::fl_ui::ContextMenuBuiltInItemsTI,
    NULL, &AS3::fl_ui::ContextMenuBuiltInItemsTI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    NULL,
};

const ThunkInfo ContextMenu::ti[5] = {
    {TFunc_Instances_ContextMenu_builtInItemsGet::Func, &ContextMenu::tit[0], "builtInItems", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_ContextMenu_builtInItemsSet::Func, &ContextMenu::tit[1], "builtInItems", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_ContextMenu_customItemsGet::Func, &ContextMenu::tit[3], "customItems", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ContextMenu_customItemsSet::Func, &ContextMenu::tit[4], "customItems", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ContextMenu_hideBuiltInItems::Func, &ContextMenu::tit[6], "hideBuiltInItems", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

ContextMenu::ContextMenu(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void ContextMenu::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ContextMenu &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

ContextMenu::ContextMenu(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> ContextMenu::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ContextMenu(vm, AS3::fl_ui::ContextMenuCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::ContextMenuCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo ContextMenuTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::ContextMenu::InstanceType),
    0, 0, 5, 0,
    "ContextMenu", "flash.ui", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo ContextMenuCI = {
    &ContextMenuTI,
    ClassTraits::fl_ui::ContextMenu::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_ui::ContextMenu::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui {

ContextMenuBuiltInItems::ContextMenuBuiltInItems(InstanceTraits::Traits &t) :
    Object(t), forwardAndBack(true), loop(true), play(true), print(true), quality(true), rewind(true), save(true), zoom(true) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui {

const MemberInfo ContextMenuBuiltInItems::mi[8] = {
    {"forwardAndBack", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, forwardAndBack), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"loop", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, loop), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"play", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, play), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"print", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, print), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"quality", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, quality), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"rewind", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, rewind), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"save", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, save), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"zoom", NULL, offsetof(Instances::fl_ui::ContextMenuBuiltInItems, zoom), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
};

ContextMenuBuiltInItems::ContextMenuBuiltInItems(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void ContextMenuBuiltInItems::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ContextMenuBuiltInItems &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

ContextMenuBuiltInItems::ContextMenuBuiltInItems(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ContextMenuBuiltInItems::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ContextMenuBuiltInItems(vm, AS3::fl_ui::ContextMenuBuiltInItemsCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::ContextMenuBuiltInItemsCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo ContextMenuBuiltInItemsTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::ContextMenuBuiltInItems::InstanceType),
    0, 0, 0, 8,
    "ContextMenuBuiltInItems", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ContextMenuBuiltInItemsCI = {
    &ContextMenuBuiltInItemsTI,
    ClassTraits::fl_ui::ContextMenuBuiltInItems::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_ui::ContextMenuBuiltInItems::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui {

ContextMenuClipboardItems::ContextMenuClipboardItems(InstanceTraits::Traits &t) :
    Object(t), clear(false), copy(false), cut(false), paste(false), selectAll(true) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui {

const MemberInfo ContextMenuClipboardItems::mi[5] = {
    {"clear", NULL, offsetof(Instances::fl_ui::ContextMenuClipboardItems, clear), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"copy", NULL, offsetof(Instances::fl_ui::ContextMenuClipboardItems, copy), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"cut", NULL, offsetof(Instances::fl_ui::ContextMenuClipboardItems, cut), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"paste", NULL, offsetof(Instances::fl_ui::ContextMenuClipboardItems, paste), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"selectAll", NULL, offsetof(Instances::fl_ui::ContextMenuClipboardItems, selectAll), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
};

ContextMenuClipboardItems::ContextMenuClipboardItems(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void ContextMenuClipboardItems::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ContextMenuClipboardItems &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

ContextMenuClipboardItems::ContextMenuClipboardItems(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ContextMenuClipboardItems::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ContextMenuClipboardItems(vm, AS3::fl_ui::ContextMenuClipboardItemsCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::ContextMenuClipboardItemsCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo ContextMenuClipboardItemsTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::ContextMenuClipboardItems::InstanceType),
    0, 0, 0, 5,
    "ContextMenuClipboardItems", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ContextMenuClipboardItemsCI = {
    &ContextMenuClipboardItemsTI,
    ClassTraits::fl_ui::ContextMenuClipboardItems::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_ui::ContextMenuClipboardItems::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

ContextMenuItem::ContextMenuItem(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> ContextMenuItem::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ContextMenuItem(vm, AS3::fl_ui::ContextMenuItemCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::ContextMenuItemCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui {

const TypeInfo *ContextMenuItem_tit[10] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_ui::ContextMenuItemTI,
};

const ThunkInfo ContextMenuItem_ti[7] = {
    {&ThunkInfo::EmptyFunc, &ContextMenuItem_tit[0], "caption", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuItem_tit[1], "caption", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuItem_tit[3], "separatorBefore", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuItem_tit[4], "separatorBefore", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuItem_tit[6], "visible", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuItem_tit[7], "visible", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ContextMenuItem_tit[9], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo ContextMenuItemTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_ui::ContextMenuItem::InstanceType),
    0, 0, 7, 0,
    "ContextMenuItem", "flash.ui", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo ContextMenuItemCI = {
    &ContextMenuItemTI,
    ClassTraits::fl_ui::ContextMenuItem::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_ui::ContextMenuItem_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

void Keyboard::isAccessible(bool &result) {
    result = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_ui::Keyboard, Classes::fl_ui::Keyboard::mid_capsLockGet, bool> TFunc_Classes_Keyboard_capsLockGet;
template <> const TFunc_Classes_Keyboard_capsLockGet::TMethod TFunc_Classes_Keyboard_capsLockGet::Method = &Classes::fl_ui::Keyboard::capsLockGet;



typedef ThunkFunc0<Classes::fl_ui::Keyboard, Classes::fl_ui::Keyboard::mid_numLockGet, bool> TFunc_Classes_Keyboard_numLockGet;
template <> const TFunc_Classes_Keyboard_numLockGet::TMethod TFunc_Classes_Keyboard_numLockGet::Method = &Classes::fl_ui::Keyboard::numLockGet;

typedef ThunkFunc0<Classes::fl_ui::Keyboard, Classes::fl_ui::Keyboard::mid_isAccessible, bool> TFunc_Classes_Keyboard_isAccessible;
template <> const TFunc_Classes_Keyboard_isAccessible::TMethod TFunc_Classes_Keyboard_isAccessible::Method = &Classes::fl_ui::Keyboard::isAccessible;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

const TypeInfo *Keyboard::tit[3] = {
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
};

const ThunkInfo Keyboard::ti[3] = {
    {TFunc_Classes_Keyboard_capsLockGet::Func, &Keyboard::tit[0], "capsLock", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Keyboard_numLockGet::Func, &Keyboard::tit[1], "numLock", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Keyboard_isAccessible::Func, &Keyboard::tit[2], "isAccessible", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo Keyboard::mi[244] = {
    {"A", NULL, offsetof(Classes::fl_ui::Keyboard, A), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"ALTERNATE", NULL, offsetof(Classes::fl_ui::Keyboard, ALTERNATE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"B", NULL, offsetof(Classes::fl_ui::Keyboard, B), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"BACKQUOTE", NULL, offsetof(Classes::fl_ui::Keyboard, BACKQUOTE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"BACKSLASH", NULL, offsetof(Classes::fl_ui::Keyboard, BACKSLASH), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"BACKSPACE", NULL, offsetof(Classes::fl_ui::Keyboard, BACKSPACE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"C", NULL, offsetof(Classes::fl_ui::Keyboard, C), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"CAPS_LOCK", NULL, offsetof(Classes::fl_ui::Keyboard, CAPS_LOCK), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"CharCodeStrings", NULL, offsetof(Classes::fl_ui::Keyboard, CharCodeStrings), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 1},
    {"COMMA", NULL, offsetof(Classes::fl_ui::Keyboard, COMMA), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"COMMAND", NULL, offsetof(Classes::fl_ui::Keyboard, COMMAND), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"CONTROL", NULL, offsetof(Classes::fl_ui::Keyboard, CONTROL), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"D", NULL, offsetof(Classes::fl_ui::Keyboard, D), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"DELETE", NULL, offsetof(Classes::fl_ui::Keyboard, DELETE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"DOWN", NULL, offsetof(Classes::fl_ui::Keyboard, DOWN), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"E", NULL, offsetof(Classes::fl_ui::Keyboard, E), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"END", NULL, offsetof(Classes::fl_ui::Keyboard, END), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"ENTER", NULL, offsetof(Classes::fl_ui::Keyboard, ENTER), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"EQUAL", NULL, offsetof(Classes::fl_ui::Keyboard, EQUAL), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"ESCAPE", NULL, offsetof(Classes::fl_ui::Keyboard, ESCAPE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F", NULL, offsetof(Classes::fl_ui::Keyboard, F), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F1", NULL, offsetof(Classes::fl_ui::Keyboard, F1), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F10", NULL, offsetof(Classes::fl_ui::Keyboard, F10), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F11", NULL, offsetof(Classes::fl_ui::Keyboard, F11), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F12", NULL, offsetof(Classes::fl_ui::Keyboard, F12), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F13", NULL, offsetof(Classes::fl_ui::Keyboard, F13), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F14", NULL, offsetof(Classes::fl_ui::Keyboard, F14), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F15", NULL, offsetof(Classes::fl_ui::Keyboard, F15), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F2", NULL, offsetof(Classes::fl_ui::Keyboard, F2), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F3", NULL, offsetof(Classes::fl_ui::Keyboard, F3), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F4", NULL, offsetof(Classes::fl_ui::Keyboard, F4), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F5", NULL, offsetof(Classes::fl_ui::Keyboard, F5), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F6", NULL, offsetof(Classes::fl_ui::Keyboard, F6), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F7", NULL, offsetof(Classes::fl_ui::Keyboard, F7), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F8", NULL, offsetof(Classes::fl_ui::Keyboard, F8), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"F9", NULL, offsetof(Classes::fl_ui::Keyboard, F9), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"G", NULL, offsetof(Classes::fl_ui::Keyboard, G), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"H", NULL, offsetof(Classes::fl_ui::Keyboard, H), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"HOME", NULL, offsetof(Classes::fl_ui::Keyboard, HOME), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"I", NULL, offsetof(Classes::fl_ui::Keyboard, I), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"INSERT", NULL, offsetof(Classes::fl_ui::Keyboard, INSERT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"J", NULL, offsetof(Classes::fl_ui::Keyboard, J), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"K", NULL, offsetof(Classes::fl_ui::Keyboard, K), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"KEYNAME_BEGIN", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_BEGIN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_BREAK", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_BREAK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_CLEARDISPLAY", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_CLEARDISPLAY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_CLEARLINE", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_CLEARLINE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_DELETE", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_DELETE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_DELETECHAR", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_DELETECHAR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_DELETELINE", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_DELETELINE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_DOWNARROW", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_DOWNARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_END", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_END), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_EXECUTE", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_EXECUTE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F1", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F1), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F10", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F10), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F11", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F11), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F12", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F12), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F13", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F13), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F14", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F14), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F15", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F15), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F16", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F16), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F17", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F17), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F18", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F18), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F19", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F19), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F2", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F2), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F20", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F20), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F21", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F21), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F22", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F22), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F23", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F23), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F24", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F24), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F25", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F25), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F26", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F26), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F27", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F27), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F28", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F28), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F29", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F29), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F3", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F3), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F30", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F30), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F31", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F31), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F32", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F32), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F33", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F33), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F34", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F34), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F35", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F35), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F4", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F4), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F5", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F5), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F6", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F6), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F7", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F7), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F8", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F8), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_F9", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_F9), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_FIND", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_FIND), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_HELP", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_HELP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_HOME", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_HOME), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_INSERT", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_INSERT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_INSERTCHAR", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_INSERTCHAR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_INSERTLINE", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_INSERTLINE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_LEFTARROW", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_LEFTARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_MENU", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_MENU), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_MODESWITCH", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_MODESWITCH), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_NEXT", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_NEXT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_PAGEDOWN", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_PAGEDOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_PAGEUP", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_PAGEUP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_PAUSE", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_PAUSE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_PREV", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_PREV), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_PRINT", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_PRINT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_PRINTSCREEN", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_PRINTSCREEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_REDO", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_REDO), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_RESET", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_RESET), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_RIGHTARROW", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_RIGHTARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_SCROLLLOCK", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_SCROLLLOCK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_SELECT", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_SELECT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_STOP", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_STOP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_SYSREQ", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_SYSREQ), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_SYSTEM", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_SYSTEM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_UNDO", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_UNDO), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_UPARROW", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_UPARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KEYNAME_USER", NULL, offsetof(Classes::fl_ui::Keyboard, KEYNAME_USER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"L", NULL, offsetof(Classes::fl_ui::Keyboard, L), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"LEFT", NULL, offsetof(Classes::fl_ui::Keyboard, LEFT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"LEFTBRACKET", NULL, offsetof(Classes::fl_ui::Keyboard, LEFTBRACKET), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"M", NULL, offsetof(Classes::fl_ui::Keyboard, M), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"MINUS", NULL, offsetof(Classes::fl_ui::Keyboard, MINUS), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"N", NULL, offsetof(Classes::fl_ui::Keyboard, N), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_0", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_0), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_1", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_1), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_2", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_2), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_3", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_3), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_4", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_4), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_5", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_5), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_6", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_6), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_7", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_7), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_8", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_8), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMBER_9", NULL, offsetof(Classes::fl_ui::Keyboard, NUMBER_9), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_0", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_0), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_1", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_1), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_2", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_2), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_3", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_3), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_4", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_4), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_5", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_5), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_6", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_6), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_7", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_7), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_8", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_8), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_9", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_9), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_ADD", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_ADD), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_DECIMAL", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_DECIMAL), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_DIVIDE", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_DIVIDE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_ENTER", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_ENTER), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_MULTIPLY", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_MULTIPLY), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMPAD_SUBTRACT", NULL, offsetof(Classes::fl_ui::Keyboard, NUMPAD_SUBTRACT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"O", NULL, offsetof(Classes::fl_ui::Keyboard, O), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"P", NULL, offsetof(Classes::fl_ui::Keyboard, P), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"PAGE_DOWN", NULL, offsetof(Classes::fl_ui::Keyboard, PAGE_DOWN), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"PAGE_UP", NULL, offsetof(Classes::fl_ui::Keyboard, PAGE_UP), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"PERIOD", NULL, offsetof(Classes::fl_ui::Keyboard, PERIOD), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"Q", NULL, offsetof(Classes::fl_ui::Keyboard, Q), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"QUOTE", NULL, offsetof(Classes::fl_ui::Keyboard, QUOTE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"R", NULL, offsetof(Classes::fl_ui::Keyboard, R), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"RIGHT", NULL, offsetof(Classes::fl_ui::Keyboard, RIGHT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"RIGHTBRACKET", NULL, offsetof(Classes::fl_ui::Keyboard, RIGHTBRACKET), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"S", NULL, offsetof(Classes::fl_ui::Keyboard, S), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"SEMICOLON", NULL, offsetof(Classes::fl_ui::Keyboard, SEMICOLON), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"SHIFT", NULL, offsetof(Classes::fl_ui::Keyboard, SHIFT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"SLASH", NULL, offsetof(Classes::fl_ui::Keyboard, SLASH), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"SPACE", NULL, offsetof(Classes::fl_ui::Keyboard, SPACE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"STRING_BEGIN", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_BEGIN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_BREAK", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_BREAK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_CLEARDISPLAY", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_CLEARDISPLAY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_CLEARLINE", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_CLEARLINE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_DELETE", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_DELETE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_DELETECHAR", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_DELETECHAR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_DELETELINE", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_DELETELINE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_DOWNARROW", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_DOWNARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_END", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_END), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_EXECUTE", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_EXECUTE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F1", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F1), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F10", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F10), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F11", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F11), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F12", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F12), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F13", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F13), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F14", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F14), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F15", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F15), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F16", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F16), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F17", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F17), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F18", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F18), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F19", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F19), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F2", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F2), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F20", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F20), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F21", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F21), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F22", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F22), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F23", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F23), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F24", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F24), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F25", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F25), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F26", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F26), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F27", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F27), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F28", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F28), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F29", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F29), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F3", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F3), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F30", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F30), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F31", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F31), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F32", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F32), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F33", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F33), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F34", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F34), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F35", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F35), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F4", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F4), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F5", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F5), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F6", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F6), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F7", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F7), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F8", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F8), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_F9", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_F9), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_FIND", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_FIND), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_HELP", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_HELP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_HOME", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_HOME), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_INSERT", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_INSERT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_INSERTCHAR", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_INSERTCHAR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_INSERTLINE", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_INSERTLINE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_LEFTARROW", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_LEFTARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_MENU", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_MENU), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_MODESWITCH", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_MODESWITCH), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_NEXT", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_NEXT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_PAGEDOWN", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_PAGEDOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_PAGEUP", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_PAGEUP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_PAUSE", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_PAUSE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_PREV", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_PREV), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_PRINT", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_PRINT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_PRINTSCREEN", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_PRINTSCREEN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_REDO", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_REDO), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_RESET", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_RESET), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_RIGHTARROW", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_RIGHTARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_SCROLLLOCK", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_SCROLLLOCK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_SELECT", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_SELECT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_STOP", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_STOP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_SYSREQ", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_SYSREQ), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_SYSTEM", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_SYSTEM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_UNDO", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_UNDO), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_UPARROW", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_UPARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"STRING_USER", NULL, offsetof(Classes::fl_ui::Keyboard, STRING_USER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"T", NULL, offsetof(Classes::fl_ui::Keyboard, T), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"TAB", NULL, offsetof(Classes::fl_ui::Keyboard, TAB), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"U", NULL, offsetof(Classes::fl_ui::Keyboard, U), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"UP", NULL, offsetof(Classes::fl_ui::Keyboard, UP), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"V", NULL, offsetof(Classes::fl_ui::Keyboard, V), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"W", NULL, offsetof(Classes::fl_ui::Keyboard, W), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"X", NULL, offsetof(Classes::fl_ui::Keyboard, X), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"Y", NULL, offsetof(Classes::fl_ui::Keyboard, Y), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"Z", NULL, offsetof(Classes::fl_ui::Keyboard, Z), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

Keyboard::Keyboard(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Keyboard::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Keyboard(vm, AS3::fl_ui::KeyboardCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::KeyboardCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo KeyboardTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::Keyboard::InstanceType),
    3, 244, 0, 0,
    "Keyboard", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo KeyboardCI = {
    &KeyboardTI,
    ClassTraits::fl_ui::Keyboard::MakeClassTraits,
    ClassTraits::fl_ui::Keyboard::ti,
    ClassTraits::fl_ui::Keyboard::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

KeyLocation::KeyLocation(ClassTraits::Traits &arTraits) : Class(arTraits), LEFT(1), NUM_PAD(3), RIGHT(2), STANDARD(0) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

const MemberInfo KeyLocation::mi[4] = {
    {"LEFT", NULL, offsetof(Classes::fl_ui::KeyLocation, LEFT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUM_PAD", NULL, offsetof(Classes::fl_ui::KeyLocation, NUM_PAD), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"RIGHT", NULL, offsetof(Classes::fl_ui::KeyLocation, RIGHT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"STANDARD", NULL, offsetof(Classes::fl_ui::KeyLocation, STANDARD), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

KeyLocation::KeyLocation(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> KeyLocation::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) KeyLocation(vm, AS3::fl_ui::KeyLocationCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::KeyLocationCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo KeyLocationTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::KeyLocation::InstanceType),
    0, 4, 0, 0,
    "KeyLocation", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo KeyLocationCI = {
    &KeyLocationTI,
    ClassTraits::fl_ui::KeyLocation::MakeClassTraits,
    NULL,
    ClassTraits::fl_ui::KeyLocation::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

Mouse::Mouse(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

void Scaleform::GFx::AS3::Classes::fl_ui::Mouse::cursorSet(const Scaleform::GFx::AS3::Value &result,
    const Scaleform::GFx::ASString &value) {
    static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieRoot()->SetMouseCursorType(value, 0);
}

void Scaleform::GFx::AS3::Classes::fl_ui::Mouse::cursorGet(Scaleform::GFx::ASString &result) {
    static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieRoot()->GetMouseCursorType(result, 0);
}

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_ui::Mouse, Classes::fl_ui::Mouse::mid_cursorSet, const Value, const ASString &>
    TFunc_Classes_Mouse_cursorSet;
typedef ThunkFunc0<Classes::fl_ui::Mouse, Classes::fl_ui::Mouse::mid_cursorGet, ASString> TFunc_Classes_Mouse_cursorGet;
typedef ThunkFunc0<Classes::fl_ui::Mouse, Classes::fl_ui::Mouse::mid_hide, const Value> TFunc_Classes_Mouse_hide;
typedef ThunkFunc0<Classes::fl_ui::Mouse, Classes::fl_ui::Mouse::mid_show, const Value> TFunc_Classes_Mouse_show;

template <> const TFunc_Classes_Mouse_cursorSet::TMethod TFunc_Classes_Mouse_cursorSet::Method = &Classes::fl_ui::Mouse::cursorSet;
template <> const TFunc_Classes_Mouse_cursorGet::TMethod TFunc_Classes_Mouse_cursorGet::Method = &Classes::fl_ui::Mouse::cursorGet;
template <> const TFunc_Classes_Mouse_hide::TMethod TFunc_Classes_Mouse_hide::Method = &Classes::fl_ui::Mouse::hide;
template <> const TFunc_Classes_Mouse_show::TMethod TFunc_Classes_Mouse_show::Method = &Classes::fl_ui::Mouse::show;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

const TypeInfo *Mouse::tit[5] = {
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL,
    NULL,
};

const ThunkInfo Mouse::ti[4] = {
    {TFunc_Classes_Mouse_cursorSet::Func, &Mouse::tit[0], "cursor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Mouse_cursorGet::Func, &Mouse::tit[2], "cursor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Mouse_hide::Func, &Mouse::tit[3], "hide", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Mouse_show::Func, &Mouse::tit[4], "show", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Mouse::Mouse(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Mouse::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Mouse(vm, AS3::fl_ui::MouseCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::MouseCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo MouseTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::Mouse::InstanceType),
    4, 0, 0, 0,
    "Mouse", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo MouseCI = {
    &MouseTI,
    ClassTraits::fl_ui::Mouse::MakeClassTraits,
    ClassTraits::fl_ui::Mouse::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

MouseCursor::MouseCursor(ClassTraits::Traits &t) :
    Class(t), ARROW("arrow"), AUTO("auto"), BUTTON("button"), HAND("hand"), IBEAM("ibeam") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

const MemberInfo MouseCursor::mi[5] = {
    {"ARROW", NULL, offsetof(Classes::fl_ui::MouseCursor, ARROW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"AUTO", NULL, offsetof(Classes::fl_ui::MouseCursor, AUTO), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"BUTTON", NULL, offsetof(Classes::fl_ui::MouseCursor, BUTTON), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"HAND", NULL, offsetof(Classes::fl_ui::MouseCursor, HAND), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"IBEAM", NULL, offsetof(Classes::fl_ui::MouseCursor, IBEAM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

MouseCursor::MouseCursor(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> MouseCursor::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MouseCursor(vm, AS3::fl_ui::MouseCursorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::MouseCursorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo MouseCursorTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::MouseCursor::InstanceType),
    0, 5, 0, 0,
    "MouseCursor", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo MouseCursorCI = {
    &MouseCursorTI,
    ClassTraits::fl_ui::MouseCursor::MakeClassTraits,
    NULL,
    ClassTraits::fl_ui::MouseCursor::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

Multitouch::Multitouch(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

void Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::maxTouchPointsGet(long &result) {
    ASVM *second = static_cast<ASVM *>(&GetTraits().GetVM());
    MovieRoot *third = second->GetMovieRoot();
    MovieImpl *node = second->GetMovieImpl();
    result = node->GetMaxTouchPoints();
}

void Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::supportsGestureEventsGet(bool &result) {
    Traits *holder = &GetTraits();
    ASVM *record = static_cast<ASVM *>(&holder->GetVM());
    MovieRoot *target = record->GetMovieRoot();
    MovieImpl *state = record->GetMovieImpl();
    result = state->GetSupportedGesturesMask() != 0;
}

void Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::supportsTouchEventsGet(bool &result) {
    Traits *inner = &GetTraits();
    MovieImpl *target = static_cast<ASVM *>(&inner->GetVM())->GetMovieImpl();
    result = target->GetMaxTouchPoints() != 0;
}

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_ui::Multitouch, Classes::fl_ui::Multitouch::mid_inputModeGet, ASString>
    TFunc_Classes_Multitouch_inputModeGet;
typedef ThunkFunc1<Classes::fl_ui::Multitouch, Classes::fl_ui::Multitouch::mid_inputModeSet, const Value, const ASString &>
    TFunc_Classes_Multitouch_inputModeSet;
typedef ThunkFunc0<Classes::fl_ui::Multitouch, Classes::fl_ui::Multitouch::mid_maxTouchPointsGet, long>
    TFunc_Classes_Multitouch_maxTouchPointsGet;
typedef ThunkFunc0<Classes::fl_ui::Multitouch, Classes::fl_ui::Multitouch::mid_supportedGesturesGet,
                    SPtr<Instances::fl_vec::Vector_String>> TFunc_Classes_Multitouch_supportedGesturesGet;
typedef ThunkFunc0<Classes::fl_ui::Multitouch, Classes::fl_ui::Multitouch::mid_supportsGestureEventsGet, bool>
    TFunc_Classes_Multitouch_supportsGestureEventsGet;
typedef ThunkFunc0<Classes::fl_ui::Multitouch, Classes::fl_ui::Multitouch::mid_supportsTouchEventsGet, bool>
    TFunc_Classes_Multitouch_supportsTouchEventsGet;

template <> const TFunc_Classes_Multitouch_inputModeGet::TMethod TFunc_Classes_Multitouch_inputModeGet::Method
    = &Classes::fl_ui::Multitouch::inputModeGet;
template <> const TFunc_Classes_Multitouch_inputModeSet::TMethod TFunc_Classes_Multitouch_inputModeSet::Method
    = &Classes::fl_ui::Multitouch::inputModeSet;
template <> const TFunc_Classes_Multitouch_maxTouchPointsGet::TMethod TFunc_Classes_Multitouch_maxTouchPointsGet::Method
    = &Classes::fl_ui::Multitouch::maxTouchPointsGet;
template <> const TFunc_Classes_Multitouch_supportedGesturesGet::TMethod TFunc_Classes_Multitouch_supportedGesturesGet::Method
    = &Classes::fl_ui::Multitouch::supportedGesturesGet;
template <> const TFunc_Classes_Multitouch_supportsGestureEventsGet::TMethod TFunc_Classes_Multitouch_supportsGestureEventsGet::Method
    = &Classes::fl_ui::Multitouch::supportsGestureEventsGet;
template <> const TFunc_Classes_Multitouch_supportsTouchEventsGet::TMethod TFunc_Classes_Multitouch_supportsTouchEventsGet::Method
    = &Classes::fl_ui::Multitouch::supportsTouchEventsGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

const TypeInfo *Multitouch::tit[7] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    NULL,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
};

const ThunkInfo Multitouch::ti[6] = {
    {TFunc_Classes_Multitouch_inputModeGet::Func, &Multitouch::tit[0], "inputMode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Multitouch_inputModeSet::Func, &Multitouch::tit[1], "inputMode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Multitouch_maxTouchPointsGet::Func, &Multitouch::tit[3], "maxTouchPoints", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Classes_Multitouch_supportedGesturesGet::Func, &Multitouch::tit[4], "supportedGestures", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Classes_Multitouch_supportsGestureEventsGet::Func, &Multitouch::tit[5], "supportsGestureEvents", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Classes_Multitouch_supportsTouchEventsGet::Func, &Multitouch::tit[6], "supportsTouchEvents", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
};

Multitouch::Multitouch(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Multitouch::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Multitouch(vm, AS3::fl_ui::MultitouchCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::MultitouchCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo MultitouchTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::Multitouch::InstanceType),
    6, 0, 0, 0,
    "Multitouch", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo MultitouchCI = {
    &MultitouchTI,
    ClassTraits::fl_ui::Multitouch::MakeClassTraits,
    ClassTraits::fl_ui::Multitouch::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui {

MultitouchInputMode::MultitouchInputMode(ClassTraits::Traits &t) :
    Class(t), GESTURE("gesture"), NONE("none"), TOUCH_POINT("touchPoint") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui {

const MemberInfo MultitouchInputMode::mi[3] = {
    {"GESTURE", NULL, offsetof(Classes::fl_ui::MultitouchInputMode, GESTURE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NONE", NULL, offsetof(Classes::fl_ui::MultitouchInputMode, NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TOUCH_POINT", NULL, offsetof(Classes::fl_ui::MultitouchInputMode, TOUCH_POINT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

MultitouchInputMode::MultitouchInputMode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> MultitouchInputMode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MultitouchInputMode(vm, AS3::fl_ui::MultitouchInputModeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_ui::MultitouchInputModeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_ui

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_ui {

const TypeInfo MultitouchInputModeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_ui::MultitouchInputMode::InstanceType),
    0, 3, 0, 0,
    "MultitouchInputMode", "flash.ui", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo MultitouchInputModeCI = {
    &MultitouchInputModeTI,
    ClassTraits::fl_ui::MultitouchInputMode::MakeClassTraits,
    NULL,
    ClassTraits::fl_ui::MultitouchInputMode::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_ui
