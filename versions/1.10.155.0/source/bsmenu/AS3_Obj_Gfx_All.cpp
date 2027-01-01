#include <stddef.h>
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepad.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textfield.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_treenode.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

FocusEventEx::FocusEventEx(InstanceTraits::Traits &t) : FocusEvent(t), controllerIdx(0) {}

Object *FocusEventEx::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).FocusEventExClass;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const MemberInfo FocusEventEx::mi[1] = {
    {"controllerIdx", NULL, offsetof(Instances::fl_gfx::FocusEventEx, controllerIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
};

FocusEventEx::FocusEventEx(VM &vm, const ClassInfo &ci) : fl_events::FocusEvent(vm, ci) {}

void FocusEventEx::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<FocusEventEx &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

FocusEventEx::FocusEventEx(VM &vm, const ClassInfo &ci) : fl_events::FocusEvent(vm, ci) {}

Pickable<Traits> FocusEventEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FocusEventEx(vm, AS3::fl_gfx::FocusEventExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::FocusEventExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo FocusEventExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::FocusEventEx::InstanceType),
    0, 0, 0, 1,
    "FocusEventEx", "scaleform.gfx", &AS3::fl_events::FocusEventTI,
    TypeInfo::None
};

const ClassInfo FocusEventExCI = {
    &FocusEventExTI,
    ClassTraits::fl_gfx::FocusEventEx::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_gfx::FocusEventEx::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

IMECandidateListStyle::IMECandidateListStyle(InstanceTraits::Traits &t) :
    Object(t), textColor(-1), selectedTextColor(-1), fontSize(-1), backgroundColor(-1), selectedBackgroundColor(-1),
    indexBackgroundColor(-1), selectedIndexBackgroundColor(-1), readingWindowTextColor(-1), readingWindowBackgroundColor(-1),
    readingWindowFontSize(-1) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const MemberInfo IMECandidateListStyle::mi[10] = {
    {"textColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, textColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"selectedTextColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, selectedTextColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"fontSize", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, fontSize), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"backgroundColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, backgroundColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"selectedBackgroundColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, selectedBackgroundColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"indexBackgroundColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, indexBackgroundColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"selectedIndexBackgroundColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, selectedIndexBackgroundColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"readingWindowTextColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, readingWindowTextColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"readingWindowBackgroundColor", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, readingWindowBackgroundColor), Abc::NS_Public, SlotInfo::BT_Int, 0},
    {"readingWindowFontSize", NULL, offsetof(Instances::fl_gfx::IMECandidateListStyle, readingWindowFontSize), Abc::NS_Public, SlotInfo::BT_Int, 0},
};

IMECandidateListStyle::IMECandidateListStyle(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void IMECandidateListStyle::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<IMECandidateListStyle &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

IMECandidateListStyle::IMECandidateListStyle(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IMECandidateListStyle::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IMECandidateListStyle(vm, AS3::fl_gfx::IMECandidateListStyleCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::IMECandidateListStyleCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo IMECandidateListStyleTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::IMECandidateListStyle::InstanceType),
    0, 0, 0, 10,
    "IMECandidateListStyle", "scaleform.gfx", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo IMECandidateListStyleCI = {
    &IMECandidateListStyleTI,
    ClassTraits::fl_gfx::IMECandidateListStyle::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_gfx::IMECandidateListStyle::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

IMEEventEx::IMEEventEx(InstanceTraits::Traits &t) :
    Event(t), message(GetVM().GetStringManager().CreateEmptyString()) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const MemberInfo IMEEventEx::mi[1] = {
    {"message", NULL, offsetof(Instances::fl_gfx::IMEEventEx, message), Abc::NS_Public, SlotInfo::BT_String, 0},
};

IMEEventEx::IMEEventEx(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void IMEEventEx::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<IMEEventEx &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

IMEEventEx::IMEEventEx(ClassTraits::Traits &t) :
    Class(t), SET_CURRENT_INPUT_LANGUAGE("SetCurrentInputLanguage"), SET_SUPPORTED_LANGUAGES("SetSupportedLanguages"),
    SET_SUPPORTED_IMENAMES("SetSupportedIMENames"), SET_IMENAME("SetIMEName"), SET_CURRENT_LANGUAGE("SetCurrentLanguage"),
    REMOVE_STATUS_WINDOW("RemoveStatusWindow"), DISPLAY_STATUS_WINDOW("DisplayStatusWindow"), SET_CONVERSION_STATUS("SetConversionStatus") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const MemberInfo IMEEventEx::mi[8] = {
    {"SET_CURRENT_INPUT_LANGUAGE", NULL, offsetof(Classes::fl_gfx::IMEEventEx, SET_CURRENT_INPUT_LANGUAGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SET_SUPPORTED_LANGUAGES", NULL, offsetof(Classes::fl_gfx::IMEEventEx, SET_SUPPORTED_LANGUAGES), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SET_SUPPORTED_IMENAMES", NULL, offsetof(Classes::fl_gfx::IMEEventEx, SET_SUPPORTED_IMENAMES), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SET_IMENAME", NULL, offsetof(Classes::fl_gfx::IMEEventEx, SET_IMENAME), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SET_CURRENT_LANGUAGE", NULL, offsetof(Classes::fl_gfx::IMEEventEx, SET_CURRENT_LANGUAGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"REMOVE_STATUS_WINDOW", NULL, offsetof(Classes::fl_gfx::IMEEventEx, REMOVE_STATUS_WINDOW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DISPLAY_STATUS_WINDOW", NULL, offsetof(Classes::fl_gfx::IMEEventEx, DISPLAY_STATUS_WINDOW), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SET_CONVERSION_STATUS", NULL, offsetof(Classes::fl_gfx::IMEEventEx, SET_CONVERSION_STATUS), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

IMEEventEx::IMEEventEx(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> IMEEventEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IMEEventEx(vm, AS3::fl_gfx::IMEEventExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::IMEEventExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo IMEEventExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::IMEEventEx::InstanceType),
    0, 8, 0, 1,
    "IMEEventEx", "scaleform.gfx", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo IMEEventExCI = {
    &IMEEventExTI,
    ClassTraits::fl_gfx::IMEEventEx::MakeClassTraits,
    NULL,
    ClassTraits::fl_gfx::IMEEventEx::mi,
    NULL,
    InstanceTraits::fl_gfx::IMEEventEx::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

KeyboardEventEx::KeyboardEventEx(InstanceTraits::Traits &t) : KeyboardEvent(t), controllerIdx(0) {}

Object *KeyboardEventEx::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).KeyboardEventExClass;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const MemberInfo KeyboardEventEx::mi[1] = {
    {"controllerIdx", NULL, offsetof(Instances::fl_gfx::KeyboardEventEx, controllerIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
};

KeyboardEventEx::KeyboardEventEx(VM &vm, const ClassInfo &ci) : fl_events::KeyboardEvent(vm, ci) {}

void KeyboardEventEx::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<KeyboardEventEx &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

KeyboardEventEx::KeyboardEventEx(VM &vm, const ClassInfo &ci) : fl_events::KeyboardEvent(vm, ci) {}

Pickable<Traits> KeyboardEventEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) KeyboardEventEx(vm, AS3::fl_gfx::KeyboardEventExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::KeyboardEventExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo KeyboardEventExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::KeyboardEventEx::InstanceType),
    0, 0, 0, 1,
    "KeyboardEventEx", "scaleform.gfx", &AS3::fl_events::KeyboardEventTI,
    TypeInfo::None
};

const ClassInfo KeyboardEventExCI = {
    &KeyboardEventExTI,
    ClassTraits::fl_gfx::KeyboardEventEx::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_gfx::KeyboardEventEx::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

MouseCursorEvent::MouseCursorEvent(InstanceTraits::Traits &t) :
    Event(t), cursor(GetVM().GetStringManager().CreateEmptyString()), mouseIdx(0) {
    Bubbles = false;
    Cancelable = true;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const MemberInfo MouseCursorEvent::mi[2] = {
    {"cursor", NULL, offsetof(Instances::fl_gfx::MouseCursorEvent, cursor), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"mouseIdx", NULL, offsetof(Instances::fl_gfx::MouseCursorEvent, mouseIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
};

MouseCursorEvent::MouseCursorEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void MouseCursorEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<MouseCursorEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

MouseCursorEvent::MouseCursorEvent(ClassTraits::Traits &t) :
    Class(t), CURSOR_CHANGE("mouseCursorChange") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const MemberInfo MouseCursorEvent::mi[1] = {
    {"CURSOR_CHANGE", NULL, offsetof(Classes::fl_gfx::MouseCursorEvent, CURSOR_CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

MouseCursorEvent::MouseCursorEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> MouseCursorEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MouseCursorEvent(vm, AS3::fl_gfx::MouseCursorEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::MouseCursorEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo MouseCursorEventTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::MouseCursorEvent::InstanceType),
    0, 1, 0, 2,
    "MouseCursorEvent", "scaleform.gfx", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo MouseCursorEventCI = {
    &MouseCursorEventTI,
    ClassTraits::fl_gfx::MouseCursorEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_gfx::MouseCursorEvent::mi,
    NULL,
    InstanceTraits::fl_gfx::MouseCursorEvent::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

MouseEventEx::MouseEventEx(InstanceTraits::Traits &t) :
    MouseEvent(t), mouseIdx(0), buttonIdx(0), nestingIdx(0) {
}

Object *MouseEventEx::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).MouseEventExClass;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const MemberInfo MouseEventEx::mi[3] = {
    {"mouseIdx", NULL, offsetof(Instances::fl_gfx::MouseEventEx, mouseIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
    {"buttonIdx", NULL, offsetof(Instances::fl_gfx::MouseEventEx, buttonIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
    {"nestingIdx", NULL, offsetof(Instances::fl_gfx::MouseEventEx, nestingIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
};

MouseEventEx::MouseEventEx(VM &vm, const ClassInfo &ci) : fl_events::MouseEvent(vm, ci) {}

void MouseEventEx::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<MouseEventEx &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

MouseEventEx::MouseEventEx(ClassTraits::Traits &t) :
    Class(t), LEFT_BUTTON(0), RIGHT_BUTTON(1), MIDDLE_BUTTON(2) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const MemberInfo MouseEventEx::mi[3] = {
    {"LEFT_BUTTON", NULL, offsetof(Classes::fl_gfx::MouseEventEx, LEFT_BUTTON), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"RIGHT_BUTTON", NULL, offsetof(Classes::fl_gfx::MouseEventEx, RIGHT_BUTTON), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"MIDDLE_BUTTON", NULL, offsetof(Classes::fl_gfx::MouseEventEx, MIDDLE_BUTTON), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

MouseEventEx::MouseEventEx(VM &vm, const ClassInfo &ci) : fl_events::MouseEvent(vm, ci) {}

Pickable<Traits> MouseEventEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MouseEventEx(vm, AS3::fl_gfx::MouseEventExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::MouseEventExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo MouseEventExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::MouseEventEx::InstanceType),
    0, 3, 0, 3,
    "MouseEventEx", "scaleform.gfx", &AS3::fl_events::MouseEventTI,
    TypeInfo::None
};

const ClassInfo MouseEventExCI = {
    &MouseEventExTI,
    ClassTraits::fl_gfx::MouseEventEx::MakeClassTraits,
    NULL,
    ClassTraits::fl_gfx::MouseEventEx::mi,
    NULL,
    InstanceTraits::fl_gfx::MouseEventEx::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

SystemEx::SystemEx(ClassTraits::Traits &t) :
    Class(t), REPORT_SHORT_FILENAMES(1), REPORT_NO_CIRCULAR_REFERENCES(2), REPORT_SUPPRESS_OVERALL_STATS(4),
    REPORT_ONLY_ANON_OBJ_ADDRESSES(8) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

void Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::setBackgroundAlpha(const Scaleform::GFx::AS3::Value &apArg2, double apArg3) {
    static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl()->SetBackgroundAlpha(apArg3);
}

void Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::getStackTrace(Scaleform::GFx::ASString &result) {
    GetTraits().GetVM().GetStackTraceASString(result, "\t");
}

void Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::getCodeFileName(Scaleform::GFx::ASString &result) {
    GetTraits().GetVM().GetCodeFileName(result);
}

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_actionVerboseSet, const Value, bool>
    TFunc_Classes_SystemEx_actionVerboseSet;
typedef ThunkFunc0<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_actionVerboseGet, bool>
    TFunc_Classes_SystemEx_actionVerboseGet;
typedef ThunkFunc1<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_setBackgroundAlpha, const Value, double>
    TFunc_Classes_SystemEx_setBackgroundAlpha;
typedef ThunkFunc0<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_getStackTrace, ASString> TFunc_Classes_SystemEx_getStackTrace;
typedef ThunkFunc0<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_getCodeFileName, ASString>
    TFunc_Classes_SystemEx_getCodeFileName;
typedef ThunkFunc0<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_getCodeFileNames, SPtr<Instances::fl::Array>>
    TFunc_Classes_SystemEx_getCodeFileNames;
typedef ThunkFunc1<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_describeType, ASString, const Value &>
    TFunc_Classes_SystemEx_describeType;
typedef ThunkFunc3<Classes::fl_gfx::SystemEx, Classes::fl_gfx::SystemEx::mid_printObjectsReport, const Value, bool, unsigned long,
                    const ASString &> TFunc_Classes_SystemEx_printObjectsReport;

template <> const TFunc_Classes_SystemEx_actionVerboseSet::TMethod TFunc_Classes_SystemEx_actionVerboseSet::Method
    = &Classes::fl_gfx::SystemEx::actionVerboseSet;
template <> const TFunc_Classes_SystemEx_actionVerboseGet::TMethod TFunc_Classes_SystemEx_actionVerboseGet::Method
    = &Classes::fl_gfx::SystemEx::actionVerboseGet;
template <> const TFunc_Classes_SystemEx_setBackgroundAlpha::TMethod TFunc_Classes_SystemEx_setBackgroundAlpha::Method
    = &Classes::fl_gfx::SystemEx::setBackgroundAlpha;
template <> const TFunc_Classes_SystemEx_getStackTrace::TMethod TFunc_Classes_SystemEx_getStackTrace::Method
    = &Classes::fl_gfx::SystemEx::getStackTrace;
template <> const TFunc_Classes_SystemEx_getCodeFileName::TMethod TFunc_Classes_SystemEx_getCodeFileName::Method
    = &Classes::fl_gfx::SystemEx::getCodeFileName;
template <> const TFunc_Classes_SystemEx_getCodeFileNames::TMethod TFunc_Classes_SystemEx_getCodeFileNames::Method
    = &Classes::fl_gfx::SystemEx::getCodeFileNames;
template <> const TFunc_Classes_SystemEx_describeType::TMethod TFunc_Classes_SystemEx_describeType::Method
    = &Classes::fl_gfx::SystemEx::describeType;
template <> const TFunc_Classes_SystemEx_printObjectsReport::TMethod TFunc_Classes_SystemEx_printObjectsReport::Method
    = &Classes::fl_gfx::SystemEx::printObjectsReport;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *SystemEx::tit[14] = {
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::StringTI, NULL,
    NULL, &AS3::fl::BooleanTI, &AS3::fl::uintTI, &AS3::fl::StringTI,
};

const Abc::ConstValue SystemEx::dva[3] = {
    {Abc::CONSTANT_True, 0}, {Abc::CONSTANT_UInt, 7}, {Abc::CONSTANT_Null, 0},
};

const ThunkInfo SystemEx::ti[8] = {
    {TFunc_Classes_SystemEx_actionVerboseSet::Func, &SystemEx::tit[0], "actionVerbose", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_SystemEx_actionVerboseGet::Func, &SystemEx::tit[2], "actionVerbose", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_SystemEx_setBackgroundAlpha::Func, &SystemEx::tit[3], "setBackgroundAlpha", NULL, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Classes_SystemEx_getStackTrace::Func, &SystemEx::tit[5], "getStackTrace", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_SystemEx_getCodeFileName::Func, &SystemEx::tit[6], "getCodeFileName", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_SystemEx_getCodeFileNames::Func, &SystemEx::tit[7], "getCodeFileNames", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Classes_SystemEx_describeType::Func, &SystemEx::tit[8], "describeType", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_SystemEx_printObjectsReport::Func, &SystemEx::tit[10], "printObjectsReport", NULL, Abc::NS_Public, CT_Method, 0, 3, 0,
     3, &SystemEx::dva[0]},
};

const MemberInfo SystemEx::mi[4] = {
    {"REPORT_SHORT_FILENAMES", NULL, offsetof(Classes::fl_gfx::SystemEx, REPORT_SHORT_FILENAMES), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"REPORT_NO_CIRCULAR_REFERENCES", NULL, offsetof(Classes::fl_gfx::SystemEx, REPORT_NO_CIRCULAR_REFERENCES), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"REPORT_SUPPRESS_OVERALL_STATS", NULL, offsetof(Classes::fl_gfx::SystemEx, REPORT_SUPPRESS_OVERALL_STATS), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"REPORT_ONLY_ANON_OBJ_ADDRESSES", NULL, offsetof(Classes::fl_gfx::SystemEx, REPORT_ONLY_ANON_OBJ_ADDRESSES), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

SystemEx::SystemEx(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SystemEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SystemEx(vm, AS3::fl_gfx::SystemExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::SystemExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo SystemExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::SystemEx::InstanceType),
    8, 4, 0, 0,
    "SystemEx", "scaleform.gfx", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SystemExCI = {
    &SystemExTI,
    ClassTraits::fl_gfx::SystemEx::MakeClassTraits,
    ClassTraits::fl_gfx::SystemEx::ti,
    ClassTraits::fl_gfx::SystemEx::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

FocusManager::FocusManager(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

void Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::alwaysEnableArrowKeysSet(const Scaleform::GFx::AS3::Value &result, bool value) {
    if (static_cast<ASVM *>(&GetTraits().GetVM())->ExtensionsEnabled) {
        MovieImpl *pMovieImpl = static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl();
        static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl()->Flags &= ~0x3000000;
        pMovieImpl->Flags |= (value & 3) * 0x1000000;
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_alwaysEnableArrowKeysSet, const Value, bool>
    TFunc_Classes_FocusManager_alwaysEnableArrowKeysSet;
typedef ThunkFunc0<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_alwaysEnableArrowKeysGet, bool>
    TFunc_Classes_FocusManager_alwaysEnableArrowKeysGet;
typedef ThunkFunc1<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_disableFocusKeysSet, const Value, bool>
    TFunc_Classes_FocusManager_disableFocusKeysSet;
typedef ThunkFunc0<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_disableFocusKeysGet, bool>
    TFunc_Classes_FocusManager_disableFocusKeysGet;
typedef ThunkFunc4<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_moveFocus,
                    SPtr<Instances::fl_display::InteractiveObject>, const ASString &, Instances::fl_display::InteractiveObject *, bool,
                    unsigned long> TFunc_Classes_FocusManager_moveFocus;
typedef ThunkFunc6<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_findFocus,
                    SPtr<Instances::fl_display::InteractiveObject>, const ASString &, Instances::fl_display::DisplayObjectContainer *,
                    bool, Instances::fl_display::InteractiveObject *, bool, unsigned long> TFunc_Classes_FocusManager_findFocus;
typedef ThunkFunc2<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_setFocus, const Value,
                    Instances::fl_display::InteractiveObject *, unsigned long> TFunc_Classes_FocusManager_setFocus;
typedef ThunkFunc1<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_getFocus,
                    SPtr<Instances::fl_display::InteractiveObject>, unsigned long> TFunc_Classes_FocusManager_getFocus;
typedef ThunkFunc0<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_numFocusGroupsGet, unsigned long>
    TFunc_Classes_FocusManager_numFocusGroupsGet;
typedef ThunkFunc2<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_setFocusGroupMask, const Value,
                    Instances::fl_display::InteractiveObject *, unsigned long> TFunc_Classes_FocusManager_setFocusGroupMask;
typedef ThunkFunc1<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_getFocusGroupMask, unsigned long,
                    Instances::fl_display::InteractiveObject *> TFunc_Classes_FocusManager_getFocusGroupMask;
typedef ThunkFunc2<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_setControllerFocusGroup, bool, unsigned long,
                    unsigned long> TFunc_Classes_FocusManager_setControllerFocusGroup;
typedef ThunkFunc1<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_getControllerFocusGroup, unsigned long,
                    unsigned long> TFunc_Classes_FocusManager_getControllerFocusGroup;
typedef ThunkFunc1<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_getControllerMaskByFocusGroup, unsigned long,
                    unsigned long> TFunc_Classes_FocusManager_getControllerMaskByFocusGroup;
typedef ThunkFunc1<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_getModalClip, SPtr<Instances::fl_display::Sprite>,
                    unsigned long> TFunc_Classes_FocusManager_getModalClip;
typedef ThunkFunc2<Classes::fl_gfx::FocusManager, Classes::fl_gfx::FocusManager::mid_setModalClip, const Value,
                    Instances::fl_display::Sprite *, unsigned long> TFunc_Classes_FocusManager_setModalClip;

template <> const TFunc_Classes_FocusManager_alwaysEnableArrowKeysSet::TMethod TFunc_Classes_FocusManager_alwaysEnableArrowKeysSet::Method
    = &Classes::fl_gfx::FocusManager::alwaysEnableArrowKeysSet;
template <> const TFunc_Classes_FocusManager_alwaysEnableArrowKeysGet::TMethod TFunc_Classes_FocusManager_alwaysEnableArrowKeysGet::Method
    = &Classes::fl_gfx::FocusManager::alwaysEnableArrowKeysGet;
template <> const TFunc_Classes_FocusManager_disableFocusKeysSet::TMethod TFunc_Classes_FocusManager_disableFocusKeysSet::Method
    = &Classes::fl_gfx::FocusManager::disableFocusKeysSet;
template <> const TFunc_Classes_FocusManager_disableFocusKeysGet::TMethod TFunc_Classes_FocusManager_disableFocusKeysGet::Method
    = &Classes::fl_gfx::FocusManager::disableFocusKeysGet;
template <> const TFunc_Classes_FocusManager_moveFocus::TMethod TFunc_Classes_FocusManager_moveFocus::Method
    = &Classes::fl_gfx::FocusManager::moveFocus;
template <> const TFunc_Classes_FocusManager_findFocus::TMethod TFunc_Classes_FocusManager_findFocus::Method
    = &Classes::fl_gfx::FocusManager::findFocus;
template <> const TFunc_Classes_FocusManager_setFocus::TMethod TFunc_Classes_FocusManager_setFocus::Method
    = &Classes::fl_gfx::FocusManager::setFocus;
template <> const TFunc_Classes_FocusManager_getFocus::TMethod TFunc_Classes_FocusManager_getFocus::Method
    = &Classes::fl_gfx::FocusManager::getFocus;
template <> const TFunc_Classes_FocusManager_numFocusGroupsGet::TMethod TFunc_Classes_FocusManager_numFocusGroupsGet::Method
    = &Classes::fl_gfx::FocusManager::numFocusGroupsGet;
template <> const TFunc_Classes_FocusManager_setFocusGroupMask::TMethod TFunc_Classes_FocusManager_setFocusGroupMask::Method
    = &Classes::fl_gfx::FocusManager::setFocusGroupMask;
template <> const TFunc_Classes_FocusManager_getFocusGroupMask::TMethod TFunc_Classes_FocusManager_getFocusGroupMask::Method
    = &Classes::fl_gfx::FocusManager::getFocusGroupMask;
template <> const TFunc_Classes_FocusManager_setControllerFocusGroup::TMethod TFunc_Classes_FocusManager_setControllerFocusGroup::Method
    = &Classes::fl_gfx::FocusManager::setControllerFocusGroup;
template <> const TFunc_Classes_FocusManager_getControllerFocusGroup::TMethod TFunc_Classes_FocusManager_getControllerFocusGroup::Method
    = &Classes::fl_gfx::FocusManager::getControllerFocusGroup;
template <> const TFunc_Classes_FocusManager_getControllerMaskByFocusGroup::TMethod TFunc_Classes_FocusManager_getControllerMaskByFocusGroup::Method
    = &Classes::fl_gfx::FocusManager::getControllerMaskByFocusGroup;
template <> const TFunc_Classes_FocusManager_getModalClip::TMethod TFunc_Classes_FocusManager_getModalClip::Method
    = &Classes::fl_gfx::FocusManager::getModalClip;
template <> const TFunc_Classes_FocusManager_setModalClip::TMethod TFunc_Classes_FocusManager_setModalClip::Method
    = &Classes::fl_gfx::FocusManager::setModalClip;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *FocusManager::tit[41] = {
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl_display::InteractiveObjectTI, &AS3::fl::StringTI, &AS3::fl_display::InteractiveObjectTI, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI,
    &AS3::fl_display::InteractiveObjectTI, &AS3::fl::StringTI, &AS3::fl_display::DisplayObjectContainerTI, &AS3::fl::BooleanTI,
    &AS3::fl_display::InteractiveObjectTI, &AS3::fl::BooleanTI, &AS3::fl::uintTI,
    NULL, &AS3::fl_display::InteractiveObjectTI, &AS3::fl::uintTI,
    &AS3::fl_display::InteractiveObjectTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl_display::InteractiveObjectTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl_display::InteractiveObjectTI,
    &AS3::fl::BooleanTI, &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl_display::SpriteTI, &AS3::fl::uintTI,
    NULL, &AS3::fl_display::SpriteTI, &AS3::fl::uintTI,
};

const ThunkInfo FocusManager::ti[16] = {
    {TFunc_Classes_FocusManager_alwaysEnableArrowKeysSet::Func, &FocusManager::tit[0], "alwaysEnableArrowKeys", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_FocusManager_alwaysEnableArrowKeysGet::Func, &FocusManager::tit[2], "alwaysEnableArrowKeys", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_FocusManager_disableFocusKeysSet::Func, &FocusManager::tit[3], "disableFocusKeys", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Classes_FocusManager_disableFocusKeysGet::Func, &FocusManager::tit[5], "disableFocusKeys", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Classes_FocusManager_moveFocus::Func, &FocusManager::tit[6], "moveFocus", NULL, Abc::NS_Public, CT_Method, 1, 4, 0, 0, NULL},
    {TFunc_Classes_FocusManager_findFocus::Func, &FocusManager::tit[11], "findFocus", NULL, Abc::NS_Public, CT_Method, 1, 6, 0, 0, NULL},
    {TFunc_Classes_FocusManager_setFocus::Func, &FocusManager::tit[18], "setFocus", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Classes_FocusManager_getFocus::Func, &FocusManager::tit[21], "getFocus", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {TFunc_Classes_FocusManager_numFocusGroupsGet::Func, &FocusManager::tit[23], "numFocusGroups", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Classes_FocusManager_setFocusGroupMask::Func, &FocusManager::tit[24], "setFocusGroupMask", NULL, Abc::NS_Public, CT_Method, 2,
     2, 0, 0, NULL},
    {TFunc_Classes_FocusManager_getFocusGroupMask::Func, &FocusManager::tit[27], "getFocusGroupMask", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {TFunc_Classes_FocusManager_setControllerFocusGroup::Func, &FocusManager::tit[29], "setControllerFocusGroup", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_FocusManager_getControllerFocusGroup::Func, &FocusManager::tit[32], "getControllerFocusGroup", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_FocusManager_getControllerMaskByFocusGroup::Func, &FocusManager::tit[34], "getControllerMaskByFocusGroup", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_FocusManager_getModalClip::Func, &FocusManager::tit[36], "getModalClip", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0,
     NULL},
    {TFunc_Classes_FocusManager_setModalClip::Func, &FocusManager::tit[38], "setModalClip", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
};

FocusManager::FocusManager(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> FocusManager::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FocusManager(vm, AS3::fl_gfx::FocusManagerCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::FocusManagerCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo FocusManagerTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::FocusManager::InstanceType),
    16, 0, 0, 0,
    "FocusManager", "scaleform.gfx", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo FocusManagerCI = {
    &FocusManagerTI,
    ClassTraits::fl_gfx::FocusManager::MakeClassTraits,
    ClassTraits::fl_gfx::FocusManager::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

Extensions::Extensions(ClassTraits::Traits &t) :
    Class(t), EDGEAA_INHERIT(0), EDGEAA_ON(1), EDGEAA_OFF(2), EDGEAA_DISABLE(3) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

void Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::noInvisibleAdvanceSet(const Scaleform::GFx::AS3::Value &result, bool value) {
    if (static_cast<ASVM *>(&GetTraits().GetVM())->ExtensionsEnabled) {
        if (value) {
            static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl()->Flags |= 0x800;
            return;
        }
        static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl()->Flags &= ~0x800;
    }
}

void Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::setMouseCursorType(const Scaleform::GFx::AS3::Value &apArg2,
    const Scaleform::GFx::ASString &apArg3, unsigned long apArg4) {
    static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieRoot()->SetMouseCursorType(apArg3, apArg4);
}

void Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getEdgeAAMode(unsigned long &result,
    Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *dispObj) {
    switch ((*dispObj->pDispObj).GetRenderNode()->GetReadOnlyData()->Flags & 0xC) {
    case 4:
        result = EDGEAA_ON;
        break;
    case 8:
        result = EDGEAA_OFF;
        break;
    case 12:
        result = EDGEAA_DISABLE;
        break;
    default:
        result = EDGEAA_INHERIT;
        break;
    }
}

void Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::setEdgeAAMode(const Scaleform::GFx::AS3::Value &unused,
    Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *src, unsigned long id) {
    Scaleform::Render::EdgeAAMode offset = Scaleform::Render::EdgeAA_Inherit;
    if (id == EDGEAA_DISABLE) {
        offset = Scaleform::Render::EdgeAA_Disable;
    } else if (id == EDGEAA_ON) {
        offset = Scaleform::Render::EdgeAA_On;
    } else if (id == EDGEAA_OFF)
        offset = Scaleform::Render::EdgeAA_Off;
    (*src->pDispObj).GetRenderNode()->SetEdgeAAMode(offset);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void Extensions::isScaleformGet(bool &result) {
    result = true;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_enabledSet, const Value, bool>
    TFunc_Classes_Extensions_enabledSet;
typedef ThunkFunc0<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_enabledGet, bool> TFunc_Classes_Extensions_enabledGet;
typedef ThunkFunc1<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_noInvisibleAdvanceSet, const Value, bool>
    TFunc_Classes_Extensions_noInvisibleAdvanceSet;
typedef ThunkFunc0<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_noInvisibleAdvanceGet, bool>
    TFunc_Classes_Extensions_noInvisibleAdvanceGet;
typedef ThunkFunc3<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_getTopMostEntity,
                    SPtr<Instances::fl_display::DisplayObject>, double, double, bool> TFunc_Classes_Extensions_getTopMostEntity;
typedef ThunkFunc2<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_getMouseTopMostEntity,
                    SPtr<Instances::fl_display::DisplayObject>, bool, unsigned long> TFunc_Classes_Extensions_getMouseTopMostEntity;
typedef ThunkFunc2<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_setMouseCursorType, const Value, const ASString &,
                    unsigned long> TFunc_Classes_Extensions_setMouseCursorType;
typedef ThunkFunc1<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_getMouseCursorType, ASString, unsigned long>
    TFunc_Classes_Extensions_getMouseCursorType;
typedef ThunkFunc1<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_getEdgeAAMode, unsigned long,
                    Instances::fl_display::DisplayObject *> TFunc_Classes_Extensions_getEdgeAAMode;
typedef ThunkFunc2<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_setEdgeAAMode, const Value,
                    Instances::fl_display::DisplayObject *, unsigned long> TFunc_Classes_Extensions_setEdgeAAMode;
typedef ThunkFunc0<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_numControllersGet, unsigned long>
    TFunc_Classes_Extensions_numControllersGet;
typedef ThunkFunc0<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_visibleRectGet, SPtr<Instances::fl_geom::Rectangle>>
    TFunc_Classes_Extensions_visibleRectGet;
typedef ThunkFunc0<Classes::fl_gfx::Extensions, Classes::fl_gfx::Extensions::mid_isScaleformGet, bool>
    TFunc_Classes_Extensions_isScaleformGet;

template <> const TFunc_Classes_Extensions_enabledSet::TMethod TFunc_Classes_Extensions_enabledSet::Method
    = &Classes::fl_gfx::Extensions::enabledSet;
template <> const TFunc_Classes_Extensions_enabledGet::TMethod TFunc_Classes_Extensions_enabledGet::Method
    = &Classes::fl_gfx::Extensions::enabledGet;
template <> const TFunc_Classes_Extensions_noInvisibleAdvanceSet::TMethod TFunc_Classes_Extensions_noInvisibleAdvanceSet::Method
    = &Classes::fl_gfx::Extensions::noInvisibleAdvanceSet;
template <> const TFunc_Classes_Extensions_noInvisibleAdvanceGet::TMethod TFunc_Classes_Extensions_noInvisibleAdvanceGet::Method
    = &Classes::fl_gfx::Extensions::noInvisibleAdvanceGet;
template <> const TFunc_Classes_Extensions_getTopMostEntity::TMethod TFunc_Classes_Extensions_getTopMostEntity::Method
    = &Classes::fl_gfx::Extensions::getTopMostEntity;
template <> const TFunc_Classes_Extensions_getMouseTopMostEntity::TMethod TFunc_Classes_Extensions_getMouseTopMostEntity::Method
    = &Classes::fl_gfx::Extensions::getMouseTopMostEntity;
template <> const TFunc_Classes_Extensions_setMouseCursorType::TMethod TFunc_Classes_Extensions_setMouseCursorType::Method
    = &Classes::fl_gfx::Extensions::setMouseCursorType;
template <> const TFunc_Classes_Extensions_getMouseCursorType::TMethod TFunc_Classes_Extensions_getMouseCursorType::Method
    = &Classes::fl_gfx::Extensions::getMouseCursorType;
template <> const TFunc_Classes_Extensions_getEdgeAAMode::TMethod TFunc_Classes_Extensions_getEdgeAAMode::Method
    = &Classes::fl_gfx::Extensions::getEdgeAAMode;
template <> const TFunc_Classes_Extensions_setEdgeAAMode::TMethod TFunc_Classes_Extensions_setEdgeAAMode::Method
    = &Classes::fl_gfx::Extensions::setEdgeAAMode;
template <> const TFunc_Classes_Extensions_numControllersGet::TMethod TFunc_Classes_Extensions_numControllersGet::Method
    = &Classes::fl_gfx::Extensions::numControllersGet;
template <> const TFunc_Classes_Extensions_visibleRectGet::TMethod TFunc_Classes_Extensions_visibleRectGet::Method
    = &Classes::fl_gfx::Extensions::visibleRectGet;
template <> const TFunc_Classes_Extensions_isScaleformGet::TMethod TFunc_Classes_Extensions_isScaleformGet::Method
    = &Classes::fl_gfx::Extensions::isScaleformGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *Extensions::tit[26] = {
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::BooleanTI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl::BooleanTI, &AS3::fl::uintTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl_geom::RectangleTI,
    &AS3::fl::BooleanTI,
};

const Abc::ConstValue Extensions::dva[3] = {
    {Abc::CONSTANT_True, 0}, {Abc::CONSTANT_True, 0}, {Abc::CONSTANT_UInt, 0},
};

const ThunkInfo Extensions::ti[13] = {
    {TFunc_Classes_Extensions_enabledSet::Func, &Extensions::tit[0], "enabled", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Extensions_enabledGet::Func, &Extensions::tit[2], "enabled", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Extensions_noInvisibleAdvanceSet::Func, &Extensions::tit[3], "noInvisibleAdvance", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Classes_Extensions_noInvisibleAdvanceGet::Func, &Extensions::tit[5], "noInvisibleAdvance", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Classes_Extensions_getTopMostEntity::Func, &Extensions::tit[6], "getTopMostEntity", NULL, Abc::NS_Public, CT_Method, 2, 3, 0,
     1, &Extensions::dva[0]},
    {TFunc_Classes_Extensions_getMouseTopMostEntity::Func, &Extensions::tit[10], "getMouseTopMostEntity", NULL, Abc::NS_Public,
     CT_Method, 0, 2, 0, 2, &Extensions::dva[1]},
    {TFunc_Classes_Extensions_setMouseCursorType::Func, &Extensions::tit[13], "setMouseCursorType", NULL, Abc::NS_Public, CT_Method, 1,
     2, 0, 0, NULL},
    {TFunc_Classes_Extensions_getMouseCursorType::Func, &Extensions::tit[16], "getMouseCursorType", NULL, Abc::NS_Public, CT_Method, 0,
     1, 0, 0, NULL},
    {TFunc_Classes_Extensions_getEdgeAAMode::Func, &Extensions::tit[18], "getEdgeAAMode", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Classes_Extensions_setEdgeAAMode::Func, &Extensions::tit[20], "setEdgeAAMode", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
    {TFunc_Classes_Extensions_numControllersGet::Func, &Extensions::tit[23], "numControllers", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Classes_Extensions_visibleRectGet::Func, &Extensions::tit[24], "visibleRect", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Extensions_isScaleformGet::Func, &Extensions::tit[25], "isScaleform", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

const MemberInfo Extensions::mi[4] = {
    {"EDGEAA_INHERIT", NULL, offsetof(Classes::fl_gfx::Extensions, EDGEAA_INHERIT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"EDGEAA_ON", NULL, offsetof(Classes::fl_gfx::Extensions, EDGEAA_ON), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"EDGEAA_OFF", NULL, offsetof(Classes::fl_gfx::Extensions, EDGEAA_OFF), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"EDGEAA_DISABLE", NULL, offsetof(Classes::fl_gfx::Extensions, EDGEAA_DISABLE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

Extensions::Extensions(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Extensions::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Extensions(vm, AS3::fl_gfx::ExtensionsCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::ExtensionsCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo ExtensionsTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::Extensions::InstanceType),
    13, 4, 0, 0,
    "Extensions", "scaleform.gfx", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ExtensionsCI = {
    &ExtensionsTI,
    ClassTraits::fl_gfx::Extensions::MakeClassTraits,
    ClassTraits::fl_gfx::Extensions::ti,
    ClassTraits::fl_gfx::Extensions::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

DisplayObjectEx::DisplayObjectEx(ClassTraits::Traits &t) : Class(t) {}

void DisplayObjectEx::disableBatching(const Value &result, Instances::fl_display::DisplayObject *apDisplayObject, bool abValue) {
    if (apDisplayObject)
        apDisplayObject->pDispObj->DisableBatching(abValue);
}

void DisplayObjectEx::isBatchingDisabled(bool &arValue, Instances::fl_display::DisplayObject *apDisplayObject) {
    if (apDisplayObject)
        arValue = apDisplayObject->pDispObj->IsBatchingDisabled();
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

void Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::setRendererString(const Scaleform::GFx::AS3::Value &result,
    Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *object, const Scaleform::GFx::ASString &text) {
    if (object)
        (*object->pDispObj).SetRendererString(text.ToCStr());
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void DisplayObjectEx::setRendererFloat(const Value &result, Instances::fl_display::DisplayObject *apDisplayObject, double adValue) {
    if (apDisplayObject)
        apDisplayObject->pDispObj->SetRendererFloat(static_cast<float>(adValue));
}

void DisplayObjectEx::getRendererFloat(double &arValue, Instances::fl_display::DisplayObject *apDisplayObject) {
    if (apDisplayObject)
        arValue = static_cast<double>(apDisplayObject->pDispObj->GetRendererFloat());
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Classes::fl_gfx::DisplayObjectEx, Classes::fl_gfx::DisplayObjectEx::mid_disableBatching, const Value,
                    Instances::fl_display::DisplayObject *, bool> TFunc_Classes_DisplayObjectEx_disableBatching;
typedef ThunkFunc1<Classes::fl_gfx::DisplayObjectEx, Classes::fl_gfx::DisplayObjectEx::mid_isBatchingDisabled, bool,
                    Instances::fl_display::DisplayObject *> TFunc_Classes_DisplayObjectEx_isBatchingDisabled;
typedef ThunkFunc2<Classes::fl_gfx::DisplayObjectEx, Classes::fl_gfx::DisplayObjectEx::mid_setRendererString, const Value,
                    Instances::fl_display::DisplayObject *, const ASString &> TFunc_Classes_DisplayObjectEx_setRendererString;
typedef ThunkFunc1<Classes::fl_gfx::DisplayObjectEx, Classes::fl_gfx::DisplayObjectEx::mid_getRendererString, ASString,
                    Instances::fl_display::DisplayObject *> TFunc_Classes_DisplayObjectEx_getRendererString;
typedef ThunkFunc2<Classes::fl_gfx::DisplayObjectEx, Classes::fl_gfx::DisplayObjectEx::mid_setRendererFloat, const Value,
                    Instances::fl_display::DisplayObject *, double> TFunc_Classes_DisplayObjectEx_setRendererFloat;
typedef ThunkFunc1<Classes::fl_gfx::DisplayObjectEx, Classes::fl_gfx::DisplayObjectEx::mid_getRendererFloat, double,
                    Instances::fl_display::DisplayObject *> TFunc_Classes_DisplayObjectEx_getRendererFloat;

template <> const TFunc_Classes_DisplayObjectEx_disableBatching::TMethod TFunc_Classes_DisplayObjectEx_disableBatching::Method
    = &Classes::fl_gfx::DisplayObjectEx::disableBatching;
template <> const TFunc_Classes_DisplayObjectEx_isBatchingDisabled::TMethod TFunc_Classes_DisplayObjectEx_isBatchingDisabled::Method
    = &Classes::fl_gfx::DisplayObjectEx::isBatchingDisabled;
template <> const TFunc_Classes_DisplayObjectEx_setRendererString::TMethod TFunc_Classes_DisplayObjectEx_setRendererString::Method
    = &Classes::fl_gfx::DisplayObjectEx::setRendererString;
template <> const TFunc_Classes_DisplayObjectEx_getRendererString::TMethod TFunc_Classes_DisplayObjectEx_getRendererString::Method
    = &Classes::fl_gfx::DisplayObjectEx::getRendererString;
template <> const TFunc_Classes_DisplayObjectEx_setRendererFloat::TMethod TFunc_Classes_DisplayObjectEx_setRendererFloat::Method
    = &Classes::fl_gfx::DisplayObjectEx::setRendererFloat;
template <> const TFunc_Classes_DisplayObjectEx_getRendererFloat::TMethod TFunc_Classes_DisplayObjectEx_getRendererFloat::Method
    = &Classes::fl_gfx::DisplayObjectEx::getRendererFloat;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *DisplayObjectEx::tit[15] = {
    NULL, &AS3::fl_display::DisplayObjectTI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl_display::DisplayObjectTI,
    NULL, &AS3::fl_display::DisplayObjectTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl_display::DisplayObjectTI,
};

const ThunkInfo DisplayObjectEx::ti[6] = {
    {TFunc_Classes_DisplayObjectEx_disableBatching::Func, &DisplayObjectEx::tit[0], "disableBatching", NULL, Abc::NS_Public, CT_Method,
     2, 2, 0, 0, NULL},
    {TFunc_Classes_DisplayObjectEx_isBatchingDisabled::Func, &DisplayObjectEx::tit[3], "isBatchingDisabled", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_DisplayObjectEx_setRendererString::Func, &DisplayObjectEx::tit[5], "setRendererString", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_DisplayObjectEx_getRendererString::Func, &DisplayObjectEx::tit[8], "getRendererString", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_DisplayObjectEx_setRendererFloat::Func, &DisplayObjectEx::tit[10], "setRendererFloat", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_DisplayObjectEx_getRendererFloat::Func, &DisplayObjectEx::tit[13], "getRendererFloat", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
};

DisplayObjectEx::DisplayObjectEx(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> DisplayObjectEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DisplayObjectEx(vm, AS3::fl_gfx::DisplayObjectExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::DisplayObjectExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo DisplayObjectExTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_gfx::DisplayObjectEx::InstanceType),
    6, 0, 0, 0,
    "DisplayObjectEx", "scaleform.gfx", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo DisplayObjectExCI = {
    &DisplayObjectExTI,
    ClassTraits::fl_gfx::DisplayObjectEx::MakeClassTraits,
    ClassTraits::fl_gfx::DisplayObjectEx::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

InteractiveObjectEx::InteractiveObjectEx(ClassTraits::Traits &t) : Class(t) {}

void InteractiveObjectEx::getTopmostLevel(bool &arValue, Instances::fl_display::InteractiveObject *apInteractiveObject) {
    if (apInteractiveObject && apInteractiveObject->pDispObj && apInteractiveObject->pDispObj->IsInteractiveObject())
        arValue = apInteractiveObject->pDispObj->IsTopmostLevelFlagSet();
    else
        arValue = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Classes::fl_gfx::InteractiveObjectEx, Classes::fl_gfx::InteractiveObjectEx::mid_setHitTestDisable, const Value,
                    Instances::fl_display::InteractiveObject *, bool> TFunc_Classes_InteractiveObjectEx_setHitTestDisable;
typedef ThunkFunc1<Classes::fl_gfx::InteractiveObjectEx, Classes::fl_gfx::InteractiveObjectEx::mid_getHitTestDisable, bool,
                    Instances::fl_display::InteractiveObject *> TFunc_Classes_InteractiveObjectEx_getHitTestDisable;
typedef ThunkFunc2<Classes::fl_gfx::InteractiveObjectEx, Classes::fl_gfx::InteractiveObjectEx::mid_setTopmostLevel, const Value,
                    Instances::fl_display::InteractiveObject *, bool> TFunc_Classes_InteractiveObjectEx_setTopmostLevel;
typedef ThunkFunc1<Classes::fl_gfx::InteractiveObjectEx, Classes::fl_gfx::InteractiveObjectEx::mid_getTopmostLevel, bool,
                    Instances::fl_display::InteractiveObject *> TFunc_Classes_InteractiveObjectEx_getTopmostLevel;

template <> const TFunc_Classes_InteractiveObjectEx_setHitTestDisable::TMethod TFunc_Classes_InteractiveObjectEx_setHitTestDisable::Method
    = &Classes::fl_gfx::InteractiveObjectEx::setHitTestDisable;
template <> const TFunc_Classes_InteractiveObjectEx_getHitTestDisable::TMethod TFunc_Classes_InteractiveObjectEx_getHitTestDisable::Method
    = &Classes::fl_gfx::InteractiveObjectEx::getHitTestDisable;
template <> const TFunc_Classes_InteractiveObjectEx_setTopmostLevel::TMethod TFunc_Classes_InteractiveObjectEx_setTopmostLevel::Method
    = &Classes::fl_gfx::InteractiveObjectEx::setTopmostLevel;
template <> const TFunc_Classes_InteractiveObjectEx_getTopmostLevel::TMethod TFunc_Classes_InteractiveObjectEx_getTopmostLevel::Method
    = &Classes::fl_gfx::InteractiveObjectEx::getTopmostLevel;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *InteractiveObjectEx::tit[10] = {
    NULL, &AS3::fl_display::InteractiveObjectTI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl_display::InteractiveObjectTI,
    NULL, &AS3::fl_display::InteractiveObjectTI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl_display::InteractiveObjectTI,
};

const ThunkInfo InteractiveObjectEx::ti[4] = {
    {TFunc_Classes_InteractiveObjectEx_setHitTestDisable::Func, &InteractiveObjectEx::tit[0], "setHitTestDisable", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_InteractiveObjectEx_getHitTestDisable::Func, &InteractiveObjectEx::tit[3], "getHitTestDisable", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_InteractiveObjectEx_setTopmostLevel::Func, &InteractiveObjectEx::tit[5], "setTopmostLevel", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_InteractiveObjectEx_getTopmostLevel::Func, &InteractiveObjectEx::tit[8], "getTopmostLevel", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
};

InteractiveObjectEx::InteractiveObjectEx(VM &vm, const ClassInfo &ci) : fl_gfx::DisplayObjectEx(vm, ci) {}

Pickable<Traits> InteractiveObjectEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) InteractiveObjectEx(vm, AS3::fl_gfx::InteractiveObjectExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::InteractiveObjectExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo InteractiveObjectExTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_gfx::InteractiveObjectEx::InstanceType),
    4, 0, 0, 0,
    "InteractiveObjectEx", "scaleform.gfx", &AS3::fl_gfx::DisplayObjectExTI,
    TypeInfo::None
};

const ClassInfo InteractiveObjectExCI = {
    &InteractiveObjectExTI,
    ClassTraits::fl_gfx::InteractiveObjectEx::MakeClassTraits,
    ClassTraits::fl_gfx::InteractiveObjectEx::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

TextEventEx::TextEventEx(InstanceTraits::Traits &t) : TextEvent(t), controllerIdx(0), buttonIdx(0) {}

Object *TextEventEx::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).TextEventExClass;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const MemberInfo TextEventEx::mi[2] = {
    {"controllerIdx", NULL, offsetof(Instances::fl_gfx::TextEventEx, controllerIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
    {"buttonIdx", NULL, offsetof(Instances::fl_gfx::TextEventEx, buttonIdx), Abc::NS_Public, SlotInfo::BT_UInt, 0},
};

TextEventEx::TextEventEx(VM &vm, const ClassInfo &ci) : fl_events::TextEvent(vm, ci) {}

void TextEventEx::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TextEventEx &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

TextEventEx::TextEventEx(ClassTraits::Traits &t) :
    Class(t), LINK_MOUSE_OVER("linkMouseOver"), LINK_MOUSE_OUT("linkMouseOut") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const MemberInfo TextEventEx::mi[2] = {
    {"LINK_MOUSE_OVER", NULL, offsetof(Classes::fl_gfx::TextEventEx, LINK_MOUSE_OVER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LINK_MOUSE_OUT", NULL, offsetof(Classes::fl_gfx::TextEventEx, LINK_MOUSE_OUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextEventEx::TextEventEx(VM &vm, const ClassInfo &ci) : fl_events::TextEvent(vm, ci) {}

Pickable<Traits> TextEventEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextEventEx(vm, AS3::fl_gfx::TextEventExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::TextEventExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo TextEventExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::TextEventEx::InstanceType),
    0, 2, 0, 2,
    "TextEventEx", "scaleform.gfx", &AS3::fl_events::TextEventTI,
    TypeInfo::None
};

const ClassInfo TextEventExCI = {
    &TextEventExTI,
    ClassTraits::fl_gfx::TextEventEx::MakeClassTraits,
    NULL,
    ClassTraits::fl_gfx::TextEventEx::mi,
    NULL,
    InstanceTraits::fl_gfx::TextEventEx::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

TextFieldEx::TextFieldEx(ClassTraits::Traits &t) :
    Class(t), VALIGN_NONE("none"), VALIGN_TOP("top"), VALIGN_CENTER("center"), VALIGN_BOTTOM("bottom"), TEXTAUTOSZ_NONE("none"),
    TEXTAUTOSZ_SHRINK("shrink"), TEXTAUTOSZ_FIT("fit"), VAUTOSIZE_NONE("none"), VAUTOSIZE_TOP("top"), VAUTOSIZE_CENTER("center"),
    VAUTOSIZE_BOTTOM("bottom") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_appendHtml, const Value,
                    Instances::fl_text::TextField *, const ASString &> TFunc_Classes_TextFieldEx_appendHtml;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setVerticalAlign, const Value,
                    Instances::fl_text::TextField *, const ASString &> TFunc_Classes_TextFieldEx_setVerticalAlign;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getVerticalAlign, ASString,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getVerticalAlign;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setVerticalAutoSize, const Value,
                    Instances::fl_text::TextField *, const ASString &> TFunc_Classes_TextFieldEx_setVerticalAutoSize;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getVerticalAutoSize, ASString,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getVerticalAutoSize;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setTextAutoSize, const Value,
                    Instances::fl_text::TextField *, const ASString &> TFunc_Classes_TextFieldEx_setTextAutoSize;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getTextAutoSize, ASString,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getTextAutoSize;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setIMEEnabled, const Value,
                    Instances::fl_text::TextField *, bool> TFunc_Classes_TextFieldEx_setIMEEnabled;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setImageSubstitutions, const Value,
                    Instances::fl_text::TextField *, const Value &> TFunc_Classes_TextFieldEx_setImageSubstitutions;
typedef ThunkFunc3<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_updateImageSubstitution, const Value,
                    Instances::fl_text::TextField *, const ASString &, Instances::fl_display::BitmapData *>
    TFunc_Classes_TextFieldEx_updateImageSubstitution;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setNoTranslate, const Value,
                    Instances::fl_text::TextField *, bool> TFunc_Classes_TextFieldEx_setNoTranslate;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getNoTranslate, bool, Instances::fl_text::TextField *>
    TFunc_Classes_TextFieldEx_getNoTranslate;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setBidirectionalTextEnabled, const Value,
                    Instances::fl_text::TextField *, bool> TFunc_Classes_TextFieldEx_setBidirectionalTextEnabled;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getBidirectionalTextEnabled, bool,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getBidirectionalTextEnabled;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setSelectionTextColor, const Value,
                    Instances::fl_text::TextField *, unsigned long> TFunc_Classes_TextFieldEx_setSelectionTextColor;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getSelectionTextColor, unsigned long,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getSelectionTextColor;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setSelectionBkgColor, const Value,
                    Instances::fl_text::TextField *, unsigned long> TFunc_Classes_TextFieldEx_setSelectionBkgColor;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getSelectionBkgColor, unsigned long,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getSelectionBkgColor;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setInactiveSelectionTextColor, const Value,
                    Instances::fl_text::TextField *, unsigned long> TFunc_Classes_TextFieldEx_setInactiveSelectionTextColor;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getInactiveSelectionTextColor, unsigned long,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getInactiveSelectionTextColor;
typedef ThunkFunc2<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_setInactiveSelectionBkgColor, const Value,
                    Instances::fl_text::TextField *, unsigned long> TFunc_Classes_TextFieldEx_setInactiveSelectionBkgColor;
typedef ThunkFunc1<Classes::fl_gfx::TextFieldEx, Classes::fl_gfx::TextFieldEx::mid_getInactiveSelectionBkgColor, unsigned long,
                    Instances::fl_text::TextField *> TFunc_Classes_TextFieldEx_getInactiveSelectionBkgColor;

template <> const TFunc_Classes_TextFieldEx_appendHtml::TMethod TFunc_Classes_TextFieldEx_appendHtml::Method
    = &Classes::fl_gfx::TextFieldEx::appendHtml;
template <> const TFunc_Classes_TextFieldEx_setVerticalAlign::TMethod TFunc_Classes_TextFieldEx_setVerticalAlign::Method
    = &Classes::fl_gfx::TextFieldEx::setVerticalAlign;
template <> const TFunc_Classes_TextFieldEx_getVerticalAlign::TMethod TFunc_Classes_TextFieldEx_getVerticalAlign::Method
    = &Classes::fl_gfx::TextFieldEx::getVerticalAlign;
template <> const TFunc_Classes_TextFieldEx_setVerticalAutoSize::TMethod TFunc_Classes_TextFieldEx_setVerticalAutoSize::Method
    = &Classes::fl_gfx::TextFieldEx::setVerticalAutoSize;
template <> const TFunc_Classes_TextFieldEx_getVerticalAutoSize::TMethod TFunc_Classes_TextFieldEx_getVerticalAutoSize::Method
    = &Classes::fl_gfx::TextFieldEx::getVerticalAutoSize;
template <> const TFunc_Classes_TextFieldEx_setTextAutoSize::TMethod TFunc_Classes_TextFieldEx_setTextAutoSize::Method
    = &Classes::fl_gfx::TextFieldEx::setTextAutoSize;
template <> const TFunc_Classes_TextFieldEx_getTextAutoSize::TMethod TFunc_Classes_TextFieldEx_getTextAutoSize::Method
    = &Classes::fl_gfx::TextFieldEx::getTextAutoSize;
template <> const TFunc_Classes_TextFieldEx_setIMEEnabled::TMethod TFunc_Classes_TextFieldEx_setIMEEnabled::Method
    = &Classes::fl_gfx::TextFieldEx::setIMEEnabled;
template <> const TFunc_Classes_TextFieldEx_setImageSubstitutions::TMethod TFunc_Classes_TextFieldEx_setImageSubstitutions::Method
    = &Classes::fl_gfx::TextFieldEx::setImageSubstitutions;
template <> const TFunc_Classes_TextFieldEx_updateImageSubstitution::TMethod TFunc_Classes_TextFieldEx_updateImageSubstitution::Method
    = &Classes::fl_gfx::TextFieldEx::updateImageSubstitution;
template <> const TFunc_Classes_TextFieldEx_setNoTranslate::TMethod TFunc_Classes_TextFieldEx_setNoTranslate::Method
    = &Classes::fl_gfx::TextFieldEx::setNoTranslate;
template <> const TFunc_Classes_TextFieldEx_getNoTranslate::TMethod TFunc_Classes_TextFieldEx_getNoTranslate::Method
    = &Classes::fl_gfx::TextFieldEx::getNoTranslate;
template <> const TFunc_Classes_TextFieldEx_setBidirectionalTextEnabled::TMethod TFunc_Classes_TextFieldEx_setBidirectionalTextEnabled::Method
    = &Classes::fl_gfx::TextFieldEx::setBidirectionalTextEnabled;
template <> const TFunc_Classes_TextFieldEx_getBidirectionalTextEnabled::TMethod TFunc_Classes_TextFieldEx_getBidirectionalTextEnabled::Method
    = &Classes::fl_gfx::TextFieldEx::getBidirectionalTextEnabled;
template <> const TFunc_Classes_TextFieldEx_setSelectionTextColor::TMethod TFunc_Classes_TextFieldEx_setSelectionTextColor::Method
    = &Classes::fl_gfx::TextFieldEx::setSelectionTextColor;
template <> const TFunc_Classes_TextFieldEx_getSelectionTextColor::TMethod TFunc_Classes_TextFieldEx_getSelectionTextColor::Method
    = &Classes::fl_gfx::TextFieldEx::getSelectionTextColor;
template <> const TFunc_Classes_TextFieldEx_setSelectionBkgColor::TMethod TFunc_Classes_TextFieldEx_setSelectionBkgColor::Method
    = &Classes::fl_gfx::TextFieldEx::setSelectionBkgColor;
template <> const TFunc_Classes_TextFieldEx_getSelectionBkgColor::TMethod TFunc_Classes_TextFieldEx_getSelectionBkgColor::Method
    = &Classes::fl_gfx::TextFieldEx::getSelectionBkgColor;
template <> const TFunc_Classes_TextFieldEx_setInactiveSelectionTextColor::TMethod TFunc_Classes_TextFieldEx_setInactiveSelectionTextColor::Method
    = &Classes::fl_gfx::TextFieldEx::setInactiveSelectionTextColor;
template <> const TFunc_Classes_TextFieldEx_getInactiveSelectionTextColor::TMethod TFunc_Classes_TextFieldEx_getInactiveSelectionTextColor::Method
    = &Classes::fl_gfx::TextFieldEx::getInactiveSelectionTextColor;
template <> const TFunc_Classes_TextFieldEx_setInactiveSelectionBkgColor::TMethod TFunc_Classes_TextFieldEx_setInactiveSelectionBkgColor::Method
    = &Classes::fl_gfx::TextFieldEx::setInactiveSelectionBkgColor;
template <> const TFunc_Classes_TextFieldEx_getInactiveSelectionBkgColor::TMethod TFunc_Classes_TextFieldEx_getInactiveSelectionBkgColor::Method
    = &Classes::fl_gfx::TextFieldEx::getInactiveSelectionBkgColor;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *TextFieldEx::tit[58] = {
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::StringTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::StringTI, &AS3::fl_display::BitmapDataTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl_text::TextFieldTI,
    NULL, &AS3::fl_text::TextFieldTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl_text::TextFieldTI,
};

const ThunkInfo TextFieldEx::ti[22] = {
    {TFunc_Classes_TextFieldEx_appendHtml::Func, &TextFieldEx::tit[0], "appendHtml", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setVerticalAlign::Func, &TextFieldEx::tit[3], "setVerticalAlign", NULL, Abc::NS_Public, CT_Method, 2, 2,
     0, 0, NULL},
    {TFunc_Classes_TextFieldEx_getVerticalAlign::Func, &TextFieldEx::tit[6], "getVerticalAlign", NULL, Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setVerticalAutoSize::Func, &TextFieldEx::tit[8], "setVerticalAutoSize", NULL, Abc::NS_Public, CT_Method,
     2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_getVerticalAutoSize::Func, &TextFieldEx::tit[11], "getVerticalAutoSize", NULL, Abc::NS_Public, CT_Method,
     1, 1, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setTextAutoSize::Func, &TextFieldEx::tit[13], "setTextAutoSize", NULL, Abc::NS_Public, CT_Method, 2, 2, 0,
     0, NULL},
    {TFunc_Classes_TextFieldEx_getTextAutoSize::Func, &TextFieldEx::tit[16], "getTextAutoSize", NULL, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Classes_TextFieldEx_setIMEEnabled::Func, &TextFieldEx::tit[18], "setIMEEnabled", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
    {TFunc_Classes_TextFieldEx_setImageSubstitutions::Func, &TextFieldEx::tit[21], "setImageSubstitutions", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_updateImageSubstitution::Func, &TextFieldEx::tit[24], "updateImageSubstitution", NULL, Abc::NS_Public,
     CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setNoTranslate::Func, &TextFieldEx::tit[28], "setNoTranslate", NULL, Abc::NS_Public, CT_Method, 2, 2, 0,
     0, NULL},
    {TFunc_Classes_TextFieldEx_getNoTranslate::Func, &TextFieldEx::tit[31], "getNoTranslate", NULL, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Classes_TextFieldEx_setBidirectionalTextEnabled::Func, &TextFieldEx::tit[33], "setBidirectionalTextEnabled", NULL,
     Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_getBidirectionalTextEnabled::Func, &TextFieldEx::tit[36], "getBidirectionalTextEnabled", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setSelectionTextColor::Func, &TextFieldEx::tit[38], "setSelectionTextColor", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_getSelectionTextColor::Func, &TextFieldEx::tit[41], "getSelectionTextColor", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setSelectionBkgColor::Func, &TextFieldEx::tit[43], "setSelectionBkgColor", NULL, Abc::NS_Public,
     CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_getSelectionBkgColor::Func, &TextFieldEx::tit[46], "getSelectionBkgColor", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setInactiveSelectionTextColor::Func, &TextFieldEx::tit[48], "setInactiveSelectionTextColor", NULL,
     Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_getInactiveSelectionTextColor::Func, &TextFieldEx::tit[51], "getInactiveSelectionTextColor", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_setInactiveSelectionBkgColor::Func, &TextFieldEx::tit[53], "setInactiveSelectionBkgColor", NULL,
     Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_TextFieldEx_getInactiveSelectionBkgColor::Func, &TextFieldEx::tit[56], "getInactiveSelectionBkgColor", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

const MemberInfo TextFieldEx::mi[11] = {
    {"VALIGN_NONE", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VALIGN_NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VALIGN_TOP", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VALIGN_TOP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VALIGN_CENTER", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VALIGN_CENTER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VALIGN_BOTTOM", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VALIGN_BOTTOM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TEXTAUTOSZ_NONE", NULL, offsetof(Classes::fl_gfx::TextFieldEx, TEXTAUTOSZ_NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TEXTAUTOSZ_SHRINK", NULL, offsetof(Classes::fl_gfx::TextFieldEx, TEXTAUTOSZ_SHRINK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"TEXTAUTOSZ_FIT", NULL, offsetof(Classes::fl_gfx::TextFieldEx, TEXTAUTOSZ_FIT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VAUTOSIZE_NONE", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VAUTOSIZE_NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VAUTOSIZE_TOP", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VAUTOSIZE_TOP), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VAUTOSIZE_CENTER", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VAUTOSIZE_CENTER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"VAUTOSIZE_BOTTOM", NULL, offsetof(Classes::fl_gfx::TextFieldEx, VAUTOSIZE_BOTTOM), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextFieldEx::TextFieldEx(VM &vm, const ClassInfo &ci) : fl_gfx::InteractiveObjectEx(vm, ci) {}

Pickable<Traits> TextFieldEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextFieldEx(vm, AS3::fl_gfx::TextFieldExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::TextFieldExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo TextFieldExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::TextFieldEx::InstanceType),
    22, 11, 0, 0,
    "TextFieldEx", "scaleform.gfx", &AS3::fl_gfx::InteractiveObjectExTI,
    TypeInfo::None
};

const ClassInfo TextFieldExCI = {
    &TextFieldExTI,
    ClassTraits::fl_gfx::TextFieldEx::MakeClassTraits,
    ClassTraits::fl_gfx::TextFieldEx::ti,
    ClassTraits::fl_gfx::TextFieldEx::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

void GamePad::supportsAnalogEvents(bool &result) {
    result = true;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_gfx::GamePad, Classes::fl_gfx::GamePad::mid_supportsAnalogEvents, bool>
    TFunc_Classes_GamePad_supportsAnalogEvents;

template <> const TFunc_Classes_GamePad_supportsAnalogEvents::TMethod TFunc_Classes_GamePad_supportsAnalogEvents::Method
    = &Classes::fl_gfx::GamePad::supportsAnalogEvents;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *GamePad::tit[1] = {
    &AS3::fl::BooleanTI,
};

const ThunkInfo GamePad::ti[1] = {
    {TFunc_Classes_GamePad_supportsAnalogEvents::Func, &GamePad::tit[0], "supportsAnalogEvents", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

const MemberInfo GamePad::mi[29] = {
    {"PAD_NONE", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_NONE), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_BACK", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_BACK), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_START", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_START), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_A", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_A), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_B", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_B), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_X", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_X), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_Y", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_Y), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_R1", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_R1), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_L1", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_L1), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_R2", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_R2), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_L2", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_L2), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_UP", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_UP), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_DOWN", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_DOWN), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_RIGHT", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_RIGHT), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_LEFT", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_LEFT), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_PLUS", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_PLUS), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_MINUS", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_MINUS), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_1", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_1), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_2", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_2), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_H", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_H), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_C", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_C), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_Z", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_Z), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_O", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_O), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_T", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_T), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_S", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_S), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_SELECT", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_SELECT), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_HOME", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_HOME), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_RT", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_RT), Abc::NS_Public, SlotInfo::BT_Value, 1},
    {"PAD_LT", NULL, offsetof(Classes::fl_gfx::GamePad, PAD_LT), Abc::NS_Public, SlotInfo::BT_Value, 1},
};

GamePad::GamePad(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> GamePad::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GamePad(vm, AS3::fl_gfx::GamePadCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::GamePadCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo GamePadTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::GamePad::InstanceType),
    1, 29, 0, 0,
    "GamePad", "scaleform.gfx", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo GamePadCI = {
    &GamePadTI,
    ClassTraits::fl_gfx::GamePad::MakeClassTraits,
    ClassTraits::fl_gfx::GamePad::ti,
    ClassTraits::fl_gfx::GamePad::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_codeGet, unsigned long>
    TFunc_Instances_GamePadAnalogEvent_codeGet;
typedef ThunkFunc1<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_codeSet, const Value, unsigned long>
    TFunc_Instances_GamePadAnalogEvent_codeSet;
typedef ThunkFunc0<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_controllerIdxGet, unsigned long>
    TFunc_Instances_GamePadAnalogEvent_controllerIdxGet;
typedef ThunkFunc1<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_controllerIdxSet, const Value,
                    unsigned long> TFunc_Instances_GamePadAnalogEvent_controllerIdxSet;
typedef ThunkFunc0<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_xvalueGet, double>
    TFunc_Instances_GamePadAnalogEvent_xvalueGet;
typedef ThunkFunc1<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_xvalueSet, const Value, double>
    TFunc_Instances_GamePadAnalogEvent_xvalueSet;
typedef ThunkFunc0<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_yvalueGet, double>
    TFunc_Instances_GamePadAnalogEvent_yvalueGet;
typedef ThunkFunc1<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_yvalueSet, const Value, double>
    TFunc_Instances_GamePadAnalogEvent_yvalueSet;
typedef ThunkFunc0<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_clone,
                    SPtr<Instances::fl_events::Event>> TFunc_Instances_GamePadAnalogEvent_clone;
typedef ThunkFunc0<Instances::fl_gfx::GamePadAnalogEvent, Instances::fl_gfx::GamePadAnalogEvent::mid_toString, ASString>
    TFunc_Instances_GamePadAnalogEvent_toString;

template <> const TFunc_Instances_GamePadAnalogEvent_codeGet::TMethod TFunc_Instances_GamePadAnalogEvent_codeGet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::codeGet;
template <> const TFunc_Instances_GamePadAnalogEvent_codeSet::TMethod TFunc_Instances_GamePadAnalogEvent_codeSet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::codeSet;
template <> const TFunc_Instances_GamePadAnalogEvent_controllerIdxGet::TMethod TFunc_Instances_GamePadAnalogEvent_controllerIdxGet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::controllerIdxGet;
template <> const TFunc_Instances_GamePadAnalogEvent_controllerIdxSet::TMethod TFunc_Instances_GamePadAnalogEvent_controllerIdxSet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::controllerIdxSet;
template <> const TFunc_Instances_GamePadAnalogEvent_xvalueGet::TMethod TFunc_Instances_GamePadAnalogEvent_xvalueGet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::xvalueGet;
template <> const TFunc_Instances_GamePadAnalogEvent_xvalueSet::TMethod TFunc_Instances_GamePadAnalogEvent_xvalueSet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::xvalueSet;
template <> const TFunc_Instances_GamePadAnalogEvent_yvalueGet::TMethod TFunc_Instances_GamePadAnalogEvent_yvalueGet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::yvalueGet;
template <> const TFunc_Instances_GamePadAnalogEvent_yvalueSet::TMethod TFunc_Instances_GamePadAnalogEvent_yvalueSet::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::yvalueSet;
template <> const TFunc_Instances_GamePadAnalogEvent_clone::TMethod TFunc_Instances_GamePadAnalogEvent_clone::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::clone;
template <> const TFunc_Instances_GamePadAnalogEvent_toString::TMethod TFunc_Instances_GamePadAnalogEvent_toString::Method
    = &Instances::fl_gfx::GamePadAnalogEvent::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {

GamePadAnalogEvent::GamePadAnalogEvent(InstanceTraits::Traits &t) : Event(t) {}

void GamePadAnalogEvent::codeGet(unsigned long &result) {
    result = Code;
}

void GamePadAnalogEvent::codeSet(const Value &result, unsigned long value) {
    Code = value;
}

void GamePadAnalogEvent::controllerIdxGet(unsigned long &result) {
    result = ControllerIdx;
}

void GamePadAnalogEvent::controllerIdxSet(const Value &result, unsigned long value) {
    ControllerIdx = value;
}

void GamePadAnalogEvent::xvalueGet(double &result) {
    result = XValue;
}

void GamePadAnalogEvent::xvalueSet(const Value &result, double value) {
    XValue = value;
}

void GamePadAnalogEvent::yvalueGet(double &result) {
    result = YValue;
}

void GamePadAnalogEvent::yvalueSet(const Value &result, double value) {
    YValue = value;
}

void GamePadAnalogEvent::clone(SPtr<fl_events::Event> &result) {
    result = Clone().GetPtr();
}

void GamePadAnalogEvent::toString(ASString &result) {
    Value value;
    VM &vm = GetVM();
    const Value params[9] = {
        Value(vm.GetStringManager().CreateConstString("GamePadAnalogEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("code")),
        Value(vm.GetStringManager().CreateConstString("controllerIdx")),
        Value(vm.GetStringManager().CreateConstString("xvalue")),
        Value(vm.GetStringManager().CreateConstString("yvalue")),
    };
    formatToString(value, 9, params);
    value.Convert2String(result);
}

SPtr<fl_events::Event> GamePadAnalogEvent::clone() {
    SPtr<Event> result;
    result = Clone().GetPtr();
    return result;
}

Object *GamePadAnalogEvent::GetEventClass() const {
    return static_cast<ASVM &>(GetVM()).GamePadAnalogEventClass;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {

const TypeInfo *GamePadAnalogEvent::tit[14] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_events::EventTI,
    &AS3::fl::StringTI,
};

const ThunkInfo GamePadAnalogEvent::ti[10] = {
    {TFunc_Instances_GamePadAnalogEvent_codeGet::Func, &GamePadAnalogEvent::tit[0], "code", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GamePadAnalogEvent_codeSet::Func, &GamePadAnalogEvent::tit[1], "code", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GamePadAnalogEvent_controllerIdxGet::Func, &GamePadAnalogEvent::tit[3], "controllerIdx", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_GamePadAnalogEvent_controllerIdxSet::Func, &GamePadAnalogEvent::tit[4], "controllerIdx", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_GamePadAnalogEvent_xvalueGet::Func, &GamePadAnalogEvent::tit[6], "xvalue", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_GamePadAnalogEvent_xvalueSet::Func, &GamePadAnalogEvent::tit[7], "xvalue", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_GamePadAnalogEvent_yvalueGet::Func, &GamePadAnalogEvent::tit[9], "yvalue", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_GamePadAnalogEvent_yvalueSet::Func, &GamePadAnalogEvent::tit[10], "yvalue", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_GamePadAnalogEvent_clone::Func, &GamePadAnalogEvent::tit[12], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_GamePadAnalogEvent_toString::Func, &GamePadAnalogEvent::tit[13], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
};

GamePadAnalogEvent::GamePadAnalogEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

void GamePadAnalogEvent::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<GamePadAnalogEvent &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

GamePadAnalogEvent::GamePadAnalogEvent(ClassTraits::Traits &t) :
    Class(t), CHANGE("gamePadAnalogChange") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const MemberInfo GamePadAnalogEvent::mi[1] = {
    {"CHANGE", NULL, offsetof(Classes::fl_gfx::GamePadAnalogEvent, CHANGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

GamePadAnalogEvent::GamePadAnalogEvent(VM &vm, const ClassInfo &ci) : fl_events::Event(vm, ci) {}

Pickable<Traits> GamePadAnalogEvent::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GamePadAnalogEvent(vm, AS3::fl_gfx::GamePadAnalogEventCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::GamePadAnalogEventCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo GamePadAnalogEventTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::GamePadAnalogEvent::InstanceType),
    0, 1, 10, 0,
    "GamePadAnalogEvent", "scaleform.gfx", &AS3::fl_events::EventTI,
    TypeInfo::None
};

const ClassInfo GamePadAnalogEventCI = {
    &GamePadAnalogEventTI,
    ClassTraits::fl_gfx::GamePadAnalogEvent::MakeClassTraits,
    NULL,
    ClassTraits::fl_gfx::GamePadAnalogEvent::mi,
    InstanceTraits::fl_gfx::GamePadAnalogEvent::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx {

IMEEx::IMEEx(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_gfx::IMEEx, Classes::fl_gfx::IMEEx::mid_getIMECandidateListStyle,
                    SPtr<Instances::fl_gfx::IMECandidateListStyle>> TFunc_Classes_IMEEx_getIMECandidateListStyle;
typedef ThunkFunc1<Classes::fl_gfx::IMEEx, Classes::fl_gfx::IMEEx::mid_setIMECandidateListStyle, const Value,
                    Instances::fl_gfx::IMECandidateListStyle *> TFunc_Classes_IMEEx_setIMECandidateListStyle;
typedef ThunkFunc3<Classes::fl_gfx::IMEEx, Classes::fl_gfx::IMEEx::mid_SendLangBarMessage, const Value, Instances::fl_display::Sprite *,
                    const ASString &, const ASString &> TFunc_Classes_IMEEx_SendLangBarMessage;
typedef ThunkFunc0<Classes::fl_gfx::IMEEx, Classes::fl_gfx::IMEEx::mid_GetOSVersion, ASString> TFunc_Classes_IMEEx_GetOSVersion;
typedef ThunkFunc0<Classes::fl_gfx::IMEEx, Classes::fl_gfx::IMEEx::mid_GetCompositionString, ASString>
    TFunc_Classes_IMEEx_GetCompositionString;

template <> const TFunc_Classes_IMEEx_getIMECandidateListStyle::TMethod TFunc_Classes_IMEEx_getIMECandidateListStyle::Method
    = &Classes::fl_gfx::IMEEx::getIMECandidateListStyle;
template <> const TFunc_Classes_IMEEx_setIMECandidateListStyle::TMethod TFunc_Classes_IMEEx_setIMECandidateListStyle::Method
    = &Classes::fl_gfx::IMEEx::setIMECandidateListStyle;
template <> const TFunc_Classes_IMEEx_SendLangBarMessage::TMethod TFunc_Classes_IMEEx_SendLangBarMessage::Method
    = &Classes::fl_gfx::IMEEx::SendLangBarMessage;
template <> const TFunc_Classes_IMEEx_GetOSVersion::TMethod TFunc_Classes_IMEEx_GetOSVersion::Method
    = &Classes::fl_gfx::IMEEx::GetOSVersion;
template <> const TFunc_Classes_IMEEx_GetCompositionString::TMethod TFunc_Classes_IMEEx_GetCompositionString::Method
    = &Classes::fl_gfx::IMEEx::GetCompositionString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx {

const TypeInfo *IMEEx::tit[9] = {
    &AS3::fl_gfx::IMECandidateListStyleTI,
    NULL, &AS3::fl_gfx::IMECandidateListStyleTI,
    NULL, &AS3::fl_display::SpriteTI, &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
};

const ThunkInfo IMEEx::ti[5] = {
    {TFunc_Classes_IMEEx_getIMECandidateListStyle::Func, &IMEEx::tit[0], "getIMECandidateListStyle", NULL, Abc::NS_Public, CT_Method, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_IMEEx_setIMECandidateListStyle::Func, &IMEEx::tit[1], "setIMECandidateListStyle", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {TFunc_Classes_IMEEx_SendLangBarMessage::Func, &IMEEx::tit[3], "SendLangBarMessage", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Classes_IMEEx_GetOSVersion::Func, &IMEEx::tit[7], "GetOSVersion", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_IMEEx_GetCompositionString::Func, &IMEEx::tit[8], "GetCompositionString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
};

IMEEx::IMEEx(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> IMEEx::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IMEEx(vm, AS3::fl_gfx::IMEExCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_gfx::IMEExCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_gfx

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_gfx {

const TypeInfo IMEExTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_gfx::IMEEx::InstanceType),
    5, 0, 0, 0,
    "IMEEx", "scaleform.gfx", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo IMEExCI = {
    &IMEExTI,
    ClassTraits::fl_gfx::IMEEx::MakeClassTraits,
    ClassTraits::fl_gfx::IMEEx::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_gfx
