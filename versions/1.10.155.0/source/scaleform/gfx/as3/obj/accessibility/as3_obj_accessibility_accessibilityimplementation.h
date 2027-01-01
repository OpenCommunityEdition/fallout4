#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_accessibility { class AccessibilityImplementation; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_accessibility { class AccessibilityImplementation; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_accessibility { class AccessibilityImplementation; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_accessibility { class AccessibilityImplementation; }}}}}
#undef errno  // a member of the class has this name

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_accessibility {

extern const Scaleform::GFx::AS3::TypeInfo AccessibilityImplementationTI;
extern const Scaleform::GFx::AS3::ClassInfo AccessibilityImplementationCI;

}  // namespace fl_accessibility

namespace Instances {

namespace fl_accessibility {

class AccessibilityImplementation : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_accessibility::AccessibilityImplementation ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_accessibility::AccessibilityImplementationTI; }
protected:
    AccessibilityImplementation(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    unsigned long errno;  // 0x40
    bool stub;  // 0x44
};

}  // namespace fl_accessibility

}  // namespace Instances

namespace InstanceTraits {

namespace fl_accessibility {

class AccessibilityImplementation : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation InstanceType;
    AccessibilityImplementation(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
    static const Scaleform::GFx::AS3::ThunkInfo ti[12];
    static const Scaleform::GFx::AS3::TypeInfo * tit[22];
};

}  // namespace fl_accessibility

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_accessibility {

class AccessibilityImplementation : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation InstanceType;
    AccessibilityImplementation(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_accessibility

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
