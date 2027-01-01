#include <stddef.h>
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_accessibility.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_accessibilityimplementation.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_accessibilityproperties.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_isearchabletext.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_isimpletextselection.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"

#undef errno

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_accessibility {

AccessibilityImplementation::AccessibilityImplementation(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), errno(0), stub(false) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_accessibility {

Accessibility::Accessibility(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_accessibility {

Accessibility::Accessibility(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Accessibility::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Accessibility(vm, AS3::fl_accessibility::AccessibilityCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_accessibility::AccessibilityCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

const TypeInfo *Accessibility_tit[2] = {
    &AS3::fl::BooleanTI,
    NULL,
};

const ThunkInfo Accessibility_ti[2] = {
    {&ThunkInfo::EmptyFunc, &Accessibility_tit[0], "active", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Accessibility_tit[1], "updateProperties", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_accessibility {

const TypeInfo AccessibilityTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_accessibility::Accessibility::InstanceType),
    2, 0, 0, 0,
    "Accessibility", "flash.accessibility", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo AccessibilityCI = {
    &AccessibilityTI,
    ClassTraits::fl_accessibility::Accessibility::MakeClassTraits,
    ClassTraits::fl_accessibility::Accessibility_ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_accessibility {

const TypeInfo *AccessibilityImplementation::tit[22] = {
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::uintTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::RectangleTI,
};

const ThunkInfo AccessibilityImplementation::ti[12] = {
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[0], "accDoDefaultAction", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[2], "accLocation", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[4], "accSelect", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[7], "get_accDefaultAction", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[9], "get_accFocus", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[10], "get_accName", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[12], "get_accRole", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[14], "get_accSelection", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[15], "get_accState", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[17], "get_accValue", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[19], "getChildIDArray", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &AccessibilityImplementation::tit[20], "isLabeledBy", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

const MemberInfo AccessibilityImplementation::mi[2] = {
    {"errno", NULL, offsetof(Instances::fl_accessibility::AccessibilityImplementation, errno), Abc::NS_Public, SlotInfo::BT_UInt, 0},
    {"stub", NULL, offsetof(Instances::fl_accessibility::AccessibilityImplementation, stub), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
};

AccessibilityImplementation::AccessibilityImplementation(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_accessibility {

AccessibilityImplementation::AccessibilityImplementation(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> AccessibilityImplementation::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) AccessibilityImplementation(vm, AS3::fl_accessibility::AccessibilityImplementationCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_accessibility::AccessibilityImplementationCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_accessibility {

const TypeInfo AccessibilityImplementationTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_accessibility::AccessibilityImplementation::InstanceType),
    0, 0, 12, 2,
    "AccessibilityImplementation", "flash.accessibility", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo AccessibilityImplementationCI = {
    &AccessibilityImplementationTI,
    ClassTraits::fl_accessibility::AccessibilityImplementation::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_accessibility::AccessibilityImplementation::ti,
    InstanceTraits::fl_accessibility::AccessibilityImplementation::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_accessibility {

const MemberInfo AccessibilityProperties::mi[6] = {
    {"description", NULL, offsetof(Instances::fl_accessibility::AccessibilityProperties, description), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"forceSimple", NULL, offsetof(Instances::fl_accessibility::AccessibilityProperties, forceSimple), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"name", NULL, offsetof(Instances::fl_accessibility::AccessibilityProperties, name), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"noAutoLabeling", NULL, offsetof(Instances::fl_accessibility::AccessibilityProperties, noAutoLabeling), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"shortcut", NULL, offsetof(Instances::fl_accessibility::AccessibilityProperties, shortcut), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"silent", NULL, offsetof(Instances::fl_accessibility::AccessibilityProperties, silent), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
};

AccessibilityProperties::AccessibilityProperties(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void AccessibilityProperties::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<AccessibilityProperties &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_accessibility {

AccessibilityProperties::AccessibilityProperties(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> AccessibilityProperties::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) AccessibilityProperties(vm, AS3::fl_accessibility::AccessibilityPropertiesCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_accessibility::AccessibilityPropertiesCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_accessibility {

const TypeInfo AccessibilityPropertiesTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_accessibility::AccessibilityProperties::InstanceType),
    0, 0, 0, 6,
    "AccessibilityProperties", "flash.accessibility", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo AccessibilityPropertiesCI = {
    &AccessibilityPropertiesTI,
    ClassTraits::fl_accessibility::AccessibilityProperties::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_accessibility::AccessibilityProperties::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_accessibility {

ISearchableText::ISearchableText(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ISearchableText::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ISearchableText(vm, AS3::fl_accessibility::ISearchableTextCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_accessibility::ISearchableTextCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_accessibility {

const TypeInfo *ISearchableText_tit[1] = {
    &AS3::fl::StringTI,
};

const ThunkInfo ISearchableText_ti[1] = {
    {&ThunkInfo::EmptyFunc, &ISearchableText_tit[0], "searchText", "flash.accessibility:ISearchableText", Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_accessibility {

const TypeInfo ISearchableTextTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_accessibility::ISearchableText::InstanceType),
    0, 0, 1, 0,
    "ISearchableText", "flash.accessibility", NULL,
    TypeInfo::None
};

const ClassInfo ISearchableTextCI = {
    &ISearchableTextTI,
    ClassTraits::fl_accessibility::ISearchableText::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_accessibility::ISearchableText_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_accessibility {

ISimpleTextSelection::ISimpleTextSelection(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ISimpleTextSelection::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ISimpleTextSelection(vm, AS3::fl_accessibility::ISimpleTextSelectionCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_accessibility::ISimpleTextSelectionCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_accessibility {

const TypeInfo *ISimpleTextSelection_tit[2] = {
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
};

const ThunkInfo ISimpleTextSelection_ti[2] = {
    {&ThunkInfo::EmptyFunc, &ISimpleTextSelection_tit[0], "selectionActiveIndex", "flash.accessibility:ISimpleTextSelection",
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &ISimpleTextSelection_tit[1], "selectionAnchorIndex", "flash.accessibility:ISimpleTextSelection",
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_accessibility

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_accessibility {

const TypeInfo ISimpleTextSelectionTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface,
    sizeof(ClassTraits::fl_accessibility::ISimpleTextSelection::InstanceType),
    0, 0, 2, 0,
    "ISimpleTextSelection", "flash.accessibility", NULL,
    TypeInfo::None
};

const ClassInfo ISimpleTextSelectionCI = {
    &ISimpleTextSelectionTI,
    ClassTraits::fl_accessibility::ISimpleTextSelection::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_accessibility::ISimpleTextSelection_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_accessibility
