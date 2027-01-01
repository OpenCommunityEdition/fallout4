// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_Accessibility_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_accessibilityimplementation.h"
#include "scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_accessibilityproperties.h"
#include "scaleform/kernel/sf_refcount.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>::Pickable(Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>::Pickable(Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties *);
template Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>::GetPtr() const;
template struct Emit<Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> (*)(Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties &), &Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties::MakeInstance>;
