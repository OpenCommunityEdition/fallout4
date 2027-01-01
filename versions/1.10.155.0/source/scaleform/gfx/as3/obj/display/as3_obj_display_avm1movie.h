#pragma once
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class AVM1Movie; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class AVM1Movie; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class AVM1Movie; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class AVM1Movie; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo AVM1MovieTI;
extern const Scaleform::GFx::AS3::ClassInfo AVM1MovieCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class AVM1Movie : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::AVM1Movie ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::AVM1MovieTI; }
protected:
    AVM1Movie(Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class AVM1Movie : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie InstanceType;
    AVM1Movie(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class AVM1Movie : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie InstanceType;
    AVM1Movie(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
