#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_accessibility { class AccessibilityProperties; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_accessibility { class AccessibilityProperties; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_accessibility { class AccessibilityProperties; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_accessibility { class AccessibilityProperties; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_accessibility {

extern const Scaleform::GFx::AS3::TypeInfo AccessibilityPropertiesTI;
extern const Scaleform::GFx::AS3::ClassInfo AccessibilityPropertiesCI;

}  // namespace fl_accessibility

namespace Instances {

namespace fl_accessibility {

class AccessibilityProperties : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_accessibility::AccessibilityProperties ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_accessibility::AccessibilityPropertiesTI; }
protected:
    AccessibilityProperties(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::ASString description;  // 0x40
    bool forceSimple;  // 0x48
    Scaleform::GFx::ASString name;  // 0x50
    bool noAutoLabeling;  // 0x58
    Scaleform::GFx::ASString shortcut;  // 0x60
    bool silent;  // 0x68
};

}  // namespace fl_accessibility

}  // namespace Instances

namespace InstanceTraits {

namespace fl_accessibility {

class AccessibilityProperties : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties InstanceType;
    AccessibilityProperties(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[6];
};

}  // namespace fl_accessibility

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_accessibility {

class AccessibilityProperties : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties InstanceType;
    AccessibilityProperties(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_accessibility

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
